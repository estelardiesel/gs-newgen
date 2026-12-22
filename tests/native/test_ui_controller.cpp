#include <cassert>
#include "../../firmware/include/ui_controller.h"

int main() {
  using namespace gsnewgen;
  UiController ui;
  assert(ui.screen() == UiScreen::HOME);
  ui.onButton(UiButton::START);
  assert(ui.screen() == UiScreen::HOME); // cannot start before health gate
  ui.setScanAllowed(true);
  ui.onButton(UiButton::START);
  assert(ui.screen() == UiScreen::SCANNING);
  ui.updateProgress(25, 50);
  assert(ui.scanProgress() == 50);
  ui.onButton(UiButton::CONFIRM);
  assert(ui.screen() == UiScreen::SCANNING); // no navigation during scan
  ui.scanCompleted(true);
  assert(ui.screen() == UiScreen::RESULTS);
  assert(ui.scanProgress() == 100);
  ui.onButton(UiButton::NEXT);
  assert(ui.page() == 1);
  ui.onButton(UiButton::BACK);
  assert(ui.screen() == UiScreen::HOME);
  ui.onButton(UiButton::START);
  assert(ui.screen() == UiScreen::SCANNING);
  ui.scanFailed();
  assert(ui.screen() == UiScreen::FAULT);
  ui.onButton(UiButton::BACK);
  assert(ui.screen() == UiScreen::HOME);
  ui.returnHomeAfterHealthFailure();
  assert(ui.screen() == UiScreen::FAULT);
  ui.onButton(UiButton::START);
  assert(ui.screen() == UiScreen::FAULT);
  return 0;
}
