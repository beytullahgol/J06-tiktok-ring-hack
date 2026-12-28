# 💍 J06 TikTok Ring Hack

**J06 Bluetooth yüzüğü** sabit TikTok kumandası olmaktan çıkarıp; **sunum kumandasına, kablosuz klavye/fareye, e-kitap/video kaydırıcıya ve mini oyun koluna** dönüştüren hazır yazılım (**Beytu Ring v2.5**) ve taşınabilir Windows kontrol uygulaması (**Beytu Ring Studio**).

---

## ✨ Neler Yapabilirsin?

- **🎭 4 Farklı Kullanım Modu (PC Uygulamasından Tek Tıkla):**
  1. **Klavye, Fare & Medya** — PowerPoint sunumları, ok tuşları, ses/medya kontrolü ve klavyeden dilediğin harf veya kısayolu atama.
  2. **Saf Fare & Medya** *(Telefon Uyumlu)* — Android ve iPhone'da ekran klavyesini **gizlemeden** çalışır.
  3. **TikTok / Reels / E-Kitap Kaydırma** *(Telefon Uyumlu)* — Aşağı/yukarı video kaydırma, sayfa çevirme, çift tıkla beğen ve kamera deklanşörü.
  4. **Mini Oyun Kolu (Gamepad)** — Yön tuşları ve oyun butonları.
- **🎨 Kişiselleştirilebilir LED Işıkları:** Açılış, bağlantı, kayıt ve tuş basımı için ayrı ayrı renk/desen tasarımı, 3 kademeli parlaklık ve tamamen ışıksız **Gizli Mod**.
- **🔍 Yüzüğümü Bul:** Yüzüğü kaybettiğinde yüksek parlaklıkta yanıp sönerek yerini belli eder; üzerindeki herhangi bir tuşa basınca durur.
- **🔋 Canlı Bilgiler & İsim Değiştirme:** Yüzüğün Bluetooth adını değiştir, pil durumunu ve sıcaklığını canlı takip et.
- **⚡ Tek Seferlik Kurulum:** Yazılımı bir kez yükledikten sonra bir daha ESP32'ye veya ekli kabloya gerek kalmaz — yüzüğü normal bir USB-C kablosuyla bilgisayara takıp tüm ayarları ve güncellemeleri tek tıkla yapabilirsin.

---

## 📦 Dosyalar

| Dosya / Klasör | Ne İşe Yarar? |
|---|---|
| `firmware/beytu_ring_v2.5_flash_256kb.bin` | Yüzüğe yüklenecek hazır yazılım (**Beytu Ring v2.5**) |
| `pc_app/BeytuRingManager.exe` | Windows kontrol ve yükleme uygulaması *(kurulum gerektirmez)* |
| `pc_app/jl-uboot-tool/` | `BeytuRingManager.exe` ile aynı klasörde durması gereken yardımcı araç |
| `esp32_uboot_key/j06_uboot_key.ino` | İlk kurulum için ESP32 Arduino kodu |

---

## 🔍 1. Adım: Yüzüğün Uyumlu mu? (Önce Kontrol Et!)

Dış görünüşü J06'ya benzeyen ama içinde farklı çip bulunan klon yüzükler vardır. **Yanlış modele yazılım yüklemek yüzüğü bozabilir.**

Başlamadan önce telefonuna ücretsiz **nRF Connect for Mobile** ([Android](https://play.google.com/store/apps/details?id=no.nordicsemi.android.mcp) / [iOS](https://apps.apple.com/app/nrf-connect-for-mobile/id1054362403)) uygulamasını kur ve şu 3 noktayı kontrol et:

![nRF Connect Uyumluluk Kontrolü](images/nrf_check.jpg)

1. **Tara & Bağlan:** Yüzüğü aç, uygulamada **SCAN** yap, listede **`J06`** cihazını bulup **`CONNECT`** butonuna bas.
2. **Servisleri Kontrol Et:** Bağlandıktan sonra listede **`0xAE40`** ve **`0xAE30`** servislerinin göründüğünden emin ol.
3. **Üretici Adını Oku:** **`Device Information (0x180A)`** başlığını aç ve satırların sağındaki aşağı ok (`↓`) ikonuna dokun:
   - **Manufacturer Name:** **`zhuhai_jieli`** yazmalı ✅
   - **Model Number:** **`hid_mouse`** yazmalı ✅

> ⚠️ Eğer **`zhuhai_jieli`** veya **`0xAE30 / 0xAE40`** görünmüyorsa yüzüğün farklı bir çipe sahiptir — **bu yazılımı yükleme!**

---

## 🔌 2. Adım: ESP32 & USB Kablo Bağlantısı

İlk yükleme için **veri aktaran bir USB-A → USB-C kablosunun** ortasını soyup 3 teli ESP32'ye eklemen yeterlidir:

![ESP32 ve USB Kablo Bağlantı Şeması](images/wiring_diagram.jpg)

| USB Kablo İçi Tel | Renk *(kabloya göre değişebilir)* | Ne Yapılır? |
|---|---|---|
| **+5V** | Kırmızı / Pembe | ✂️ **Ortadan kes ve iki ucunu bantla!** *(ESP32'ye bağlama)* |
| **GND** | Siyah | Düz devam eder + ortadan ekle **ESP32 `GND`** |
| **D+** | Mavi / Yeşil | Düz devam eder + ortadan ekle **ESP32 `A1`** |
| **D-** | Beyaz | Düz devam eder + ortadan ekle **ESP32 `A0`** |

> 💡 **Notlar:**
> - ESP32'yi ve yüzüğün USB-A ucunu bilgisayarın **iki farklı USB portuna** tak.
> - Farklı bir ESP32 kartı kullanıyorsan pin numaralarını `j06_uboot_key.ino` dosyasının en üstünden değiştirebilirsin.

---

## 🚀 3. Adım: Yazılımı Yükle

![3 Adımda Kurulum Rehberi](images/setup_steps.jpg)

1. **ESP32'yi Hazırla & Yüzüğü Kapat:**
   - `esp32_uboot_key/j06_uboot_key.ino` kodunu **Arduino IDE** ile ESP32'ye yükle.
   - Yukarıdaki şemaya göre kabloları tak.
   - Yüzüğün **`F1` (Güç)** tuşuna uzun basarak yüzüğü **tamamen kapat**.
2. **Yükleme Moduna Gir (`BD19 UBOOT1.00`):**
   - Arduino IDE'de **Serial Monitor**'ü `115200 baud` olarak aç.
   - **`m`** yazıp gönder ve hemen ardından yüzüğün **`F1` tuşuna 1 kez bas**.
   - Birkaç saniye içinde Windows'ta **`BD19 UBOOT1.00`** adlı bir USB diski belirecektir. *(İlk denemede gelmezse yüzüğü tekrar kapatıp `m` + `F1` adımını tekrarla.)*
   - 🛡️ **Son Güvenlik Kontrolü:** Diskin adı tam olarak **`BD19 UBOOT1.00`** olmalıdır. Farklı bir kod (`BR23`, `BR25`, `BD29` vb.) görürsen **yazılımı yükleme!**
3. **Yedek Al & Yazdır:**
   - `pc_app` klasöründeki **`BeytuRingManager.exe`** uygulamasını aç ve sağ üstten **⚡ Yedek / Güncelle** bölümüne gir.
   - *(Önerilen)* Önce **💾 Mevcut Yazılımı Yedekle** ile yüzüğünün orijinal yedeğini bilgisayarına kaydet.
   - `firmware/beytu_ring_v2.5_flash_256kb.bin` dosyasını seçip **🚀 Yazdır & Doğrula** butonuna bas.
   - İşlem bitince yüzük otomatik yeniden başlar. Artık ESP32'yi ve kesik kabloyu kaldırıp yüzüğünü normal bir USB-C kablosuyla veya Bluetooth üzerinden **`Beytu Ring`** adıyla kullanabilirsin! 💚

---

## 🎛️ Kurulum Sonrası: Beytu Ring Studio Kontrol Paneli

Kurulumu tamamladığında artık yüzüğünü **`BeytuRingManager.exe`** (Beytu Ring Studio) kontrol panelinden hem **normal USB-C kablosuyla** hem de **Bluetooth üzerinden** dilediğin zaman özelleştirebilirsin:

![Beytu Ring Studio Kontrol Paneli](images/pc_app_screenshot.png)

- Sol taraftan **kullanım modunu** veya hazır şablonları (**PowerPoint, E-Kitap, Müzik, Kamera**) seç.
- Ortadaki yüzük üzerinde değiştirmek istediğin **tuşa tıkla**, kısa ve uzun basış görevlerini belirle.
- Sağdaki **LED Stüdyosu**'ndan açılış, bağlantı, kayıt ve tuş basımı ışık desenlerini tasarla.
- **`Yüzüğe Güç Ver`** butonuna tıkla — tüm ayarlar anında yüzüğüne kaydedilsin!

---

## ⚠️ Sorumluluk Reddi
Yazılımı yüklemeden önce mutlaka uyumluluk kontrolünü yapın ve kendi yüzüğünüzün orijinal yedeğini alın. Tüm işlemler kullanıcının kendi sorumluluğundadır.
