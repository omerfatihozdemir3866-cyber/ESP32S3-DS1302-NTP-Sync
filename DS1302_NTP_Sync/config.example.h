// =====================================================================
//  DS1302 NTP Sync — configuration / yapılandırma
// ---------------------------------------------------------------------
//  EN: Copy this file as "config.h" in the same folder and edit it.
//      config.h is git-ignored, so your Wi-Fi password stays private.
//  TR: Bu dosyayı aynı klasöre "config.h" adıyla kopyalayıp düzenleyin.
//      config.h depoya girmez; Wi-Fi şifreniz gizli kalır.
// =====================================================================
#pragma once

// Serial monitor language / Seri monitör dili:  LANG_EN  or / veya  LANG_TR
#define LANGUAGE            LANG_EN

// Wi-Fi network (2.4 GHz only) / Wi-Fi ağı (yalnızca 2,4 GHz)
#define WIFI_SSID           "your-wifi-name"
#define WIFI_PASSWORD       "your-wifi-password"

// POSIX time zone / POSIX saat dilimi
//   Türkiye / Turkey : "<+03>-3"
//   UTC              : "UTC0"
//   Central Europe   : "CET-1CEST,M3.5.0,M10.5.0/3"
//   US Eastern       : "EST5EDT,M3.2.0,M11.1.0"
#define TIME_ZONE           "<+03>-3"

// NTP servers / NTP sunucuları
#define NTP_SERVER_1        "pool.ntp.org"
#define NTP_SERVER_2        "time.google.com"

// DS1302 pins as ESP32-S3 GPIO numbers / DS1302 pinleri (ESP32-S3 GPIO numarası)
// Defaults match Deneyap Kart v2 labels D13 / D14 / D15.
// Varsayılanlar Deneyap Kart v2'deki D13 / D14 / D15 pinleridir.
#define DS1302_CLK_PIN      10
#define DS1302_DAT_PIN      9
#define DS1302_RST_PIN      8

// How often the offset is measured (ms) / Farkın ölçülme aralığı (ms)
#define MEASURE_INTERVAL_MS 10000
