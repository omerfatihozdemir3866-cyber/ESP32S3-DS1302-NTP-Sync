#pragma once
#include <stdint.h>

// One immediate attempt after the portal closes or a connection drops.
// Unsigned elapsed time also works across millis() rollover.
class SavedNetworkRetry {
 public:
  bool due(uint32_t now, bool portal, bool online) {
    if (portal || online) {
      waiting_ = false;
      return false;
    }
    if (waiting_ && uint32_t(now - last_) < 30000UL) return false;
    last_ = now;
    waiting_ = true;
    return true;
  }
 private:
  uint32_t last_ = 0;
  bool waiting_ = false;
};
