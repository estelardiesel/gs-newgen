#pragma once
#include <stdint.h>

namespace gsnewgen {

// Agendador lógico de varredura. Não acessa ADC ou GPIO diretamente.
// O serviço de aquisição chama next() e fornece a leitura do canal retornado.
class ScanScheduler {
public:
  static constexpr uint8_t CHANNEL_COUNT = 36;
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
