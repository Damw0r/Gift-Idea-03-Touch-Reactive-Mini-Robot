# Build Guide — Touch-Reactive 8Bit Robot

[Project Overview](../README_EN.md) · [Wiring](../hardware/WIRING_EN.md) · [Türkçe Rehber](BUILD_TR.md)

## 1. Overview

This project builds an expressive mini desk robot with an OLED display, a TTP223-type capacitive touch module, and a two-pin passive piezo buzzer. An **ESP32-C3 SuperMini** reads touch input, cycles through eye expressions and plays short tones.

**3D enclosure download:** [MakerWorld — 8Bit 2.0 by tipflow](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840). The shell is a third-party design; its STL files are not redistributed here.

## 2. Components

| Item | Qty |
|---|---:|
| ESP32-C3 SuperMini board | 1 |
| 0.96-inch 128×64 I²C OLED (SSD1306-compatible) | 1 |
| TTP223 capacitive touch sensor board | 1 |
| Two-pin low-current passive piezo buzzer | 1 |
| Printed 8Bit 2.0 enclosure set | 1 |
| Hookup wire, solder, USB-C cable | As needed |

Software requires Arduino IDE, Adafruit SSD1306, and Adafruit GFX libraries.

## 3. Print the housing

1. Visit the original MakerWorld model page linked above.
2. Download the appropriate print profile or model files directly from the designer.
3. Print and clean up the enclosure parts. Follow the designer's assembly instructions where available.
4. Dry-fit the OLED, ESP32-C3, touch module and buzzer before final soldering.

No fixed printing temperature, layer height, nozzle diameter or infill is imposed here; use values appropriate to your printer, material and chosen model files.

## 4. Wire the electronics

Disconnect USB power before making any connections. Verify the pin labels printed on each module.

| Connection | ESP32-C3 SuperMini |
|---|---|
| OLED VCC | **3V3** |
| OLED GND | **GND** |
| OLED SDA | **GPIO8** |
| OLED SCL | **GPIO9** |
| TTP223 VCC | **3V3** |
| TTP223 GND | **GND** |
| TTP223 OUT | **GPIO3** |
| Two-pin passive buzzer + (if marked) | **GPIO4** |
| Two-pin passive buzzer − | **GND** |

**Passive buzzer:** Although the diagram depicts a three-pin module, the robot uses a **two-pin passive buzzer**. Connect one leg to **GND** and the other to **GPIO4**. The firmware uses GPIO4.

![User-supplied circuit diagram](../assets/images/wiring-diagram.png)

Wiring table: [Connections](../hardware/WIRING_EN.md).

## 5. Assemble the robot

1. Align and secure the OLED behind the front display window.
2. Place the TTP223 sensing surface near the part of the housing you want to touch. Avoid thick metal in front of the capacitive sensor.
3. Secure the piezo buzzer where its sound can be heard.
4. Fit the ESP32-C3 board, keeping its USB-C port accessible.
5. Insulate exposed solder joints and make sure the lid does not pinch any wires.

## 6. Set up Arduino IDE

1. Install **Arduino IDE** and `esp32 by Espressif Systems` through Boards Manager.
2. Choose the correct ESP32-C3 SuperMini board variant. If not listed, `ESP32C3 Dev Module` is a common starting point.
3. Install `Adafruit SSD1306` and `Adafruit GFX Library` from Library Manager, including requested dependencies such as `Adafruit BusIO`.
4. Open [`firmware/TouchRobot/TouchRobot.ino`](../firmware/TouchRobot/TouchRobot.ino).
5. Select the correct serial port and, if needed, enable `USB CDC On Boot` for serial messages.
6. Click **Upload**. Some boards require the BOOT/RESET buttons to enter download mode.

The sketch includes compatibility handling for buzzer PWM on Arduino-ESP32 core **2.x and 3.x**.

## 7. Test

1. Connect USB power; the initial eye expression should appear.
2. Touch the sensor briefly. The face should change and the piezo should chirp.
3. Release and touch again to cycle through **neutral → happy → angry → sleepy → hearts**.
4. Watch for idle blinking.
5. If necessary, open Serial Monitor at **115200 baud** for initialization messages.

## 8. Troubleshooting

| Symptom | Check |
|---|---|
| Blank OLED | 3V3/GND, SDA and SCL, address 0x3C/0x3D, SSD1306 versus SH1106 controller |
| Touch not detected | Sensor OUT is on GPIO3; common ground; sensor output polarity |
| No buzzer sound | Two-pin **passive** piezo is on **GPIO4/GND**; the early three-pin diagram is not the final circuit |
| ESP32-C3 boot issue | Power and soldering; GPIO8 and GPIO9 have boot-strapping roles and must not be shorted |
| USB upload fails | Data-capable cable, selected port/board, BOOT/RESET sequence |

## 9. Planned wireless and rechargeable version (not implemented)

The existing build is **USB-powered**. A future portable version could add a **single-cell 3.7 V LiPo**, **TP4056 charger**, suitable **battery protection**, a **regulated 3.3 V power stage**, and a switch. A full LiPo cell may reach approximately **4.2 V**, so **never connect the cell or TP4056 output directly to 3V3**. Charging current, operation during USB charging, load sharing and regulator peak-current ratings need a separate power design.

The ESP32-C3's **Wi-Fi and BLE** could support selecting expressions from a phone, playing custom audio cues, or reacting happily to phone notifications through a suitable companion app/automation. BLE pairing does not automatically forward notifications; the phone side needs the appropriate OS integration and permissions.

More ideas: [English project overview](../README_EN.md#future-improvements--wi-fi-ble-and-rechargeable-operation).

## 10. Files and credits

- [Final working robot video](../assets/video/robot-demo.mp4)
- [Assembly video](../assets/video/robot-assembly.mp4)
- [Arduino example source](../firmware/TouchRobot/TouchRobot.ino)
- [8Bit 2.0 by tipflow on MakerWorld](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840)

*The included sketch is a new example for this documented circuit; it has not yet been verified on the user's physical device.*
