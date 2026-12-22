#include <cassert>
#include <cstdint>
#include "../../firmware/include/scan_scheduler.h"

int main() {
  gsnewgen::ScanScheduler scan;
  assert(gsnewgen::ScanScheduler::CHANNEL_COUNT == 50);
  for (uint8_t expected = 0; expected < 50; ++expected) {
    assert(scan.next() == expected);
  }
  assert(scan.sequence() == 1);
  assert(scan.next() == 0);
  for (int i = 1; i < 50; ++i) scan.next();
  assert(scan.sequence() == 2);
  scan.reset();
  assert(scan.sequence() == 0);
  assert(scan.next() == 0);
  return 0;
}
