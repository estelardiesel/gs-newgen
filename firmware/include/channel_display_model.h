#pragma once
#include <stdint.h>
#include <stdio.h>
#include "acquisition_manager.h"
#include "channel_pager.h"
#include "voltage_scaling.h"

namespace gsnewgen {
inline const char* channelLabel(uint8_t index) {
  if (index < 46) return nullptr; // physical pin labels are formatted numerically below
  switch (index) {
    case 46: return "CH";
    case 47: return "CL";
    case 48: return "A";
    case 49: return "B";
    default: return nullptr;
  }
}

inline bool formatChannelLabel(uint8_t index, char* out, size_t size) {
  if (!out || size == 0 || index >= PHYSICAL_INPUTS) return false;
  const char* special = channelLabel(index);
  if (special) {
    return snprintf(out, size, "%s", special) > 0;
  }
  return snprintf(out, size, "PINO %02u", static_cast<unsigned>(index + 1)) > 0;
}

enum class DisplayReadingState : uint8_t {
  UNAVAILABLE, VALID, UNCALIBRATED, OUT_OF_RANGE
};
struct DisplayChannel {
  char label[12];
  char voltage[16];
  DisplayReadingState state;
};

inline DisplayChannel makeDisplayChannel(uint8_t index,
                                         const ScanSnapshot& snapshot,
                                         const Calibration& calibration,
                                         bool calibrated) {
  DisplayChannel result{};
  if (!formatChannelLabel(index, result.label, sizeof(result.label)) ||
      !snapshot.valid || !snapshot.complete ||
      snapshot.channels[index].validity != ChannelValidity::VALID) {
    result.state = DisplayReadingState::UNAVAILABLE;
    snprintf(result.voltage, sizeof(result.voltage), "--.- V");
    return result;
  }

  if (!calibrated) {
    result.state = DisplayReadingState::UNCALIBRATED;
    snprintf(result.voltage, sizeof(result.voltage), "--.- V");
    return result;
  }

  const float volts = adcCodeToInputVolts(snapshot.channels[index].rawCode, calibration);
  if (volts < 0.0f || volts > 28.0f) {
    result.state = DisplayReadingState::OUT_OF_RANGE;
    snprintf(result.voltage, sizeof(result.voltage), "FORA FAIXA");
    return result;
  }
  const float rounded = displayVolts01(volts);
  snprintf(result.voltage, sizeof(result.voltage), "%0.1f V", rounded);
  result.state = DisplayReadingState::VALID;
  return result;
}
} // namespace gsnewgen
