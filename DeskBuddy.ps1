param([string]$Port='COM10',[switch]$ShowKey,[switch]$TestTimer,[switch]$TestDashboard)
$ErrorActionPreference='Stop'
$serial=[System.IO.Ports.SerialPort]::new($Port,115200)
$serial.DtrEnable=$true
$serial.Open()
try {
  Start-Sleep -Milliseconds 800
  $serial.WriteLine('key')
  $data=''
  for($i=0;$i -lt 35;$i++){
    Start-Sleep -Milliseconds 500
    $data+=$serial.ReadExisting()
    $key=[regex]::Match($data,'(?m)^[a-f0-9]{24}(?=\r?$)').Value
    $status=[regex]::Match($data,'Desk Buddy oled=\S+ wifi=1 [^\r\n]*?ip=([0-9.]+)')
    if($key -and $status.Success){break}
  }
} finally { $serial.Close() }
if(!$key){throw 'No Desk Buddy key received. Check USB and close Serial Monitor.'}
if($ShowKey){Write-Host "Username buddy, device key $key"}
if(!$status.Success){throw 'No Wi-Fi address. Check the network and retry.'}
Write-Host $status.Value
$ip=$status.Groups[1].Value
if($ip -notmatch '^(10\.|192\.168\.|172\.(1[6-9]|2[0-9]|3[01])\.)'){throw 'Expected a private LAN IP'}
$base="http://$ip"
Write-Host "Local controls $base"
$headers=@{Authorization='Basic '+[Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes("buddy:"+$key));'X-Buddy'='1'}
function Get-DeskState {Invoke-RestMethod "$base/state" -Headers $headers -TimeoutSec 5 -NoProxy -MaximumRedirection 0}
function Set-DeskTimer([int]$action){Invoke-RestMethod "$base/set" -Method Post -Headers $headers -Body @{'20'=[string]$action} -TimeoutSec 5 -NoProxy -MaximumRedirection 0 | Out-Null}
$initial=Get-DeskState
if($initial.Length -ne 40){throw 'Unexpected device state'}
Write-Host "Local API OK. Page $($initial[9]), brightness $($initial[4]), speed $($initial[13])"
if($TestDashboard){
  $panel=Invoke-WebRequest "$base/" -Headers $headers -NoProxy -MaximumRedirection 0 -TimeoutSec 8
  if(!$panel.Content.Contains('/hello') -or !$panel.Content.Contains('Idle seconds')){throw 'Old dashboard detected'}
  $settings=Invoke-RestMethod "$base/personality" -Headers $headers -NoProxy -MaximumRedirection 0 -TimeoutSec 8
  if($settings.face -notin (0..23) -or $settings.seconds -lt 15 -or $settings.seconds -gt 900){throw 'Invalid personality state'}
  Write-Host "Expression $($settings.face), interval $($settings.seconds) seconds, automatic $($initial[0]), idle $($initial[15])"
  if($settings.percent -ge 0){Write-Host "Gauge $($settings.percent)% at $($settings.millivolts) mV"}
  else{Write-Host 'Battery reading unavailable'}
  if($settings.api){
    # Firmware 0.8 and later describes its hardware. Missing parts are not failures.
    $hardware=Invoke-RestMethod "$base/api/v1/capabilities" -Headers $headers -NoProxy -MaximumRedirection 0 -TimeoutSec 8
    $parts=$hardware.capabilities
    Write-Host "Hardware $($hardware.hardware_profile). Display $($parts.display.state), touch $($parts.touch.state), lights $(@($parts.lighting.channels).Count), battery monitor $($parts.battery_monitor.state)"
  }
  $reply=Invoke-RestMethod "$base/hello" -Method Post -Headers $headers -Body @{name='Windows PC'} -NoProxy -MaximumRedirection 0 -TimeoutSec 8
  if($reply -ne 'OK'){throw 'Dashboard connection notice failed'}
  Write-Host 'Dashboard connection notice accepted'
}
if($TestTimer){
  if($initial[29] -ne 0){throw 'Timer already active. Skipping test.'}
  try {
    Set-DeskTimer 1
    Start-Sleep -Seconds 3
    $state=Get-DeskState
    if($state[9] -ne 5 -or $state[29] -ne 1 -or $state[28] -ge $initial[19]*60){throw 'Focus screen or countdown failed'}
    Set-DeskTimer 2
    $paused=Get-DeskState
    Start-Sleep -Seconds 2
    if($paused[29] -ne 2 -or (Get-DeskState)[28] -ne $paused[28]){throw 'Pause failed'}
    Set-DeskTimer 1
    Start-Sleep -Seconds 2
    if((Get-DeskState)[28] -ge $paused[28]){throw 'Resume failed'}
  } finally { Set-DeskTimer 3 }
  if((Get-DeskState)[29] -ne 0){throw 'Reset failed'}
  Write-Host 'Timer start, pause, resume and reset OK'
}
