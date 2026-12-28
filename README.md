# 💍 J06 TikTok Ring Hack — Beytu Ring v2.2 & Beytu Ring Studio

Ucuz Çin malı **J06 TikTok BLE Yüzüğünü** (JieLi `AC6323A2 / BD19`) kapalı kutu kısıtlamalarından kurtarıp; **4 farklı donanım profili**, **tam özelleştirilebilir 7 tuş**, **Android & iPhone ekran klavyesi uyumluluğu**, **4 olaylı 8 adımlı LED Stüdyosu**, **Yüzüğümü Bul** ve **kasa açmadan tek tıkla USB-C yönetimi** sunan açık donanım projesidir!

---

## ✨ Neler Kazanıyorsun?

- **⌨️ 4 Donanım Profili (PC Uygulamasından Tek Tıkla):**
  1. **Klavye, Fare & Medya** — PowerPoint / bilgisayar sunumları ve tüm klavye kısayolları (`F5`, `B`, oklar, `Enter`, `Space`, özel harf/kısayol yakalama).
  2. **Saf Fare & Medya** *(Android & iPhone Ekran Klavyesi Uyumlu)* — Klavye tanımlamadığı için telefondaki ekran klavyesini **asla gizlemez**.
  3. **TikTok / Instagram Reels / E-Kitap Kaydırma** *(Android & iPhone Ekran Klavyesi Uyumlu)* — Gerçek dokunmatik aşağı/yukarı video kaydırma, sola/sağa sayfa çevirme, çift tıkla beğen ❤️ ve kamera deklanşörü 📷.
  4. **Mini Oyun Kolu (Gamepad)** *(Android & iPhone Ekran Klavyesi Uyumlu)* — 8 yönlü D-Pad + A / B / X / Y / Start butonları.
- **💡 LED Stüdyosu & Arka Plan Işıkları:**
  - **4 ayrı olay (`Açılış`, `Bağlantı`, `Kayıt`, `Tuş Basımı`)** için bağımsız **8 adımlı renk & hız sekanseri** (Mavi / Kırmızı / Mor) + canlı önizleme.
  - **3 kademeli donanım parlaklığı (`Loş / Normal / Parlak`)** ve **Gizli Mod (tüm ışıklar kapalı)**.
  - Eşleşme arama ve USB şarj durumlarında yumuşak **nefes alma** efekti.
- **🔍 Yüzüğümü Bul:** Yüzük üzerindeki herhangi bir tuşa basılana kadar kesintisiz yüksek parlaklık çakarı (Polis / Mor / SOS) + canlı Bluetooth yakınlık göstergesi.
- **🌡️ Canlı Yüzük Bilgileri:** Gerçek Li-Po pil yüzdesi ve gerilimi, yüzük sıcaklığı (`°C`), güç durumu ve Bluetooth sinyali.
- **⚡ Tek Tıkla Yedekleme & Güncelleme:** `Beytu Ring v2.2` yüklendikten sonra bir daha ESP32'ye veya kesilmiş kabloya gerek kalmaz; yüzüğü normal USB-C kablosuyla PC'ye takıp tek tıkla yedek alabilir veya güncelleyebilirsin!

---

## 📦 Depo İçeriği

| Dosya / Klasör | Açıklama |
|---|---|
| `firmware/beytu_ring_v2.2_flash_256kb.bin` | Hazır derlenmiş son sürüm **Beytu Ring v2.2** yazılımı *(JieLi AC6323A2 / BD19, batch chipkey `0x077A`)* |
| `pc_app/BeytuRingManager.exe` | Taşınabilir Windows uygulaması (**Beytu Ring Studio**, kurulum gerektirmez) |
| `pc_app/jl-uboot-tool/` | `BeytuRingManager.exe` ile aynı klasörde bulunması gereken USB flash/yedekleme aracı |
| `esp32_uboot_key/j06_uboot_key.ino` | İlk kez `BD19 UBOOT1.00` moduna girmek için Arduino IDE ESP32 kodu |

---

## 🔍 Uyumluluk Kontrolü (Yüklemeden Önce Mutlaka Yap!)

Piyasada dış görünüşü birebir **J06** yüzüğe benzeyen fakat içinde tamamen farklı marka çip (Telink, PixArt, Phyplus, farklı JieLi ailesi vb.) bulunan çok sayıda klon vardır. **Yanlış modele yazılım yüklemek yüzüğü kullanılmaz hale getirebilir.**

Kabloyu kesmeden ve yüzüğü açmadan önce telefonuna ücretsiz **nRF Connect for Mobile** ([Android / Google Play](https://play.google.com/store/apps/details?id=no.nordicsemi.android.mcp) veya [iOS / App Store](https://apps.apple.com/app/nrf-connect-for-mobile/id1054362403)) uygulamasını kurarak 1 dakikada uyumluluğu doğrulayabilirsin:

![nRF Connect ile J06 Uyumluluk Kontrolü](images/nrf_check_cartoon.svg)

### Adım Adım Kontrol Listesi

1. **Tara & Bağlan (`SCANNER` sekmesi):**
   - Yüzüğü aç, telefonunda Bluetooth ve Konum izinlerini verip **nRF Connect** uygulamasında **SCAN** başlat.
   - Listede **`J06`** adıyla çıkan cihazı bul (`Device type: LE only`, `Service UUID: 0x1812`, `Appearance: [961] Keyboard`) ve yanındaki **`CONNECT`** butonuna bas.
2. **JieLi Servislerini Doğrula (`CLIENT` sekmesi):**
   - Bağlandıktan sonra servis listesinin en altına kaydır.
   - Aşağıdaki **JieLi'ye özgü iki servisi** mutlaka görmelisin:
     - `Unknown Service` — **`0xAE40`** *(içinde `0xAE41`, `0xAE42`)*
     - `Unknown Service` — **`0xAE30`** *(içinde `0xAE01`–`0xAE05`, `0xAE10`)*
3. **Üretici & Model Adını Oku (`Device Information — 0x180A`):**
   - **`Device Information (0x180A)`** satırına dokunup genişlet ve sağdaki **aşağı ok (`↓`)** ikonlarına basarak değerleri oku:

| Kontrol Alanı (UUID) | Uyumlu Yüzükte Görünmesi Gereken Değer | Farklı Çıkarsa |
|---|---|---|
| **Cihaz Adı (`0x2A00`)** | `J06` | Klon/farklı model olabilir |
| **Manufacturer Name (`0x2A29`)** | **`zhuhai_jieli`** | ❌ **UYUMSUZ — Yükleme!** |
| **Model Number (`0x2A24`)** | **`hid_mouse`** | ⚠️ Farklı donanım düzeni olabilir |
| **HW / FW / SW Rev (`0x2A27/26/28`)** | `0.0.1` *(Serial: `000000`)* | Bilgi amaçlı |
| **Özel Servisler** | **`0xAE40`** ve **`0xAE30`** mevcut | ❌ **UYUMSUZ — Yükleme!** |

> 🛡️ **Nihai Donanım Kilidi (USB Aşamasında):** `nRF Connect` testi çipin **Zhuhai JieLi** olduğunu doğrular. ESP32 ile USB moduna girdiğinde Windows'ta tam olarak **`BD19 UBOOT1.00`** diskini görmen çipin doğru aile (`AC6323A2 / BD19`) olduğunu kesinleştirir. Eğer `BR23`, `BR25`, `BD29` gibi farklı bir kod görürsen **ASLA bu yazılımı yazdırma!** Ayrıca yazdırmadan önce mutlaka **Mevcut Yazılımı Yedekle (`.bin`)** adımını uygula.

---

## 🔌 İlk Kurulum: Kasa Açmadan & Batarya Sökmeden Bağlantı

Orijinal yazılımlı bir J06 yüzüğü ilk kez USB yükleme (`BD19 UBOOT1.00`) moduna almak için yüzüğün kasasını açmana veya bataryayı sökmene gerek yoktur — sadece **veri aktaran bir USB-A → USB-C kablosunun** ortasını soyup 3 telle ESP32'ye ek yapmak yeterlidir:

![Kasa Açmadan 3-Kablo Bağlantı Şeması](images/wiring_cartoon.svg)

### Kablo Bağlantı Tablosu

| USB Kablo İçi Tel | Renk *(kabloya göre değişebilir)* | Ne Yapılır? |
|---|---|---|
| **+5V (VBUS)** | Pembe / Kırmızı | ✂️ **ORTADAN KES VE İKİ UCUNU BANTLA!** *(ESP32'ye veya yüzüğe bağlama)* |
| **GND** | Siyah | Düz devam eder + ortadan ek ile **ESP32 `GND`** |
| **D+ (CLK)** | Mavi / Yeşil | Düz devam eder + ortadan ek ile **ESP32 `A1` (GPIO3)** |
| **D- (DATA)** | Beyaz | Düz devam eder + ortadan ek ile **ESP32 `A0` (GPIO4)** |

> ⚠️ **Önemli:** ESP32'nin USB kablosu ile yüzüğün USB-A kablosunu bilgisayarın **iki farklı ana USB portuna** tak (aynı çoklayıcı/hub üzerinde olmasınlar).

---

## 🚀 Adım Adım Yükleme Rehberi

![3 Adımda Yükleme Çizgi Rehberi](images/uboot_steps_cartoon.svg)

### 1. ESP32 Kodunu Yükle
1. `esp32_uboot_key/j06_uboot_key.ino` dosyasını **Arduino IDE** ile açıp ESP32-C3 (veya başka bir ESP32 kartına, pin numaralarını uyarlayarak) yükle.
2. Yukarıdaki şemaya göre kablo bağlantısını yap (**+5V kesik**, `GND / D+ / D-` bağlı).
3. Yüzüğü **tamamen kapat** (`F1` güç tuşuna uzun bas).

### 2. `BD19 UBOOT1.00` Moduna Gir
1. Arduino IDE'de **Serial Monitor**'ü `115200 baud` olarak aç.
2. Komut satırından **`m`** yazıp gönder *(alternatif olarak **`b`** komutu 10 saniye boyunca hızlı dinler)*.
3. Hemen ardından yüzüğün **`F1` (Güç) tuşuna 1 kez bas**.
4. Windows'ta birkaç saniye içinde **`BD19 UBOOT1.00`** diski görünecektir! *(Eğer ilk seferde görünmezse yüzüğü tekrar kapatıp `m` + `F1` adımını tekrarla.)*

### 3. Yedek Al ve `Beytu Ring v2.2` Yazdır
1. `pc_app` klasöründeki **`BeytuRingManager.exe`** uygulamasını aç *(aynı klasörde `jl-uboot-tool` klasörü bulunmalıdır)*.
2. Sağ üstten **⚡ Yedek / Güncelle** çekmecesini aç.
3. *(Önerilen)* Önce **`💾 Mevcut Yazılımı Yedekle (.bin)`** ile kendi orijinal fabrika yedeğini sakla!
4. **`firmware/beytu_ring_v2.2_flash_256kb.bin`** dosyasını seçip **`🚀 Yazdır & Doğrula`** butonuna tıkla.
   - Uygulama yalnızca güvenli yazılım alanını (`0x1000..0x3DFFF`) yazar ve SHA-256 ile doğrular; yüzüğün fabrika kalibrasyon ve MAC bölgesi (`0x3EF00..0x3FFFF`) korunur.
5. İşlem bittiğinde yüzük otomatik yeniden başlar — artık kesik kabloyu ve ESP32'yi kaldırıp yüzüğü normal bir USB-C kablosuyla veya Bluetooth ile **`Beytu Ring`** adıyla kullanabilirsin! 💚

---

## ⚠️ Uyarı & Sorumluluk Reddi
- Bu yazılım **JieLi AC6323A2 (BD19)** çipli ve `0x077A` parti anahtarlı J06 yüzüklerde canlı donanımda test edilmiştir. Farklı çip/parti anahtarına sahip klonlarda yazmadan önce mutlaka **Mevcut Yazılımı Yedekle** adımını uygulayın.
- Tüm işlemler kullanıcının kendi sorumluluğundadır.
