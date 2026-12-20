<div align="center">

# DS1302 NTP Sync for ESP32-S3

**Set a DS1302 real-time clock from internet time with millisecond precision, then measure how much it drifts.**

[![Build](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/ESP32S3-DS1302-NTP-Sync/actions/workflows/build.yml)
![Board](https://img.shields.io/badge/board-ESP32--S3-E7352C)
![Core](https://img.shields.io/badge/arduino--esp32-3.x-00979D)
![Libraries](https://img.shields.io/badge/libraries-none-brightgreen)
![License](https://img.shields.io/badge/license-all%20rights%20reserved-lightgrey)

**English** · [Türkçe](README.tr.md)

</div>

---

## Why

Most DS1302 examples set the clock to "about now": they write the time whenever the code happens to run, which leaves the module up to a second off before it has even started drifting. This sketch:

1. Gets the exact time over Wi-Fi from NTP servers.
2. Halts the DS1302, pre-writes the date, hours and minutes, then waits for the **start of the next second** and writes the seconds at that instant. Writing the seconds also restarts the clock.
3. Measures the offset between the module and NTP every 10 seconds, in **milliseconds**.
4. After 15 minutes it estimates the module's **daily drift** (seconds/day and ppm), so you know how good your crystal is.

## Features

- **No libraries.** It includes a small 3-wire DS1302 driver.
- **English or Turkish** serial output, chosen in `config.h`.
- **Connection test.** It writes to the chip's RAM and reads it back, so wiring mistakes are caught immediately.
- **Trickle charger disabled.** This keeps a non-rechargeable CR2032 safe.
- **Re-sync any time.** Send `s` in the serial monitor.
- Any POSIX time zone works; the default is Türkiye (UTC+3).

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
> Any free GPIOs can be used; change them in `config.h`.

## Getting started

1. Install the **esp32** board package (3.x) in the Arduino IDE.
2. Open `DS1302_NTP_Sync/DS1302_NTP_Sync.ino`.
3. Copy `config.example.h` to **`config.h`** in the same folder. Enter your Wi-Fi name and password, and pick your time zone and language.
4. Choose your board, for example *ESP32S3 Dev Module* or *Deneyap Kart v2*, then upload.
5. Open the serial monitor at **115200 baud**.

`config.h` is git-ignored, so your Wi-Fi password never ends up in a repository.

## Example output

```text
------------------------------------------------------------
  DS1302 NTP Sync v1.0.0  —  ESP32-S3
------------------------------------------------------------
0) Module connection: OK
   Current module time: 2026-12-13 18:48:02
1) Connecting to Wi-Fi
  Wi-Fi network: home-2g ... connected
2) Getting internet time (NTP)
   Received
3) Setting the module
  Written to module: 2026-12-13 18:49:19 (latency 41 µs)
  Check: offset  -160 ms
------------------------------------------------------------
RTC 2026-12-13 18:49:29 | offset  -161 ms
RTC 2026-12-13 18:49:39 | offset  -160 ms
...
RTC 2026-12-13 19:04:29 | offset   -69 ms | drift +8.7 s/day (+101 ppm, 0.3 h)
```

### Reading the numbers

- **About −160 ms right after setting is normal.** The DS1302's oscillator needs a moment to start again after being halted. This fixed offset does not grow over time.
- **Drift** is what matters: it is the change in offset over time. A typical cheap module drifts a few seconds per day (±20–100 ppm), and warmer or colder rooms change it.
- If the seconds do not advance, check the wiring and the crystal on the module.

## Serial commands

| Key | Action |
|:-:|---|
| `s` | Set the clock again from NTP |
| `h` | Show help |

## Configuration

| Setting | Default | Description |
|---|---|---|
| `LANGUAGE` | `LANG_EN` | `LANG_EN` or `LANG_TR` |
| `WIFI_SSID` / `WIFI_PASSWORD` | — | 2.4 GHz network |
| `TIME_ZONE` | `<+03>-3` | POSIX TZ string |
| `NTP_SERVER_1/2` | `pool.ntp.org`, `time.google.com` | Time servers |
| `DS1302_*_PIN` | 10 / 9 / 8 | GPIO numbers |
| `MEASURE_INTERVAL_MS` | `10000` | Offset measurement interval |

## Troubleshooting

| Message | Cause |
|---|---|
| `Module connection: NOT FOUND` | The wiring or pins are wrong, or VCC/GND is missing. |
| `The module clock is not running` | The crystal is not oscillating, or a bad module. |
| Wi-Fi `failed` | Wrong password, or a 5 GHz-only network. |
| `Could not reach the time server` | The network is blocking NTP (UDP 123). |

## Project

Made by [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber).

## License

Copyright © 2026 [omerfatihozdemir3866-cyber](https://github.com/omerfatihozdemir3866-cyber). **All rights reserved.** See [LICENSE](LICENSE).
