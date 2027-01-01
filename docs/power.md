# Battery runtime and display traffic

## Estimating runtime

The documented battery is marked 3.7 V and 1,000 mAh, which gives 3.7 Wh nominal. If the IP5306 feeds a 5 V input and 85% of the nominal pack energy reaches that input, the available energy is about 3.15 Wh, equivalent to 629 mAh at 5 V. The 85% figure is a planning assumption. Cell age, cutoff, conversion efficiency, lights, lit OLED pixels, Wi-Fi signal and reconnects all matter.

Divide 629 by the average **5 V input current in mA** for hours. For a battery-side current measurement use the usable battery capacity divided by that current, without applying conversion losses twice.

| Example old 5 V load | Old runtime | New if load drops 3 mA | New if load drops 6 mA |
|---|---|---|---|
| 60 mA | 10 h 29 min | 11 h 02 min | 11 h 39 min |
| 90 mA | 6 h 59 min | 7 h 14 min | 7 h 29 min |
| 120 mA | 5 h 15 min | 5 h 23 min | 5 h 31 min |

These scenarios show sensitivity to load. There is no current measurement for this board yet. [Espressif's ESP32-C3 datasheet, tables 5-7 and 5-8](https://documentation.espressif.com/esp32-c3_datasheet_en.pdf) gives a chip-level difference of 3 mA idle or 6 mA running between 160 and 80 MHz in modem sleep. The table explores what happens **if** this same saving carries through to the 5 V load. Radio traffic, regulator losses, longer execution at lower clock speed and other components can change the result. A [boost converter's peak efficiency](https://files.waveshare.com/upload/b/b5/IP5306_EN.pdf) is not its guaranteed efficiency at this load.

A real comparison needs representative runs on the same hardware with the same brightness, page, radio links, lights and dashboard usage. Compare elapsed time from a full charge to normal cutoff, or measure average power on the same supply rail across equivalent periods. A battery percentage reading alone does not establish average current.

## What changed in 0.6

- The ESP32-C3 normally runs at 80 MHz and requests 160 MHz during Blynk TLS connection and OTA verification. Wi-Fi retains [minimum modem sleep](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-guides/wifi-driver/wifi-performance-and-power-save.html), already active in the previous build. Bluetooth, Wi-Fi, notifications and touch remain available.
- The display keeps its brightness, pixel content and 65 ms animation schedule. The driver compares the eight physical SSD1306 pages and writes changed spans. Identical images require no transfer. A complete refresh once per minute and after an I²C failure restores the panel. The OLED itself still uses power while showing a static image.
- The 0.6 app and web dashboard reuse unchanged pixels. A hidden or offscreen mirror stops asking for frames. Moving the display or changing a light still sends current state with the next poll. Older apps continue to receive complete frames.

## Board checks on 1 January 2027

The board reported brightness 142, motion speed 6, both lights off, BLE connected, Wi-Fi modem sleep enabled and Blynk online. The previous firmware wrote 1,024 pixel bytes for every render. In a 10.11-second Face sample, 0.6 rendered 143 frames, skipped 59 identical frames and sent 6,816 pixel bytes compared with 146,432 for the old full-frame algorithm at that render count. That is a 95.3% drop in pixel data. The 3.36-second Clock sample had 46 unchanged renders and zero pixel writes. The display driver reported no I²C transfer errors.

| Dashboard test | 0.5.1 body bytes | 0.6 body bytes |
|---|---:|---:|
| 10 Face requests | 13,940 | 14,040 |
| 10 Clock requests | 13,940 | 1,746 |

All ten Face images changed between the sampled requests, so the new frame ID added a little overhead. The Clock replied with one full frame and nine reuse signals, reducing response body bytes by 87.5%. HTTP headers and radio airtime are excluded. These savings apply to traffic only. Battery current and full-discharge duration were not measured.

## Verify the counters

Run `./tests/Test-Power.ps1 -Seconds 30` in PowerShell 7.2+ with the local Windows pairing record. This takes two authenticated readings over Wi-Fi without changing settings. The previous transfer count is computed from the same number of renders at 1,024 pixel bytes each. The measured byte count excludes I²C control overhead. Neither figure measures current. The read-only `/power` endpoint also reports clock, modem sleep setting and transfer errors.

Run `node --test tests/mirror.cjs` for dashboard cache, pairing privacy, visibility and compatibility tests.
