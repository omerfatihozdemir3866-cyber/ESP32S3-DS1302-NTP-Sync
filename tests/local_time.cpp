#include "../examples/PhoneSetup/LocalTime.h"
#include <assert.h>
#include <string.h>
static void check(int64_t utc, int offset, const char *expected) {
  char text[64];
  formatLocalAndUtc(text, sizeof text, utc, offset);
  assert(strcmp(text, expected) == 0);
}
int main() {
  check(1797778800LL, 180, "2026-12-20 18:00:00 (UTC 2026-12-20 15:00:00)");
  check(1798751700LL, 180, "2027-01-01 00:15:00 (UTC 2026-12-31 21:15:00)");
  check(1709240400LL, 180, "2024-03-01 00:00:00 (UTC 2024-02-29 21:00:00)");
  check(1797778800LL, 0, "2026-12-20 15:00:00 (UTC 2026-12-20 15:00:00)");
  check(1767227400LL, -300, "2025-12-31 19:30:00 (UTC 2026-01-01 00:30:00)");
  check(1797778800LL, 330, "2026-12-20 20:30:00 (UTC 2026-12-20 15:00:00)");
  // Every half day from 2000 to 2099 must survive a round trip.
  for (int64_t s = 946684800LL; s < 4102444800LL; s += 43199) {
    const time_t now = time_t(s);
    struct tm t;
    gmtime_r(&now, &t);
    assert(utcSeconds(t) == s);
  }
}
