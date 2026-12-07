# Kablolama — ESP32-C3 SuperMini

[Proje Anasayfası](../README_TR.md) · [Yapım Rehberi](../docs/BUILD_TR.md) · [English](WIRING_EN.md)

## Nihai bağlantı tablosu

| ESP32-C3 pini | Bağlanan bileşen |
|---|---|
| 3V3 | OLED VCC **ve** TTP223 VCC |
| GND | OLED GND, TTP223 GND, pasif buzzer eksi bacağı (ortak GND) |
| GPIO8 | OLED SDA |
| GPIO9 | OLED SCL |
| GPIO3 | TTP223 OUT / I/O |
| **GPIO4** | **İki bacaklı pasif buzzer'ın diğer bacağı (+ işaretliyse +)** |

**Ses çıkışı:** ESP32-C3 **GPIO4 → pasif piezo → GND**. Mevcut iki bacaklı buzzer'ın akımı GPIO'nun izin verdiği seviyeyi aşmamalı; daha büyük ses vericileri için sürücü transistör kullanılır. GPIO2'de bir bağlantı gerekmiyor.

## Devre şeması

![Gönderilen devre diyagramı](../assets/images/wiring-diagram.png)

**Not:** Görseldeki buzzer üç pinli olarak çizilmiş. Gerçekte **iki bacaklı pasif buzzer** kullanıldı: bir uç **GND**, diğer uç **GPIO4**.

### Önemli noktalar

- Bu kartın pin yazıları, kullanılan ESP32-C3 SuperMini varyantına göre görsel olarak farklı yerleşebilir; **GPIO numaralarını** esas al.
- **3V3 kullan**, OLED ve TTP223'ü rastgele 5V'a bağlama.
- OLED için yazılım `Wire.begin(8, 9)` kullanıyor: SDA=8, SCL=9.
- GPIO8 ve GPIO9, ESP32-C3 üzerinde açılış/strapping işlevine sahiptir. Modülleri bağladıktan sonra açılış sorunu olursa bu kabloları ve güç seviyelerini kontrol et.
- TTP223 çoğunlukla dokununca HIGH üretir. Farklı modül ayarında kodda `TOUCH_ACTIVE_LEVEL` değiştirilebilir.
- Pasif buzzer ses frekansıyla sürülür; sabit HIGH vererek melodi çalmaz.
