#include <cassert>
#include "../../firmware/include/ads8688_driver.h"

int main() {
  using namespace gsnewgen;
  uint16_t cmd = 0;
  assert(ads8688ManualChannelCommand(0, cmd) && cmd == 0xC000);
  assert(ads8688ManualChannelCommand(1, cmd) && cmd == 0xC400);
  assert(ads8688ManualChannelCommand(7, cmd) && cmd == 0xDC00);
  assert(!ads8688ManualChannelCommand(8, cmd));
  assert(ADS8688_CMD_NO_OP == 0x0000);
  assert(ADS8688_CMD_RESET == 0x8500);
  return 0;
}
