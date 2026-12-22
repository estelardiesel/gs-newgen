#include <cassert>
#include "../../firmware/include/adc_chip_select.h"
using namespace gsnewgen;
class FakeLines : public IAdcSelectLines {
public:
  bool enabled=false; uint8_t address=0; int writes=0;
  void setEnable(bool v) override { enabled=v; ++writes; }
  void setAddress(uint8_t v) override { address=v; ++writes; }
};
int main(){
  FakeLines lines; AdcChipSelect cs(lines);
  cs.beginSafe(); assert(!lines.enabled && cs.selectedDevice()==-1);
  for(uint8_t d=0;d<7;++d){
    assert(cs.select(d)); assert(lines.enabled); assert(lines.address==d);
    assert(cs.selectedDevice()==d);
    cs.deselectAll(); assert(!lines.enabled && cs.selectedDevice()==-1);
  }
  assert(!cs.select(7)); assert(!lines.enabled);
  return 0;
}
