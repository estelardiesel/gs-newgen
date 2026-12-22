#pragma once
#include <stdint.h>

namespace gsnewgen {
// Preliminary engineering model only. Range and transfer function must be
// checked against the exact ADS8688 configuration before hardware use.
static constexpr float ADS8688_RANGE_VOLTS = 10.24f;
static constexpr float ADC_CODE_COUNT = 65536.0f;

// Preliminary divider: Rtop=220k, Rbottom=100k, ADC input modeled as 1M.
// Effective lower resistance = 100k || 1M = 90.909k.
// Gain = 90.909k / (220k + 90.909k) = 0.292397...
static constexpr float PRELIMINARY_DIVIDER_GAIN = 0.2923976608f;

struct Calibration {
  float gain;    // multiplicative correction, default 1.0
  float offsetV; // connector-referred offset, default 0.0 V
};

inline float adcCodeToAdcVolts(uint16_t code) {
  return (static_cast<float>(code) * ADS8688_RANGE_VOLTS) / ADC_CODE_COUNT;
}

inline float adcCodeToInputVolts(uint16_t code, Calibration cal) {
  const float rawInput = adcCodeToAdcVolts(code) / PRELIMINARY_DIVIDER_GAIN;
  return (rawInput * cal.gain) + cal.offsetV;
}

inline float displayVolts01(float volts) {
  // Round to nearest 0.1 V for display only; preserve full precision internally.
  const float scaled = volts * 10.0f;
  const float rounded = (scaled >= 0.0f)
      ? static_cast<float>(static_cast<int32_t>(scaled + 0.5f))
      : static_cast<float>(static_cast<int32_t>(scaled - 0.5f));
  return rounded / 10.0f;
}
} // namespace gsnewgen
