#pragma once
#include <stdint.h>
#include "acquisition_manager.h"
#include "diagnostic_health.h"

namespace gsnewgen {

// Application-level coordinator. Startup checks are supplied by the board
// layer; this class never exposes technical self-test details to the UI.
class DiagnosticCoordinator {
public:
  DiagnosticCoordinator(DiagnosticHealth& health, AcquisitionManager& acquisition)
      : health_(health), acquisition_(acquisition) {}

  bool beginScan(uint32_t nowMs) {
    if (!health_.diagnosticsAllowed()) return false;
    return acquisition_.start(nowMs);
  }

  bool serviceScan(uint32_t nowMs, IChannelReader& reader) {
    if (!health_.diagnosticsAllowed()) {
      acquisition_.abortScan();
      return false;
    }
    return acquisition_.step(nowMs, reader);
  }

  void invalidateOnRuntimeFault() {
    acquisition_.abortScan();
    health_.beginCheck();
  }

  bool operatorReady() const {
    return health_.diagnosticsAllowed() && !acquisition_.busy();
  }

  const ScanSnapshot& latestSnapshot() const { return acquisition_.snapshot(); }

private:
  DiagnosticHealth& health_;
  AcquisitionManager& acquisition_;
};

} // namespace gsnewgen
