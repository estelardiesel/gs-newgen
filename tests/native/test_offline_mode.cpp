#include <cassert>
#include "../../firmware/include/offline_mode.h"

int main() {
  using namespace gsnewgen;
  static_assert(!WIFI_ENABLED, "V1 must remain offline");
  static_assert(!BLUETOOTH_ENABLED, "V1 must remain offline");
  static_assert(!NETWORK_REQUIRED, "No network dependency in V1");
  static_assert(LOCAL_DISPLAY_REQUIRED, "Local display is required");
  static_assert(PHYSICAL_BUTTONS_REQUIRED, "Physical controls are required");
  static_assert(PHYSICAL_BUTTON_COUNT == 4, "Expected four physical buttons");
  assert(static_cast<uint8_t>(PhysicalButtonRole::BACK) == 0);
  assert(static_cast<uint8_t>(PhysicalButtonRole::START_TEST) == 3);
  return 0;
}
