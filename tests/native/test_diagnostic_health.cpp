#include <cassert>
#include "../../firmware/include/diagnostic_health.h"

int main() {
  using namespace gsnewgen;
  DiagnosticHealth health;
  assert(!health.diagnosticsAllowed());
  assert(health.state() == HealthState::NOT_CHECKED);

  health.beginCheck();
  for (uint8_t d = 0; d < ADS8688_COUNT; ++d) health.markDeviceChecked(d, true);
  health.finishCheck(true, true, true);
  assert(health.state() == HealthState::READY);
  assert(health.diagnosticsAllowed());

  health.beginCheck();
  for (uint8_t d = 0; d < ADS8688_COUNT; ++d) health.markDeviceChecked(d, d != 3);
  health.finishCheck(true, true, true);
  assert(health.state() == HealthState::BLOCKED);
  assert(!health.diagnosticsAllowed());
  assert((health.faults() & faultBit(HealthFault::ADC_DEVICE_UNAVAILABLE)) != 0);

  health.beginCheck();
  for (uint8_t d = 0; d < ADS8688_COUNT; ++d) health.markDeviceChecked(d, true);
  health.finishCheck(true, false, true);
  assert(health.state() == HealthState::BLOCKED);
  assert(!health.diagnosticsAllowed());
  return 0;
}
