// Starts the ESP32's own clock from the DS1302, without Wi-Fi.
// ESP32'nin saatini Wi-Fi olmadan DS1302'den başlatır.
// Set the module first with the BasicSync example.
#include <DS1302_NTP_Sync.h>

Ds1302Rtc rtc(10, 9, 8);   // CLK, DAT, RST (GPIO numbers)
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
