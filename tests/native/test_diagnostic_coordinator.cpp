#include <cassert>
#include "../../firmware/include/diagnostic_coordinator.h"

class Reader : public gsnewgen::IChannelReader {
public:
  gsnewgen::Ads8688Status read(uint8_t d, uint8_t c, gsnewgen::Ads8688Sample& s) override {
    s.rawCode = static_cast<uint16_t>(d * 8 + c);
    s.status = gsnewgen::Ads8688Status::OK;
    return gsnewgen::Ads8688Status::OK;
  }
};

static void makeReady(gsnewgen::DiagnosticHealth& h) {
  h.beginCheck();
  for (uint8_t d = 0; d < gsnewgen::ADS8688_COUNT; ++d) h.markDeviceChecked(d, true);
  h.finishCheck(true, true, true);
}

int main() {
  using namespace gsnewgen;
  DiagnosticHealth health;
  AcquisitionManager acquisition;
  DiagnosticCoordinator app(health, acquisition);
  Reader reader;

  assert(!app.beginScan(0)); // blocked before successful internal checks
  makeReady(health);
  assert(app.beginScan(10));
  assert(!app.operatorReady()); // busy while scanning

  bool completed = false;
  for (uint8_t i = 0; i < PHYSICAL_INPUTS; ++i)
    completed = app.serviceScan(10 + i, reader) || completed;
  assert(completed);
  assert(app.latestSnapshot().valid);
  assert(app.operatorReady());

  assert(app.beginScan(100));
  app.invalidateOnRuntimeFault();
  assert(!app.serviceScan(101, reader));
  assert(!app.latestSnapshot().valid);
  assert(!app.beginScan(102));
  return 0;
}
