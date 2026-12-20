// DS1302 NTP Sync - precise setting, offset and drift measurement
// Copyright (c) 2026 omerfatihozdemir3866-cyber. MIT License, see LICENSE.
#pragma once

#include "Ds1302Rtc.h"

struct Ds1302Measurement {
  struct tm rtcTime;      // what the module shows
  int64_t offsetMs;       // > 0: module is ahead of system time, < 0: behind
  bool hasDrift;          // false until 15 minutes after the first measurement
  float hours;            // time since the first measurement
  float secondsPerDay;    // drift, valid if hasDrift
  float ppm;              // drift, valid if hasDrift
};

class Ds1302NtpSync {
 public:
  explicit Ds1302NtpSync(Ds1302Rtc &rtc) : rtc_(rtc) {}

  // Starts NTP in the background. Wi-Fi must be started by the sketch.
  // timeZone is a POSIX string, for example "UTC0" or "<+03>-3".
  // The strings must stay valid (string literals are fine).
  void beginNtp(const char *timeZone, const char *server1 = "pool.ntp.org",
                const char *server2 = "time.google.com");

  // True once NTP time has arrived.
  bool ntpReady();
  bool waitForNtp(uint32_t timeoutMs = 30000);

  // Writes system time to the module exactly when the next second begins and
  // turns the trickle charger off. Blocks for up to 1.2 s. Returns false if
  // the time is unsupported or a clock jump prevents alignment. On a jump
  // the RTC is restarted and should be synced again. Outputs give the written time
  // and how late after the second boundary the write began.
  bool sync(struct tm *written = nullptr, long *latencyUs = nullptr);

  // Waits for the module's seconds to tick (up to 1.5 s) and compares that
  // instant with system time. Returns false if the clock is not running.
  // Drift is relative to the first measurement after sync().
  bool measure(Ds1302Measurement &result);

  // Sets the ESP32's system time from the module, for use without internet.
  // Waits for a tick, so the error is about the module's own offset.
  bool restoreSystemTime(const char *timeZone);

 private:
  Ds1302Rtc &rtc_;
  bool ntpReady_ = false;
  bool hasFirst_ = false;
  int64_t firstOffsetMs_ = 0;
  int64_t firstAtUs_ = 0;

  bool waitForTick();
};
