#pragma once
#include <stdint.h>

namespace gsnewgen {

// Physical converter population and logical measurement inventory.
static constexpr uint8_t ADS8688_COUNT = 7;
static constexpr uint8_t ADS8688_CHANNELS_PER_DEVICE = 8;
static constexpr uint8_t ADC_CAPACITY = ADS8688_COUNT * ADS8688_CHANNELS_PER_DEVICE;

static constexpr uint8_t MAIN_POINT_COUNT = 46;
static constexpr uint8_t CAN_POINT_COUNT = 2;  // CAN-H and CAN-L remain separate.
static constexpr uint8_t AUX_POINT_COUNT = 2;  // AUX_A and AUX_B remain separate.
static constexpr uint8_t MEASUREMENT_POINT_COUNT =
    MAIN_POINT_COUNT + CAN_POINT_COUNT + AUX_POINT_COUNT;
static constexpr uint8_t RESERVED_INPUTS = ADC_CAPACITY - MEASUREMENT_POINT_COUNT;

static constexpr uint32_t FULL_SCAN_DEADLINE_MS = 2000;

// Address values are zero-based: device 0..6, channel 0..7.
// This is only a logical slot map. It does NOT identify a physical GS connector pin.
// Physical pin-to-slot mapping must come from the validated 50-point inventory.
struct AdcChannelAddress {
  uint8_t device;
  uint8_t channel;
};

inline constexpr AdcChannelAddress mapInputToAdc(uint8_t logicalIndex) {
  return {
    static_cast<uint8_t>(logicalIndex / ADS8688_CHANNELS_PER_DEVICE),
    static_cast<uint8_t>(logicalIndex % ADS8688_CHANNELS_PER_DEVICE)
  };
}

static_assert(ADC_CAPACITY == 56, "Unexpected ADC capacity");
static_assert(MEASUREMENT_POINT_COUNT == 50, "Expected 50 measurement points");
static_assert(RESERVED_INPUTS == 6, "Expected six spare ADC inputs");
static_assert(mapInputToAdc(0).device == 0, "First logical slot must map to ADC1");
static_assert(mapInputToAdc(49).device == 6, "Last logical slot must map to ADC7");
static_assert(mapInputToAdc(49).channel == 1, "AUX_B logical slot must map to ADC7 AIN1");

} // namespace gsnewgen
