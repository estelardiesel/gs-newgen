#include <cassert>
#include "../../firmware/include/ads8688_channel_reader.h"
#include "../../firmware/include/simulated_ads8688_bus.h"
#include "../../firmware/include/acquisition_manager.h"

int main() {
  using namespace gsnewgen;
  SimulatedAds8688Bus bus;
  Ads8688Driver driver(bus);
  assert(driver.begin());

  Ads8688ChannelReader reader(driver);
  AcquisitionManager manager;
  assert(manager.start(100));

  bool complete = false;
  for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i) {
    complete = manager.step(100 + i * 5, reader) || complete;
  }

  assert(complete);
  const ScanSnapshot& snap = manager.snapshot();
  assert(snap.valid && snap.complete);
  assert(snap.sequence == 1);
  assert(snap.completedAtMs - snap.startedAtMs <= FULL_SCAN_DEADLINE_MS);

  // Mapping: logical 0 -> device 0/channel 0; logical 49 -> device 6/channel 1.
  assert(snap.channels[0].rawCode == 0x1000);
  assert(snap.channels[49].rawCode == 0x1610);
  for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i)
    assert(snap.channels[i].validity == ChannelValidity::VALID);

  return 0;
}
