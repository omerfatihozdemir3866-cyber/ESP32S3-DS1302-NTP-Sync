<div align="center">

# DS1302 NTP Sync

**Arduino library for ESP32: sets a DS1302 real-time clock from internet time with millisecond precision, then measures how much it drifts.**

[![Build](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml)
![Board](https://img.shields.io/badge/board-ESP32--S3-E7352C)
![Core](https://img.shields.io/badge/arduino--esp32-3.x-00979D)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)
![License](https://img.shields.io/badge/license-MIT-blue)

**English** · [Türkçe](README.tr.md)

</div>

---

**Migration.** The DS1302 stores no zone identifier. If an earlier SyncAndMeasure wrote Türkiye time (UTC+3), run BasicSync online once to set UTC before offline use. Otherwise the restored clock can be three hours fast. Convert to local time for display only.

**Local time.** The RTC stores UTC. Examples that print the time show local time with UTC beside it: `2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)`. Set `UTC_OFFSET_MINUTES` at the top of the sketch. The default is 180 (Türkiye, UTC+3). Use 0 for UTC. Daylight saving changes are not automatic.

## Set up Wi-Fi from a phone

1. Only [PhoneSetup](examples/PhoneSetup/PhoneSetup.ino) requires **WiFiManager** by tzapu (2.0.17). Install it through Arduino Library Manager. Check the chip and pins before uploading. A successful network sync writes UTC to the RTC.
2. Open a trusted serial monitor at 115200 baud and restart. If saved Wi-Fi fails, join the printed `RTC-Clock-Setup-…` network using its temporary key. Stay connected even if your phone reports no internet.
3. Open [192.168.4.1](http://192.168.4.1/) if the portal does not appear. Choose EN or TR, select your 2.4 GHz network, enter its password and tap **Connect**. Credentials are stored on the ESP32. No home Wi-Fi password goes into the sketch.
4. The setup window lasts 180 seconds. Restart to retry. A valid RTC remains readable during setup and offline. Keep serial logs private. Phone setup still needs a physical hardware test.
5. After the portal closes or Wi-Fi drops, PhoneSetup retries a saved network immediately and every 30 seconds while offline. No extra attempts run during setup. Restart to provision if no network is saved.

## Why

Most DS1302 examples set the clock to "about now": they write the time whenever the code happens to run, which leaves the module up to a second off before it has even started drifting. This library:

1. Gets the exact time from NTP servers.
2. Halts the DS1302, pre-writes the date, hours and minutes, then waits for the **start of the next second** and writes the seconds at that instant. Writing the seconds also restarts the clock.
3. Measures the offset between the module and NTP in **milliseconds**.
4. After 15 minutes it estimates the module's **daily drift** (seconds/day and ppm), so you know how good your crystal is.

## Features

- **No dependencies.** It includes a small 3-wire DS1302 driver.
- **Works offline.** The ESP32's clock can be started from the module when there is no internet.
- **Connection test.** It writes to the chip's RAM and reads it back, so wiring mistakes are caught immediately.
- **Trickle charger disabled.** This keeps a non-rechargeable CR2032 safe.
- All examples default to UTC.

## Hardware

| DS1302 module | ESP32-S3 (GPIO) | Deneyap Kart v2 label |
|:-:|:-:|:-:|
| VCC | 3V3 | 3V3 |
| GND | GND | GND |
| CLK | GPIO 10 | D13 |
| DAT | GPIO 9 | D14 |
| RST | GPIO 8 | D15 |

![Wiring diagram](docs/wiring.svg)

> [!IMPORTANT]
> Power the module from **3.3 V**, not 5 V. The ESP32-S3 pins are not 5 V tolerant.
> Any free GPIOs can be used. The library was tested on an ESP32-S3; other ESP32 chips should work but are untested.

## Installation

**Arduino IDE:** download this repository with *Code → Download ZIP*, then choose *Sketch → Include Library → Add .ZIP Library*. You also need the **esp32** board package (3.x).

**PlatformIO:** add `https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync.git` to `lib_deps`. This has not been tested; it needs a platform with arduino-esp32 3.x.

## Upgrading from 1.x

Open **File → Examples → DS1302_NTP_Sync → SyncAndMeasure** and save a personal copy. Move your settings from the old config.h into the constants at the top of that copy. Keep credentials out of your commits.

SyncAndMeasure retries startup failures after 30 seconds. If system time jumps during a write, sync() may return false after restarting the module. Retry once system time is stable. The driver accepts valid 24-hour dates in 2024–2099. Use the same time zone for writing and offline recovery.

## Quick start

```cpp
#define WIFI_SSID      "your-wifi-name"
#define WIFI_PASSWORD  "your-wifi-password"
#define DS1302_CLK_PIN 10
#define DS1302_DAT_PIN 9
#define DS1302_RST_PIN 8

#include <DS1302_NTP_Sync.h>
#include <WiFi.h>

Ds1302Rtc rtc(DS1302_CLK_PIN, DS1302_DAT_PIN, DS1302_RST_PIN);
Ds1302NtpSync ntpSync(rtc);

void setup() {
  rtc.begin();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  ntpSync.beginNtp("UTC0");      // POSIX time zone
  if (ntpSync.waitForNtp()) ntpSync.sync();
}
```

| Example | What it does |
|---|---|
| [BasicSync](examples/BasicSync/BasicSync.ino) | Sets the module once and prints its time |
| [OfflineClock](examples/OfflineClock/OfflineClock.ino) | Starts the ESP32's clock from the module, without Wi-Fi |
| [SyncAndMeasure](examples/SyncAndMeasure/SyncAndMeasure.ino) | Interactive tool that measures offset and drift (the v1 sketch) |

## API

**`Ds1302Rtc(clk, dat, rst)`** is the driver.

| Function | Description |
|---|---|
| `begin()` | Configures the pins |
| `isConnected()` | Tests the wiring through the chip's RAM |
| `read(tm)` | Reads local time; `false` if the clock is halted or was never set |
| `set(tm)` | Sets the clock right away |
| `disableTrickleCharger()` | Protects a non-rechargeable CR2032 |

**`Ds1302NtpSync(rtc)`** sets and measures the clock.

| Function | Description |
|---|---|
| `beginNtp(tz, server1, server2)` | Starts NTP; the servers are optional |
| `ntpReady()` / `waitForNtp(ms)` | Checks or waits for NTP time |
| `sync(&written, &latencyUs)` | Writes the time on the next second boundary; both outputs are optional |
| `measure(result)` | Offset in ms, and drift after 15 minutes |
| `restoreSystemTime(tz)` | Sets the ESP32's clock from the module |

`sync()`, `measure()` and `restoreSystemTime()` wait for a second to begin, so each can block for up to about 1.5 s.

## The SyncAndMeasure example

1. Open *File → Examples → DS1302_NTP_Sync → SyncAndMeasure* and save it to your sketchbook.
2. Enter your Wi-Fi name and password, the pins and the UTC offset in the first six lines. Language is a little further down.
3. Choose your board, for example *ESP32S3 Dev Module* or *Deneyap Kart v2*, then upload.
4. Open the serial monitor at **115200 baud**.

Your password is inside the sketch: remove it before you share the file or push it to GitHub.

### Example output

```text
------------------------------------------------------------
  DS1302 NTP Sync v2.0.0  —  ESP32
------------------------------------------------------------
0) Module connection: OK
   Current module time: 2026-12-13 18:48:02 (UTC 2026-12-13 15:48:02)
1) Connecting to Wi-Fi
  Wi-Fi network: home-2g ... connected
2) Getting internet time (NTP)
   Received
3) Setting the module
  Written to module: 2026-12-13 18:49:19 (UTC 2026-12-13 15:49:19) (latency 41 µs)
  Check: offset  -160 ms
------------------------------------------------------------
RTC 2026-12-13 18:49:29 (UTC 2026-12-13 15:49:29) | offset  -161 ms
RTC 2026-12-13 18:49:39 (UTC 2026-12-13 15:49:39) | offset  -160 ms
...
RTC 2026-12-13 19:04:29 (UTC 2026-12-13 16:04:29) | offset   -69 ms | drift +8.7 s/day (+101 ppm, 0.3 h)
```

### Reading the numbers

- **About −160 ms right after setting is normal.** The DS1302's oscillator needs a moment to start again after being halted. This fixed offset does not grow over time.
- **Drift** is what matters: it is the change in offset over time. A typical cheap module drifts a few seconds per day (±20–100 ppm), and warmer or colder rooms change it.
- If the seconds do not advance, check the wiring and the crystal on the module.

### Serial commands

| Key | Action |
|:-:|---|
| `s` | Set the clock again from NTP |
| `h` | Show help |

### Configuration

| Setting | Default | Description |
|---|---|---|
| `LANGUAGE` | `LANG_EN` | `LANG_EN` or `LANG_TR` |
| `WIFI_SSID` / `WIFI_PASSWORD` | — | 2.4 GHz network |
| `UTC_OFFSET_MINUTES` | `180` | Displayed local time, minutes from UTC |
| `NTP_SERVER_1/2` | `pool.ntp.org`, `time.google.com` | Time servers |
| `DS1302_*_PIN` | 10 / 9 / 8 | GPIO numbers |
| `MEASURE_INTERVAL_MS` | `10000` | Offset measurement interval |

### Troubleshooting

| Message | Cause |
|---|---|
| `Module connection: NOT FOUND` | The wiring or pins are wrong, or VCC/GND is missing. |
| `The module clock is not running` | The crystal is not oscillating, or a bad module. |
| Wi-Fi `failed` | Wrong password, or a 5 GHz-only network. |
| `Could not reach the time server` | The network is blocking NTP (UDP 123). |

## Project

Made by [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber).

## License

Copyright © 2026 [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber). Released under the [MIT License](LICENSE).
