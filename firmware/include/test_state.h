#pragma once
#include <stdint.h>
namespace gsnewgen {
enum class TestState : uint8_t {
  POWER_OFF, SELF_TEST, CHECK_INPUT, ENABLE_LINE30, CHECK_LINE30,
  ENABLE_LINE15, SETTLE, ACQUIRE_DC, EVALUATE, SHOW_REPORT, FAULT_SHUTDOWN
};
enum class TestFault : uint8_t {
  NONE, SUPPLY_INVALID, OVERCURRENT, ADC_FAILURE, INTERNAL_ERROR
};
// State definitions only: no power outputs are driven by this header.
// Hardware interlocks and current limiting must remain independent of firmware.
} // namespace gsnewgen
