<div align="center">

# DS1302 NTP Sync

**ESP32 için Arduino kütüphanesi: DS1302 saat modülünü internet saatiyle milisaniye hassasiyetinde ayarlar, sonra ne kadar kaydığını ölçer.**

[![Derleme](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml)
![Kart](https://img.shields.io/badge/kart-ESP32--S3-E7352C)
![Çekirdek](https://img.shields.io/badge/arduino--esp32-3.x-00979D)
![Bağımlılık](https://img.shields.io/badge/ba%C4%9F%C4%B1ml%C4%B1l%C4%B1k-yok-brightgreen)
![Lisans](https://img.shields.io/badge/lisans-MIT-blue)

[English](README.md) · **Türkçe**

</div>

---

**Eski sürümden geçiş.** DS1302 saat dilimini saklamaz. Önceki SyncAndMeasure Türkiye saati (UTC+3) yazdıysa yeni örneklerle çevrimdışı kullanmadan önce BasicSync ile internet üzerinden bir kez UTC ayarla. Aksi halde saat üç saat ileri görünebilir. Yerel saati yalnızca gösterirken dönüştür.

**Yerel saat.** Modülde UTC saklanır. Saati yazdıran örnekler yerel saati, yanında UTC ile gösterir: `2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)`. Saat farkını kodun başındaki `UTC_OFFSET_MINUTES` satırından dakika olarak ayarla. Varsayılan 180'dir (Türkiye, UTC+3). Yalnızca UTC için 0 yaz. Yaz saati uygulanan ülkelerde değeri elle değiştirmek gerekir.

## Telefonla Wi-Fi kurulumu

1. Yalnızca [PhoneSetup örneği](examples/PhoneSetup/PhoneSetup.ino) için Arduino Kütüphane Yöneticisi'nden **WiFiManager** (tzapu, 2.0.17) kur. Yüklemeden önce modülü ve pinleri doğrula. Bu örnek NTP yanıtından sonra RTC'ye UTC yazar.
2. Seri monitörü 115200 baud ile aç ve kartı yeniden başlat. Kayıtlı ağa bağlanamazsa seri monitördeki `RTC-Clock-Setup-…` ağına telefonla katıl. Aynı ekranda yazan geçici anahtarı kullan. Telefon internet olmadığı için uyarırsa bağlı kal.
3. Sayfa açılmazsa [192.168.4.1](http://192.168.4.1/) adresini aç. TR / EN ile dili seç. 2,4 GHz ağını seçip parolanı gir ve **Bağlan** düğmesine dokun. Bilgiler ESP32'de saklanır. Ev ağının şifresi kaynak koduna yazılmaz.
4. Kurulum süresi 180 saniyedir. Gerekirse kartı yeniden başlat. Geçerli RTC saati portal açıkken ve internet yokken okunur. Seri çıktıyı paylaşma. Telefonla kurulum henüz fiziksel kart üzerinde denenmedi.
5. Portal kapandığında veya bağlantı kesildiğinde PhoneSetup kayıtlı ağı hemen, ardından 30 saniyede bir dener. Portal açıkken ek deneme yapmaz. Ağ kaydı yoksa kurulum için kartı yeniden başlat.

## Neden

Çoğu DS1302 örneği saati "aşağı yukarı şimdi"ye ayarlar. Kod saati hangi anda çalışırsa o anda yazar. Bu yüzden modül daha kaymaya başlamadan bir saniyeye kadar geride ya da ileride olabilir. Bu kütüphane:

1. NTP sunucularından kesin saati alır.
2. DS1302'yi durdurur; tarihi, saati ve dakikayı önceden yazar. Sonra **bir sonraki saniyenin başlamasını** bekler ve saniyeyi tam o anda yazar. Saniyeyi yazmak saati de yeniden başlatır.
3. Modül ile NTP arasındaki farkı **milisaniye** olarak ölçer.
4. 15 dakika sonra modülün **günlük kaymasını** (saniye/gün ve ppm) hesaplar. Böylece kristalinin ne kadar iyi olduğunu öğrenirsin.

## Özellikler

- **Başka kütüphane gerekmez.** İçinde küçük bir 3 telli DS1302 sürücüsü var.
- **İnternetsiz çalışır.** İnternet yokken ESP32'nin saati modülden başlatılabilir.
- **Bağlantı testi.** Kod çipin RAM'ine yazıp geri okur; kablo hatası hemen anlaşılır.
- **Şarj devresi kapalı.** Bu, şarj edilemeyen CR2032 pili korur.
- Tüm örnekler varsayılan olarak UTC kullanır.

## Bağlantı

| DS1302 modülü | ESP32-S3 (GPIO) | Deneyap Kart v2 etiketi |
|:-:|:-:|:-:|
| VCC | 3V3 | 3V3 |
| GND | GND | GND |
| CLK | GPIO 10 | D13 |
| DAT | GPIO 9 | D14 |
| RST | GPIO 8 | D15 |

![Bağlantı şeması](docs/wiring.svg)

> [!IMPORTANT]
> Modülü **5 V'a değil 3,3 V'a** bağla. ESP32-S3 pinleri 5 V'a dayanıklı değildir.
> Boştaki herhangi bir GPIO kullanılabilir. Kod ESP32-S3'te denendi; diğer ESP32'lerde de çalışması beklenir ama denenmedi.

## Kurulum

**Arduino IDE:** bu depoyu *Code → Download ZIP* ile indir, sonra *Taslak → Kütüphane Ekle → .ZIP Kitaplığı Ekle*'yi seç. **esp32** kart paketi (3.x) de kurulu olmalı.

**PlatformIO:** `lib_deps` içine `https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync.git` ekle. Bu yol denenmedi; arduino-esp32 3.x kullanan bir platform gerekir.

## 1.x sürümünden geçiş

**Dosya → Örnekler → DS1302_NTP_Sync → SyncAndMeasure** yolundan örneği aç ve kişisel bir kopya kaydet. Eski config.h ayarlarını kopyanın başındaki sabitlere taşı. Wi-Fi bilgilerini GitHub'a gönderme.

SyncAndMeasure açılışta hata alırsa 30 saniye sonra yeniden dener. Yazma sırasında sistem saati aniden değişirse sync() modülü yeniden başlatıp false döndürebilir. Sistem saati kararlı hâle geldiğinde tekrar dene. Sürücü 2024–2099 arasındaki geçerli tarihleri ve 24 saat biçimini kabul eder. Yazarken ve çevrimdışı geri yüklerken aynı saat dilimini kullan.

## Hızlı başlangıç

```cpp
#define WIFI_SSID      "your-wifi-name"
#define WIFI_PASSWORD  "your-wifi-password"
#define DS1302_CLK_PIN 10
#define DS1302_DAT_PIN 9
#define DS1302_RST_PIN 8

#include <DS1302_NTP_Sync.h>
#include <WiFi.h>

Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntpSync(rtc);

void setup() {
  rtc.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  ntpSync.beginNtp("UTC0");   // POSIX saat dilimi
  if (ntpSync.waitForNtp()) ntpSync.sync();
}
```

| Örnek | Ne yapar |
|---|---|
| [BasicSync](examples/BasicSync/BasicSync.ino) | Modülü bir kez ayarlar, saatini yazar |
| [OfflineClock](examples/OfflineClock/OfflineClock.ino) | ESP32'nin saatini Wi-Fi olmadan modülden başlatır |
| [SyncAndMeasure](examples/SyncAndMeasure/SyncAndMeasure.ino) | Farkı ve kaymayı ölçen etkileşimli araç (v1'deki kod) |

## Fonksiyonlar

**`Ds1302Rtc(clk, dat, rst)`** sürücüdür.

| Fonksiyon | Açıklama |
|---|---|
| `begin()` | Pinleri ayarlar |
| `isConnected()` | Kabloları çipin RAM'i üzerinden dener |
| `read(tm)` | Yerel saati okur; saat durmuşsa ya da hiç ayarlanmamışsa `false` |
| `set(tm)` | Saati hemen ayarlar |
| `disableTrickleCharger()` | Şarj edilemeyen CR2032'yi korur |

**`Ds1302NtpSync(rtc)`** saati ayarlar ve ölçer.

| Fonksiyon | Açıklama |
|---|---|
| `beginNtp(tz, sunucu1, sunucu2)` | NTP'yi başlatır; sunucular isteğe bağlı |
| `ntpReady()` / `waitForNtp(ms)` | NTP saatinin gelip gelmediğine bakar / bekler |
| `sync(&yazilan, &gecikmeUs)` | Saati bir sonraki saniyenin başında yazar; iki çıktı da isteğe bağlı |
| `measure(sonuc)` | Farkı ms olarak, 15 dakika sonra kaymayı da verir |
| `restoreSystemTime(tz)` | ESP32'nin saatini modülden ayarlar |

`sync()`, `measure()` ve `restoreSystemTime()` saniyenin başlamasını bekler; her biri yaklaşık 1,5 saniyeye kadar bekletebilir.

## SyncAndMeasure örneği

1. *Dosya → Örnekler → DS1302_NTP_Sync → SyncAndMeasure*'ı aç ve kendi klasörüne kaydet.
2. İlk altı satıra Wi-Fi adını, şifresini, pinleri ve saat farkını yaz. Biraz aşağıda dili `LANG_TR` yap.
3. Kartını seç (örneğin *ESP32S3 Dev Module* veya *Deneyap Kart v2*) ve yükle.
4. Seri monitörü **115200 baud** hızında aç.

Şifren kodun içinde durur: dosyayı paylaşmadan ya da GitHub'a göndermeden önce sil.

### Örnek çıktı

```text
------------------------------------------------------------
  DS1302 NTP Sync v2.0.0  —  ESP32
------------------------------------------------------------
0) Modül bağlantısı: TAMAM
   Modülün şimdiki saati: 2026-12-13 18:48:02 (UTC 2026-12-13 15:48:02)
1) Wi-Fi'ye bağlanılıyor
  Wi-Fi ağı: ev-2g ... bağlandı
2) İnternet saati alınıyor (NTP)
   Alındı
3) Saat modüle yazılıyor
  Modüle yazıldı: 2026-12-13 18:49:19 (UTC 2026-12-13 15:49:19) (gecikme 41 µs)
  Kontrol: fark  -160 ms
------------------------------------------------------------
Modül 2026-12-13 18:49:29 (UTC 2026-12-13 15:49:29) | fark  -161 ms
Modül 2026-12-13 18:49:39 (UTC 2026-12-13 15:49:39) | fark  -160 ms
...
Modül 2026-12-13 19:04:29 (UTC 2026-12-13 16:04:29) | fark   -69 ms | kayma günde +8.7 sn (+101 ppm, 0.3 sa)
```

### Sayılar ne anlama geliyor

- **Ayarlamadan hemen sonra yaklaşık −160 ms görmek normaldir.** DS1302'nin osilatörü durdurulduktan sonra yeniden başlamak için kısa bir süreye ihtiyaç duyar. Bu sabit fark zamanla büyümez.
- **Önemli olan kaymadır:** farkın zaman içinde ne kadar değiştiği. Ucuz modüller genelde günde birkaç saniye kayar (±20–100 ppm). Ortamın sıcaklığı da bunu değiştirir.
- Saniyeler ilerlemiyorsa kabloları ve modüldeki kristali kontrol et.

### Seri monitör komutları

| Tuş | İşlev |
|:-:|---|
| `s` | Saati NTP'den yeniden ayarlar |
| `h` | Yardımı gösterir |

### Ayarlar

| Ayar | Varsayılan | Açıklama |
|---|---|---|
| `LANGUAGE` | `LANG_EN` | `LANG_EN` veya `LANG_TR` |
| `WIFI_SSID` / `WIFI_PASSWORD` | — | 2,4 GHz ağ |
| `UTC_OFFSET_MINUTES` | `180` | Ekrandaki yerel saatin UTC'den farkı (dakika) |
| `NTP_SERVER_1/2` | `pool.ntp.org`, `time.google.com` | Saat sunucuları |
| `DS1302_*_PIN` | 10 / 9 / 8 | GPIO numaraları |
| `MEASURE_INTERVAL_MS` | `10000` | Ölçüm aralığı (ms) |

### Sorun giderme

| Mesaj | Sebep |
|---|---|
| `Modül bağlantısı: YOK` | Kablolar veya pinler yanlış, ya da VCC/GND takılı değil. |
| `Modül saati ilerlemiyor` | Kristal çalışmıyor ya da modül arızalı. |
| Wi-Fi `bağlanamadı` | Şifre yanlış ya da ağ yalnızca 5 GHz. |
| `Saat sunucusuna ulaşılamadı` | Ağ NTP'yi (UDP 123) engelliyor. |

## Proje

[omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber) tarafından hazırlanmıştır.

## Lisans

Telif hakkı © 2026 [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber). [MIT Lisansı](LICENSE) ile yayınlanmıştır.
