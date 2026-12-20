#define WIFI_SSID      "your-wifi-name"       // 2.4 GHz
#define WIFI_PASSWORD  "your-wifi-password"
#define DS1302_CLK_PIN 10                     // GPIO (Deneyap Kart v2: D13)
#define DS1302_DAT_PIN 9                      // GPIO (Deneyap Kart v2: D14)
#define DS1302_RST_PIN 8                      // GPIO (Deneyap Kart v2: D15)
#define UTC_OFFSET_MINUTES 180                // Display only: Türkiye UTC+3 = 180, UTC = 0

// Sets the DS1302 from internet time once, then prints the module's time.
// DS1302'yi bir kez internet saatiyle ayarlar, sonra modülün saatini yazar.
#include <DS1302_NTP_Sync.h>
#include <WiFi.h>
#include "LocalTime.h"

Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntpSync(rtc);

void setup() {
  Serial.begin(115200);
  rtc.begin();
  if (!rtc.isConnected()) {
    Serial.println("DS1302 not found, check the wiring");
    return;
  }

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  ntpSync.beginNtp("UTC0");   // the module always stores UTC
  if (ntpSync.waitForNtp() && ntpSync.sync()) Serial.println("Clock set");
  else Serial.println("Sync failed. Check network and system time.");
}

void loop() {
  struct tm t;
  if (rtc.read(t)) {
    printLocalAndUtc(utcSeconds(t));
    Serial.println();
  } else Serial.println("Clock not set or halted");
  delay(1000);
}
