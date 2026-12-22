# TFT purchase candidate — MSP3521 (AliExpress) — conditional selection

## Preferred candidate
3.5-inch TFT module, SKU/model MSP3521, ILI9488 controller, 480 × 320, 4-wire SPI, without touch.

The MSP3521 designation is documented by LCDWiki as the no-touch version; MSP3520 is the touch version. Both share the ILI9488/480×320/SPI family specification. Reference: https://www.lcdwiki.com/3.5inch_SPI_Module_ILI9488_SKU%3AMSP3520

## Purchase instruction
Search AliExpress for:
"MSP3521 3.5 inch ILI9488 SPI 480x320 no touch"

Do not order a listing merely because its title says "ILI9488 3.5 SPI". Confirm in the seller's variant selector and actual photos:
- MSP3521 / without touch (not MSP3520 touch version);
- controller ILI9488;
- 480 × 320;
- 4-wire SPI display interface;
- 3.3 V logic level (not 5 V logic);
- pin labels/pinout matching VCC, GND, CS, RESET, DC/RS, SDI/MOSI, SCK, LED, optional SDO/MISO;
- exact module dimensions and connector spacing;
- backlight supply and current;
- whether SD-card and touch circuitry are present on the PCB; unused functions will not be connected.

## Known family specifications (verify seller revision)
- 3.5-inch diagonal.
- 480 × 320 pixels.
- ILI9488 controller.
- 4-wire SPI.
- Active area 48.96 × 73.44 mm.
- PCB outline 56.34 × 98 mm.
- Logic I/O 3.3 V TTL.
- Some variants accept 3.3–5 V at VCC; this does NOT mean logic pins are 5 V tolerant.

## Engineering caveats
- ILI9488 in 4-wire SPI uses 18-bit pixel transfer; full-screen updates are relatively bandwidth-heavy. Use partial redraws and keep UI rendering non-blocking so the 50-point acquisition deadline is preserved.
- Do not assume the module's LED pin is a bare LED input or can be driven directly by an ESP32 GPIO. Verify onboard resistor/driver and backlight current. Plan a transistor driver/PWM on the main PCB if required.
- The currently configured TFT_eSPI ILI9488 build is only a software demo target until the received module is electrically checked.
- Do not freeze PCB connector footprint/GPIOs until the physical sample is received and tested.

## Bench acceptance before PCB freeze
1. Photograph front/back and record exact board revision.
2. Verify VCC and logic voltage requirements.
3. Measure backlight current and identify LED pin circuit.
4. Verify pin order/spacing and mechanical outline.
5. Initialize with ESP32 over SPI; test rotation, color order, fonts and partial updates.
6. Run display refresh while simulating ADC scan load; verify scan deadline remains <=2 s.
7. Record actual SPI clock stable without artifacts.

## Status
Preferred purchase candidate only. Not yet purchased, received, or electrically approved.
