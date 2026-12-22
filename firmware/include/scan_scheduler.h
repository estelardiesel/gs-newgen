#pragma once
#include <stdint.h>
namespace gsnewgen {
// Varredura lógica de 50 entradas independentes: pinos 01–46 + CH + CL + A + B.
// Índices internos 0–45 representam pinos 01–46; 46=CH, 47=CL, 48=A, 49=B.
class ScanScheduler {
public:
  static constexpr uint8_t CHANNEL_COUNT = 50;
  ScanScheduler() : current_(0), sequence_(0) {}
  uint8_t next() {
    const uint8_t selected = current_;
    current_ = (current_ + 1) % CHANNEL_COUNT;
    if (current_ == 0) ++sequence_;
    return selected;
  }
  uint32_t sequence() const { return sequence_; }
  void reset() { current_ = 0; sequence_ = 0; }
private:
  uint8_t current_;
  uint32_t sequence_;
};
} // namespace gsnewgen
