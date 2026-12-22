#pragma once
#include <stdint.h>
#include "ads8688_driver.h"
#include "adc_chip_select.h"

namespace gsnewgen {

// Platform-independent SPI transaction contract. The ESP32 adapter must
// enforce the ADS8688 timing/mode from the TI datasheet and hold selected CS
// active for exactly one 32-clock frame.
class ISpiFrameTransport {
public:
  virtual ~ISpiFrameTransport() = default;
  virtual bool beginTransaction() = 0;
  virtual bool transfer32(uint32_t tx, uint32_t& rx) = 0;
  virtual void endTransaction() = 0;
};

class DecodedAds8688Bus final : public IAds8688Bus {
public:
  DecodedAds8688Bus(IAdcSelectLines& selectLines, ISpiFrameTransport& spi)
      : chipSelect_(selectLines), spi_(spi), initialized_(false) {}

  bool begin() override {
    chipSelect_.beginSafe();
    initialized_ = true;
    return true;
  }

  bool transferFrame32(uint8_t device, uint16_t command,
                       uint16_t& conversionWord) override {
    if (!initialized_ || device >= 7) return false;
    chipSelect_.deselectAll();
    if (!chipSelect_.select(device)) return false;
    if (!spi_.beginTransaction()) {
      chipSelect_.deselectAll();
      return false;
    }
    uint32_t rx = 0;
    const uint32_t tx = static_cast<uint32_t>(command) << 16;
    const bool ok = spi_.transfer32(tx, rx);
    spi_.endTransaction();
    chipSelect_.deselectAll();
    if (!ok) return false;
    conversionWord = static_cast<uint16_t>(rx & 0xFFFFu);
    return true;
  }

private:
  AdcChipSelect chipSelect_;
  ISpiFrameTransport& spi_;
  bool initialized_;
};
} // namespace gsnewgen
