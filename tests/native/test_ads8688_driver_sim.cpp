#include <cassert>
#include "../../firmware/include/ads8688_driver.h"
#include "../../firmware/include/simulated_ads8688_bus.h"

int main() {
  using namespace gsnewgen;
  SimulatedAds8688Bus bus;
  Ads8688Driver driver(bus);
  Ads8688Sample sample{};

  assert(driver.readChannel(0, 0, sample) == Ads8688Status::NOT_INITIALIZED);
  assert(driver.begin());
  assert(driver.readChannel(0, 0, sample) == Ads8688Status::OK);
  assert(sample.rawCode == 0x1000);
  assert(bus.frameCount() == 2);
  assert(bus.lastCommand() == ADS8688_CMD_NO_OP);

  assert(driver.readChannel(6, 7, sample) == Ads8688Status::OK);
  assert(sample.rawCode == 0x1670);
  assert(driver.readChannel(7, 0, sample) == Ads8688Status::INVALID_DEVICE);
  assert(driver.readChannel(0, 8, sample) == Ads8688Status::INVALID_CHANNEL);

  SimulatedAds8688Bus failingBus;
  Ads8688Driver failingDriver(failingBus);
  assert(failingDriver.begin());
  failingBus.failFrame(1);
  assert(failingDriver.readChannel(0, 0, sample) == Ads8688Status::SPI_ERROR);
  return 0;
}
