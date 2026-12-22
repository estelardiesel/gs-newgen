#pragma once
#include <stdint.h>
#include "channel_pager.h"

namespace gsnewgen {
enum class UiScreen : uint8_t { HOME, SCANNING, RESULTS, FAULT, INFO };
enum class UiButton : uint8_t { NONE, START, NEXT, BACK, CONFIRM };

class UiController {
public:
  UiController() : screen_(UiScreen::HOME), pager_(), scanProgress_(0), scanAllowed_(false) {}

  UiScreen screen() const { return screen_; }
  uint8_t page() const { return pager_.page(); }
  uint8_t pageCount() const { return pager_.pageCount(); }
  uint8_t scanProgress() const { return scanProgress_; }

  void setScanAllowed(bool allowed) { scanAllowed_ = allowed; }

  void onButton(UiButton button) {
    switch (button) {
      case UiButton::START:
        if (scanAllowed_ && screen_ != UiScreen::SCANNING) {
          screen_ = UiScreen::SCANNING;
          scanProgress_ = 0;
          pager_.first();
        }
        break;
      case UiButton::NEXT:
        if (screen_ == UiScreen::RESULTS) pager_.next();
        break;
      case UiButton::BACK:
        if (screen_ == UiScreen::RESULTS || screen_ == UiScreen::INFO ||
            screen_ == UiScreen::FAULT) screen_ = UiScreen::HOME;
        else if (screen_ == UiScreen::SCANNING) screen_ = UiScreen::HOME;
        break;
      case UiButton::CONFIRM:
        if (screen_ != UiScreen::SCANNING) screen_ = UiScreen::INFO;
        break;
      case UiButton::NONE:
        break;
    }
  }

  void updateProgress(uint8_t completed, uint8_t total) {
    if (screen_ != UiScreen::SCANNING || total == 0) return;
    scanProgress_ = completed >= total ? 100 :
        static_cast<uint8_t>((static_cast<uint16_t>(completed) * 100u) / total);
  }

  void scanCompleted(bool snapshotValid) {
    if (screen_ != UiScreen::SCANNING) return;
    if (snapshotValid) {
      scanProgress_ = 100;
      pager_.first();
      screen_ = UiScreen::RESULTS;
    } else {
      scanProgress_ = 0;
      screen_ = UiScreen::FAULT;
    }
  }

  void scanFailed() {
    if (screen_ == UiScreen::SCANNING) {
      scanProgress_ = 0;
      screen_ = UiScreen::FAULT;
    }
  }

  void returnHomeAfterHealthFailure() {
    scanAllowed_ = false;
    scanProgress_ = 0;
    screen_ = UiScreen::FAULT;
  }

private:
  UiScreen screen_;
  ChannelPager pager_;
  uint8_t scanProgress_;
  bool scanAllowed_;
};
} // namespace gsnewgen
