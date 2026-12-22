#pragma once
#include "measurement_model.h"
namespace gsnewgen {
class DiagnosticEngine {
public:
  static void evaluate(ChannelReading& channel) {
    if (channel.state == ReadingState::ADC_ERROR || channel.state == ReadingState::NOT_SAMPLED) return;
    if (!channel.limitsValidated) { channel.state = ReadingState::CALIBRATION_REQUIRED; return; }
    channel.state = (channel.measuredVolts >= channel.minimumVolts &&
                     channel.measuredVolts <= channel.maximumVolts)
                        ? ReadingState::VALID : ReadingState::OUT_OF_RANGE;
  }
};
} // namespace gsnewgen
