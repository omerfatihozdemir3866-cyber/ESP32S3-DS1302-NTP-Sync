#pragma once
#include <stddef.h>
#include <stdint.h>
#include <time.h>

// Display only. The RTC and the ESP32 system clock stay in UTC.
// A fixed offset leaves the global TZ setting alone.

// Seconds since 1970 for a UTC calendar time (2000-2099).
inline int64_t utcSeconds(const struct tm &t) {
  static const int beforeMonth[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  const int years = t.tm_year - 100;  // since 2000
  int days = years * 365 + (years + 3) / 4 + beforeMonth[t.tm_mon] + t.tm_mday - 1;
  if (years % 4 == 0 && t.tm_mon > 1) ++days;
  return 946684800LL + days * 86400LL + t.tm_hour * 3600L + t.tm_min * 60 + t.tm_sec;
}

// "2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)"
inline void formatLocalAndUtc(char *out, size_t size, int64_t utc, int offsetMinutes) {
  const time_t utcTime = time_t(utc);
  const time_t localTime = time_t(utc + offsetMinutes * 60L);
  struct tm u, l;
  gmtime_r(&utcTime, &u);
  gmtime_r(&localTime, &l);
  const size_t n = strftime(out, size, "%Y-%m-%d %H:%M:%S", &l);
  strftime(out + n, size - n, " (UTC %Y-%m-%d %H:%M:%S)", &u);
}

#ifdef ARDUINO
inline void printLocalAndUtc(int64_t utc) {
  char text[64];
  formatLocalAndUtc(text, sizeof text, utc, UTC_OFFSET_MINUTES);
  Serial.print(text);
}
#endif
