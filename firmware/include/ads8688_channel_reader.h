#pragma once
#include "acquisition_manager.h"
#include "ads8688_driver.h"

namespace gsnewgen {

// Bridges the acquisition scheduler to the ADS8688 driver.
// Device/channel routing is supplied by AcquisitionManager's board map.
class Ads8688ChannelReader final : public IChannelReader {
public:
  explicit Ads8688ChannelReader(Ads8688Driver& driver) : driver_(driver) {}

  Ads8688Status read(uint8_t device, uint8_t channel,
                     Ads8688Sample& sample) override {
    return driver_.readChannel(device, channel, sample);
  }

private:
  Ads8688Driver& driver_;
};

} // namespace gsnewgen
