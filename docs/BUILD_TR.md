# Yapım Rehberi — Touch-Reactive 8Bit Robot

[Proje Ana Sayfası](../README_TR.md) · [Bağlantılar](../hardware/WIRING_TR.md) · [English Build Guide](BUILD_EN.md)

## 1. Proje hakkında

Bu çalışma, basit elektronik bileşenlerle dokunmaya tepki veren bir masaüstü robot oluşturur. OLED'de göz ifadeleri gösterilir, TTP223 kapasitif sensör dokunmayı algılar ve iki bacaklı pasif buzzer kısa sesler üretir. Denetleyici **ESP32-C3 SuperMini**'dir.

**Kasa dosyalarının kaynağı:** [MakerWorld — 8Bit 2.0, tipflow](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840). Kasa tasarımı üçüncü şahsa aittir; bu depoda STL dosyaları yeniden dağıtılmaz.

## 2. Malzemeler

| Donanım | Miktar |
|---|---:|
| ESP32-C3 SuperMini | 1 |
| 128×64 0,96" I²C OLED (SSD1306) | 1 |
| TTP223 tipi dokunmatik sensör kartı | 1 |
| 2 bacaklı düşük akımlı pasif piezo buzzer | 1 |
| 8Bit 2.0 baskı parçaları | 1 takım |
| Kablolar, lehim, uygun USB-C kablo | Gerektiği kadar |

Arduino IDE ve Adafruit SSD1306 / Adafruit GFX kütüphaneleri yazılım kurulumu için gereklidir.

## 3. Kasanın 3D baskısı

1. Yukarıdaki MakerWorld bağlantısından tasarımcının model sayfasını aç.
2. Uygun baskı profilini veya parçaları model sayfasından indir. Varsa üreticinin montaj açıklamalarını esas al.
3. Kasanın ekran çerçevesini ve elektroniklerin yerleşeceği iç hacmi kontrol et. Gerekirse destekleri ve baskı çapaklarını temizle.
4. OLED ekranı, ESP32 kartını ve sensörün dokunma yüzeyini **kablolamadan önce** gövde içinde deneme amaçlı yerleştir.

Baskı ayarları yazıcına, malzemene ve seçtiğin model dosyasına bağlıdır. Bu projede belli bir duvar kalınlığı, doluluk veya nozzle değerinin zorunlu olduğu iddia edilmez.

## 4. Elektronik bağlantılar

USB kablosunu çıkartıp enerjiyi kes. Modüllerin üzerinde yazan gerçek `VCC`, `GND`, `SDA`, `SCL`, `OUT` pinlerini takip et.

| Bağlantı | Kart üzerindeki pin |
|---|---|
| OLED VCC | **3V3** |
| OLED GND | **GND** |
| OLED SDA | **GPIO8** |
| OLED SCL | **GPIO9** |
| TTP223 VCC | **3V3** |
| TTP223 GND | **GND** |
| TTP223 OUT | **GPIO3** |
| Pasif buzzer bir bacağı (tercihen işaretli +) | **GPIO4** |
| Pasif buzzer diğer bacağı (−) | **GND** |

**Pasif buzzer:** Görselde üç pinli bir modül çizilmiş olsa da kullanılan buzzer **iki bacaklıdır**. Bir bacağı **GND**’ye, diğer bacağı **GPIO4**’e bağlanır. Kod bu pine göre hazırlanmıştır.

![Gönderilen devre diyagramı](../assets/images/wiring-diagram.png)

Bağlantı tablosu: [Kablolama](../hardware/WIRING_TR.md).

## 5. Kartı kasaya yerleştirme

1. OLED ekranı ön panelde sabitle. Görünen alanın çerçeveyle hizasını kontrol et.
2. Dokunmatik sensörün algılama yüzeyini robotta erişilebilir bir bölgeye yerleştir; sensörle dış yüzey arasında kalın metal kullanma.
3. Pasif buzzer'ı sesin duyulabileceği ve hareket etmeyeceği şekilde konumlandır.
4. ESP32-C3 kartının USB-C girişini erişilebilir bırak; antenin önüne mümkün olduğunca metal parça yerleştirme.
5. Kabloları kasanın hareketli / kapanan bölgelerine sıkıştırmadan düzenle. Kısa devreye karşı yalıtım yap.

## 6. Arduino IDE kurulumu

1. **Arduino IDE** aç. **Boards Manager** kısmında `esp32 by Espressif Systems` kart paketini kur.
2. **Tools → Board** bölümünden kartına uygun ESP32-C3 SuperMini profilini seç. Profil görünmüyorsa `ESP32C3 Dev Module` ile başlayabilirsin.
3. **Library Manager** içinde `Adafruit SSD1306` ve `Adafruit GFX Library` kütüphanelerini kur. İstenen `Adafruit BusIO` bağımlılığını da kur.
4. [`firmware/TouchRobot/TouchRobot.ino`](../firmware/TouchRobot/TouchRobot.ino) dosyasını aç.
5. **Tools → Port** kısmında USB ile bağlanan ESP32-C3 portunu seç. Seri monitör için gerekiyorsa **USB CDC On Boot** özelliğini etkinleştir.
6. **Upload** butonuna bas. Bazı C3 kartlarında yükleme moduna almak için BOOT/RESET düğmeleri gerekebilir.

Kod hem Arduino-ESP32 **2.x**, hem **3.x** LEDC çağrılarına uygun koşullu buzzer sürücüsü içerir.

## 7. İlk çalıştırma ve test

1. USB-C ile ESP32'yi besle. OLED'de başlangıç gözleri görünmeli.
2. Dokunmatik sensöre bir kez dokun. Yeni bir göz ifadesi görünmeli ve kısa bir ses duyulmalı.
3. Dokunmayı bırakıp tekrar dene. Sırayla **normal → mutlu → kızgın → uykulu → kalpli** ifadeleri dönmeli.
4. Dokunmadan bir süre bekle. Ekran ara sıra göz kırpmalı.
5. Seri monitörü `115200` baud ile aç; OLED veya buzzer başlatma sorunları orada yazabilir.

## 8. Sorun giderme

| Belirti | Kontrol |
|---|---|
| OLED boş | OLED 3V3/GND/SDA/SCL, I²C adresi 0x3C veya 0x3D, kartın SSD1306 yerine SH1106 olup olmadığı |
| Dokunma çalışmıyor | TTP223 OUT'un GPIO3'e bağlı olması, ortak GND; sensörün HIGH/LOW çıkış mantığı |
| Ses yok | **Pasif iki bacaklı buzzer'ın GPIO4/GND** bağlantısı ve 3-pin modül kullanılmaması |
| Kart başlamıyor | Güç ve lehimler; GPIO8/9'un açılışta özel işlevleri olduğu için OLED bağlantısında kısa devre bulunmaması |
| Kart portu görünmüyor | USB-C kablonun veri desteklemesi, doğru port/sürücü ve BOOT işlemi |

## 9. Planlanan şarjlı ve kablosuz sürüm (henüz uygulanmadı)

Mevcut montaj **USB beslemelidir**. İleride **tek hücre 3,7 V LiPo pil**, **TP4056 şarj modülü**, uygun **pil koruması**, **3,3 V regülatör** ve **açma/kapama anahtarı** ile taşınabilir sürüm geliştirilebilir. Pilin tam doluyken yaklaşık 4,2 V olabileceğini unutma; **pili veya TP4056 çıkışını 3V3 pinine doğrudan bağlama**. Şarj akımı, USB ile çalışırken yük paylaşımı ve 3,3 V çıkışın yeterli akımı sağlaması ayrıca tasarlanmalıdır.

ESP32-C3'ün **Wi-Fi ve BLE** desteği, telefondan göz ifadesi seçme, özel sesler çalma ve uygun bir telefon uygulaması/otomasyonu aracılığıyla bildirim geldiğinde robotun sevinmesi gibi fikirler için kullanılabilir. Telefon bildirimleri BLE eşleşmesiyle otomatik gelmez; telefon tarafında ilgili izinleri alan bir uygulama veya entegrasyon gerekir.

Ayrıntılı fikirler: [Türkçe proje sayfası](../README_TR.md#gelecekteki-geliştirmeler--wi-fi-ble-ve-şarjlı-kullanım).

## 10. Proje çıktıları

- [Çalışan robot videosu](../assets/video/robot-demo.mp4)
- [Elektronik montaj videosu](../assets/video/robot-assembly.mp4)
- [Arduino kodu](../firmware/TouchRobot/TouchRobot.ino)
- [3D baskı tasarımcısının sayfası](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840)

*Not: Bu kılavuzdaki kod yeni hazırlanmış bir örnek sürümdür ve gerçek devrede ayrıca test edilmelidir.*
