#pragma once
#include <stdint.h>

namespace gsnewgen {
static constexpr bool WIFI_ENABLED = false;
static constexpr bool BLUETOOTH_ENABLED = false;
static constexpr bool NETWORK_REQUIRED = false;
static constexpr bool LOCAL_DISPLAY_REQUIRED = true;
static constexpr bool PHYSICAL_BUTTONS_REQUIRED = true;
static constexpr uint8_t PHYSICAL_BUTTON_COUNT = 4;
// GPIOs remain unassigned until the exact TFT module and PCB pin budget are frozen.
enum class PhysicalButtonRole : uint8_t { BACK, NEXT, CONFIRM, START_TEST };
}
