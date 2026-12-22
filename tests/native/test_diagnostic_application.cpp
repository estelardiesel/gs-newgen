#include <cassert>
#include <cstring>
#include "../../firmware/include/diagnostic_application.h"
#include "../../firmware/include/simulated_ads8688_bus.h"

using namespace gsnewgen;
class FakeReader : public IChannelReader {
public:
  Ads8688Status read(uint8_t d,uint8_t c,Ads8688Sample& s) override {
    s.rawCode=static_cast<uint16_t>(0x1000u+d*0x100u+c*0x10u);
    s.status=Ads8688Status::OK;
    return Ads8688Status::OK;
  }
};
int main() {
  DiagnosticHealth health;
  AcquisitionManager acquisition;
  DiagnosticCoordinator coordinator(health, acquisition);
  UiController ui;
  DiagnosticApplication app(coordinator, acquisition, ui);
  FakeReader reader;

  assert(!app.startFromOperator(100));
  health.beginCheck();
  for(uint8_t d=0;d<ADS8688_COUNT;++d) health.markDeviceChecked(d,true);
  health.finishCheck(true,true,true);
  assert(app.startFromOperator(100));
  assert(ui.screen()==UiScreen::SCANNING);

  bool complete=false;
  for(uint8_t i=0;i<PHYSICAL_INPUTS;++i)
    complete=app.service(100+i*10,reader)||complete;
  assert(complete);
  assert(ui.screen()==UiScreen::RESULTS);
  assert(ui.scanProgress()==100);
  assert(app.currentPageRows()==8);

  Calibration cal{1.0f,0.0f};
  auto row=app.channelForCurrentPage(0,cal,true);
  assert(std::strcmp(row.label,"PINO 01")==0);
  assert(row.state==DisplayReadingState::VALID);
  ui.onButton(UiButton::NEXT);
  assert(ui.page()==1);
  assert(app.currentPageRows()==8);

  ui.onButton(UiButton::BACK);
  assert(ui.screen()==UiScreen::HOME);
  return 0;
}
