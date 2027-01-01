#requires -Version 5.1
# Use Windows PowerShell for the built-in WinRT projection.
param([switch]$Check, [switch]$Once, [switch]$Stop, [switch]$Wifi)
$ErrorActionPreference = 'Stop'
$local = Join-Path $env:LOCALAPPDATA DeskBuddy
$flag = Join-Path $local 'pause-windows-media'
if ($Stop) {
  Set-Content -LiteralPath $flag -Value 'Stop'
  return
}
if ($PSVersionTable.PSEdition -ne 'Desktop') {throw 'Run with powershell.exe (Windows PowerShell 5.1)'}
Add-Type -AssemblyName System.Runtime.WindowsRuntime
Add-Type -AssemblyName System.Windows.Forms
# Windows reports only the last activity timestamp. No input contents are read.
Add-Type -TypeDefinition @'
using System;
using System.Net;
using System.Runtime.InteropServices;
// A sleeping or rebooting board should not block the next status or stop check.
public sealed class DeskClient : WebClient {
    protected override WebRequest GetWebRequest(Uri address) {
        HttpWebRequest req = (HttpWebRequest)base.GetWebRequest(address);
        req.Timeout = req.ReadWriteTimeout = 8000;
        req.AllowAutoRedirect = false;
        return req;
    }
}
public static class DeskActivity {
    [StructLayout(LayoutKind.Sequential)]
    private struct LastInput { public uint Size, Tick; }
    [DllImport("user32.dll")]
    private static extern bool GetLastInputInfo(ref LastInput data);
    public static bool IsAway() {
        LastInput data = new LastInput { Size = (uint)Marshal.SizeOf(typeof(LastInput)) };
        if (!GetLastInputInfo(ref data)) return false;
        int idle = unchecked(Environment.TickCount - (int)data.Tick);
        return idle >= 300000;
    }
}
'@
function Get-DeskFlags {
  $power = [Windows.Forms.SystemInformation]::PowerStatus
  $charge = $power.BatteryLifePercent
  $low = $power.PowerLineStatus -eq 'Offline' -and $charge -ge 0 -and [Math]::Round(100*$charge) -le 20
  return @{away=[string][int][DeskActivity]::IsAway(); low=[string][int]$low}
}
$adapter = [System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object {
  $_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and
  $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation' + [char]96 + '1'
} | Select-Object -First 1
function Wait-Operation($op, [Type]$type) {
  $task = $adapter.MakeGenericMethod($type).Invoke($null,@($op))
  if (!$task.Wait(4500)) {throw 'Windows media timeout'}
  $task.GetAwaiter().GetResult()
}
$managerType = [Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager,Windows.Media.Control,ContentType=WindowsRuntime]
$propsType = [Windows.Media.Control.GlobalSystemMediaTransportControlsSessionMediaProperties,Windows.Media.Control,ContentType=WindowsRuntime]
$bleType = [Windows.Devices.Bluetooth.BluetoothLEDevice,Windows.Devices.Bluetooth,ContentType=WindowsRuntime]
$connection = [Windows.Devices.Bluetooth.BluetoothConnectionStatus,Windows.Devices.Bluetooth,ContentType=WindowsRuntime]
$deviceType = [Windows.Devices.Enumeration.DeviceInformation,Windows.Devices.Enumeration,ContentType=WindowsRuntime]
$listType = [Windows.Devices.Enumeration.DeviceInformationCollection,Windows.Devices.Enumeration,ContentType=WindowsRuntime]
function Test-BuddyLink {
  $selector = $bleType::GetDeviceSelectorFromConnectionStatus($connection::Connected)
  $devices = Wait-Operation ($deviceType::FindAllAsync($selector)) $listType
  return [bool]($devices | Where-Object Name -eq 'Desk Buddy')
}
function Get-Track($manager) {
  $active = $manager.GetCurrentSession()
  if (!$active -or $active.GetPlaybackInfo().PlaybackStatus -ne 'Playing') {
    foreach($session in $manager.GetSessions()) {
      if ($session.GetPlaybackInfo().PlaybackStatus -eq 'Playing') { $active=$session; break }
    }
  }
  if (!$active) {return}
  $props = Wait-Operation ($active.TryGetMediaPropertiesAsync()) $propsType
  if (!$props.Title) {return}
  $status = [string]$active.GetPlaybackInfo().PlaybackStatus
  if ($status -notin 'Playing','Paused') {return}
  $time = $active.GetTimelineProperties()
  $duration = [Math]::Max(0, ($time.EndTime - $time.StartTime).TotalSeconds)
  $position = ($time.Position - $time.StartTime).TotalSeconds
  if ($status -eq 'Playing' -and $time.LastUpdatedTime.Year -ge 2020) {
    $position += [Math]::Max(0, ([DateTimeOffset]::Now - $time.LastUpdatedTime).TotalSeconds)
  }
  if ($duration -gt 0) { $position = [Math]::Min($position,$duration) }
  return @{'30'=$props.Title; '31'=$props.Artist; '32'=$props.AlbumTitle;
    '33'=$(if($status -eq 'Playing'){'1'}else{'2'}); '34'='Windows';
    '35'=[string][int][Math]::Max(0,$position); '36'=[string][int]$duration}
}
$manager = $null
try {$manager = Wait-Operation ($managerType::RequestAsync()) $managerType} catch {}
if ($Check) {
  $test = if ($manager) {Get-Track $manager}
  $flags = Get-DeskFlags
  "Desk activity available, away $($flags.away), battery low $($flags.low)"
  "Desk Buddy connected over BLE: $(Test-BuddyLink)"
  "Windows media session with title: $([bool]$test)"
  if ($test) { "Playback state $($test['33']), artist present $([bool]$test['31'])" }
  return
}
$login = Get-Content -Raw (Join-Path $local 'Device-login.txt')
$key = [regex]::Match($login,'[0-9a-f]{24}').Value
$address = [regex]::Match($login,'\b(?:192\.168|10\.\d{1,3}|172\.(?:1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}\b').Value
if (!$key -or !$address) {throw 'No saved device address or pairing key. See docs/windows.md.'}
$auth = [Convert]::ToBase64String([Text.Encoding]::ASCII.GetBytes('buddy:' + $key))
function Send-WindowsUpdate($track) {
  $encoded = foreach($entry in $track.GetEnumerator()) {
    $entry.Key + '=' + [uri]::EscapeDataString([string]$entry.Value)
  }
  $client = New-Object DeskClient
  try {
    $client.Proxy = $null
    $client.Headers['Authorization'] = 'Basic ' + $auth
    $client.Headers['X-Buddy'] = '1'
    $client.Headers['Content-Type'] = 'application/x-www-form-urlencoded'
    $result = $client.UploadString('http://' + $address + '/windows','POST',($encoded -join '&'))
    if ($result -eq 'Phone') {return 'Android session has priority'}
    if ($result -ne 'OK') {
      throw 'Update rejected'
    }
    if ($track.ContainsKey('30')) {return 'Windows status and track accepted'}
    return 'Windows status accepted'
  } finally { $client.Dispose() }
}
$mutex = New-Object Threading.Mutex($false,'Local\DeskBuddyWindowsMedia')
if (!$Once -and !$mutex.WaitOne(0)) {return}
try {
  if (!$Once) {Set-Content -LiteralPath $flag -Value 'Running'}
  $lastFlags = ''
  $lastSent = [DateTime]::MinValue
  do {
    $delay = 6
    try {
      $bluetooth = $false
      try {$bluetooth = Test-BuddyLink} catch {if (!$Wifi) {throw}}
      if ($bluetooth -or $Wifi) {
        $flags = Get-DeskFlags
        $state = $flags.away + $flags.low
        $track = $null
        try {
          if (!$manager) {$manager = Wait-Operation ($managerType::RequestAsync()) $managerType}
          $track = Get-Track $manager
        } catch {$manager = $null}
        if ($track -or $Once -or $lastFlags -ne $state -or
            ([DateTime]::UtcNow - $lastSent).TotalSeconds -ge 30) {
          if (!$track) {$track = @{}}
          $track.away=$flags.away
          $track.low=$flags.low
          if (!$bluetooth) {$track['wifi']='1'}
          $message = Send-WindowsUpdate $track
          $lastSent = [DateTime]::UtcNow
          $lastFlags = $state
          if ($Once) {Write-Output $message}
        }
        $delay = 3
      } elseif ($Once) {Write-Output 'Desk Buddy is not connected to Windows Bluetooth'}
    } catch {
      if ($Once) {throw}
      $delay = 10
      try {$manager = Wait-Operation ($managerType::RequestAsync()) $managerType} catch {}
    }
    if (!$Once) {Start-Sleep -Seconds $delay}
  } while (!$Once -and (Get-Content -LiteralPath $flag -First 1) -eq 'Running')
} finally {
  if (!$Once) {$mutex.ReleaseMutex()}
  $mutex.Dispose()
}
