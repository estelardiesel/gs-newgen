#pragma once
#include <stdint.h>
#include "ads8688_driver.h"

namespace gsnewgen {

// Deterministic native-test adapter. It does not emulate analog behavior,
// timing, noise, or the complete ADS8688 serial protocol.
class SimulatedAds8688Bus final : public IAds8688Bus {
public:
  SimulatedAds8688Bus() : initialized_(false), failDevice_(-1),
      failFrameIndex_(-1), frameCount_(0), lastCommand_(0), selectedChannel_(0) {}

  bool begin() override {
    initialized_ = true;
    frameCount_ = 0;
    return true;
  }

  bool transferFrame32(uint8_t device, uint16_t command,
                       uint16_t& conversionWord) override {
    if (!initialized_ || device >= 7) return false;
    if (device == failDevice_ || frameCount_ == failFrameIndex_) {
      ++frameCount_;
      return false;
    }
    ++frameCount_;
    lastCommand_ = command;
    if ((command & 0xFC00u) == ADS8688_CMD_MANUAL_CHANNEL_BASE) {
      selectedChannel_ = static_cast<uint8_t>((command >> 10) & 0x07u);
    }
    // Synthetic deterministic pattern for software integration tests only.
    conversionWord = static_cast<uint16_t>(0x1000u +
        static_cast<uint16_t>(device) * 0x0100u + selectedChannel_ * 0x0010u);
    return true;
  }

  void failDevice(int device) { failDevice_ = device; }
  void failFrame(int frameIndex) { failFrameIndex_ = frameIndex; }
  uint32_t frameCount() const { return frameCount_; }
  uint16_t lastCommand() const { return lastCommand_; }

private:
  bool initialized_;
  int failDevice_;
  int failFrameIndex_;
  int frameCount_;
  uint16_t lastCommand_;
  uint8_t selectedChannel_;
};

} // namespace gsnewgen
