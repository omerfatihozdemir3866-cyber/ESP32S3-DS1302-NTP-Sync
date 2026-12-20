<div align="center">

# ESP32-S3 için DS1302 NTP Saat Ayarlayıcı

**DS1302 saat modülünü internet saatiyle milisaniye hassasiyetinde ayarlar, sonra ne kadar kaydığını ölçer.**

[![Derleme](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml)
![Kart](https://img.shields.io/badge/kart-ESP32--S3-E7352C)
![Çekirdek](https://img.shields.io/badge/arduino--esp32-3.x-00979D)
![Kütüphane](https://img.shields.io/badge/k%C3%BCt%C3%BCphane-gerekmez-brightgreen)
![Lisans](https://img.shields.io/badge/lisans-t%C3%BCm%20haklar%C4%B1%20sakl%C4%B1d%C4%B1r-lightgrey)

[English](README.md) · **Türkçe**

</div>

---

## Neden

Çoğu DS1302 örneği saati "aşağı yukarı şimdi"ye ayarlar. Kod saati hangi anda çalışırsa o anda yazar. Bu yüzden modül daha kaymaya başlamadan bir saniyeye kadar geride ya da ileride olabilir. Bu kod:

1. Wi-Fi üzerinden NTP sunucularından kesin saati alır.
2. DS1302'yi durdurur; tarihi, saati ve dakikayı önceden yazar. Sonra **bir sonraki saniyenin başlamasını** bekler ve saniyeyi tam o anda yazar. Saniyeyi yazmak saati de yeniden başlatır.
3. Modül ile NTP arasındaki farkı her 10 saniyede bir **milisaniye** olarak ölçer.
4. 15 dakika sonra modülün **günlük kaymasını** (saniye/gün ve ppm) hesaplar. Böylece kristalinin ne kadar iyi olduğunu öğrenirsin.

## Özellikler

- **Kütüphane gerekmez.** İçinde küçük bir 3 telli DS1302 sürücüsü var.
- **Türkçe veya İngilizce** seri monitör çıktısı; dil `config.h` içinde seçilir.
- **Bağlantı testi.** Kod çipin RAM'ine yazıp geri okur; kablo hatası hemen anlaşılır.
- **Şarj devresi kapalı.** Bu, şarj edilemeyen CR2032 pili korur.
- **İstediğin an yeniden ayarlama.** Seri monitörden `s` gönder.
- Her POSIX saat dilimi kullanılabilir; varsayılan Türkiye (UTC+3).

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
> Boştaki herhangi bir GPIO kullanılabilir; pinleri `config.h` içinde değiştir.

## Kurulum

1. Arduino IDE'de **esp32** kart paketini (3.x) kur.
2. `DS1302_NTP_Sync/DS1302_NTP_Sync.ino` dosyasını aç.
3. `config.example.h` dosyasını aynı klasöre **`config.h`** adıyla kopyala. Wi-Fi adını ve şifresini yaz, saat dilimini seç ve dili `LANG_TR` yap.
4. Kartını seç (örneğin *ESP32S3 Dev Module* veya *Deneyap Kart v2*) ve yükle.
5. Seri monitörü **115200 baud** hızında aç.

`config.h` git tarafından yok sayılır; Wi-Fi şifren hiçbir depoya gitmez.

## Örnek çıktı

```text
------------------------------------------------------------
  DS1302 NTP Sync v1.0.0  —  ESP32-S3
------------------------------------------------------------
0) Modül bağlantısı: TAMAM
   Modülün şimdiki saati: 2026-12-13 18:48:02
1) Wi-Fi'ye bağlanılıyor
  Wi-Fi ağı: ev-2g ... bağlandı
2) İnternet saati alınıyor (NTP)
   Alındı
3) Saat modüle yazılıyor
  Modüle yazıldı: 2026-12-13 18:49:19 (gecikme 41 µs)
  Kontrol: fark  -160 ms
------------------------------------------------------------
Modül 2026-12-13 18:49:29 | fark  -161 ms
Modül 2026-12-13 18:49:39 | fark  -160 ms
...
Modül 2026-12-13 19:04:29 | fark   -69 ms | kayma günde +8.7 sn (+101 ppm, 0.3 sa)
```

### Sayılar ne anlama geliyor

- **Ayarlamadan hemen sonra yaklaşık −160 ms görmek normaldir.** DS1302'nin osilatörü durdurulduktan sonra yeniden başlamak için kısa bir süreye ihtiyaç duyar. Bu sabit fark zamanla büyümez.
- **Önemli olan kaymadır:** farkın zaman içinde ne kadar değiştiği. Ucuz modüller genelde günde birkaç saniye kayar (±20–100 ppm). Ortamın sıcaklığı da bunu değiştirir.
- Saniyeler ilerlemiyorsa kabloları ve modüldeki kristali kontrol et.

## Seri monitör komutları

| Tuş | İşlev |
|:-:|---|
| `s` | Saati NTP'den yeniden ayarlar |
| `h` | Yardımı gösterir |

## Ayarlar

| Ayar | Varsayılan | Açıklama |
|---|---|---|
| `LANGUAGE` | `LANG_EN` | `LANG_EN` veya `LANG_TR` |
| `WIFI_SSID` / `WIFI_PASSWORD` | — | 2,4 GHz ağ |
| `TIME_ZONE` | `<+03>-3` | POSIX saat dilimi |
| `NTP_SERVER_1/2` | `pool.ntp.org`, `time.google.com` | Saat sunucuları |
| `DS1302_*_PIN` | 10 / 9 / 8 | GPIO numaraları |
| `MEASURE_INTERVAL_MS` | `10000` | Ölçüm aralığı (ms) |

## Sorun giderme

| Mesaj | Sebep |
|---|---|
| `Modül bağlantısı: YOK` | Kablolar veya pinler yanlış, ya da VCC/GND takılı değil. |
| `Modül saati ilerlemiyor` | Kristal çalışmıyor ya da modül arızalı. |
| Wi-Fi `bağlanamadı` | Şifre yanlış ya da ağ yalnızca 5 GHz. |
| `Saat sunucusuna ulaşılamadı` | Ağ NTP'yi (UDP 123) engelliyor. |

## Proje

[omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber) tarafından hazırlanmıştır.

## Lisans

Telif hakkı © 2026 [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber). **Tüm hakları saklıdır.** Ayrıntılar için [LICENSE](LICENSE).
