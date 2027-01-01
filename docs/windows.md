# Windows track display

Connect Desk Buddy to this laptop in Bluetooth settings. Keep both on the same trusted Wi-Fi and open a player that shows its title in the Windows media controls. Double-click [Start-Windows-Media.cmd](../Start-Windows-Media.cmd). Open Music on Desk Buddy. The helper runs in the background for the current login. Use [Stop-Windows-Media.cmd](../Stop-Windows-Media.cmd) to pause it. If you already have the Desk Buddy Media shortcut in your Windows Startup folder, it starts automatically at sign-in. The shortcut uses the installed copy in %LOCALAPPDATA%\DeskBuddy. Update that copy too when changing versions. On a new installation you can put a shortcut to the launcher in your Startup folder.

Bluetooth sends the media keys. The helper reads title, artist, album, playback state and timeline from the [Windows media session](https://learn.microsoft.com/en-us/uwp/api/windows.media.control.globalsystemmediatransportcontrolssession). Windows decides which apps expose a session. A playing session takes priority over a paused one. Supported browsers may show video titles too. No audio is captured. Windows cover art is not transferred.

The launcher enables Wi-Fi fallback, so a Windows title can appear even if Bluetooth is disconnected. The helper sends the session about every three seconds to the paired board on the LAN. This path does not forward Windows metadata to Blynk. Paired dashboards can see the title, artist and live OLED content. The local transport is unencrypted. Use only on a trusted private network. When Windows is the Bluetooth host it takes priority. With Wi-Fi fallback, a playing Android session takes priority. Windows fields expire after 15 seconds without an update. For Bluetooth-only detection omit the -Wifi argument when launching the helper from PowerShell.

## Activity and battery reactions

Version 0.7 adds two yes/no signals for [automatic reactions](reactions.md). The helper checks whether Windows has been idle for five minutes and whether the laptop is unplugged at 20% or below. It reads the last input timestamp locally without recording keys or pointer positions. The board receives the flags with media updates, when they change, or about every 30 seconds between tracks. The flags stay on the local network. Stopping the helper can cause an automatic nap after five minutes.

## Check the connection

Run these in the repository folder with Windows PowerShell 5.1.

```powershell
powershell.exe -NoProfile -File .\Windows-Media.ps1 -Check
powershell.exe -NoProfile -File .\Windows-Media.ps1 -Once -Wifi
```

The first command checks Bluetooth and session availability without printing the title. The second sends a single update. If no session is reported, play a track and check that the player has enabled Windows media integration.

The helper uses the local pairing record at `%LOCALAPPDATA%\DeskBuddy\Device-login.txt`. It reads the first private IPv4 address and the 24-character device key. If the address changes, update this private file using the Status screen IP. Keep the file private. A reserved DHCP address prevents changes. For another PC, transfer the record privately to that user's local DeskBuddy folder.
