# Gift Idea 03 · Touch-Reactive 8Bit Robot 🤖

**[Türkçe](README_TR.md) · [English](README_EN.md)**

A small, expressive desk robot built with an **ESP32-C3 SuperMini**, **0.96-inch I²C OLED**, **TTP223 capacitive touch sensor**, and **two-pin passive buzzer**. Touching the sensor changes the face on the display and plays a short tone.

OLED ekranında dokunmayla değişen göz ifadeleri ve pasif buzzer sesleri bulunan, **ESP32-C3 SuperMini** tabanlı küçük bir masaüstü robotu.

![Completed desk robot](assets/images/robot-on.png)

| Documentation / Belgeler | Turkish / Türkçe | English / İngilizce |
|---|---|---|
| Project introduction & components / Proje ve malzemeler | [README_TR](README_TR.md) | [README_EN](README_EN.md) |
| Assembly & upload / Yapım ve kod yükleme | [Build guide](docs/BUILD_TR.md) | [Build guide](docs/BUILD_EN.md) |
| Wiring / Kablolama | [Wiring](hardware/WIRING_TR.md) | [Wiring](hardware/WIRING_EN.md) |

### Wiring / Bağlantı şeması

![User-supplied circuit diagram / Kullanıcının gönderdiği devre şeması](assets/images/wiring-diagram.png)

### Demo / Gösterim

[Finished robot video / Son hâl videosu](assets/video/robot-demo.mp4) · [Assembly video / Montaj videosu](assets/video/robot-assembly.mp4)

### Firmware / Yazılım

[`firmware/TouchRobot/TouchRobot.ino`](firmware/TouchRobot/TouchRobot.ino) — new Arduino example matching the documented pin connections and face-changing interaction.

### Future ideas / Gelecek geliştirmeler

The ESP32-C3's **Wi-Fi and Bluetooth Low Energy (BLE)** capabilities offer room for remote facial-expression control, notification-triggered reactions, personalized sounds, and playful phone interactions. A **single-cell 3.7 V LiPo + TP4056 charger**, with appropriate battery protection and **regulated 3.3 V power**, could also make a rechargeable version possible. These are **planned possibilities**, not functions in the current USB-powered build.

ESP32-C3'ün **Wi-Fi ve BLE** desteğiyle telefondan ifade kontrolü, bildirimlere neşeli tepkiler, kişiye özel sesler ve yeni animasyonlar geliştirilebilir. **3,7 V tek hücre LiPo + TP4056**, gerekli koruma ve **3,3 V regülasyonuyla** şarjlı sürüm de mümkün olabilir. Bunlar **mevcut USB ile çalışan sürümün özellikleri değil, geliştirme fikirleridir.**

Read the ideas / Ayrıntılı fikirler: **[Türkçe](README_TR.md#gelecekteki-geliştirmeler--wi-fi-ble-ve-şarjlı-kullanım)** · **[English](README_EN.md#future-improvements--wi-fi-ble-and-rechargeable-operation)**

### 3D model / Kasa tasarımı

**8Bit 2.0** by **tipflow**, available on [MakerWorld](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840). The enclosure is **third-party design**, not presented as our original 3D model. Obtain printable files from the designer's page and follow its license. STL files are not redistributed here.

**Passive buzzer / Pasif buzzer:** The image shows a 3-pin buzzer module, but the built robot uses a **two-pin passive buzzer**: one leg to **GND**, the other to **GPIO4**. / Görselde üç pinli modül bulunuyor; gerçek robotta **iki bacaklı pasif buzzer** kullanılıyor: bir bacak **GND**, diğeri **GPIO4**.
