#pragma once
#include <stdint.h>
#include "diagnostic_coordinator.h"
#include "ui_controller.h"
#include "channel_display_model.h"

namespace gsnewgen {

// Application glue between internal diagnostic flow and the presentation model.
// Rendering and GPIO sampling remain platform-specific.
class DiagnosticApplication {
public:
  DiagnosticApplication(DiagnosticCoordinator& coordinator,
                        AcquisitionManager& acquisition,
                        UiController& ui)
      : coordinator_(coordinator), acquisition_(acquisition), ui_(ui) {}

  bool startFromOperator(uint32_t nowMs) {
    ui_.setScanAllowed(coordinator_.operatorReady());
    if (!coordinator_.beginScan(nowMs)) return false;
    ui_.onButton(UiButton::START);
    return true;
  }

  // Call repeatedly from the main loop. One ADC channel is serviced per call.
  bool service(uint32_t nowMs, IChannelReader& reader) {
    if (ui_.screen() != UiScreen::SCANNING) return false;
    const bool completed = coordinator_.serviceScan(nowMs, reader);
    if (completed) {
      ui_.scanCompleted(coordinator_.latestSnapshot().valid);
      return true;
    }
    if (!acquisition_.busy()) {
      ui_.scanFailed();
      return false;
    }
    ui_.updateProgress(acquisition_.inputsRead(), PHYSICAL_INPUTS);
    return false;
  }

  void onButton(UiButton button) {
    // START must be routed through startFromOperator(millis()) so the
    // acquisition deadline always uses a real monotonic platform timestamp.
    if (button == UiButton::START) return;
    ui_.onButton(button);
  }

  void onRuntimeFault() {
    coordinator_.invalidateOnRuntimeFault();
    ui_.returnHomeAfterHealthFailure();
  }

  DisplayChannel channelForCurrentPage(uint8_t row,
                                       const Calibration& calibration,
                                       bool calibrated) const {
    const ScanSnapshot& snapshot = coordinator_.latestSnapshot();
    const uint8_t index = static_cast<uint8_t>(
        (ui_.page() * UI_ROWS_PER_PAGE) + row);
    if (row >= currentPageRows() || index >= PHYSICAL_INPUTS) {
      DisplayChannel empty{};
      empty.state = DisplayReadingState::UNAVAILABLE;
      return empty;
    }
    return makeDisplayChannel(index, snapshot, calibration, calibrated);
  }

  uint8_t currentPageRows() const {
    const uint8_t first = static_cast<uint8_t>(ui_.page() * UI_ROWS_PER_PAGE);
    const uint8_t remaining = static_cast<uint8_t>(PHYSICAL_INPUTS - first);
    return remaining < UI_ROWS_PER_PAGE ? remaining : UI_ROWS_PER_PAGE;
  }

private:
  DiagnosticCoordinator& coordinator_;
  AcquisitionManager& acquisition_;
  UiController& ui_;
};

} // namespace gsnewgen
