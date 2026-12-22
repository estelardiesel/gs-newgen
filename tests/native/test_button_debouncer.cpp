#include <cassert>
#include "../../firmware/include/button_debouncer.h"
int main() {
  using namespace gsnewgen;
  ButtonDebouncer b(35);
  b.update(false,0);
  assert(!b.pressedEvent());
  b.update(true,10);
  assert(!b.pressedEvent());
  b.update(true,30);
  assert(!b.pressedEvent());
  b.update(true,45);
  assert(b.pressedEvent() && b.isPressed());
  b.update(true,46);
  assert(!b.pressedEvent());
  b.update(false,50);
  b.update(false,90);
  assert(!b.isPressed());
  return 0;
}
