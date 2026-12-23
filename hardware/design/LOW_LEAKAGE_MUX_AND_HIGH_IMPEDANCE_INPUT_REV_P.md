# GS-NEWGEN — Rev P: low-leakage 48-channel acquisition and DMM-like input impedance

## 1. Design intent and fixed constraints
This revision supersedes the CD74HC4067 and 1MΩ/120kΩ front-end candidates in Rev M and Rev O.
The instrument automates the existing static DC multimeter procedure on the common GS1/GS2 connector. Only static voltage observation is included. No CAN decoding, frequency measurement, pulse capture, coil actuation, current injection or continuity test.
- One common external connector/harness for both GS hardware revisions; user confirmed connectors are identical and only module HW differs.
- Operator manually selects GS1 HW or GS2 HW on TFT; no automatic HW detection.
- External stabilized supply nominal 24V; jack continuous maximum 30V.
- 50 physical connector positions, 46 GS2 observation positions (45 numeric + pin 16 OSCILA), 4 X positions disabled. GS1 source contains 35 mapped records.
- PCB 100% SMD, manually solderable. Allowed examples: 1206/0805 passives, SOIC, TSSOP, SOT-23 gull-wing. No BGA/CSP/WLCSP/LGA/QFN/DFN or bottom-pad-only packages.

## 2. Multiplexer decision — replace CD74HC4067
CD74HC4067 is no longer preferred. TI datasheet Rev D specifies off-switch leakage up to ±0.8µA at 25°C under the listed test condition and up to ±8µA over wider temperature range. This is excessive for the proposed high-impedance divider, particularly when many unselected channels are attached to the mux.
Preferred candidate: Analog Devices ADG706, 16:1, single-supply 1.8–5.5V, 28-lead TSSOP, approximately 2.5Ω typical on-resistance and 100pA leakage specification. Three devices provide 48 channels. Verify exact suffix, full temperature leakage limits, availability and footprint from the latest ADI datasheet before procurement.
All three muxes share address lines A0–A3. Each has an independent enable. Only one mux is enabled at a time. Their common D outputs may be connected to one ADC input only after confirming the disabled-state high impedance and checking crosstalk/settling on the bench. No separate 3:1 selector is needed if this is verified.
Mux supply: 3.3V. This gives direct ESP32 logic compatibility and keeps all conditioned analog inputs within the mux supply range.
Sources: ADI ADG706 product page/datasheet; TI CD74HC4067 Rev D datasheet.

## 3. Per-channel divider — revised high input impedance study
Goal: emulate the approximately 10MΩ input impedance of a typical DMM and avoid loading ECU outputs more than necessary.
Per measured pin, study this fault-tolerant divider:
- R_TOP_A = 5.1MΩ, 1%, 1206, in series with R_TOP_B = 5.1MΩ, 1%, 1206.
- R_BOTTOM_A = 470kΩ, 1%, 0805/1206, in parallel with R_BOTTOM_B = 470kΩ, 1%, 0805/1206.
- The two bottom resistors return to the verified ECU measurement reference.
- The divider node goes to one ADG706 input.
- ADS8688 input impedance is 1MΩ. When a channel is selected, the ADC input loads the divider and must be included in the scale calculation.
Total upper resistance = 10.2MΩ.
Bottom resistance with both bottom resistors fitted = 235kΩ.
Bottom resistance in parallel with ADS8688 1MΩ input when selected = 190.283kΩ.
Loaded ratio when selected = 0.0183136.
Effective input resistance while selected = 10.3903MΩ.
Calculated selected-channel node voltage:
- 30.0V -> 0.5494V
- 24.0V -> 0.4395V
- 23.9V -> 0.4377V
- 17.9V -> 0.3278V
- 5.8V -> 0.1062V
- 5.1V -> 0.0934V
- 4.4V -> 0.0806V
- 3.2V -> 0.0586V
- 1.6V -> 0.0293V
The ADC unipolar 0–5.12V range is suitable. Ideal input-referred ADC code size is approximately 4.27mV per code with this divider. This is ample for a 0.1V display and workshop comparison, subject to real noise and error testing.
This divider is a study candidate, not yet released. Use the actual ADS8688 input model and exact resistor tolerances in the final scale calculation.

## 4. Single-resistor fault behavior (first-order)
The split upper resistor and duplicated lower resistors are intentional:
- One bottom resistor open: the remaining 470kΩ still pulls the mux input down. With 30V at the pin and the channel unselected, node is about 1.32V; selected with the ADC's 1MΩ load, about 0.91V.
- One upper 5.1MΩ resistor short: the remaining 5.1MΩ remains in series; with both lower resistors fitted, the unselected node remains about 1.32V at 30V.
- One bottom resistor short: node is pulled toward the reference, not overvolted.
- One upper resistor open: reading goes to approximately zero; it does not expose mux to raw input voltage.
These are single-fault first-order calculations, not a formal safety certification. Do not claim protection against simultaneous faults, arbitrary transients or incorrect wiring. The input connector still needs a coordinated transient/ESD strategy and current limiting appropriate to the actual bench harness.
At 30V continuous, the proposed network keeps the mux input well below 3.3V even for the listed single resistor faults. Validate tolerance corners and unpowered behavior before PCB release.

## 5. ADC and signal chain
Candidate ADC remains ADS8688IDBT, TSSOP-38, AVDD 5V, IOVDD 3.3V, SPI, 16-bit. It provides 8 multiplexed input channels, constant 1MΩ input impedance and programmable ranges including unipolar 0–5.12V. Use one ADC input for the common mux output initially.
The ADC's 1MΩ input impedance is included in the divider calculations above. Do not mistakenly calculate the divider as if the ADC input were infinite impedance.
Each ADG706 output D is connected to the common ADC input only while its EN is asserted; keep the other two disabled. Share A0–A3. Add weak defined pull states to address and enable lines so all muxes are disabled during ESP32 reset.
Firmware sequence: disable all muxes → set address → enable one bank → wait for analog settling → read ADC → optionally discard first sample if bench tests show memory effect → average a small number of static samples → disable bank → next channel.
No requirement for high scan speed; target a complete useful scan within a few seconds after settling tests.

## 6. Accuracy and display
The user does not require laboratory-grade precision. Target display resolution: 0.1V. Validate practical agreement with the workshop DMM on the same ECU pin, same reference ground and same power state.
Do not infer pin acceptance bands from a single nominal value. Until per-pin tolerances are established, show measured value, reference value and difference; label the result "LIMITE NÃO VALIDADO" rather than declaring ECU failure.
GS2 pin 16 is marked OSCILA: take repeated static samples over a short observation window and show observed min/max or "OSCILANTE"; do not implement frequency measurement or fixed-voltage pass/fail.
GS2 X pins 13, 18, 41, 48 remain disabled.
GS1 and GS2 profiles share physical acquisition hardware and harness; only data table/labels and any validated thresholds change.

## 7. Grounding
Voltage is measured relative to a verified ECU reference conductor. Do not assume chassis, line 30 return, sensor ground and signal ground are interchangeable.
The divider lower resistors must return to the selected measurement reference. The ADS8688 analog ground and the ECU reference must be connected using a deliberate single-point/reference arrangement after confirming the ADC AIN_GND requirements and the module's actual ground offsets. Keep line 30/line 15 current return separate from high-impedance analog return; join at the designated point only after review.
Do not use this voltage-only stage to test ground integrity by measuring a ground pin against itself.

## 8. Test coupon and release gates
Build one-channel test coupon before populating 48 channels:
1. 2×5.1MΩ upper series + 2×470kΩ lower parallel.
2. One ADG706 channel, one ADS8688 input and ESP32 SPI.
3. Test points: connector input, divider node, mux D, ADC input, ECU reference, AGND, 3V3 and 5V.
4. Apply 0, 1.6, 1.9, 3.2, 4.4, 5.8, 17.9, 23.9, 24 and 30V from a current-limited calibrated source.
5. Compare with a DMM of known input impedance; quantify loading and reading difference.
6. Test one top resistor open/short and one bottom resistor open/short individually.
7. Test mux disabled leakage with other channels at 0V and 30V.
8. Test instrument off while 30V remains on the input; confirm no backfeed into 3V3/5V rails.
9. Test reverse polarity and defined bench transients with current limiting; do not connect to real GS until passed.
10. Repeat at representative workshop temperatures.
11. Only then replicate the input channel 48 times and release schematic/PCB.

## 9. BOM impact
- U_MUX1/U_MUX2/U_MUX3: ADG706, TSSOP-28, 3 units, candidate.
- U_MUX_SEL: not fitted if common D bus with EN isolation is validated.
- R_TOP_A and R_TOP_B: 48 each, 5.1MΩ, 1%, 1206.
- R_BOTTOM_A and R_BOTTOM_B: 48 each, 470kΩ, 1%, 0805 or 1206.
- 48 individual input protection positions remain subject to transient design; do not populate arbitrary clamps without leakage review.
- U_ADC remains ADS8688 TSSOP-38 candidate.
All components remain SMD and hand-solderable.

## 10. Status
- 48 sequential channels: architecture capacity confirmed.
- CD74HC4067: rejected as preferred candidate due to leakage.
- ADG706: preferred mux candidate, not yet released.
- 2×5.1MΩ / 2×470kΩ divider: calculated candidate with ~10.39MΩ selected input impedance.
- ADC 1MΩ loading included in calculations.
- Ground reference, transient protection, exact footprints, tolerance corner simulation and one-channel bench test remain open.
- No schematic or PCB fabrication release.


## Status update — superseded by Rev Q
The 3×ADG706 16:1 bank proposal is superseded. A buffer after each 16:1 mux output does not eliminate leakage currents from the 15 inactive source channels into the selected source. Rev Q reduces the number of inactive channels per bank by using six ADG1208 8:1 devices, six independent output buffers and six ADS8688 inputs. Rev Q also removes the ADS8688 1MΩ loading from the divider calculation because each divider is isolated by the mux and buffer. See `hardware/design/SIX_BANK_ADG1208_OPA2320_TEST_COUPON_REV_Q.md`.
