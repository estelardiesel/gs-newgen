#pragma once
#include <stdint.h>

namespace gsnewgen {
class IAdcSelectLines {
public:
  virtual ~IAdcSelectLines() = default;
  virtual void setEnable(bool enabled) = 0;
  virtual void setAddress(uint8_t address) = 0;
};

// Logical control for a 74HC138-style active-low decoder.
// Hardware adapter must ensure decoder outputs are all inactive while disabled.
class AdcChipSelect {
public:
  explicit AdcChipSelect(IAdcSelectLines& lines) : lines_(lines), selected_(-1) {}

  void beginSafe() {
    lines_.setEnable(false);
    lines_.setAddress(0);
    selected_ = -1;
  }

  bool select(uint8_t device) {
    if (device >= 7) return false; // Y7 intentionally reserved
    lines_.setEnable(false);
    lines_.setAddress(device);
    lines_.setEnable(true);
    selected_ = static_cast<int8_t>(device);
    return true;
  }

  void deselectAll() {
    lines_.setEnable(false);
    selected_ = -1;
  }

  int8_t selectedDevice() const { return selected_; }

private:
  IAdcSelectLines& lines_;
  int8_t selected_;
};
} // namespace gsnewgen
