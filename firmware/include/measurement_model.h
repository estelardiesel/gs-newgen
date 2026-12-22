#pragma once
#include <Arduino.h>
#include <stdint.h>
namespace gsnewgen {
enum class ReadingState : uint8_t { NOT_SAMPLED, VALID, OUT_OF_RANGE, ADC_ERROR, CALIBRATION_REQUIRED };
struct ChannelReading {
  uint8_t physicalPosition;
  char label[16];
  float measuredVolts, referenceVolts, minimumVolts, maximumVolts;
  ReadingState state;
  bool limitsValidated;
};
struct DiagnosticSnapshot {
  uint32_t sequence, capturedAtMs;
  uint8_t channelCount;
  bool ecuPowerEnabled, supplyHealthy;
  float supplyVolts, currentMilliamps;
  ChannelReading channels[36];
};
} // namespace gsnewgen
