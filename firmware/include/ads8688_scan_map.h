#pragma once
#include <stdint.h>
#include "ads8688_board_config.h"

namespace gsnewgen {
enum class InputKind : uint8_t { MAIN_PIN, CAN_H, CAN_L, AUX_A, AUX_B, RESERVED, INVALID };
struct InputDescriptor { const char* label; InputKind kind; uint8_t logicalIndex; };

inline InputDescriptor describeInput(uint8_t index) {
  if (index < 46) return {"MAIN", InputKind::MAIN_PIN, index};
  if (index == 46) return {"CH", InputKind::CAN_H, index};
  if (index == 47) return {"CL", InputKind::CAN_L, index};
  if (index == 48) return {"A", InputKind::AUX_A, index};
  if (index == 49) return {"B", InputKind::AUX_B, index};
  if (index < ADC_CAPACITY) return {"RESERVED", InputKind::RESERVED, index};
  return {"INVALID", InputKind::INVALID, index};
}

inline bool mapPhysicalInput(uint8_t index, AdcChannelAddress& address) {
  if (index >= PHYSICAL_INPUTS) return false;
  address = mapInputToAdc(index);
  return true;
}
} // namespace gsnewgen
