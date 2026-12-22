#pragma once
#include <stdint.h>
#include "ads8688_board_config.h"

namespace gsnewgen {
static constexpr uint8_t UI_ROWS_PER_PAGE = 8;
static constexpr uint8_t UI_PAGE_COUNT =
    static_cast<uint8_t>((PHYSICAL_INPUTS + UI_ROWS_PER_PAGE - 1) / UI_ROWS_PER_PAGE);

class ChannelPager {
public:
  ChannelPager() : page_(0) {}
  uint8_t page() const { return page_; }
  uint8_t pageCount() const { return UI_PAGE_COUNT; }
  uint8_t firstIndex() const { return static_cast<uint8_t>(page_ * UI_ROWS_PER_PAGE); }
  uint8_t rowCount() const {
    const uint8_t remaining = static_cast<uint8_t>(PHYSICAL_INPUTS - firstIndex());
    return remaining < UI_ROWS_PER_PAGE ? remaining : UI_ROWS_PER_PAGE;
  }
  uint8_t logicalIndex(uint8_t row) const {
    return row < rowCount() ? static_cast<uint8_t>(firstIndex() + row) : PHYSICAL_INPUTS;
  }
  void next() { if (page_ + 1 < UI_PAGE_COUNT) ++page_; }
  void previous() { if (page_ > 0) --page_; }
  void first() { page_ = 0; }
  void last() { page_ = UI_PAGE_COUNT - 1; }
private:
  uint8_t page_;
};
} // namespace gsnewgen
