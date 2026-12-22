#pragma once
#include <Arduino.h>
#include <stdint.h>
namespace gsnewgen {
enum class ReadingState : uint8_t { NOT_SAMPLED, VALID, OUT_OF_RANGE, ADC_ERROR, CALIBRATION_REQUIRED };
enum class ChannelGroup : uint8_t { MAIN_PIN, COMMUNICATION, AUXILIARY };
struct ChannelReading {
  uint8_t physicalPosition; // 1..46 for MAIN_PIN; 47..50 for extras
  char label[16];           // "01".."46", "CH", "CL", "A", "B"
  ChannelGroup group;
  float measuredVolts, referenceVolts, minimumVolts, maximumVolts;
  ReadingState state;
  bool limitsValidated;
};
struct DiagnosticSnapshot {
  uint32_t sequence, capturedAtMs;
  uint8_t channelCount;
  bool ecuPowerEnabled, supplyHealthy;
  float supplyVolts, currentMilliamps;
  ChannelReading channels[50];
};
} // namespace gsnewgen
