# Wiring — ESP32-C3 SuperMini

[Project Homepage](../README_EN.md) · [Build Guide](../docs/BUILD_EN.md) · [Türkçe](WIRING_TR.md)

## Final wiring table

| ESP32-C3 pin | Connect to |
|---|---|
| 3V3 | OLED VCC **and** TTP223 VCC |
| GND | OLED GND, TTP223 GND, passive piezo − (common ground) |
| GPIO8 | OLED SDA |
| GPIO9 | OLED SCL |
| GPIO3 | TTP223 OUT / I/O |
| **GPIO4** | **Other leg of the two-pin passive buzzer (+ if marked)** |

**Audio connection:** **GPIO4 → low-current passive piezo → GND**. Do not exceed the ESP32-C3 GPIO current capability. Larger buzzers and loudspeakers require an appropriate driver circuit. GPIO2 is not needed for the sounder in the final wiring.

## Circuit diagram

![User-supplied circuit diagram](../assets/images/wiring-diagram.png)

**Note:** The image shows a three-pin buzzer module. The physical robot uses a **two-pin passive buzzer**: one leg to **GND**, the other to **GPIO4**.

### Notes

- SuperMini clone boards may have slightly different physical layouts; use the **printed GPIO numbers**.
- Power the OLED and touch module from **3V3**, not an unspecified 5 V connection.
- The firmware initializes I²C with `Wire.begin(8, 9)` (SDA=8, SCL=9).
- GPIO8 and GPIO9 are ESP32-C3 strapping pins. If startup is unreliable, check module wiring and the boot-time voltage levels.
- Most TTP223 modules drive the output HIGH on touch. If yours differs, adjust `TOUCH_ACTIVE_LEVEL` in the sketch.
- A passive buzzer needs an alternating waveform to produce tones.
