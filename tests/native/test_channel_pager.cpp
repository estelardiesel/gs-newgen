#include <cassert>
#include "../../firmware/include/channel_pager.h"

int main() {
  using namespace gsnewgen;
  ChannelPager p;
  assert(p.pageCount() == 7);
  assert(p.page() == 0 && p.firstIndex() == 0 && p.rowCount() == 8);
  assert(p.logicalIndex(7) == 7);
  p.previous();
  assert(p.page() == 0);
  p.last();
  assert(p.page() == 6 && p.firstIndex() == 48 && p.rowCount() == 2);
  assert(p.logicalIndex(0) == 48 && p.logicalIndex(1) == 49);
  assert(p.logicalIndex(2) == PHYSICAL_INPUTS);
  p.next();
  assert(p.page() == 6);
  p.first();
  assert(p.page() == 0);
  for (uint8_t page = 0; page < p.pageCount(); ++page) p.next();
  assert(p.page() == 6);
  return 0;
}
