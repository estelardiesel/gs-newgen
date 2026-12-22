#pragma once
#include <stdint.h>

namespace gsnewgen {

enum class Ads8688Status : uint8_t {
  OK, NOT_INITIALIZED, INVALID_DEVICE, INVALID_CHANNEL, SPI_ERROR, TIMEOUT
};

struct Ads8688Sample {
  uint16_t rawCode;
  Ads8688Status status;
};

// Datasheet SBAS582C: MAN_Ch_n command words, 32 SCLK complete command frame.
// Each command takes effect on the next CS falling edge.
static constexpr uint16_t ADS8688_CMD_NO_OP = 0x0000;
static constexpr uint16_t ADS8688_CMD_RESET = 0x8500;
static constexpr uint16_t ADS8688_CMD_MANUAL_CHANNEL_BASE = 0xC000;

inline bool ads8688ManualChannelCommand(uint8_t channel, uint16_t& command) {
  if (channel > 7) return false;
  command = static_cast<uint16_t>(ADS8688_CMD_MANUAL_CHANNEL_BASE |
                                  (static_cast<uint16_t>(channel) << 10));
  return true;
}

// Hardware adapter contract. A frame must generate exactly 32 SCLK pulses,
// MSB first, with CS low for the complete frame. Returned word is the 16-bit
// conversion word defined by the selected SDO format. SPI mode/clock must be
// set from the TI timing table and verified on the bench before use.
class IAds8688Bus {
public:
  virtual ~IAds8688Bus() = default;
  virtual bool begin() = 0;
  virtual bool transferFrame32(uint8_t device, uint16_t command,
                               uint16_t& conversionWord) = 0;
};

class Ads8688Driver {
public:
  explicit Ads8688Driver(IAds8688Bus& bus) : bus_(bus), initialized_(false) {}

  bool begin() {
    initialized_ = bus_.begin();
    return initialized_;
  }

  Ads8688Status readChannel(uint8_t device, uint8_t channel,
                            Ads8688Sample& sample) {
    if (!initialized_) return Ads8688Status::NOT_INITIALIZED;
    if (device >= 7) return Ads8688Status::INVALID_DEVICE;

    uint16_t command = 0;
    if (!ads8688ManualChannelCommand(channel, command))
      return Ads8688Status::INVALID_CHANNEL;

    // MAN_Ch_n is issued in one complete 32-clock frame. The conversion for
    // that selected channel is returned by the following NO_OP data frame.
    uint16_t ignoredPrevious = 0;
    if (!bus_.transferFrame32(device, command, ignoredPrevious))
      return Ads8688Status::SPI_ERROR;

    uint16_t raw = 0;
    if (!bus_.transferFrame32(device, ADS8688_CMD_NO_OP, raw))
      return Ads8688Status::SPI_ERROR;

    sample.rawCode = raw;
    sample.status = Ads8688Status::OK;
    return Ads8688Status::OK;
  }

private:
  IAds8688Bus& bus_;
  bool initialized_;
};

} // namespace gsnewgen
