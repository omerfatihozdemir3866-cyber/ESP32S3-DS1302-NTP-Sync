#define WIFI_SSID      "your-wifi-name"       // 2.4 GHz
#define WIFI_PASSWORD  "your-wifi-password"
#define DS1302_CLK_PIN 10                     // GPIO (Deneyap Kart v2: D13)
#define DS1302_DAT_PIN 9                      // GPIO (Deneyap Kart v2: D14)
#define DS1302_RST_PIN 8                      // GPIO (Deneyap Kart v2: D15)

/*
  =====================================================================
   DS1302 NTP Sync - SyncAndMeasure example
  =====================================================================
   EN  Sets a DS1302 real-time clock from internet time (NTP) at the
       exact start of a second, then keeps measuring the module's
       offset in milliseconds and estimates its daily drift.

   TR  DS1302 saat modülünü internet saatiyle (NTP), saniyenin tam
       başladığı anda ayarlar; ardından modülün farkını milisaniye
       olarak ölçer ve günlük kaymasını hesaplar.

   Board / Kart : any ESP32-S3 (tested: Deneyap Kart v2)
   Core         : Arduino-ESP32 3.x
   Libraries    : DS1302_NTP_Sync
   Settings     : Wi-Fi and pins at the top of this file, the rest below

   Copyright (c) 2026 omerfatihozdemir3866-cyber. MIT License, see LICENSE.
  =====================================================================
*/

#define LANG_EN 0
#define LANG_TR 1

// ---------------------------------------------------------------------
//  Settings / Ayarlar  (Wi-Fi, pins: top of the file / Wi-Fi ve pinler: dosyanın başında)
// ---------------------------------------------------------------------
// Serial monitor language / Seri monitör dili:  LANG_EN  or / veya  LANG_TR
#define LANGUAGE            LANG_EN

// POSIX time zone / POSIX saat dilimi
//   Türkiye / Turkey : "<+03>-3"
//   UTC              : "UTC0"
//   Central Europe   : "CET-1CEST,M3.5.0,M10.5.0/3"
//   US Eastern       : "EST5EDT,M3.2.0,M11.1.0"
// All examples store UTC. Re-sync online once after switching from local time.
#define TIME_ZONE           "UTC0"

// NTP servers / NTP sunucuları
#define NTP_SERVER_1        "pool.ntp.org"
#define NTP_SERVER_2        "time.google.com"

// How often the offset is measured (ms) / Farkın ölçülme aralığı (ms)
#define MEASURE_INTERVAL_MS 10000

#if LANGUAGE == LANG_TR
  #define TXT(tr, en) tr
#else
  #define TXT(tr, en) en
#endif

#include <DS1302_NTP_Sync.h>
#include <WiFi.h>

Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntpSync(rtc);

// =====================================================================
//  Helpers
// =====================================================================
static void printTime(const struct tm &t) {
  Serial.printf("%04d-%02d-%02d %02d:%02d:%02d",
                t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
}

static void line() { Serial.println(F("------------------------------------------------------------")); }

// =====================================================================
//  Wi-Fi
// =====================================================================
static bool connectWiFi() {
  Serial.printf(TXT("  Wi-Fi ağı: %s ", "  Wi-Fi network: %s "), WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000) {
    delay(500);
    Serial.print('.');
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(TXT(" bağlandı", " connected"));
    return true;
  }
  Serial.println(TXT(" bağlanamadı", " failed"));
  return false;
}

// =====================================================================
//  Main program
// =====================================================================
static bool ready = false;
static uint32_t lastMeasureAt = 0;

static void printHelp() {
  Serial.println(TXT("  Komutlar:  s = yeniden ayarla   h = yardım",
                     "  Commands:  s = sync again   h = help"));
}

static bool syncAndReport() {
  Serial.println(TXT("3) Saat modüle yazılıyor", "3) Setting the module"));
  struct tm written;
  long latencyUs = 0;
  if (!ntpSync.sync(&written, &latencyUs)) {
    Serial.println(TXT("  !! Saat eşitlenemedi. Sistem saatini kontrol edin.",
                       "  !! Sync failed. Check system time."));
    return false;
  }
  Serial.print(TXT("  Modüle yazıldı: ", "  Written to module: "));
  printTime(written);
  Serial.printf(TXT(" (gecikme %ld µs)\n", " (latency %ld µs)\n"), latencyUs);
  delay(200);

  Ds1302Measurement m;
  if (ntpSync.measure(m)) {
    Serial.printf(TXT("  Kontrol: fark %+lld ms\n", "  Check: offset %+lld ms\n"), (long long)m.offsetMs);
  } else {
    Serial.println(TXT("  !! Modül saati ilerlemiyor. Kabloları kontrol edin.",
                       "  !! The module clock is not running. Check the wiring."));
    return false;
  }
  line();
  Serial.printf(TXT("Fark her %d sn ölçülür. 15 dk sonra günlük kayma da gösterilir.\n",
                    "Offset is measured every %d s. Daily drift appears after 15 min.\n"),
                MEASURE_INTERVAL_MS / 1000);
  printHelp();
  line();
  lastMeasureAt = millis();
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  rtc.begin();

  Serial.println();
  line();
  Serial.printf("  DS1302 NTP Sync v%s  —  ESP32\n", DS1302_NTP_SYNC_VERSION);
  line();

}

static bool initializeClock() {
  Serial.print(TXT("0) Modül bağlantısı: ", "0) Module connection: "));
  if (!rtc.isConnected()) {
    Serial.println(TXT("YOK", "NOT FOUND"));
    Serial.printf(TXT("   Kontrol edin: CLK->GPIO%d  DAT->GPIO%d  RST->GPIO%d  VCC->3.3V  GND->GND\n",
                      "   Check: CLK->GPIO%d  DAT->GPIO%d  RST->GPIO%d  VCC->3.3V  GND->GND\n"),
                  DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
    return false;
  }
  Serial.println(TXT("TAMAM", "OK"));
  rtc.disableTrickleCharger();

  struct tm before;
  Serial.print(TXT("   Modülün şimdiki saati: ", "   Current module time: "));
  if (rtc.read(before)) { printTime(before); Serial.println(); }
  else Serial.println(TXT("ayarlı değil / durmuş", "not set / halted"));

  Serial.println(TXT("1) Wi-Fi'ye bağlanılıyor", "1) Connecting to Wi-Fi"));
  if (WiFi.status() != WL_CONNECTED && !connectWiFi()) {
    Serial.println(TXT("   Ağ adını ve şifreyi dosyanın başında kontrol edin (yalnızca 2,4 GHz).",
                       "   Check the network name and password at the top of the file (2.4 GHz only)."));
    return false;
  }

  Serial.println(TXT("2) İnternet saati alınıyor (NTP)", "2) Getting internet time (NTP)"));
  ntpSync.beginNtp(TIME_ZONE, NTP_SERVER_1, NTP_SERVER_2);
  if (!ntpSync.waitForNtp()) {
    Serial.println(TXT("   Saat sunucusuna ulaşılamadı.", "   Could not reach the time server."));
    return false;
  }
  Serial.println(TXT("   Alındı", "   Received"));

  return syncAndReport();
}

void loop() {
  if (!ready) {
    ready = initializeClock();
    if (!ready) {
      Serial.println(TXT("30 saniye sonra yeniden denenecek.", "Retrying in 30 seconds."));
      delay(30000);
    }
    return;
  }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's' || c == 'S') ready = syncAndReport();
    else if (c == 'h' || c == 'H' || c == '?') printHelp();
  }

  if (millis() - lastMeasureAt < MEASURE_INTERVAL_MS) return;
  lastMeasureAt = millis();

  Ds1302Measurement m;
  if (!ntpSync.measure(m)) {
    Serial.println(TXT("!! Modül saati ilerlemiyor.", "!! The module clock is not running."));
    return;
  }
  Serial.print(TXT("Modül ", "RTC "));
  printTime(m.rtcTime);
  Serial.printf(TXT(" | fark %+5lld ms", " | offset %+5lld ms"), (long long)m.offsetMs);
  if (m.hasDrift) {
    Serial.printf(TXT(" | kayma günde %+.1f sn (%+.0f ppm, %.1f sa)",
                      " | drift %+.1f s/day (%+.0f ppm, %.1f h)"),
                  m.secondsPerDay, m.ppm, m.hours);
  }
  Serial.println();
}
