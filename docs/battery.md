# Optional battery monitoring

The reported pack is a KP 523450 marked 3.7 V, 1000 mAh. This label alone does not establish protection, maximum charge voltage or connector polarity. Check the pack documentation and actual IP5306 board before installation.

Use one **Adafruit MAX17048 single-cell LiPo/Li-ion fuel gauge breakout**, four logic wires or a STEMMA QT cable, and a matching battery harness. First verify that the pack is a supported single 3.7 V nominal Li-ion or LiPo cell with a 4.2 V charge limit. Confirm the connector polarity, battery protection, charging board rating and battery wiring before connecting anything. A JST plug that fits can still have reversed polarity. If the pack or IP5306 board is unidentified, stop before making battery connections.

| Adafruit breakout | Desk Buddy |
|---|---|
| VIN | 3.3 V logic supply |
| GND | Common ground |
| SDA | GPIO4, shared with OLED |
| SCL | GPIO5, shared with OLED |
| Battery connector | Same compatible protected cell monitored by the power module, using a correctly polarized harness |
| ALRT / INT | Leave unused |

Disconnect USB and battery power before changing the wiring. The gauge reads the cell side of the power circuit. Keep the existing charger and protection in place. Avoid connecting the boosted 5 V output to the battery input or routing raw battery voltage to an ESP32 GPIO. Verify that any pass-through connector and harness support the load. The gauge provides no charging or cell protection.

The OLED uses address 0x3C. The firmware checks 0x36 every 30 seconds for a MAX17048-compatible version and plausible readings. The Status page shows voltage and estimated percentage. The dashboard shows the percentage under More → Connections. Clients read both from the [capability API](api/capabilities.md), which reports `null` until a gauge gives a plausible reading. Only the `prototype` [profile](hardware/profiles.md) looks for the gauge. Set `.batteryGauge = true` in your own. V27 publishes percentage on change and periodically. V26 is an integer in the current template and remains unused to avoid rounding fractional voltage. No gauge was attached during testing.

References: [Adafruit pinouts](https://learn.adafruit.com/adafruit-max17048-lipoly-liion-fuel-gauge-and-battery-monitor/pinouts), [Adafruit overview](https://learn.adafruit.com/adafruit-max17048-lipoly-liion-fuel-gauge-and-battery-monitor/overview), [Analog Devices MAX17048 data sheet](https://www.analog.com/media/en/technical-documentation/data-sheets/max17048-max17049.pdf).
