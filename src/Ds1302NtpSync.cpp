// DS1302 NTP Sync - precise setting, offset and drift measurement
// Copyright (c) 2026 omerfatihozdemir3866-cyber. MIT License, see LICENSE.
#include "Ds1302NtpSync.h"

#include <esp_sntp.h>
#include <esp_timer.h>
#include <stdlib.h>
#include <sys/time.h>

namespace {

constexpr time_t OLDEST_VALID_TIME = 1704067200;   // 2024-01-01 UTC
constexpr float MIN_DRIFT_HOURS = 0.25f;

int64_t systemMs() {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

}  // namespace

void Ds1302NtpSync::beginNtp(const char *timeZone, const char *server1, const char *server2) {
  ntpReady_ = false;
  configTzTime(timeZone, server1, server2);
}

bool Ds1302NtpSync::ntpReady() {
  // The status goes back to RESET after it is read once, so remember it.
  if (!ntpReady_ && sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) ntpReady_ = true;
  return ntpReady_;
}

bool Ds1302NtpSync::waitForNtp(uint32_t timeoutMs) {
  const uint32_t t0 = millis();
  while (!ntpReady()) {
    if (millis() - t0 >= timeoutMs) return false;
    delay(50);
  }
  return true;
}

bool Ds1302NtpSync::sync(struct tm *written, long *latencyUs) {
  struct timeval tv;
  gettimeofday(&tv, nullptr);
  if (tv.tv_sec < OLDEST_VALID_TIME) return false;

  // Leave at least 100 ms for prepare()
  const time_t target = tv.tv_sec + (tv.tv_usec > 900000 ? 2 : 1);
  struct tm t;
  if (!localtime_r(&target, &t) || t.tm_year < 124 || t.tm_year > 199) return false;

  rtc_.disableTrickleCharger();
  rtc_.prepare(t);
  const int64_t deadline = esp_timer_get_time() + 1200000;
  do {
    gettimeofday(&tv, nullptr);
    if (tv.tv_sec < target && esp_timer_get_time() >= deadline) {
      // A backwards system clock adjustment must never leave the RTC halted.
      rtc_.start(t.tm_sec);
      hasFirst_ = false;
      return false;
    }
  } while (tv.tv_sec < target);   // wait for the boundary
  rtc_.start(t.tm_sec);

  hasFirst_ = false;
  if (tv.tv_sec != target) return false;
  if (written) *written = t;
  if (latencyUs) *latencyUs = (long)(tv.tv_sec - target) * 1000000L + (long)tv.tv_usec;
  return true;
}

bool Ds1302NtpSync::waitForTick() {
  const uint8_t first = rtc_.rawSeconds();
  const uint32_t t0 = millis();
  while (millis() - t0 < 1500) {
    if (rtc_.rawSeconds() != first) return true;
  }
  return false;
}

bool Ds1302NtpSync::measure(Ds1302Measurement &result) {
  if (!waitForTick()) return false;
  const int64_t realMs = systemMs();
  const int64_t nowUs = esp_timer_get_time();
  if (!rtc_.read(result.rtcTime)) return false;

  struct tm copy = result.rtcTime;
  result.offsetMs = (int64_t)mktime(&copy) * 1000 - realMs;

  if (!hasFirst_) {
    hasFirst_ = true;
    firstOffsetMs_ = result.offsetMs;
    firstAtUs_ = nowUs;
  }
  result.hours = (float)(nowUs - firstAtUs_) / 3.6e9f;
  result.hasDrift = result.hours >= MIN_DRIFT_HOURS;
  result.secondsPerDay = 0;
  result.ppm = 0;
  if (result.hasDrift) {
    const float driftMs = (float)(result.offsetMs - firstOffsetMs_);
    result.secondsPerDay = driftMs / 1000.0f / result.hours * 24.0f;
    result.ppm = driftMs / (result.hours * 3.6e6f) * 1e6f;
  }
  return true;
}

bool Ds1302NtpSync::restoreSystemTime(const char *timeZone) {
  setenv("TZ", timeZone, 1);
  tzset();
  struct tm t;
  if (!waitForTick() || !rtc_.read(t)) return false;
  struct timeval tv = {};
  tv.tv_sec = mktime(&t);
  if (tv.tv_sec == (time_t)-1 || settimeofday(&tv, nullptr) != 0) return false;
  hasFirst_ = false;
  return true;
}
