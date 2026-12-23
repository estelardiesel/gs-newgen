# GS-NEWGEN — Rev Q1: one-bank electrical connection specification

This document turns the Rev Q architecture into a pin-level prototype wiring plan. It is not a released schematic. Use only the SOIC/TSSOP/SOT-23 gull-wing packages specified below.

## A. One acquisition bank

### A1. Eight identical pin input front ends
For each input PIN_IN[n], n=1..8:
- PIN_IN[n] → R_TOP_A[n] 5.1MΩ 1% 1206 → R_TOP_B[n] 5.1MΩ 1% 1206 → node DIV[n].
- DIV[n] → R_BOTTOM_A[n] 470kΩ 1% → ECU_REF.
- DIV[n] → R_BOTTOM_B[n] 470kΩ 1% → ECU_REF.
- DIV[n] → ADG1208 S[n].
- Place a test pad at PIN_IN[1] and DIV[1]; optional test pads at all eight DIV nodes on coupon.
- The lower resistors return to the same verified ECU reference used by the DMM. Do not tie to a guessed chassis or logic ground.
- No protection clamp is finalized. Leave a footprint position only after protection leakage, reverse voltage and transient coordination are calculated. Do not add an ordinary TVS directly at DIV[n]; leakage may dominate.
- Keep the divider clean and dry. High-value resistors need spacing/clean flux removal and guarded routing where practical.

Nominal values:
R_TOP = 10.2MΩ; R_BOTTOM = 235kΩ.
K = 235k / (10.2M + 235k) = 0.0225208.
R_IN = 10.435MΩ.
R_TH at DIV = 10.2MΩ || 235kΩ ≈ 229.7kΩ.
VIN 30V gives DIV ≈0.6756V; VIN 24V gives ≈0.5405V.
These calculations exclude resistor tolerances and mux leakage.

### A2. ADG1208 — SOIC-16 pin map
Use the ADG1208 SOIC-16 top-view pin map from ADI datasheet Rev E:
- Pin 1 A0 ← ESP32 GPIO_MUX_A0.
- Pin 2 EN ← common MUX_EN, active HIGH. Fit 100kΩ pulldown to GND so all muxes are disabled during reset.
- Pin 3 VSS → AGND (0V).
- Pins 4–7 S1–S4 ← DIV[1]–DIV[4].
- Pin 8 D → OPA2320 non-inverting input for this bank.
- Pins 9–12 S8–S5 ← DIV[8]–DIV[5] respectively.
- Pin 13 VDD → +12V_MUX.
- Pin 14 GND → AGND.
- Pin 15 A2 ← ESP32 GPIO_MUX_A2.
- Pin 16 A1 ← ESP32 GPIO_MUX_A1.
- Place 100nF ceramic bypass directly between pins 13 and 14; add local 1uF nearby.
- A0/A1/A2 are shared across all six ADG1208 banks.
- All six EN pins share MUX_EN; EN is active high. Keep MUX_EN low until +12V_MUX is stable and firmware has initialized.
- Address truth table: A2 A1 A0 = 000 selects S1; 001 S2; 010 S3; 011 S4; 100 S5; 101 S6; 110 S7; 111 S8.
- Do not use LFCSP. SOIC-16 is allowed and manually solderable.

### A3. OPA2320AIDR — SOIC-8 dual buffer pin map
Use one OPA2320 dual package for two independent mux banks:
- Pin 8 V+ → +3V3_A (or clean +3V3 after supply-noise test).
- Pin 4 V− → AGND.
- Channel A: pin 3 +IN_A ← ADG1208 bank 1 D; pin 2 −IN_A tied to pin 1 OUT_A; pin 1 OUT_A → ADS8688 AIN0 through optional 0Ω/47Ω footprint.
- Channel B: pin 5 +IN_B ← ADG1208 bank 2 D; pin 6 −IN_B tied to pin 7 OUT_B; pin 7 OUT_B → ADS8688 AIN1 through optional 0Ω/47Ω footprint.
- 100nF bypass directly between pins 8 and 4.
- Repeat for U_BUF2 (banks 3/4 to AIN2/AIN3) and U_BUF3 (banks 5/6 to AIN4/AIN5).
- OPA2320 is unity-gain stable, RRIO, 1.8–5.5V supply, max input bias 0.9pA and max offset 150µV at 25°C per TI datasheet Rev F.
- Use the 3.3V rail only after confirming the ESP32/TFT current budget and analog noise. A separate quiet 3V3_A ferrite/RC branch may be evaluated; do not create a ground split without a controlled connection.

### A4. ADS8688 — analog and digital connection concept
- AIN0..AIN5 ← six OPA2320 buffer outputs.
- AIN6/AIN7: do not leave floating. Terminate or configure exactly as TI datasheet recommends for unused channels; document selected approach in schematic.
- AVDD → +5V_A; IOVDD → +3V3.
- AGND and DGND follow TI recommended grounding/layout; join at the ADC's designated reference point. Do not route ECU line 30/line 15 current through AGND.
- SPI: ESP32 SCLK→SCLK, MOSI→SDI, MISO←SDO, GPIO→CS. RESET, CONVST, DAISY and RANGE/ALARM functions must be connected/strapped exactly per the chosen ADS8688 operating mode and TI datasheet; do not leave digital control pins floating.
- Configure AIN0..AIN5 for unipolar 0–5.12V range.
- Use internal 4.096V reference initially and the exact REFIO bypass capacitor network from TI datasheet.
- Put 100nF + 1uF AVDD bypass and 100nF IOVDD bypass close to the IC.
- ADC's ±20V input overvoltage protection does not replace the external per-pin divider or cable transient protection.

## B. Six-bank channel assignment
Bank 1 → ADC AIN0 → logical channels 1–8.
Bank 2 → ADC AIN1 → logical channels 9–16.
Bank 3 → ADC AIN2 → logical channels 17–24.
Bank 4 → ADC AIN3 → logical channels 25–32.
Bank 5 → ADC AIN4 → logical channels 33–40.
Bank 6 → ADC AIN5 → logical channels 41–48.
The three address lines are common. At each address setting, the six muxes connect one signal from each bank to its own buffer/ADC input. The ADS8688 then scans six inputs. This is not a common analog output bus.
Physical connector pin-to-logical channel mapping is loaded from the GS1_HW or GS2_HW table. Do not assume logical channel 1 equals physical pin 1 until connector orientation and mapping have been verified.

## C. +12V_MUX rail
The ADG1208 is specified for single-supply operation at VDD=12V ±10%, VSS=0V. The +12V_MUX rail is internal to the instrument and must be derived from VIN_PROT, not the ECU 24V output.
Candidate regulator: LMR51606 in SOT-23-6, already used as a project regulator candidate elsewhere. A separate instance may be used for +12V_MUX. Verify exact version, VIN rating, output range, minimum on-time, light-load behavior, thermal conditions and layout against the datasheet before release.
For a 0.6V feedback reference, a nominal divider candidate is R_TOP=190kΩ and R_BOTTOM=10.0kΩ, yielding 12.0V. This is only a first-pass value; use the exact regulator reference and bias-current specifications for final calculation.
Provide input capacitor(s) rated above VIN_PROT transient clamp, bootstrap capacitor per regulator datasheet, output ceramic capacitance per stability requirements, and an inductor sized for 24–30V to 12V at the actual mux load. Do not copy the 8V rail inductor blindly.
Use +12V_MUX power-good or a supervisor/ESP32 ADC check to hold MUX_EN low until the rail is valid. If 12V is absent, the scan must be inhibited.

## D. Coupon layout and manual assembly
- One ADG1208 SOIC-16, one OPA2320 SOIC-8, one ADS8688 TSSOP-38, eight divider channels.
- 0805/1206 passive footprints, no QFN/DFN/LGA/BGA/CSP or bottom-pad-only parts.
- Leave 1.27mm or wider test-point spacing where practical and clearly label pads.
- Keep the 10.2MΩ divider upper chains away from switching nodes, SPI clock and TFT backlight traces.
- Route high-impedance DIV nodes short, clean and guarded by AGND copper where practical without adding parasitic capacitance that harms settling.
- Separate VIN/12V buck switch node and ECU line 30/15 power routing from analog input network.
- Clean flux thoroughly; high impedance nodes are sensitive to contamination.
- Use large, visible reference designators and pin-1 markings for hand assembly.

## E. Coupon validation gates
1. Visual inspection and resistance check of all divider networks before applying voltage.
2. Power +12V_MUX, 5V_A and 3V3 with current-limited bench supplies; confirm no unexpected current.
3. Verify MUX_EN defaults low during ESP32 reset and 12V ramp.
4. Apply 0–30V calibrated DC to one input at a time; compare DMM and ADC results.
5. Set all seven unselected channels to mixed divider-node levels while selected channel is measured; quantify ADG1208 leakage interaction.
6. Repeat leakage test at warm board temperature up to the intended product environment.
7. Test address transitions and settling; determine fixed wait and sample-discard strategy.
8. Test each resistor open/short individually; verify no analog input exceeds mux/op-amp/ADC absolute maximums.
9. Power down instrument with up to 30V still on a connector pin; check backfeed into 12V, 5V, 3V3 and ESP32 rails.
10. Test reverse input and cable transient protection only after the protection network is designed.
11. Only after the one-bank coupon passes should the design be expanded to six banks.

## F. Important safety boundary
This coupon is initially tested with a current-limited laboratory source and DMM, not with a live GS module. No ECU connection until the complete input protection, reference-ground method, power sequencing and harness pinout are reviewed and bench-validated.
