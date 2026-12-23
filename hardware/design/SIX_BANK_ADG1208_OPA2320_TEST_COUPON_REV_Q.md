# GS-NEWGEN — Rev Q: 6-bank low-leakage acquisition and single-bank test coupon

## 1. Purpose and decisions
Rev Q supersedes the 3×ADG706 proposal in Rev P. The 16-channel ADG706 has excellent typical leakage, but the maximum drain-off leakage and the number of inactive channels connected to each selected bank can accumulate through the selected source impedance. A single output buffer after a 16:1 mux does not eliminate this error: the leakage currents of unselected channels still flow through the selected channel's source resistance.
Preferred architecture for prototype evaluation:
- Six ADG1208 8:1 multiplexers, one bank per 8 measurement channels.
- Three OPA2320 dual op amps in SOIC-8, providing six unity-gain output buffers, one per mux bank.
- One ADS8688 TSSOP-38, using six independent analog inputs; two ADC inputs remain spare.
- Shared address lines A0/A1/A2 across all six muxes. All banks select the same channel index simultaneously.
- Each mux output D feeds its own OPA2320 buffer; each buffer output feeds a separate ADS8688 input.
- All six muxes may remain enabled during a scan after power-up, with a defined global disable during reset/fault. The ESP32 scans address 0–7; for each address it reads six ADC inputs. This yields 48 positions in eight address steps.
- Mux supply: regulated +12V single supply, VSS/GND = 0V. ADG1208 is specified for VDD = 12V ±10% and its logic inputs are 3V compatible (VIH min 2.0V), so ESP32 3.3V logic is compatible. Add a dedicated 12V buck rail from the 24–30V instrument input; no 12V rail is assumed available until power tree is revised.
- Signal range at each mux input remains about 0–0.68V, within the 0–12V analog range.
This is a preferred candidate architecture, not a released schematic or BOM.

## 2. Why six 8:1 muxes instead of three 16:1 muxes
The ADG706 16:1 bank has up to 15 off channels per bank. With high-impedance dividers, the off leakage of all inactive channels can add at the common D node and cause error through the selected source impedance. A buffer after the D node does not remove this error.
The ADG1208 has eight channels, leaving at most seven off channels in a bank. Its Rev E datasheet, single-supply table at VDD = 12V ±10%, VSS = 0V, lists off leakage max ±0.1nA at 25°C, ±0.6nA over −40°C to +85°C, and ±1nA over −40°C to +125°C. At the worst listed +125°C limit, a conservative seven-channel sum is 7nA.
The divider source resistance is approximately 10.2MΩ || 235kΩ = 229.7kΩ. A 7nA aggregate leakage produces approximately 1.61mV at the divider node, or about 71.5mV referred to the ECU pin with the new divider ratio. This is a conservative bound; actual direction and channel voltages matter. At +85°C the corresponding estimate is about 43mV. This is closer to the 0.1V display resolution but still requires bench validation with mixed channel voltages and temperature.
At 25°C, the corresponding datasheet maximum bound is about 7.2mV input-referred. Typical leakage is much lower, but do not design solely around typical values.
Sources: ADI ADG1208/ADG1209 Rev E datasheet, single-supply Table 2; ADI ADG706 Rev B datasheet; TI ADS8688 Rev C datasheet.

## 3. Exact divider topology — recalculated with buffer
Per channel:
- R_TOP_A = 5.1MΩ, 1%, 1206, in series with R_TOP_B = 5.1MΩ, 1%, 1206.
- R_BOTTOM_A = 470kΩ, 1%, 0805/1206, in parallel with R_BOTTOM_B = 470kΩ, 1%, 0805/1206.
- Lower network returns to the verified ECU measurement reference.
- Divider node goes to one ADG1208 S input.
- The selected ADG1208 D output goes to a high-impedance OPA2320 buffer input.
- OPA2320 output drives one ADS8688 input.
Because the op amp buffer is between mux and ADS8688, the ADS8688's 1MΩ input impedance does NOT load the divider. This corrects the loaded-divider assumption in Rev P.
Calculations:
R_TOP = 10.2MΩ.
R_BOTTOM = 235kΩ.
Divider ratio K = 235k / (10.2M + 235k) = 0.0225208.
Input resistance = 10.435MΩ.
Thevenin/source resistance at divider node = 10.2MΩ || 235kΩ = approximately 229.7kΩ.
Expected divider node:
- 30.0V -> 0.6756V
- 24.0V -> 0.5405V
- 23.9V -> 0.5383V
- 17.9V -> 0.4031V
- 5.8V -> 0.1306V
- 5.1V -> 0.1149V
- 4.4V -> 0.0991V
- 3.2V -> 0.0721V
- 1.6V -> 0.0360V
With ADS8688 range 0–5.12V, ideal ADC LSB is 78.125µV, equivalent to approximately 3.47mV at the ECU pin. Actual system error is dominated by leakage, offsets, resistor tolerances, reference error, ground differences and noise, not ideal ADC code width.
The divider's approximately 10.435MΩ input impedance is close to the common 10MΩ DMM class, but actual DMM input impedance used in the workshop must be confirmed.

## 4. Buffer choice
Preferred candidate: OPA2320AIDR, dual precision CMOS op amp, SOIC-8, 3 units for six buffers.
Relevant TI data: RRIO; 1.8–5.5V supply; maximum input bias 0.9pA; maximum offset 150µV at 25°C; 20MHz GBW; unity-gain stable. Operate from regulated 3.3V or 5V after power and output swing validation. For this slow DC application, 3.3V is sufficient for the expected 0–0.68V signal.
One buffer per mux output isolates the high-impedance mux output from the ADS8688 1MΩ input and provides a low-impedance ADC drive. Place local 100nF bypass per IC supply pin pair, close to package. Add optional small series resistor at each op amp output only if stability/ADC kickback tests require it; do not fit a capacitor or RC filter until settling tests define the value.
Source: TI OPAx320/OPA2320 datasheet Rev F; OPA2320AIDR orderable SOIC-8.

## 5. ADS8688 interface
Use ADS8688IDBT, TSSOP-38, one device.
- AVDD = 5V.
- IOVDD = 3.3V.
- SPI from ESP32: SCLK, MOSI/SDI, MISO/SDO, CS; RESET and CONVST according to datasheet timing.
- Six buffered mux-bank outputs connect to six ADS8688 analog inputs. Use unipolar 0–5.12V range for each.
- Two analog inputs remain unused; terminate/configure per TI datasheet recommendation, not left in an undefined state.
- Reference: initially use the internal 4.096V reference and required REFIO bypass per datasheet; validate output scale against calibrated source. Do not add an external reference unless tests show need.
- ADC's input protection ±20V is not a substitute for the ECU input divider and transient protection.
Source: TI ADS8688 Rev C datasheet.

## 6. Scan sequence
1. Confirm input power rails 12V, 5V, 3.3V and ADC reset complete.
2. Set all mux address lines to 000 and wait the characterized settling interval.
3. Read ADC channels corresponding to all six banks.
4. Increment shared address 001 through 111.
5. Store each reading under channel = bank*8 + address, then map channel to physical pin via selected GS1_HW/GS2_HW profile.
6. For each channel, optionally take 3–8 readings and use median or trimmed mean. Select filter only after noise tests.
7. Repeat pin 16 for GS2 over a short static observation interval and display variation; no frequency measurement.
8. X positions remain disabled in profile.
The scan is 8 address settings × 6 ADC channels = 48 potential measurements. Actual GS2 profile uses 46, GS1 currently uses 35.

## 7. Single-bank test coupon (first PCB)
Do not fabricate all 48 front ends first. Build a coupon with:
- One ADG1208 in SOIC-16, powered at 12V.
- Eight independent divider inputs using 2×5.1MΩ series and 2×470kΩ parallel per input.
- One OPA2320 dual SOIC-8; use one amplifier as unity buffer for the ADG1208 output, reserve second amplifier for a spare test signal or configure safely as specified by TI.
- One ADS8688 may be represented by a 1MΩ load during first mux coupon, then integrate the actual ADC in a second test coupon. Preferred complete coupon includes one ADS8688 input to test the full path.
- ESP32 DevKit external header for A0/A1/A2/EN and SPI.
- Test pads at every divider node (or at least one representative channel), mux D, buffer output, ADC input, 12V, 5V, 3V3, AGND and ECU reference.
- Input simulation through current-limited precision DC source, not an ECU at first.
A complete channel should be duplicated only after the coupon passes.

## 8. Bench test matrix
A. Divider linearity, each channel:
Apply 0, 1.6, 1.9, 2.0, 2.6, 3.2, 3.9, 4.1, 4.2, 4.3, 4.4, 4.9, 5.8, 17.9, 23.0, 23.9, 24.0 and 30.0V; compare with a DMM at the same input and same reference.
B. Multiplexer leakage interaction:
Set seven inactive inputs to mixed levels (0V, ~0.1V, ~0.3V, ~0.5V, ~0.68V at divider nodes) while the selected channel is held at each reference. Observe selected channel error. Repeat with reversed high/low patterns.
C. Temperature:
Test at room ambient first; if intended workshop ambient exceeds 40°C, perform warm-board tests. Use datasheet max leakage limits for engineering margin.
D. Settling:
Switch from 0V to 30V-equivalent divider node and back. Determine delay and number of samples needed for stable 0.1V display.
E. Faults:
Test each resistor open/short one at a time, reversed polarity, mux unpowered with input present, instrument off with 30V present, and loss of 12V/3.3V/5V rails. Confirm no backfeed and all mux/ADC/op-amp pins remain within absolute maximum ratings.
F. Cross-channel:
Verify no channel value changes beyond agreed tolerance when another input changes between 0 and 30V.
G. Ground:
Measure all voltages against the verified ECU reference lead; compare DMM and tester ground connections.
Do not connect to a real GS until the test coupon passes and input transient protection is designed.

## 9. 12V rail implications
ADG1208 is specified at single-supply VDD = 12V ±10%; minimum operating VDD is 10.8V in this configuration. Add a dedicated 12V buck rail from the instrument's 24–30V jack input, with:
- input voltage rating above 30V including defined input transients;
- output 12V regulated;
- local decoupling at each ADG1208 bank;
- enable/default state that keeps muxes disabled if 12V is absent.
The ADG1208 is not powered from the 24V ECU supply directly. The 12V rail is an internal logic/analog rail only. Do not use a 5V single-supply configuration unless a later exact datasheet revision explicitly guarantees performance there.

## 10. BOM delta
- U_MUX1–U_MUX6: ADG1208, SOIC-16 gull-wing, 6 units, candidate.
- U_BUF1–U_BUF3: OPA2320AIDR, SOIC-8 dual, 3 units, candidate.
- U_ADC: ADS8688IDBT, TSSOP-38, 1 unit, candidate.
- R_TOP_A/B: 96 total, 5.1MΩ 1%, 1206.
- R_BOTTOM_A/B: 96 total, 470kΩ 1%, 0805/1206.
- U_12V_BUCK: 1 unit, package must be gull-wing and manually solderable; exact IC selection pending transient and power-tree review.
- Six buffer outputs use six ADS8688 channels; two ADC channels remain spare.
- No CD74HC4067, no ADG706, no shared analog D output bus.

## 11. Open issues and release gates
- Verify exact ADG1208 SOIC-16 orderable MPN and footprint against ADI ordering guide.
- Verify OPA2320AIDR package/footprint and power decoupling.
- Add 12V rail to power tree and verify startup/shutdown behavior.
- Design input transient/ESD protection for cable-connected ECU pins without excessive leakage.
- Confirm connector pin numbering and reference-ground point.
- Complete single-bank coupon simulation and bench tests.
- Define actual tolerance thresholds only after comparison against DMM and known-good/known-fault modules.
- No final schematic, BOM purchase release or PCB fabrication until all gates pass.

## 12. Status
- Three ADG706 16:1 architecture: superseded due leakage aggregation risk with high impedance source.
- Six ADG1208 8:1 banks: preferred test candidate; six SOIC-16 devices.
- Three OPA2320 dual SOIC-8 packages: preferred buffer candidate.
- One ADS8688 using six inputs: candidate.
- Divider recalculated for unbuffered ADC loading removed by per-bank buffer; 10.435MΩ input resistance, ratio 0.0225208.
- New 12V mux rail required.
- Single-bank coupon and fault/temperature tests required before scaling to 48.
