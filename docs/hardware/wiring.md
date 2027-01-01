# Wiring

Disconnect USB and battery power before changing any wire. Logic is 3.3 V. Battery connections are covered only in [battery monitoring](../battery.md).

## Prototype

| Part | ESP32-C3 SuperMini |
|---|---|
| SSD1306 SDA, SCL | GPIO4, GPIO5, address `0x3C` |
| TTP223 output | GPIO7, high when touched |
| Heart LED driver (MOSFET) | GPIO3, high is on |
| Two-pin multicolour LED | GPIO6, high is on |
| VCC and GND of each module | 3.3 V and common ground |

## Which GPIO can I use?

| GPIO | Accepted | Reason |
|---|---|---|
| 0, 1, 3, 10 | Yes | No boot, flash or USB role |
| 4, 5, 6, 7 | Yes | JTAG pins, free unless you attach an external debugger |
| 20, 21 | Yes, with care | UART0. The chip can print on GPIO21 during boot, so a light there may flicker. |
| 2, 8, 9 | No | Strapping pins, read at reset to choose the boot mode. An attached part can stop the board booting. |
| 11 | No | Flash supply (VDD_SPI) by default |
| 12 to 17 | No | Connected to flash |
| 18, 19 | No | USB, needed for recovery |

Many SuperMini boards have an LED on GPIO8, but revisions differ, so it is not supported. Compare the labels on your board with this table.

## Current limits

- The default drive strength is 10 mA on GPIO2 to GPIO5 and 20 mA on the other pins accepted here. That includes the heart pin, GPIO3.
- The datasheet's typical 40 mA source and 28 mA sink figures apply to the strongest drive setting, which this firmware does not select. They are not design targets.
- Give every directly driven LED its own resistor and stay below the drive strength of its pin. Use a transistor or MOSFET for anything larger.

The resistor and current of the prototype's multicolour LED have not been measured.

## Sources

[ESP32-C3 datasheet v2.5](https://documentation.espressif.com/esp32-c3_datasheet_en.pdf): drive strength in the notes on page 17, GPIO restrictions in section 2.3, strapping pins in section 3, electrical limits in table 5-4. [ESP-IDF GPIO summary](https://docs.espressif.com/projects/esp-idf/en/v5.5/esp32c3/api-reference/peripherals/gpio.html) for the pin roles.
