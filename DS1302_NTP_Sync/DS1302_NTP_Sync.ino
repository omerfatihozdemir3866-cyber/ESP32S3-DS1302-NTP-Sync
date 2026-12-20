/*
  =====================================================================
   DS1302 NTP Sync for ESP32-S3                                 v1.0.0
  =====================================================================
   EN  Sets a DS1302 real-time clock from internet time (NTP) at the
       exact start of a second, then keeps measuring the module's
       offset in milliseconds and estimates its daily drift.

   TR  DS1302 saat modülünü internet saatiyle (NTP), saniyenin tam
       başladığı anda ayarlar; ardından modülün farkını milisaniye
       olarak ölçer ve günlük kaymasını hesaplar.

   Board / Kart : any ESP32-S3 (tested: Deneyap Kart v2)
   Core         : Arduino-ESP32 3.x
   Libraries    : none / ek kütüphane gerekmez
   Settings     : config.h  (copy of config.example.h)

   Copyright (c) 2026 omerfatihozdemir3866-cyber. All rights reserved. See LICENSE.
  =====================================================================
*/

#define LANG_EN 0
#define LANG_TR 1

#if __has_include("config.h")
  #include "config.h"
#else
  #include "config.example.h"
  #define USING_EXAMPLE_CONFIG 1
#endif

#if LANGUAGE == LANG_TR
  #define TXT(tr, en) tr
#else
  #define TXT(tr, en) en
#endif

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <sys/time.h>
#include <esp_sntp.h>

#if !defined(CONFIG_IDF_TARGET_ESP32S3)
  #warning "Written and tested for ESP32-S3. Other ESP32 chips should work but are untested."
#endif

static const char *VERSION = "1.0.0";

// =====================================================================
//  DS1302 driver (3-wire interface, no library needed)
// =====================================================================
class DS1302 {
 public:
  DS1302(uint8_t clk, uint8_t dat, uint8_t rst) : clk_(clk), dat_(dat), rst_(rst) {}

  void begin() {
    pinMode(rst_, OUTPUT); digitalWrite(rst_, LOW);
    pinMode(clk_, OUTPUT); digitalWrite(clk_, LOW);
    pinMode(dat_, INPUT_PULLDOWN);
  }

  // Writes test patterns to the chip's RAM and reads them back.
  bool probe() {
    writeReg(REG_WRITE_PROTECT, 0x00);
    const uint8_t patterns[] = {0xA5, 0x5A, 0xFF, 0x00};
    for (uint8_t p : patterns) {
      writeReg(REG_RAM0, p);
      if (readReg(REG_RAM0) != p) return false;
    }
    return true;
  }

  // A CR2032 is not rechargeable: keep the trickle charger off.
  void disableTrickleCharger() { writeReg(REG_TRICKLE, 0x00); }

  // Reads the clock with one burst read. Returns false if the clock is
  // halted, in 12-hour mode or holds an invalid date.
  bool readTime(struct tm &t) {
    uint8_t r[7];
    select();
    writeByte(CMD_CLOCK_BURST_READ);
    for (int i = 0; i < 7; i++) r[i] = readByte();
    deselect();
    if ((r[0] & 0x80) || (r[2] & 0x80)) return false;
    memset(&t, 0, sizeof(t));
    t.tm_sec  = fromBcd(r[0] & 0x7F);
    t.tm_min  = fromBcd(r[1] & 0x7F);
    t.tm_hour = fromBcd(r[2] & 0x3F);
    t.tm_mday = fromBcd(r[3] & 0x3F);
    t.tm_mon  = fromBcd(r[4] & 0x1F) - 1;
    t.tm_year = 100 + fromBcd(r[6]);
    t.tm_isdst = -1;
    return t.tm_year >= 124 && t.tm_mon >= 0 && t.tm_mon < 12 &&
           t.tm_mday >= 1 && t.tm_mday <= 31 && t.tm_hour < 24 &&
           t.tm_min < 60 && t.tm_sec < 60;
  }

  // Step 1: halt the clock and write everything except the seconds.
  void prepare(const struct tm &t) {
    writeReg(REG_WRITE_PROTECT, 0x00);
    writeReg(REG_SECONDS, 0x80);                       // CH = 1: halt
    writeReg(REG_YEAR,    toBcd(t.tm_year - 100));
    writeReg(REG_MONTH,   toBcd(t.tm_mon + 1));
    writeReg(REG_DATE,    toBcd(t.tm_mday));
    writeReg(REG_DAY,     t.tm_wday == 0 ? 7 : t.tm_wday); // 1 = Monday
    writeReg(REG_HOURS,   toBcd(t.tm_hour));            // 24-hour mode
    writeReg(REG_MINUTES, toBcd(t.tm_min));
  }

  // Step 2: write the seconds; clearing CH starts the clock immediately.
  void start(uint8_t seconds) { writeReg(REG_SECONDS, toBcd(seconds)); }

  uint8_t rawSeconds() { return readReg(REG_SECONDS); }

 private:
  static constexpr uint8_t REG_SECONDS = 0x80, REG_MINUTES = 0x82, REG_HOURS = 0x84,
                           REG_DATE = 0x86, REG_MONTH = 0x88, REG_DAY = 0x8A,
                           REG_YEAR = 0x8C, REG_WRITE_PROTECT = 0x8E,
                           REG_TRICKLE = 0x90, CMD_CLOCK_BURST_READ = 0xBF,
                           REG_RAM0 = 0xC0;

  uint8_t clk_, dat_, rst_;

  static uint8_t toBcd(uint8_t v)   { return ((v / 10) << 4) | (v % 10); }
  static uint8_t fromBcd(uint8_t b) { return (b >> 4) * 10 + (b & 0x0F); }

  void select()   { digitalWrite(clk_, LOW); digitalWrite(rst_, HIGH); delayMicroseconds(4); }
  void deselect() { digitalWrite(rst_, LOW); delayMicroseconds(4); }

  void writeByte(uint8_t b) {                          // LSB first, sampled on rising edge
    pinMode(dat_, OUTPUT);
    for (int i = 0; i < 8; i++) {
      digitalWrite(dat_, b & 1);
      b >>= 1;
      delayMicroseconds(2);
      digitalWrite(clk_, HIGH); delayMicroseconds(2);
      digitalWrite(clk_, LOW);  delayMicroseconds(2);
    }
  }

  uint8_t readByte() {                                 // data valid after falling edge
    pinMode(dat_, INPUT_PULLDOWN);
    uint8_t b = 0;
    for (int i = 0; i < 8; i++) {
      if (digitalRead(dat_)) b |= (1 << i);
      digitalWrite(clk_, HIGH); delayMicroseconds(2);
      digitalWrite(clk_, LOW);  delayMicroseconds(2);
    }
    return b;
  }

  void writeReg(uint8_t reg, uint8_t value) { select(); writeByte(reg); writeByte(value); deselect(); }
  uint8_t readReg(uint8_t reg) { select(); writeByte(reg | 1); uint8_t v = readByte(); deselect(); return v; }
};

DS1302 rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);

// =====================================================================
//  Helpers
// =====================================================================
static int64_t nowMs() {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

static void printTime(const struct tm &t) {
  Serial.printf("%04d-%02d-%02d %02d:%02d:%02d",
                t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec);
}

static void line() { Serial.println(F("------------------------------------------------------------")); }

// =====================================================================
//  Wi-Fi and NTP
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

static bool waitForNtp() {
  configTzTime(TIME_ZONE, NTP_SERVER_1, NTP_SERVER_2);
  uint32_t t0 = millis();
  while (millis() - t0 < 30000) {
    if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) return true;
    delay(50);
  }
  return false;
}

// =====================================================================
//  Precise setting and measurement
// =====================================================================

// Writes NTP time to the module exactly when the next second begins.
static void syncRtc() {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  time_t target = tv.tv_sec + (tv.tv_usec > 900000 ? 2 : 1);
  struct tm t;
  localtime_r(&target, &t);

  rtc.disableTrickleCharger();
  rtc.prepare(t);
  do { gettimeofday(&tv, nullptr); } while (tv.tv_sec < target);   // wait for the boundary
  rtc.start(t.tm_sec);

  Serial.print(TXT("  Modüle yazıldı: ", "  Written to module: "));
  printTime(t);
  Serial.printf(TXT(" (gecikme %ld µs)\n", " (latency %ld µs)\n"), (long)tv.tv_usec);
}

// Waits for the module's seconds to tick, then compares that instant with
// system (NTP) time. offsetMs > 0: module is ahead, < 0: module is behind.
static bool measureOffset(int64_t &offsetMs, struct tm &rtcTime) {
  uint8_t first = rtc.rawSeconds();
  uint32_t t0 = millis();
  while (millis() - t0 < 1500) {
    if (rtc.rawSeconds() != first) {
      int64_t real = nowMs();
      if (!rtc.readTime(rtcTime)) return false;
      struct tm copy = rtcTime;
      offsetMs = (int64_t)mktime(&copy) * 1000 - real;
      return true;
    }
  }
  return false;   // no tick within 1.5 s: clock halted
}

// =====================================================================
//  Main program
// =====================================================================
static bool ready = false;
static int64_t firstOffset = 0;
static uint32_t firstMeasureAt = 0, lastMeasureAt = 0;

static void printHelp() {
  Serial.println(TXT("  Komutlar:  s = yeniden ayarla   h = yardım",
                     "  Commands:  s = sync again   h = help"));
}

static void syncAndReport() {
  Serial.println(TXT("3) Saat modüle yazılıyor", "3) Setting the module"));
  syncRtc();
  delay(200);
  int64_t off; struct tm rt;
  if (measureOffset(off, rt)) {
    Serial.printf(TXT("  Kontrol: fark %+lld ms\n", "  Check: offset %+lld ms\n"), (long long)off);
    firstOffset = off;
    firstMeasureAt = millis();
  } else {
    Serial.println(TXT("  !! Modül saati ilerlemiyor. Kabloları kontrol edin.",
                       "  !! The module clock is not running. Check the wiring."));
  }
  line();
  Serial.printf(TXT("Fark her %d sn ölçülür. 15 dk sonra günlük kayma da gösterilir.\n",
                    "Offset is measured every %d s. Daily drift appears after 15 min.\n"),
                MEASURE_INTERVAL_MS / 1000);
  printHelp();
  line();
  lastMeasureAt = millis();
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  rtc.begin();

  Serial.println();
  line();
  Serial.printf("  DS1302 NTP Sync v%s  —  ESP32-S3\n", VERSION);
  line();

#ifdef USING_EXAMPLE_CONFIG
  Serial.println(TXT("!! config.h bulunamadı; örnek ayarlar kullanılıyor.\n"
                     "   config.example.h dosyasını config.h olarak kopyalayıp düzenleyin.",
                     "!! config.h not found; using example settings.\n"
                     "   Copy config.example.h to config.h and edit it."));
#endif

  Serial.print(TXT("0) Modül bağlantısı: ", "0) Module connection: "));
  if (!rtc.probe()) {
    Serial.println(TXT("YOK", "NOT FOUND"));
    Serial.printf(TXT("   Kontrol edin: CLK->GPIO%d  DAT->GPIO%d  RST->GPIO%d  VCC->3.3V  GND->GND\n",
                      "   Check: CLK->GPIO%d  DAT->GPIO%d  RST->GPIO%d  VCC->3.3V  GND->GND\n"),
                  DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
    return;
  }
  Serial.println(TXT("TAMAM", "OK"));
  rtc.disableTrickleCharger();

  struct tm before;
  Serial.print(TXT("   Modülün şimdiki saati: ", "   Current module time: "));
  if (rtc.readTime(before)) { printTime(before); Serial.println(); }
  else Serial.println(TXT("ayarlı değil / durmuş", "not set / halted"));

  Serial.println(TXT("1) Wi-Fi'ye bağlanılıyor", "1) Connecting to Wi-Fi"));
  if (!connectWiFi()) {
    Serial.println(TXT("   Ağ adını ve şifreyi config.h'de kontrol edin (yalnızca 2,4 GHz).",
                       "   Check the network name and password in config.h (2.4 GHz only)."));
    return;
  }

  Serial.println(TXT("2) İnternet saati alınıyor (NTP)", "2) Getting internet time (NTP)"));
  if (!waitForNtp()) {
    Serial.println(TXT("   Saat sunucusuna ulaşılamadı.", "   Could not reach the time server."));
    return;
  }
  Serial.println(TXT("   Alındı", "   Received"));

  syncAndReport();
  ready = true;
}

void loop() {
  if (!ready) { delay(1000); return; }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's' || c == 'S') syncAndReport();
    else if (c == 'h' || c == 'H' || c == '?') printHelp();
  }

  if (millis() - lastMeasureAt < MEASURE_INTERVAL_MS) return;
  lastMeasureAt = millis();

  int64_t off; struct tm rt;
  if (!measureOffset(off, rt)) {
    Serial.println(TXT("!! Modül saati ilerlemiyor.", "!! The module clock is not running."));
    return;
  }
  Serial.print(TXT("Modül ", "RTC "));
  printTime(rt);
  Serial.printf(TXT(" | fark %+5lld ms", " | offset %+5lld ms"), (long long)off);

  float hours = (millis() - firstMeasureAt) / 3600000.0f;
  if (hours >= 0.25f) {
    float driftMs = (float)(off - firstOffset);
    float perDay  = driftMs / 1000.0f / hours * 24.0f;
    float ppm     = driftMs / (hours * 3600000.0f) * 1e6f;
    Serial.printf(TXT(" | kayma günde %+.1f sn (%+.0f ppm, %.1f sa)",
                      " | drift %+.1f s/day (%+.0f ppm, %.1f h)"),
                  perDay, ppm, hours);
  }
  Serial.println();
}
