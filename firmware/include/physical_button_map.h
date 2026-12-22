#pragma once
#include "offline_mode.h"
#include "ui_controller.h"

namespace gsnewgen {
inline UiButton toUiButton(PhysicalButtonRole role) {
  switch (role) {
    case PhysicalButtonRole::BACK: return UiButton::BACK;
    case PhysicalButtonRole::NEXT: return UiButton::NEXT;
    case PhysicalButtonRole::CONFIRM: return UiButton::CONFIRM;
    case PhysicalButtonRole::START_TEST: return UiButton::START;
  }
  return UiButton::NONE;
}
}
