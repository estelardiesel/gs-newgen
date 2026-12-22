#pragma once
#include <stdint.h>

namespace gsnewgen {
static constexpr uint8_t ADS8688_COUNT = 7;
static constexpr uint8_t ADS8688_CHANNELS_PER_DEVICE = 8;
static constexpr uint8_t ADC_CAPACITY = ADS8688_COUNT * ADS8688_CHANNELS_PER_DEVICE;
static constexpr uint8_t PHYSICAL_INPUTS = 50;
static constexpr uint8_t RESERVED_INPUTS = ADC_CAPACITY - PHYSICAL_INPUTS;
static constexpr uint32_t FULL_SCAN_DEADLINE_MS = 2000;
static constexpr uint32_t PER_INPUT_BUDGET_MS = FULL_SCAN_DEADLINE_MS / PHYSICAL_INPUTS;

// Device/channel allocation: logical input indexes 0..49.
// 0..45 = physical pins 01..46; 46=CH; 47=CL; 48=A; 49=B.
// Inputs 50..55 are reserved and must remain disconnected in V1.
struct AdcChannelAddress { uint8_t device; uint8_t channel; };
inline AdcChannelAddress mapInputToAdc(uint8_t inputIndex) {
  return { static_cast<uint8_t>(inputIndex / 8), static_cast<uint8_t>(inputIndex % 8) };
}
static_assert(ADC_CAPACITY == 56, "Unexpected ADC capacity");
static_assert(RESERVED_INPUTS == 6, "Unexpected reserve count");
static_assert(PER_INPUT_BUDGET_MS == 40, "Unexpected per-input time budget");
} // namespace gsnewgen
