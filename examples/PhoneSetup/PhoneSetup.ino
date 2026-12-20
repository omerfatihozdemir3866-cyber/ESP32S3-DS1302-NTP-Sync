#define DS1302_CLK_PIN 10
#define DS1302_DAT_PIN 9
#define DS1302_RST_PIN 8
#define UTC_OFFSET_MINUTES 180                // Display only: Türkiye UTC+3 = 180, UTC = 0

// Optional example. Install WiFiManager by tzapu (2.0.17).
// Use a trusted serial console at 115200 to see the temporary setup key.
#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_system.h>
#include "ClockPortal.h"
#include "Retry.h"
#include "LocalTime.h"

#include <DS1302_NTP_Sync.h>
#include <esp_sntp.h>
// CLK, DAT, RST. Change these GPIOs to match your wiring.
Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntp(rtc);

void startClock() {
  rtc.begin();
  if (ntp.restoreSystemTime("UTC0")) Serial.println("Restored UTC from RTC");
}

bool updateClock() {
  sntp_get_sync_status();  // discard any previous completion
  ntp.beginNtp("UTC0");
  return ntp.waitForNtp(8000) && ntp.sync();
}

void printClock() {
  struct tm t = {};
  if (rtc.read(t)) {
    printLocalAndUtc(utcSeconds(t));
    Serial.println();
  } else Serial.println("RTC unavailable");
}

void handleTime(bool online) {
  static uint32_t last = 0, interval = 0;
  if (!online || millis() - last < interval) return;
  const bool ok = updateClock();
  Serial.println(ok ? "NTP synchronized" : "Check NTP and RTC");
  last = millis();
  interval = ok ? 21600000UL : 300000UL;
}

WiFiManager manager;
char setupName[24];
char setupKey[17];

void announcePortal() {
  Serial.printf("Setup Wi-Fi: %s  Temporary key: %s\n", setupName, setupKey);
  Serial.println("Open http://192.168.4.1/ if the setup page does not appear.");
}

void setup() {
  Serial.begin(115200);
  startClock();
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  snprintf(setupName, sizeof setupName, "RTC-Clock-Setup-%06X",
           unsigned(ESP.getEfuseMac() & 0xffffffULL));
  snprintf(setupKey, sizeof setupKey, "%08X%08X",
           unsigned(esp_random()), unsigned(esp_random()));
  manager.setDebugOutput(false);
  manager.setConnectTimeout(12);
  manager.setConfigPortalBlocking(false);
  manager.setConfigPortalTimeout(180);
  installClockPortal(manager, setupName);
  manager.autoConnect(setupName, setupKey);
  if (manager.getConfigPortalActive()) announcePortal();
}

void loop() {
  manager.process();
  static uint32_t report = 0;
  if (millis() - report >= 1000UL) {
    report = millis();
    static SavedNetworkRetry retry;
    const bool portal = manager.getConfigPortalActive();
    const bool online = WiFi.status() == WL_CONNECTED;
    if (retry.due(report, portal, online) && manager.getWiFiIsSaved()) {
      WiFi.begin();  // saved station credentials, no new portal or blocking wait
    }
    if (portal) {
      static uint32_t reminder = 0;
      if (millis() - reminder >= 15000UL) {
        reminder = millis();
        announcePortal();
      }
    } else {
      handleTime(online);
    }
    printClock();
  }
  delay(5);
}
