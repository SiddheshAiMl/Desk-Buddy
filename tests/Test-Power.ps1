#requires -Version 7.2
# Read-only power-work diagnostic. Doesn't require USB, switch pages or estimate current.
param([ValidateRange(2,300)][int]$Seconds=10)
$ErrorActionPreference = 'Stop'
$record = Get-Content -Raw (Join-Path $env:LOCALAPPDATA 'DeskBuddy/Device-login.txt')
$key = [regex]::Match($record, '[0-9a-f]{24}').Value
$address = [regex]::Match($record, '\b(?:192\.168|10\.\d{1,3}|172\.(?:1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}\b').Value
if (!$key -or !$address) { throw 'Check the private Windows pairing file.' }
$headers = @{Authorization='Basic '+[Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes('buddy:'+$key))}
function Get-DisplayWork {
  $status = Invoke-RestMethod "http://$address/power" -Headers $headers -NoProxy -TimeoutSec 15 -MaximumRedirection 0
  if ($null -eq $status.oledBytes) {throw 'Missing display counters. Requires firmware 0.6 or later.'}
  return $status
}
$before = Get-DisplayWork
Start-Sleep -Seconds $Seconds
$after = Get-DisplayWork
$frames = $after.renders - $before.renders
$bytes = $after.oledBytes - $before.oledBytes
if ($after.ms -le $before.ms -or $frames -lt 0 -or $bytes -lt 0) {throw 'Device restarted or counters rolled over. Repeat the sample.'}
if ($after.errors -ne $before.errors) {throw 'OLED transfer failed during sample. Check display connection.'}
if ($bytes -gt 1024 * $frames) {throw 'Unexpected OLED transfer count.'}
[pscustomobject]@{
  Seconds = [Math]::Round(($after.ms - $before.ms)/1000,2)
  CpuMHz = $after.cpuMHz
  WifiModemSleep = $after.wifiSleep -gt 0
  Frames = $frames
  IdenticalFramesSkipped = $after.skipped - $before.skipped
  PreviousFullFrameBytes = 1024 * $frames
  ActualPixelBytes = $bytes
  PixelTrafficReductionPercent = if ($frames) {[Math]::Round(100*(1-$bytes/(1024*$frames)),1)}
}
