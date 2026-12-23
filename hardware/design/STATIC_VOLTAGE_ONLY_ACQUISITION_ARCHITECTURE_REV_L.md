# GS-NEWGEN — static-voltage-only acquisition architecture Rev L

## 1. Scope freeze
User-confirmed requirement: GS-NEWGEN measures ONLY static DC voltage levels at GS ECU connector pins. The instrument is a static voltage checker, not a protocol analyzer or dynamic signal analyzer.
Explicitly out of scope for this revision and initial product:
- Frequency in Hz, pulse width, duty cycle or rotation sensor waveform capture.
- Tachograph decoding.
- CAN protocol communication, CAN frame decoding, bus termination or CAN transceiver.
- Coil/solenoid activation, current measurement or load testing.
- Oscilloscope or transient waveform capture.
CAN-H and CAN-L pins may be read as individual static voltages relative to a defined ECU reference only. No inference about CAN communication health from those voltages.
All values shown in existing GS1 CSV are single reference observations, not min/max tolerance windows. The product must distinguish reference value from approved acceptance range; do not mark OK/FAIL until min/max thresholds are validated from source specifications or repeatable bench characterization.

## 2. Source mapping
Source CSV in estelardiesel/GS-PRO-1.0: docs/mapeamento-pinos-externos-gs1.csv.
It lists more than eight populated pins, including 24V supplies, grounds, sensor signals, actuator-control status pins, CAN pair and rotation-related pins. Since only static DC values are in scope, rotation-related pins are simply static voltage measurement points; no frequency circuitry.
A1/A4 values (6.0V and 18.1V) are unusual if interpreted as ordinary CAN-H/CAN-L to ECU ground. They remain raw reference observations pending source verification; do not normalize or classify them as normal CAN levels without checking measurement reference and original documentation.

## 3. ADC and scan strategy
ADS8688IDBT remains a candidate:
- 8 multiplexed channels, 16-bit, 500kSPS aggregate.
- TSSOP-38 DBT gull-wing, hand-solderable with magnification/flux.
- 1MΩ input impedance; per-channel programmable ranges.
- AVDD 5V; IOVDD 3.3V SPI.
Official TI datasheet: https://www.ti.com/lit/ds/symlink/ads8688.pdf
The existing GS1 map contains more than eight measurement points. Static measurements do not require simultaneous sampling, so use sequential scanning.
Architecture to evaluate: per-pin high-impedance protection/divider → analog mux bank(s) → ADS8688. Candidate mux architecture is two 16:1 analog multiplexers plus a 2:1 bank select (or equivalent 32:1 arrangement), controlled by ESP32. Choose only switches whose analog signal range includes the conditioned signal and whose leakage over temperature meets error budget. Packages must be visible-lead TSSOP/SOIC; no QFN/DFN.
Alternative is multiple ADS8688 devices, but higher cost/area and unnecessary simultaneous sampling for this scope. Do not choose until mux leakage, settling and channel count are calculated.
Do not multiplex raw ECU voltages. Every pin must have its own fault-limiting input network before the mux, so a fault on one connector pin cannot expose other channels or damage the mux/ADC.

## 4. Static channel front-end study
A common divider can be used only after classifying source type and confirming source impedance and fault envelope. For a 0–30V DC range feeding a 5V analog mux:
- R_TOP=1.00MΩ, 0.1%, 0805.
- R_BOTTOM=180kΩ, 0.1%, 0805.
- ADS8688 input resistance=1MΩ when selected; mux leakage and switch resistance to be included in final model.
R_EQ=180k||1M=152.54kΩ.
Loaded ratio = 152.54/(1000+152.54)=0.13234.
At 30V, ADC/mux node ≈3.970V.
At 24V, ≈3.176V.
At 18.7V, ≈2.476V.
At 8.1V, ≈1.072V.
At 5.1V, ≈0.675V.
At 3.3V, ≈0.437V.
At 1.7V, ≈0.225V.
Input resistance ≈1.153MΩ; input current at 30V ≈26µA.
For ADS8688 range 0–5.12V, ideal input-referred LSB ≈(5.12/65536)/0.13234 ≈0.590mV/LSB.
This is a topology study only. It is not approved until source impedance, mux leakage, open/short resistor behavior, external protection, resistor working voltage, settling and actual ADC range are checked. If ADS8688 input impedance is not in circuit when mux unselected, each channel's divider ratio changes between selected and unselected states; calibration must be performed in the actual selected topology.
Use separate front ends for any pin whose fault voltage, polarity or source impedance differs. High-impedance sensor outputs require source loading analysis; buffer only if necessary and use gull-wing SOIC/TSSOP op amp.
Never connect raw 24/30V to mux or ADC.

## 5. Mux design considerations
Potential mux family to investigate: TI CD74HC4067 (16:1), package variants must be checked for visible leads and exact analog input range. It is a study candidate, not selected.
Important: CD74HC4067 analog terminals are limited to the supply rails. With 5V supply, conditioned node must remain within 0–5V under normal and fault conditions. The 3.97V nominal at 30V has margin, but external faults must be clamped/limited so mux pins never exceed rails/absolute maximum.
Mux leakage and on-resistance vary with voltage and temperature; calculate total error with high-impedance divider and ADC 1M load. Use low-leakage mux if needed. If HC4067 leakage causes unacceptable errors, prefer multiple ADCs or per-channel buffers.
Scan sequence: select one channel; wait for analog settling; issue ADS8688 conversion; optionally discard first reading after mux transition; take N samples and average/median; record raw code and calibrated voltage. Determine settling time experimentally at worst source impedance and channel-to-channel voltage step (e.g. 0V to 24V).
Do not claim all channels are sampled simultaneously.

## 6. Ground/reference scheme
Define a dedicated ECU reference pin/lead for voltage measurements, likely one of the documented module grounds A2/A5 after pinout validation. Instrument analog measurement reference connects to ECU reference through a protected, controlled path. Do not use a sensor ground as reference without confirming its role.
Ground pins are not to be tested by injecting current in this static-voltage phase. Their voltage is measured relative to the chosen ECU reference while the ECU is powered. Continuity/low-resistance testing is a separate future feature and out of scope.
Keep ADC AGND, mux ground and divider returns quiet. Join analog and digital ground at a controlled point. Keep ECU 24V supply current return separate from ADC measurement return.

## 7. Software behavior
For each selected pin, show:
- External pin name and internal pin number.
- Reference voltage from verified source.
- Measured voltage.
- Difference from reference.
- Status: within approved window / below / above / reference not yet validated.
Do not use binary OK/FAIL until min/max limits exist. A single CSV reference voltage may be displayed as nominal/reference only, with an explicit unvalidated status.
Store per-channel calibration coefficient and firmware/hardware revision with CRC. Provide scan-all and single-pin modes. Display scan timestamp and indicate sequential measurement.
No radio, no cloud or online dependency.

## 8. Bench validation
1. Verify the exact GS1 connector mapping and identify the correct ECU reference ground.
2. Characterize pin voltages using calibrated DMM at defined states: ECU unpowered, line 30 only, line 15 only, both lines, and relevant static commanded states. No dynamic pulse capture required.
3. Determine whether each pin is low-impedance, high-impedance, supply, return or static control status.
4. Build one protected divider channel and measure loading against a calibrated DMM.
5. Build one mux channel and test 0–30V equivalent input, 0–5V mux-node range, channel leakage and settling after 0V↔24V channel change.
6. Test fault conditions using current-limited bench supply: input overvoltage, reverse polarity, divider top open, divider bottom open, short to ground and short to 30V. Verify mux/ADC pins remain safe.
7. Verify accuracy, repeatability and temperature drift at 1.7, 3.3, 5.1, 8.1, 18.7, 24 and 30V.
8. Only after test coupon passes, replicate per channel and validate full scan.
9. No real ECU connection until input protection, reference ground and pin mapping are verified.
10. No fabrication release until all channel thresholds and measurement tolerances are documented.

## 9. Status
- Scope: static DC voltage only, user-confirmed.
- Frequency/pulse capture: removed from initial design.
- CAN transceiver/protocol analysis: removed from initial design; static voltage read only.
- Solenoid/coil activation/current test: excluded.
- ADS8688: candidate for DC acquisition.
- Analog mux bank: preferred cost/area study for sequential static scan, not yet selected.
- Per-pin protection before mux: mandatory.
- 1M/180k divider: illustrative 0–30V static channel only.
- Ground reference, acceptance windows and source impedances: open.
- No direct 24/30V to mux or ADC.
- No BOM release, no PCB fabrication release.
