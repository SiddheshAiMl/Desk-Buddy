#requires -Version 7.2
param([switch]$Usb, [string]$Cli = "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe",
      [string]$Config = "$HOME\.arduinoIDE\arduino-cli.yaml")
$ErrorActionPreference = "Stop"
$root = Join-Path $env:LOCALAPPDATA DeskBuddy
$src = Join-Path $PSScriptRoot firmware/DeskBuddy
$secret = Join-Path $src secrets.h
$private = Join-Path $root owner.p8
$pub = Join-Path $src ota_key.h
$board = 'esp32:esp32:esp32c3:CDCOnBoot=cdc,PartitionScheme=min_spiffs'
# Without the Arduino IDE, use a standalone arduino-cli and its own configuration.
if (!(Test-Path $Cli)) {
  if ($PSBoundParameters.ContainsKey('Cli')) {throw "No Arduino CLI at $Cli"}
  $Cli = (Get-Command arduino-cli -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1).Source
  if (!$Cli) {throw 'Install Arduino IDE 2 or arduino-cli.'}
}
$settings = @()
if (Test-Path $Config) {$settings = @('--config-file', $Config)}
elseif ($PSBoundParameters.ContainsKey('Config')) {throw "No Arduino configuration at $Config"}
# An optional, ignored header selects the hardware. See docs/hardware.
$hardware = Join-Path $src hardware_local.h
$hardwareProfile = 'prototype'
if (Test-Path $hardware) {
  $choice = [regex]::Match((Get-Content $hardware -Raw), '(?m)^\s*#\s*define\s+BUDDY_PROFILE\s+(\w+)')
  if ($choice.Success) {$hardwareProfile = $choice.Groups[1].Value}
}
Write-Host "Hardware profile: $hardwareProfile"
New-Item -ItemType Directory -Force $root | Out-Null
if (!(Test-Path $secret)) { throw 'Prepare the ignored secrets.h first.' }
$signer = [Security.Cryptography.ECDsa]::Create([Security.Cryptography.ECCurve+NamedCurves]::nistP256)
$scope = [Security.Cryptography.DataProtectionScope]::CurrentUser
try {
  if (!(Test-Path $private)) {
    if (!$Usb -or (Test-Path $pub)) {throw 'Missing signing key. Restore it or provision a new key via USB.'}
    $protected = [Security.Cryptography.ProtectedData]::Protect($signer.ExportPkcs8PrivateKey(), $null, $scope)
    [IO.File]::WriteAllBytes($private, $protected)
  }
  $key = [Security.Cryptography.ProtectedData]::Unprotect([IO.File]::ReadAllBytes($private), $null, $scope)
  $read = 0
  $signer.ImportPkcs8PrivateKey($key, [ref]$read)
  $line = 'const unsigned char otaPublicKey[] = {' + ($signer.ExportSubjectPublicKeyInfo() -join ',') + '};'
  if ((Test-Path $pub) -and (Get-Content $pub -Raw).Trim() -ne $line) {throw 'Unexpected signing key for this project.'}
  if (!(Test-Path $pub)) {Set-Content -Path $pub -Value $line -Encoding ascii}
  $sketch = $src
  $build = Join-Path $root build04
  if (!$Usb) {
    # Compile a fresh staging sketch without Wi-Fi or cloud credentials.
    $sketch = Join-Path $root "ota-src/DeskBuddy"
    New-Item -ItemType Directory -Force $sketch | Out-Null
    # Drop the last build's hardware choice. The copy below restores a current one.
    $staged = Join-Path $sketch hardware_local.h
    if (Test-Path $staged -PathType Leaf) {Remove-Item -LiteralPath $staged}
    foreach ($existing in Get-ChildItem $sketch) {
      if (($existing.Attributes -band [IO.FileAttributes]::ReparsePoint) -or
          $existing.PSIsContainer -or $existing.Extension -notin '.ino','.h' -or
          !(Test-Path (Join-Path $src $existing.Name))) {throw "Review unexpected staging file $existing"}
    }
    Get-ChildItem $src -File | Where-Object { $_.Name -ne 'secrets.h' -and $_.Extension -in '.h','.ino' } |
        Copy-Item -Destination $sketch
    $template = Get-Content $secret | Where-Object {$_ -match '^#define BLYNK_TEMPLATE_(ID|NAME) "[^"]*"\s*$'}
    if ($template.Count -ne 2) {throw 'Expected two Blynk template definitions.'}
    @($template) + @('#define BLYNK_AUTH_TOKEN ""','const char* WIFI_SSID = "";','const char* WIFI_PASS = "";') |
        Set-Content -Encoding utf8NoBOM (Join-Path $sketch secrets.h)
    $build = Join-Path $root ota-build
  }
  & $Cli @settings compile --jobs 6 -b $board --build-path $build $sketch
  if ($LASTEXITCODE) {throw 'Firmware compilation failed.'}
  if ($Usb) {Write-Host "USB build ready in $build"; return}
  $image = [IO.File]::ReadAllBytes((Join-Path $build DeskBuddy.ino.bin))
  if ($image.Length -gt 1966080 -or $image[0] -ne 0xe9) {throw 'Invalid app image.'}
  $binary = [Text.Encoding]::UTF8.GetString($image)
  foreach ($setting in Get-Content $secret) {
    if ($setting -match '(?:WIFI_SSID|WIFI_PASS|BLYNK_AUTH_TOKEN)[^"]*"([^"]+)"' -and
        $binary.Contains($Matches[1])) {throw 'Private settings found in the OTA image.'}
  }
  $hash = [Security.Cryptography.SHA256]::HashData($image)
  $format = [Security.Cryptography.DSASignatureFormat]::Rfc3279DerSequence
  $sig = $signer.SignHash($hash, $format)
  if (!$signer.VerifyHash($hash, $sig, $format)) {throw 'Invalid package signature.'}
  $header = [byte[]]::new(116)
  [Text.Encoding]::ASCII.GetBytes('DB04').CopyTo($header, 0)
  [BitConverter]::GetBytes($image.Length).CopyTo($header, 4)
  $hash.CopyTo($header, 8)
  $header[40] = $sig.Length
  $sig.CopyTo($header, 41)
  $out = Join-Path $root 'DeskBuddy.dbota'
  $stream = [IO.File]::Create($out)
  try { $stream.Write($header); $stream.Write($image) } finally { $stream.Dispose() }
  Write-Host "Signed update ready at $out"
} finally { $signer.Dispose() }
