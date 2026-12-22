#pragma once
#include <stdint.h>
#include "ads8688_board_config.h"
#include "ads8688_driver.h"

namespace gsnewgen {
enum class ChannelValidity : uint8_t { NOT_READ, VALID, READ_ERROR };
struct ChannelReading {
  uint16_t rawCode;
  ChannelValidity validity;
};
struct ScanSnapshot {
  ChannelReading channels[PHYSICAL_INPUTS];
  uint32_t sequence;
  uint32_t startedAtMs;
  uint32_t completedAtMs;
  bool complete;
  bool valid;
};

class IChannelReader {
public:
  virtual ~IChannelReader() = default;
  virtual Ads8688Status read(uint8_t device, uint8_t channel,
                             Ads8688Sample& sample) = 0;
};

// Incremental manager: call start() then step() repeatedly from the main loop.
// A snapshot is published only when all 50 inputs were read successfully
// within the 2 s deadline. Partial scans are never marked valid.
class AcquisitionManager {
public:
  AcquisitionManager()
      : active_(false), nextInput_(0), sequence_(0), deadlineMs_(FULL_SCAN_DEADLINE_MS) {
    clearSnapshot(published_);
    clearSnapshot(working_);
  }

  bool start(uint32_t nowMs) {
    if (active_) return false;
    clearSnapshot(working_);
    clearSnapshot(published_); // never expose a previous scan as current while a new scan runs
    working_.sequence = ++sequence_;
    working_.startedAtMs = nowMs;
    nextInput_ = 0;
    active_ = true;
    return true;
  }

  // Returns true only when a complete scan has been published.
  bool step(uint32_t nowMs, IChannelReader& reader) {
    if (!active_) return false;
    if (static_cast<uint32_t>(nowMs - working_.startedAtMs) > deadlineMs_) {
      abortScan();
      return false;
    }

    const AdcChannelAddress address = mapInputToAdc(nextInput_);
    Ads8688Sample sample{};
    const Ads8688Status status = reader.read(address.device, address.channel, sample);
    if (status != Ads8688Status::OK) {
      working_.channels[nextInput_].validity = ChannelValidity::READ_ERROR;
      abortScan();
      return false;
    }

    working_.channels[nextInput_].rawCode = sample.rawCode;
    working_.channels[nextInput_].validity = ChannelValidity::VALID;
    ++nextInput_;

    if (nextInput_ == PHYSICAL_INPUTS) {
      working_.completedAtMs = nowMs;
      working_.complete = true;
      working_.valid = true;
      published_ = working_;
      active_ = false;
      return true;
    }
    return false;
  }

  void abortScan() {
    active_ = false;
    working_.complete = false;
    working_.valid = false;
  }

  bool busy() const { return active_; }
  uint8_t inputsRead() const { return nextInput_; }
  const ScanSnapshot& snapshot() const { return published_; }

private:
  static void clearSnapshot(ScanSnapshot& s) {
    for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i) {
      s.channels[i].rawCode = 0;
      s.channels[i].validity = ChannelValidity::NOT_READ;
    }
    s.sequence = 0;
    s.startedAtMs = 0;
    s.completedAtMs = 0;
    s.complete = false;
    s.valid = false;
  }

  bool active_;
  uint8_t nextInput_;
  uint32_t sequence_;
  uint32_t deadlineMs_;
  ScanSnapshot published_;
  ScanSnapshot working_;
};
} // namespace gsnewgen
