#include <cassert>
#include "../../firmware/include/physical_button_map.h"

int main() {
  using namespace gsnewgen;
  assert(toUiButton(PhysicalButtonRole::BACK) == UiButton::BACK);
  assert(toUiButton(PhysicalButtonRole::NEXT) == UiButton::NEXT);
  assert(toUiButton(PhysicalButtonRole::CONFIRM) == UiButton::CONFIRM);
  assert(toUiButton(PhysicalButtonRole::START_TEST) == UiButton::START);
  return 0;
}
