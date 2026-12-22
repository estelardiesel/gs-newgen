# KiCad capture preparation — ADS8688IDBT

## Deliverables
- `hardware/kicad/symbols/ADS8688IDBT.lib`: legacy KiCad symbol library importable in KiCad Symbol Editor.
- `hardware/design/ADS8688IDBT_PIN_MAP.csv`: auditable pin-number/name/type table.
- `tools/validate_ads8688_pinmap.py`: checks complete 1..38 pin coverage and critical pin assignments.

## Important symbol-library note
The symbol file is a capture aid, not a manufacturer-certified library. Before assigning a footprint or manufacturing:
1. Open/import the .lib in the installed KiCad version.
2. Run ERC after placing it in the schematic.
3. Compare every pin number and package orientation against TI datasheet SBAS582C, DBT package drawing.
4. Compare the TSSOP-38 land pattern against TI package drawing / IPC footprint calculator.
5. Confirm pin 35 DNC has no wire, label, power symbol or copper connection.
6. Verify that the ADS8688 symbol—not ADS8684—is used. ADS8684 has NC at pins 12–15 and is not interchangeable in this symbol.

## Electrical notes
- ADS8688 is 8-channel single-ended, 16-bit, 500-kSPS aggregate-throughput ADC with integrated input front ends and 1-MΩ constant resistive input impedance.
- Each channel uses the paired AINnP/AINnGND pins; follow the TI recommended connection and do not arbitrarily tie each pair to digital ground.
- AUX_IN/AUX_GND are auxiliary input pins, not an additional primary channel.
- AVDD and DVDD are separate supplies.
- REFSEL_N low enables internal reference; follow the TI reference capacitor and decoupling network.
- This symbol deliberately names active-low signals with _N suffix to avoid font/overbar ambiguity.

## Next KiCad action
Create a pilot schematic sheet with U1, J1 (eight signal inputs), J2 (regulated 5 V / 3.3 V / GND input), J3 (SPI/control), and accessible SMD test pads. Values for the 0–28 V analog protection/divider network remain TBD pending the system input impedance/current budget and transient envelope.
