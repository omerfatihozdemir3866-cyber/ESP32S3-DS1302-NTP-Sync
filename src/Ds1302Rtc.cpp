// DS1302 NTP Sync - DS1302 driver (3-wire interface)
// Copyright (c) 2026 omerfatihozdemir3866-cyber. MIT License, see LICENSE.
#include "Ds1302Rtc.h"

#include <string.h>

namespace {

constexpr uint8_t REG_SECONDS = 0x80;
constexpr uint8_t REG_MINUTES = 0x82;
constexpr uint8_t REG_HOURS = 0x84;
constexpr uint8_t REG_DATE = 0x86;
constexpr uint8_t REG_MONTH = 0x88;
constexpr uint8_t REG_DAY = 0x8A;
constexpr uint8_t REG_YEAR = 0x8C;
constexpr uint8_t REG_WRITE_PROTECT = 0x8E;
constexpr uint8_t REG_TRICKLE = 0x90;
constexpr uint8_t REG_RAM0 = 0xC0;
constexpr uint8_t CMD_CLOCK_BURST_READ = 0xBF;

uint8_t toBcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }
uint8_t fromBcd(uint8_t b) { return (b >> 4) * 10 + (b & 0x0F); }

bool validBcd(uint8_t b) { return (b & 0x0F) <= 9 && (b >> 4) <= 9; }

}  // namespace

Ds1302Rtc::Ds1302Rtc(uint8_t clkPin, uint8_t datPin, uint8_t rstPin)
    : clk_(clkPin), dat_(datPin), rst_(rstPin) {}

void Ds1302Rtc::begin() {
  pinMode(rst_, OUTPUT);
  digitalWrite(rst_, LOW);
  pinMode(clk_, OUTPUT);
  digitalWrite(clk_, LOW);
  pinMode(dat_, INPUT_PULLDOWN);
}

bool Ds1302Rtc::isConnected() {
  const uint8_t protect = readReg(REG_WRITE_PROTECT) & 0x80;
  writeReg(REG_WRITE_PROTECT, 0x00);
  const uint8_t original = readReg(REG_RAM0);
  const uint8_t patterns[] = {0xA5, 0x5A, 0xFF, 0x00};
  bool ok = true;
  for (uint8_t p : patterns) {
    writeReg(REG_RAM0, p);
    if (readReg(REG_RAM0) != p) {
      ok = false;
      break;
    }
  }
  writeReg(REG_RAM0, original);
  const bool restored = readReg(REG_RAM0) == original;
  writeReg(REG_WRITE_PROTECT, protect);
  return ok && restored;
}

bool Ds1302Rtc::read(struct tm &time) {
  uint8_t r[7];
  select();
  writeByte(CMD_CLOCK_BURST_READ);   // burst read: all fields from the same instant
  for (uint8_t &b : r) b = readByte();
  deselect();

  for (uint8_t value : r) {
    if (!validBcd(value)) return false;
  }
  // Reject halted/12-hour mode, reserved bits and invalid weekdays.
  if (r[0] > 0x59 || r[1] > 0x59 || r[2] > 0x23 || r[3] > 0x31 ||
      r[4] < 1 || r[4] > 0x12 || r[5] < 1 || r[5] > 7 || r[6] < 0x24) return false;
  constexpr uint8_t days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
  const int month = fromBcd(r[4]);
  // The supported interval (2024-2099) has no century exceptions.
  const bool leapDay = month == 2 && fromBcd(r[6]) % 4 == 0;
  if (!r[3] || fromBcd(r[3]) > days[month - 1] + leapDay) return false;
  memset(&time, 0, sizeof(time));
  time.tm_sec = fromBcd(r[0] & 0x7F);
  time.tm_min = fromBcd(r[1] & 0x7F);
  time.tm_hour = fromBcd(r[2] & 0x3F);
  time.tm_mday = fromBcd(r[3] & 0x3F);
  time.tm_mon = fromBcd(r[4] & 0x1F) - 1;
  time.tm_wday = (r[5] & 0x07) % 7;                    // chip: 1 = Monday ... 7 = Sunday
  time.tm_year = 100 + fromBcd(r[6]);
  time.tm_isdst = -1;
  return true;
}

void Ds1302Rtc::set(const struct tm &time) {
  prepare(time);
  start(time.tm_sec);
}

void Ds1302Rtc::prepare(const struct tm &time) {
  writeReg(REG_WRITE_PROTECT, 0x00);
  writeReg(REG_SECONDS, 0x80);                         // CH = 1: halt
  writeReg(REG_YEAR, toBcd(time.tm_year % 100));
  writeReg(REG_MONTH, toBcd(time.tm_mon + 1));
  writeReg(REG_DATE, toBcd(time.tm_mday));
  writeReg(REG_DAY, time.tm_wday == 0 ? 7 : time.tm_wday);
  writeReg(REG_HOURS, toBcd(time.tm_hour));            // 24-hour mode
  writeReg(REG_MINUTES, toBcd(time.tm_min));
}

void Ds1302Rtc::start(uint8_t seconds) { writeReg(REG_SECONDS, toBcd(seconds)); }

void Ds1302Rtc::disableTrickleCharger() {
  writeReg(REG_WRITE_PROTECT, 0x00);
  writeReg(REG_TRICKLE, 0x00);
}

uint8_t Ds1302Rtc::rawSeconds() { return readReg(REG_SECONDS); }

void Ds1302Rtc::select() {
  digitalWrite(clk_, LOW);
  digitalWrite(rst_, HIGH);
  delayMicroseconds(4);
}

void Ds1302Rtc::deselect() {
  digitalWrite(rst_, LOW);
  delayMicroseconds(4);
}

void Ds1302Rtc::writeByte(uint8_t value) {             // LSB first, sampled on the rising edge
  pinMode(dat_, OUTPUT);
  for (int i = 0; i < 8; i++) {
    digitalWrite(dat_, value & 1);
    value >>= 1;
    delayMicroseconds(2);
    digitalWrite(clk_, HIGH);
    delayMicroseconds(2);
    digitalWrite(clk_, LOW);
    delayMicroseconds(2);
  }
}

uint8_t Ds1302Rtc::readByte() {                        // data is valid after the falling edge
  pinMode(dat_, INPUT_PULLDOWN);
  uint8_t value = 0;
  for (int i = 0; i < 8; i++) {
    if (digitalRead(dat_)) value |= (1 << i);
    digitalWrite(clk_, HIGH);
    delayMicroseconds(2);
    digitalWrite(clk_, LOW);
    delayMicroseconds(2);
  }
  return value;
}

void Ds1302Rtc::writeReg(uint8_t reg, uint8_t value) {
  select();
  writeByte(reg);
  writeByte(value);
  deselect();
}

uint8_t Ds1302Rtc::readReg(uint8_t reg) {
  select();
  writeByte(reg | 1);
  const uint8_t value = readByte();
  deselect();
  return value;
}
