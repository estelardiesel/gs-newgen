# GS-NEWGEN — static input channel and mux electrical design Rev M

## 1. Scope
Static DC voltage measurement only. No frequency, pulse capture, CAN protocol, coil actuation or continuity injection. All PCB components SMD and hand-solderable; no BGA/CSP/WLCSP/LGA/QFN/DFN/PowerPAK/TDSON or exposed-bottom-pad components.

## 2. Critical correction to Rev L mux logic
A 5V-powered CD74HC4067 is not automatically compatible with ESP32 3.3V GPIO: standard HC input VIH can be a fraction of VCC (commonly 0.7×VCC), so a 3.3V high may not meet the guaranteed VIH at 5V supply. Do not approve 5V HC mux controlled directly by ESP32.
For first prototype, evaluate mux powered at 3.3V so ESP32 logic levels are compatible. Analog signal at mux pins must stay within 0V to 3.3V under normal operation and safe fault conditions. Confirm exact chosen mux's analog input range, VIH/VIL, leakage and absolute maximum from its own datasheet.
A 3.3V-powered CD74HC4067 remains a candidate only after the analog input voltage is limited below its supply rails. If the mux requires 5V analog range, use an HCT-compatible control strategy or level translation, but do not improvise.

## 3. Revised 0–30V static divider study
For ADS8688 input range 0–5.12V and 3.3V mux, evaluate:
- R_TOP = 1.00MΩ, 0.1%, 0805.
- R_BOTTOM = 120kΩ, 0.1%, 0805.
- ADS8688 selected-channel input impedance = 1.00MΩ.
Effective lower resistance while selected: 120k || 1M = 107.143kΩ.
Loaded ratio = 107.143/(1000+107.143)=0.096774.
Input resistance while selected = 1.10714MΩ.
Nominal node voltage:
30V -> 2.903V
24V -> 2.323V
18.7V -> 1.810V
8.1V -> 0.784V
5.1V -> 0.494V
3.3V -> 0.319V
1.7V -> 0.165V
Ideal input-referred LSB in 0–5.12V ADC range = (5.12/65536)/0.096774 ≈0.807mV/LSB.
This is a topology study, not released. Check exact ADS input model, mux leakage, source impedance, resistor tolerances/tempco, settling, protection and calibration.

## 4. Mandatory fault containment per pin
Every connector pin has its own independent front end before the analog mux. No raw ECU pin or 24/30V node may be routed directly to mux or ADC.
Potential fault cases include:
- Top divider resistor open.
- Bottom divider resistor open.
- Either resistor shorted.
- Connector pin short to 30V, ground or reverse polarity.
- Instrument unpowered while ECU remains powered.
- Mux unpowered or 3.3V rail collapsing.
- ESD and cable transients.
A single 1M/120k divider is not fail-safe by itself. If R_BOTTOM opens, the 1MΩ ADC input may form a divider with R_TOP and allow the node to rise to about half the connector voltage, far beyond the 3.3V mux rail. If the mux/ADC is unpowered, protection diodes can back-power rails.
Therefore design independent fail-safe protection that limits the mux pin below its absolute maximum even under a single component fault and when instrument is unpowered. Evaluate low-leakage clamp/series network, redundant divider elements or a protected analog switch. Quantify clamp leakage because high impedance dividers are sensitive to microamp/nanoamp leakage. Do not choose clamp MPN until leakage at temperature and unpowered behavior are reviewed.
A fuse is not adequate for microamp-level divider faults. Do not assume ADS8688's ±20V input protection protects the mux or the 3.3V domain.

## 5. Multiplexer architecture
Two 16:1 mux banks plus a bank selector can provide up to 32 sequential static channels. Candidate CD74HC4067 package must be SOIC-24 gull-wing; verify orderable suffix and footprint. Prefer powering mux at 3.3V for direct ESP32 address control, subject to input range.
Do not tie two mux outputs together without an explicit isolation/bank-selection design. Provide one 2:1 analog selector or separate enable control with defined high-impedance inactive output, according to device datasheet.
Mux on-resistance, leakage and charge injection are part of the accuracy budget. With ~1MΩ source impedance, leakage is a major error term: e.g. 100nA leakage through 100kΩ source equivalent causes 10mV error. Select lower-leakage switch if required, or buffer each channel with a gull-wing op amp. A generic HC4067 may prove too leaky for high accuracy; it is a candidate for evaluation, not selected.
After changing channel, wait for measured settling. Use at least one dummy conversion if bench results show memory effect. Static scan rate can be slow; accuracy is more important than speed.

## 6. ADS8688 configuration
Use ADS8688IDBT TSSOP-38, 5V AVDD, 3.3V IOVDD, SPI. Configure selected channel to 0–5.12V for the revised 0–30V divider study. Do not configure ±10.24V by default because this reduces resolution for unipolar signals.
Verify input impedance and range behavior against TI datasheet and characterize with actual mux connected. Calibration is per channel and includes divider ratio, ADC gain/offset and mux path.
ADC input is never directly connected to raw 24/30V.

## 7. Ground and ECU reference
Use a dedicated verified ECU ground/reference lead. Do not assume chassis ground or sensor return is interchangeable. All voltage readings are relative to the verified ECU reference. Do not inject test current into ground pins in this version.
When instrument is powered off, no unintended current may flow from ECU pin through protection network into instrument rails or ESP32/ADC.

## 8. Bench test coupon
Before replicating 32 channels, make a small test coupon with:
- One protected input divider.
- One candidate mux channel.
- One ADS8688 channel.
- Test pads at connector input, divider node, mux output, ADC input, 3.3V and AGND.
Tests:
1. 0, 1.7, 3.3, 5.1, 8.1, 18.7, 24 and 30V calibrated DC inputs.
2. Compare input loading to a DMM with >10MΩ input.
3. Channel switching from 0V to 24V and 24V to 0V; measure settling and residual error.
4. Mux off-channel leakage with adjacent channels at 0V and 30V.
5. Divider top open, bottom open, top short and bottom short.
6. Instrument powered-off with 30V on input; measure backfeed into 3.3V/5V rails.
7. Input reverse polarity using current-limited source; verify no damage and safe leakage.
8. Repeat at temperature extremes intended for product.
9. Only accept if mux/ADC pin stays inside absolute maximum for every tested fault and measured error meets defined accuracy target.

## 9. Accuracy requirement still needed
A 16-bit ADC's code resolution is not system accuracy. Accuracy includes:
- ADC gain/offset/INL/noise/reference.
- Divider tolerance and tempco.
- Mux on resistance and leakage.
- PCB contamination and surface leakage at high impedance.
- ECU output source impedance.
- Protection clamp leakage.
- Calibration instrument uncertainty.
Do not advertise ±mV accuracy based on ideal LSB. Define allowed error after pin-specific ranges and benchmark tests.

## 10. Status
- Scope static DC only: confirmed.
- Mux at 5V directly controlled by ESP32: rejected unless logic compatibility is resolved.
- 3.3V mux and 1M/120k divider: candidate study only.
- Per-pin fail-safe protection including unpowered state: mandatory and not yet designed.
- CD74HC4067 SOIC-24: candidate only; leakage may disqualify.
- ADS8688: candidate only.
- No final BOM, no schematic release, no fabrication, no ECU connection.


## Status update
This revision is superseded for mux and divider selection by `hardware/design/LOW_LEAKAGE_MUX_AND_HIGH_IMPEDANCE_INPUT_REV_P.md`. CD74HC4067 and the 1MΩ/120kΩ divider are no longer preferred candidates. Retain this file only as historical design review.
