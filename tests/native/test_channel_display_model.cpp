#include <cassert>
#include <cstring>
#include "../../firmware/include/channel_display_model.h"

int main() {
  using namespace gsnewgen;
  char label[12];
  assert(formatChannelLabel(0, label, sizeof(label)) && std::strcmp(label, "PINO 01") == 0);
  assert(formatChannelLabel(45, label, sizeof(label)) && std::strcmp(label, "PINO 46") == 0);
  assert(formatChannelLabel(46, label, sizeof(label)) && std::strcmp(label, "CH") == 0);
  assert(formatChannelLabel(47, label, sizeof(label)) && std::strcmp(label, "CL") == 0);
  assert(formatChannelLabel(48, label, sizeof(label)) && std::strcmp(label, "A") == 0);
  assert(formatChannelLabel(49, label, sizeof(label)) && std::strcmp(label, "B") == 0);
  assert(!formatChannelLabel(50, label, sizeof(label)));

  ScanSnapshot snapshot{};
  snapshot.valid = true;
  snapshot.complete = true;
  for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i)
    snapshot.channels[i].validity = ChannelValidity::VALID;

  Calibration cal{1.0f, 0.0f};
  auto row = makeDisplayChannel(0, snapshot, cal, false);
  assert(row.state == DisplayReadingState::UNCALIBRATED);
  assert(std::strcmp(row.voltage, "--.- V") == 0);

  // Synthetic code selected to produce a valid in-range display voltage.
  snapshot.channels[0].rawCode = 10000;
  row = makeDisplayChannel(0, snapshot, cal, true);
  assert(row.state == DisplayReadingState::VALID);
  assert(std::strstr(row.voltage, " V") != nullptr);

  snapshot.valid = false;
  row = makeDisplayChannel(0, snapshot, cal, true);
  assert(row.state == DisplayReadingState::UNAVAILABLE);
  return 0;
}
