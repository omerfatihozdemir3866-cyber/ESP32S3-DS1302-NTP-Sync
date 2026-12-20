// DS1302 NTP Sync - DS1302 driver (3-wire interface)
// Copyright (c) 2026 omerfatihozdemir3866-cyber. MIT License, see LICENSE.
#pragma once

#include <Arduino.h>
#include <time.h>

class Ds1302Rtc {
 public:
  Ds1302Rtc(uint8_t clkPin, uint8_t datPin, uint8_t rstPin);

  // Configures the pins. Call once in setup().
  void begin();

  // Writes test patterns to the chip's RAM, reads them back and restores the
  // original byte. false = wiring problem or no module.
  bool isConnected();

  // Reads 24-hour local time. Rejects halted clocks, invalid register data
  // and dates outside 2024-2099.
  bool read(struct tm &time);

  // Sets the clock right away. For a write aligned to the start of a second,
  // use Ds1302NtpSync::sync(). tm_wday must be filled in (mktime() does it).
  void set(const struct tm &time);

  // The two halves of set(): prepare() halts the clock and writes everything
  // except the seconds; start() writes the seconds, which starts the clock.
  void prepare(const struct tm &time);
  void start(uint8_t seconds);

  // Keeps the trickle charger off. A CR2032 is not rechargeable.
  void disableTrickleCharger();

  // Seconds register as stored in the chip (BCD, bit 7 = halted).
  uint8_t rawSeconds();

 private:
  uint8_t clk_, dat_, rst_;

  void select();
  void deselect();
  void writeByte(uint8_t value);
  uint8_t readByte();
  void writeReg(uint8_t reg, uint8_t value);
  uint8_t readReg(uint8_t reg);
};
