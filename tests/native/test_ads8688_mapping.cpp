#include <cassert>
#include "../../firmware/include/ads8688_scan_map.h"

int main() {
  using namespace gsnewgen;
  AdcChannelAddress a{};
  assert(mapPhysicalInput(0, a) && a.device == 0 && a.channel == 0);
  assert(mapPhysicalInput(45, a) && a.device == 5 && a.channel == 5);
  assert(mapPhysicalInput(46, a) && a.device == 5 && a.channel == 6);
  assert(mapPhysicalInput(47, a) && a.device == 5 && a.channel == 7);
  assert(mapPhysicalInput(48, a) && a.device == 6 && a.channel == 0);
  assert(mapPhysicalInput(49, a) && a.device == 6 && a.channel == 1);
  assert(!mapPhysicalInput(50, a));
  assert(describeInput(46).kind == InputKind::CAN_H);
  assert(describeInput(47).kind == InputKind::CAN_L);
  assert(describeInput(48).kind == InputKind::AUX_A);
  assert(describeInput(49).kind == InputKind::AUX_B);
  assert(describeInput(55).kind == InputKind::RESERVED);
  assert(describeInput(56).kind == InputKind::INVALID);
  return 0;
}
