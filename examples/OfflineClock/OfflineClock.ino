#define DS1302_CLK_PIN 10                     // GPIO (Deneyap Kart v2: D13)
#define DS1302_DAT_PIN 9                      // GPIO (Deneyap Kart v2: D14)
#define DS1302_RST_PIN 8                      // GPIO (Deneyap Kart v2: D15)

// Starts the ESP32's own clock from the DS1302, without Wi-Fi.
// ESP32'nin saatini Wi-Fi olmadan DS1302'den başlatır.
// Set the module first with the BasicSync example.
#include <DS1302_NTP_Sync.h>

Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntpSync(rtc);

void setup() {
  Serial.begin(115200);
  rtc.begin();
  // Use the same time zone the module was set with
  if (!ntpSync.restoreSystemTime("UTC0")) Serial.println("The module is not set or not running");
}

void loop() {
  struct tm t;
  if (getLocalTime(&t, 0)) Serial.println(&t, "%A %Y-%m-%d %H:%M:%S");
  delay(1000);
}
