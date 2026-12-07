# Gift Idea 03 — Dokunmatik Göz İfadeli Robot 🤖

[English version](README_EN.md) | [Yapım Rehberi](docs/BUILD_TR.md) | [Bağlantılar](hardware/WIRING_TR.md)

![Robotun çalışır hâli](assets/images/robot-on.png)

## Projenin amacı

Bu proje, **dokunulduğunda göz ifadesi değişen ve sesli tepki veren küçük bir masaüstü robot** oluşturmak için hazırlandı. ESP32-C3 SuperMini, OLED ekran, kapasitif dokunmatik sensör ve iki bacaklı pasif buzzer ile etkileşimli bir elektronik hediye tasarımı elde edildi. Robot USB üzerinden besleniyor.

## Çalışma mantığı

ESP32-C3, TTP223 tipi dokunmatik sensörün dijital çıkışını izler. Dokunma algılandığında yazılım bir sonraki göz ifadesine geçer ve pasif buzzer üzerinde kısa bir ses üretir. OLED ekran yalnızca gözleri gösterir; farklı ifadeler için ayrı çizim desenleri kullanılır. Yazılımda dokunma filtrelemesi vardır, böylece parmağı sensörde basılı tutmak arka arkaya kontrolsüz geçiş oluşturmaz.

### Donanım / İhtiyaç listesi

| Parça | Adet | Görevi |
|---|---:|---|
| ESP32-C3 SuperMini geliştirme kartı | 1 | Kontrol, dokunma okuma, ekran ve ses yönetimi |
| 0,96 inç 128×64 I²C OLED ekran (SSD1306 uyumlu) | 1 | Göz ifadelerini görüntüleme |
| TTP223 tipi kapasitif dokunmatik sensör modülü | 1 | Dokunmayı algılama |
| İki bacaklı **pasif** buzzer / piezo | 1 | Farklı frekanslarda ses üretme |
| 8Bit 2.0 3D baskı kasa parçaları | 1 takım | Robotun gövdesi, hareketli olmayan dekoratif parçaları |
| İnce bağlantı kablosu | Yeteri kadar | Modüllerin bağlantısı |
| Lehim, makaron / yalıtım malzemesi | Yeteri kadar | Montaj |
| USB-C kablo ve uygun USB güç kaynağı | 1 | Besleme ve programlama |

> Buzzer iki bacaklı ve düşük akımlı pasif piezo tipinde olmalıdır. Daha yüksek akım isteyen bir hoparlör/buzzer doğrudan GPIO'ya bağlanmamalıdır.

### Elektrik bağlantıları

| Bileşen | Pin | ESP32-C3 SuperMini |
|---|---|---|
| OLED | VCC / GND | 3V3 / GND |
| OLED | SDA | **GPIO8** |
| OLED | SCL | **GPIO9** |
| TTP223 | VCC / GND | 3V3 / GND |
| TTP223 | OUT / I/O | **GPIO3** |
| İki bacaklı pasif buzzer | (+) / (−) | **GPIO4 / GND** |

![Projede kullanılan devre şeması](assets/images/wiring-diagram.png)

**Pasif buzzer notu:** Gönderilen çizimde üç pinli buzzer modülü görünse de fiziksel robotta **iki bacaklı pasif buzzer** kullanıldı. Bir bacağı **GND**’ye, diğer bacağı **GPIO4**’e bağlanır. Kod da GPIO4’e göre ayarlanmıştır.

Ayrıntılar: **[Kablolama ve kontrol notları](hardware/WIRING_TR.md)**.

## Montaj özeti

1. 8Bit 2.0 kasa parçalarını tasarımcının MakerWorld sayfasından indirip yazdır.
2. OLED ekranı ön paneldeki görüntü penceresine yerleştir.
3. ESP32-C3, dokunmatik sensör ve pasif buzzer'ı kasaya yerleştir; sensörün dokunulacak yüzeye yakın olmasına dikkat et.
4. Bağlantı tablosuna göre düşük gerilim kablolamasını tamamla. Ortak GND bağlantısı kullan.
5. Arduino IDE'ye ESP32 kart desteğini, **Adafruit SSD1306** ve **Adafruit GFX** kütüphanelerini kur.
6. [`TouchRobot.ino`](firmware/TouchRobot/TouchRobot.ino) dosyasını ESP32-C3 SuperMini'ye yükle; gözlerin ve dokunmaya bağlı sesin çalıştığını doğrula.

Adım adım anlatım: **[Türkçe Build Guide](docs/BUILD_TR.md)**.

## Robotun tepkileri

Hazırladığımız örnek yazılımda normal, mutlu, kızgın, uykulu ve kalpli göz olmak üzere **5 ifade** bulunur. Her dokunuşta ifade sırayla değişir; kısa bir pasif buzzer sesi duyulur. Robot boşta dururken ara sıra göz kırpar.

Bu dosyadaki yazılım, projeyi yeniden kurmayı kolaylaştırmak için hazırlanmış **yeni bir örnek uygulamadır**; videoda kullanılan eski yazılımın birebir kopyası olduğu iddia edilmez.

## Gelecekteki geliştirmeler — Wi-Fi, BLE ve şarjlı kullanım

Bu robotun en güzel taraflarından biri, küçük bir hediye olmasının yanında **yeni özellikler eklenebilecek bir platform** olması. Kullanılan **ESP32-C3 SuperMini**, **2,4 GHz Wi-Fi** ve **Bluetooth Low Energy (BLE)** bağlantılarını destekler. Böylece yalnızca dokunmatik sensörle değil, telefondan veya yerel ağdan gelen komutlarla da göz ifadeleri ve sesler yönetilebilir. **Bunlar mevcut sürümde henüz uygulanmamış geliştirme fikirleridir.**

### Telefonla kontrol ve yaratıcı özellik fikirleri

| Geliştirme fikri | Robotta neler yapılabilir? |
|---|---|
| **BLE ile telefon kumandası** | Telefondaki bir arayüzden *mutlu, kızgın, uykulu, şaşırmış, kalpli* gibi ifadeleri seçmek; kısa sesler tetiklemek |
| **Bildirimlere duygusal tepki** | Telefona mesaj veya uygulama bildirimi geldiğinde robotun sevinmesi, göz kırpması ya da buzzer'dan özel bir bildirim sesi çıkarması |
| **Wi-Fi üzerinden kontrol paneli** | Aynı ağa bağlı telefondaki tarayıcıdan robotun ifadesini, sesini ve davranış modunu değiştirmek |
| **Kişiye özel tepkiler** | Belirli bir kişiden mesaj gelince kalpli gözler; farklı bildirim türleri için farklı tepkiler göstermek |
| **Mini masaüstü yardımcısı** | Pomodoro, mola, ders çalışma ve hatırlatma zamanlarında ekranda ifade veya kısa animasyon göstermek |
| **Sürpriz hediye modu** | Doğum günü mesajı, gizli animasyonlar, kişiselleştirilmiş kalpler ve kısa melodiler eklemek |
| **Uyku ve sessiz mod** | Belirli saatlerde gözlerin uyuması, buzzer'ın susması; telefondan sessiz moda geçmek |
| **Birden fazla robotun etkileşimi** | İki robotun Wi-Fi/BLE üzerinden olay paylaşarak birbirlerine farklı ifadelerle tepki vermesi |

**Telefon bildirimi nasıl çalışabilir?** Robot, yalnızca BLE ile eşleştiği için telefonun bütün bildirimlerini kendiliğinden göremez. Bunun için **bildirim erişim iznine sahip bir telefon uygulaması, otomasyon veya işletim sistemi tarafından desteklenen uygun bir entegrasyon** gerekir. Bu yazılım, izin verilen olayları robota BLE veya Wi-Fi üzerinden iletir; robot da seçilen yüz animasyonunu ve sesi oynatır. Platforma göre bu entegrasyonun imkânları değişebilir.

### Şarj edilebilir, kablosuz güç seçeneği

Şu anki robot **USB kablosuyla çalışıyor; içinde batarya ve şarj devresi yok**. Gelecekte masada kablosuz kullanılabilmesi için şu parçalar eklenebilir:

| Planlanan ek donanım | Adet | Görevi |
|---|---:|---|
| **3,7 V tek hücre LiPo pil** | 1 | Taşınabilir enerji kaynağı |
| **TP4056 tek hücre Li-ion/LiPo şarj modülü** | 1 | USB üzerinden pili şarj etmek |
| **Uygun pil koruma devresi** | 1 | Aşırı şarj, aşırı deşarj ve kısa devreye karşı koruma (korumalı pil/modül varsa ayrıca gerekmez) |
| **Kararlı 3,3 V çıkış sağlayan regülatör** | 1 | Batarya gerilimini ESP32-C3 ve modüllere uygun hâle getirmek |
| **Açma-kapama anahtarı** | 1 | Taşınabilir kullanımda güç kontrolü |

**Güç tasarımı notu:** 3,7 V LiPo pilin tam dolu gerilimi yaklaşık **4,2 V** olabilir. Bu nedenle bataryayı veya TP4056 çıkışını **doğrudan ESP32-C3'ün 3V3 pinine bağlamamak** gerekir. Seçilen pilin kapasitesine göre TP4056 şarj akımı, koruma, regülatörün sağlayabileceği tepe akım ve USB takılıyken aynı anda çalıştırma için gerekebilecek **power-path/load-sharing** çözümü ayrı değerlendirilmelidir. Bu bölüm mevcut USB bağlantısının yerine doğrulanmış bir kablolama şeması değildir.

Yeni sürümlerde Wi-Fi/BLE kontrolü ve şarjlı güç sistemi geliştirilirken çalışır durumdaki dokunmatik kontrol korunabilir. Böylece aynı robot, basit bir hediyeden kişiselleştirilebilen **etkileşimli bir masaüstü arkadaşına** dönüşebilir.

## Fotoğraf ve videolar

![Farklı göz ifadeleri](assets/images/robot-faces.png)

- [Robotun çalışma videosu](assets/video/robot-demo.mp4)
- [Montaj ve devre videosu](assets/video/robot-assembly.mp4)

## 3D baskı kaynağı ve tasarımcı

Gövdenin 3D tasarımını **biz yapmadık**. Kullanılan model: **8Bit 2.0**, tasarımcı: **tipflow**.

**[MakerWorld — 8Bit 2.0 model sayfası](https://makerworld.com/tr/models/2071000-8bit-2-0#profileId-2236840)**

Model sayfasında *Standard Digital File License* belirtiliyor. Bu nedenle STL dosyalarını burada yeniden dağıtmıyor, indirme için orijinal tasarımcıya yönlendiriyoruz. Bu GitHub deposu, modelin elektronik montajı ve bu projeye ait örnek Arduino yazılımını belgeliyor.

## Durum

**Fiziksel robot tamamlandı ve videoda çalışıyor.** Depodaki yeni örnek Arduino kodu, belgelenen bağlantıları hedefler; fiziksel kart üzerinde ayrıca test edilmelidir.
