#pragma once
#include <stdint.h>

namespace gsnewgen {
enum class Ads8688Status : uint8_t { OK, NOT_INITIALIZED, SPI_ERROR, INVALID_CHANNEL, TIMEOUT };
struct Ads8688Sample { uint16_t rawCode; float adcVolts; Ads8688Status status; };

// Protocol implementation is intentionally pending datasheet-reviewed command
// definitions and bench validation. This interface prevents UI/diagnostics from
// depending on low-level SPI details.
class IAds8688 {
public:
  virtual ~IAds8688() = default;
  virtual bool begin() = 0;
  virtual Ads8688Sample readChannel(uint8_t device, uint8_t channel) = 0;
};
} // namespace gsnewgen
