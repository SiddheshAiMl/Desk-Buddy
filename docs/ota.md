# Signed firmware updates

## Install once over USB

Version 0.3 used a single Huge APP partition. Version 0.4 uses the [ESP32-C3 two-slot OTA layout](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/api-reference/system/ota.html) with Minimal SPIFFS. Both layouts keep settings at the same NVS offset. Back up the device first. Changing the layout replaces the old filesystem area. Desk Buddy stores settings in NVS.

On Windows, install PowerShell 7.2+, Arduino IDE 2, the [pinned board core and libraries](development/building-and-testing.md#tools). Prepare firmware/DeskBuddy/secrets.h from example.h and select the correct port. Run these commands from the repository root.

```powershell
./Build-Firmware.ps1 -Usb
$cli = 'C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe'
$board = 'esp32:esp32:esp32c3:CDCOnBoot=cdc,PartitionScheme=min_spiffs'
& $cli --config-file "$HOME\.arduinoIDE\arduino-cli.yaml" upload -b $board -p COM10 --input-dir "$env:LOCALAPPDATA\DeskBuddy\build04" firmware/DeskBuddy
./DeskBuddy.ps1 -TestDashboard
```

The first USB build creates a P-256 signing key protected by Windows DPAPI for this user in %LOCALAPPDATA%\DeskBuddy\owner.p8. The local ota_key.h contains its public key. Keep the key private and use the same Windows profile for future builds. Losing the key requires new provisioning over USB. Preserve the private USB build for recovery. Never publish it.

## Update over Wi-Fi

1. Run `./Build-Firmware.ps1` on the original PC. The script stages a fresh build without Wi-Fi credentials or a Blynk token, checks the resulting binary and signs it. The board reuses credentials saved on USB setup.
2. In a paired browser on that PC open [Desk Buddy](http://deskbuddy.local/) → More → Firmware update. Select `%LOCALAPPDATA%\DeskBuddy\DeskBuddy.dbota`. For Android, transfer the file privately to the phone and use the same menu.
3. Finish or reset any timer and keep the board powered. Select **Install & restart**. Keep the page open. After reboot, check More for the version. Reload the browser if Wi-Fi takes longer to reconnect.
4. If an upload is interrupted, reconnect and check the version before retrying. Use USB recovery for a firmware that cannot boot or join Wi-Fi.

Build with the right [hardware profile](hardware/profiles.md#updates-over-wi-fi). The board does not check it. Only install packages you built and trust. The local connection uses HTTP on a trusted private LAN. The paired update endpoint verifies the signature against the embedded public key and checks the SHA-256 digest of the streamed application before selecting the new slot. It accepts previously signed versions. There is no automatic downgrade protection or guaranteed recovery after a bad boot. This updates the ESP32 firmware. Android app updates use the APK separately.
