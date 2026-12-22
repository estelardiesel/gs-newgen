#pragma once
#include <stdint.h>
#include "ads8688_board_config.h"

namespace gsnewgen {
enum class HealthState : uint8_t { NOT_CHECKED, READY, DEGRADED, BLOCKED };
enum class HealthFault : uint16_t {
  NONE = 0,
  ADC_BUS_INIT = 1u << 0,
  ADC_DEVICE_UNAVAILABLE = 1u << 1,
  POWER_RAIL_OUT_OF_RANGE = 1u << 2,
  CONFIGURATION_INVALID = 1u << 3
};

inline uint16_t faultBit(HealthFault f) { return static_cast<uint16_t>(f); }

class DiagnosticHealth {
public:
  DiagnosticHealth() : faults_(0), checkedDevices_(0), state_(HealthState::NOT_CHECKED) {}

  void beginCheck() {
    faults_ = 0;
    checkedDevices_ = 0;
    state_ = HealthState::NOT_CHECKED;
  }
  void setFault(HealthFault fault) { faults_ |= faultBit(fault); }
  void markDeviceChecked(uint8_t device, bool ok) {
    if (device >= ADS8688_COUNT) {
      setFault(HealthFault::CONFIGURATION_INVALID);
      return;
    }
    if (ok) checkedDevices_ |= static_cast<uint8_t>(1u << device);
    else setFault(HealthFault::ADC_DEVICE_UNAVAILABLE);
  }
  void finishCheck(bool busOk, bool railsOk, bool configOk) {
    if (!busOk) setFault(HealthFault::ADC_BUS_INIT);
    if (!railsOk) setFault(HealthFault::POWER_RAIL_OUT_OF_RANGE);
    if (!configOk) setFault(HealthFault::CONFIGURATION_INVALID);
    const uint8_t expected = static_cast<uint8_t>((1u << ADS8688_COUNT) - 1u);
    const bool allDevices = checkedDevices_ == expected;
    state_ = (faults_ == 0 && allDevices) ? HealthState::READY : HealthState::BLOCKED;
  }
  bool diagnosticsAllowed() const { return state_ == HealthState::READY; }
  HealthState state() const { return state_; }
  uint16_t faults() const { return faults_; }
  uint8_t checkedDevicesMask() const { return checkedDevices_; }

private:
  uint16_t faults_;
  uint8_t checkedDevices_;
  HealthState state_;
};
} // namespace gsnewgen
