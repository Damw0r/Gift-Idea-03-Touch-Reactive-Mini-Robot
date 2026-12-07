# Gift Idea 03 — Touch-Reactive Robot 🤖

[Türkçe](README_TR.md) | [Build Guide](docs/BUILD_EN.md) | [Wiring](hardware/WIRING_EN.md)

![Completed robot](assets/images/robot-on.png)

## Project goal

This project is a **small desk companion that changes its eye expressions and responds with sound when touched**. An ESP32-C3 SuperMini controls an OLED display, a capacitive touch module and a two-pin passive buzzer. The finished project is powered over USB and presented as a creative electronics gift.

## How it works

The ESP32-C3 monitors the digital output of a TTP223-style capacitive touch sensor. A new touch cycles to the next eye expression and triggers a short tone on the passive buzzer. The OLED displays custom monochrome eye graphics. Touch debouncing prevents repeated unintended changes while a finger remains on the sensor.

## Bill of materials

| Component | Qty | Purpose |
|---|---:|---|
| ESP32-C3 SuperMini development board | 1 | Main controller |
| 0.96-inch 128×64 I²C OLED (SSD1306-compatible) | 1 | Animated eye display |
| TTP223-style capacitive touch module | 1 | Touch input |
| Two-pin **passive** buzzer / low-current piezo | 1 | Audible feedback |
| 8Bit 2.0 3D-printed enclosure parts | 1 set | Desk robot enclosure |
| Hookup wire | As needed | Electrical connections |
| Solder and insulation / heat-shrink | As needed | Assembly |
| USB-C cable and suitable USB supply | 1 | Power and flashing |

> Use a low-current passive piezo. Do not connect a high-current speaker or buzzer directly to a GPIO pin.

## Wiring

| Device | Pin | ESP32-C3 SuperMini |
|---|---|---|
| OLED | VCC / GND | 3V3 / GND |
| OLED | SDA | **GPIO8** |
| OLED | SCL | **GPIO9** |
| TTP223 | VCC / GND | 3V3 / GND |
| TTP223 | OUT / I/O | **GPIO3** |
| Two-pin passive buzzer | (+) / (−) | **GPIO4 / GND** |

![Circuit diagram supplied for this project](assets/images/wiring-diagram.png)

**Passive buzzer note:** The supplied drawing depicts a three-pin buzzer module, but the physical robot uses a **two-pin passive buzzer**: one leg goes to **GND**, and the other to **GPIO4**. The firmware is configured for GPIO4.

See [Detailed wiring](hardware/WIRING_EN.md).

## Build summary

1. Download and print the 8Bit 2.0 shell from the designer's MakerWorld page.
2. Fit the OLED into the robot's display opening.
3. Arrange the ESP32-C3, touch module and passive piezo buzzer inside the printed shell. Place the touch sensor close to an accessible surface.
4. Connect all components according to the wiring table and share a common ground.
5. Install the ESP32 board package plus **Adafruit SSD1306** and **Adafruit GFX** in Arduino IDE.
6. Upload [`TouchRobot.ino`](firmware/TouchRobot/TouchRobot.ino), then test the display, touch changes and sound.

See the [English Build Guide](docs/BUILD_EN.md) for detailed steps.

## Expressive face modes

The new example firmware includes **five faces**: neutral, happy, angry, sleepy and hearts. Each new touch advances the expression and makes a brief sound. Idle blinking adds a little personality.

The firmware in this repository is a **new example for the documented build**, not a claim to reproduce the exact firmware originally shown in the videos.

## Future improvements — Wi-Fi, BLE and rechargeable operation

One of the most exciting aspects of this robot is how easily it can grow beyond a simple electronic gift. The **ESP32-C3 SuperMini** supports **2.4 GHz Wi-Fi** and **Bluetooth Low Energy (BLE)**, which could allow a smartphone or a local-network interface to control facial expressions and sounds. **The features below are ideas for future versions, not functionality already included in the current firmware.**

### Smartphone control and creative possibilities

| Future idea | What the robot could do |
|---|---|
| **BLE smartphone remote** | Select *happy, angry, sleepy, surprised or heart eyes* from a phone and trigger playful sounds |
| **Expressive notification reactions** | Smile, blink or play a custom buzzer tone when a permitted message or app notification arrives |
| **Wi-Fi control dashboard** | Change expressions, sounds and behavior modes from a browser on the same local network |
| **Personalized reactions** | Display heart eyes for a message from a special person or use different animations for different notification types |
| **Mini desk companion** | React to study sessions, Pomodoro timers, breaks and reminders |
| **Surprise gift mode** | Display birthday messages, hidden animations, personalized hearts and playful sound effects |
| **Quiet and sleep modes** | Dim or sleep the eyes, mute the buzzer at night, or activate silent mode from a phone |
| **Robot-to-robot interaction** | Let two robots exchange events using Wi-Fi or BLE and react to each other |

**How would phone notifications work?** BLE pairing alone does **not** automatically give the robot access to a phone's notifications. A **companion app, automation, or supported OS integration with the necessary notification permissions** would need to forward selected events over BLE or Wi-Fi. The robot could then choose a face animation and a short sound. Available options depend on the phone platform.

### Optional rechargeable battery upgrade

The current robot is **USB-powered and has no battery or charging circuit installed**. A future portable version could use:

| Planned additional component | Qty | Purpose |
|---|---:|---|
| **Single-cell 3.7 V LiPo battery** | 1 | Portable power source |
| **TP4056 single-cell Li-ion/LiPo charging module** | 1 | Recharge the cell from USB |
| **Suitable battery protection** | 1 | Overcharge, over-discharge and short-circuit protection (unless integrated in the cell/module) |
| **Regulator providing a stable 3.3 V output** | 1 | Supply suitable voltage to the ESP32-C3 and peripherals |
| **On/off power switch** | 1 | Portable power control |

**Power design note:** A nominal **3.7 V LiPo** can reach about **4.2 V when fully charged**. Do **not** connect the raw cell or TP4056 output directly to the ESP32-C3's **3V3 pin**. Charger current must suit the cell capacity; protection, regulator peak-current capability, and possible **power-path/load-sharing** requirements for operation while USB charging should be addressed in the actual power circuit. This is a future concept, **not a verified drop-in wiring replacement** for the current USB build.

Touch-based interaction could remain available alongside wireless features. With these additions, the robot could become a **personalized, expressive desktop companion** rather than just a one-purpose gift.

## Photos and demo videos

![Robot face expression](assets/images/robot-faces.png)

- [Final robot demo](assets/video/robot-demo.mp4)
- [Assembly and electronics video](assets/video/robot-assembly.mp4)

## Enclosure design credit and download

The 3D enclosure is **not our original design**. Model: **8Bit 2.0**, designed by **tipflow**.

**[MakerWorld — 8Bit 2.0 by tipflow](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840)**

The listing specifies a *Standard Digital File License*. Instead of redistributing STL files, this repository links to the designer's own download page. The repository documents the project's electronics, assembly process and example firmware.

## Status

**Physical build completed and demonstrated in the supplied videos.** The newly prepared example firmware still requires testing on the physical ESP32-C3 board.
