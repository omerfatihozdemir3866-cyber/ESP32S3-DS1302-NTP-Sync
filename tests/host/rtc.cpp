#include "Ds1302Rtc.h"
#include <assert.h>
#include <stdio.h>

// Model the DS1302 serial transaction, including a failed RAM readback.
namespace {
constexpr int CLK = 1, DAT = 2, RST = 3;
uint8_t regs[256], data, cmd, value;
int bits, reads;
bool selected, corrupt;
}
void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin == RST) {
    selected = level;
    bits = reads = cmd = value = 0;
  } else if (pin == DAT) {
    data = level;
  } else if (selected && level) {
    if (bits < 8) cmd |= data << bits;
    else if (!(cmd & 1) && bits < 16) {
      value |= data << (bits - 8);
      if (bits == 15 && (cmd == 0x8E || !regs[0x8E])) regs[cmd] = value;
    }
    ++bits;
  }
}
int digitalRead(uint8_t) {
  const int addr = cmd == 0xBF ? 0x80 + 2 * (reads / 8) : cmd & 0xFE;
  const int bit = reads++ % 8;
  if (corrupt && addr == 0xC0 && regs[addr] == 0x5A && bit == 0) return 1;
  return (regs[addr] >> bit) & 1;
}
int main() {
  Ds1302Rtc rtc(CLK, DAT, RST);
  rtc.begin();
  regs[0xC0] = 42;
  regs[0x8E] = 0x80;
  assert(rtc.isConnected());
  assert(regs[0xC0] == 42 && regs[0x8E] == 0x80);
  corrupt = true;
  assert(!rtc.isConnected());
  assert(regs[0xC0] == 42 && regs[0x8E] == 0x80);
  struct tm t = {};
  t.tm_year = 124; t.tm_mon = 1; t.tm_mday = 29; t.tm_wday = 4;
  t.tm_hour = 23; t.tm_min = 59; t.tm_sec = 58;
  rtc.set(t);
  struct tm out;
  assert(rtc.read(out) && out.tm_mday == 29 && out.tm_sec == 58);
  regs[0x8C] = 0x25;
  assert(!rtc.read(out));
  regs[0x88] = 0x04; regs[0x86] = 0x31;
  assert(!rtc.read(out));
  regs[0x86] = 0x30;
  assert(rtc.read(out));
  regs[0x80] = 0x1A;
  assert(!rtc.read(out));
  regs[0x80] = 0x80;
  assert(!rtc.read(out));
  puts("DS1302 register tests passed");
}
