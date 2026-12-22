#pragma once
#include <stdint.h>

namespace gsnewgen {
class ButtonDebouncer {
public:
  explicit ButtonDebouncer(uint16_t debounceMs = 35)
      : debounceMs_(debounceMs), stablePressed_(false), lastRawPressed_(false),
        rawChangedAt_(0), pressEvent_(false) {}

  // Call frequently with rawPressed=true when the switch is electrically pressed.
  void update(bool rawPressed, uint32_t nowMs) {
    pressEvent_ = false;
    if (rawPressed != lastRawPressed_) {
      lastRawPressed_ = rawPressed;
      rawChangedAt_ = nowMs;
    }
    if (rawPressed != stablePressed_ &&
        static_cast<uint32_t>(nowMs - rawChangedAt_) >= debounceMs_) {
      stablePressed_ = rawPressed;
      if (stablePressed_) pressEvent_ = true;
    }
  }

  bool pressedEvent() const { return pressEvent_; }
  bool isPressed() const { return stablePressed_; }

private:
  uint16_t debounceMs_;
  bool stablePressed_;
  bool lastRawPressed_;
  uint32_t rawChangedAt_;
  bool pressEvent_;
};
} // namespace gsnewgen
