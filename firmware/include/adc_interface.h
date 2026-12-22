#pragma once
#include <stdint.h>

namespace gsnewgen {
enum class AdcStatus : uint8_t { OK, NOT_INITIALIZED, BUS_ERROR, OUT_OF_RANGE };
struct AdcSample { uint16_t rawCode; float adcVolts; AdcStatus status; };

// Hardware-independent contract. Concrete driver will be added only after
// ADC/front-end schematic and exact parts are approved and bench-tested.
class IAdc {
public:
  virtual ~IAdc() = default;
  virtual bool begin() = 0;
  virtual AdcSample read(uint8_t channel) = 0;
};
} // namespace gsnewgen
