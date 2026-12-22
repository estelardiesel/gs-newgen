#include <cassert>
#include <cmath>
#include "../../firmware/include/voltage_scaling.h"

static bool near(float a, float b, float tolerance) {
  return std::fabs(a - b) <= tolerance;
}

int main() {
  using namespace gsnewgen;
  const Calibration unity{1.0f, 0.0f};

  assert(near(adcCodeToAdcVolts(0), 0.0f, 0.00001f));
  assert(near(adcCodeToAdcVolts(32768), 5.12f, 0.001f));

  // Synthetic codes from the preliminary divider model, quantized to 16 bits.
  const float gain = PRELIMINARY_DIVIDER_GAIN;
  const uint16_t code5V = static_cast<uint16_t>((5.0f * gain / ADS8688_RANGE_VOLTS) * ADC_CODE_COUNT + 0.5f);
  const float measured5V = adcCodeToInputVolts(code5V, unity);
  assert(near(measured5V, 5.0f, 0.02f));

  const Calibration adjusted{1.002f, -0.01f};
  const float corrected = adcCodeToInputVolts(code5V, adjusted);
  assert(near(corrected, measured5V * 1.002f - 0.01f, 0.0001f));

  assert(near(displayVolts01(24.04f), 24.0f, 0.0001f));
  assert(near(displayVolts01(24.06f), 24.1f, 0.0001f));
  return 0;
}
