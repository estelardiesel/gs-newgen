#pragma once
#include <stdint.h>
namespace gsnewgen {
struct VoltageCalibration {
  float inputPerAdcVolt; // calibrated transfer gain
  float inputOffsetVolt;
  bool valid;
};
inline float adcToInputVolts(float adcVolts, const VoltageCalibration& c) {
  return adcVolts * c.inputPerAdcVolt + c.inputOffsetVolt;
}
} // namespace gsnewgen
