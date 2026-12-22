#include <cassert>
#include "../../firmware/include/acquisition_manager.h"

class FakeReader : public gsnewgen::IChannelReader {
public:
  int failAt;
  uint16_t calls;
  FakeReader() : failAt(-1), calls(0) {}
  gsnewgen::Ads8688Status read(uint8_t device, uint8_t channel,
                                gsnewgen::Ads8688Sample& sample) override {
    const int index = calls++;
    if (index == failAt) return gsnewgen::Ads8688Status::SPI_ERROR;
    sample.rawCode = static_cast<uint16_t>(device * 8 + channel + 100);
    sample.status = gsnewgen::Ads8688Status::OK;
    return gsnewgen::Ads8688Status::OK;
  }
};

int main() {
  using namespace gsnewgen;
  AcquisitionManager manager;
  FakeReader reader;
  assert(!manager.snapshot().valid);
  assert(manager.start(100));
  for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i)
    manager.step(100 + i * 10, reader);
  assert(!manager.busy());
  assert(manager.snapshot().complete && manager.snapshot().valid);
  assert(manager.snapshot().channels[0].rawCode == 100);
  assert(manager.snapshot().channels[49].rawCode == 149);
  assert(manager.snapshot().completedAtMs - manager.snapshot().startedAtMs <= FULL_SCAN_DEADLINE_MS);

  FakeReader failing;
  failing.failAt = 5;
  assert(manager.start(1000));
  for (int i = 0; i < 8 && manager.busy(); ++i) manager.step(1000 + i, failing);
  assert(!manager.snapshot().valid); // no stale/partial snapshot published
  assert(!manager.busy());

  FakeReader timeoutReader;
  assert(manager.start(2000));
  manager.step(2000, timeoutReader);
  manager.step(4001, timeoutReader);
  assert(!manager.busy());
  assert(!manager.snapshot().valid);
  return 0;
}
