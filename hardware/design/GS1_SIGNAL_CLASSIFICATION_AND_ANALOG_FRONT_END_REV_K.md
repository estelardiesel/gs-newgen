# GS-NEWGEN — GS1 signal classification and analog front-end Rev K

## 1. Source data and scope
This revision uses the current CSV mapping retrieved from the separate repository estelardiesel/GS-PRO-1.0:
docs/mapeamento-pinos-externos-gs1.csv
The CSV fields include connector, external pin, internal GS pin, one reference_voltage_v, function and mapping_source.
Important limitation: a single reference voltage is not a min/nominal/max envelope. It does not specify ECU operating state, source impedance, pulse amplitude/frequency, CAN reference, or transient limits. Thus it is evidence for classification only, not sufficient for final resistor/clamp release.
The GS-NEWGEN board remains fully SMD and hand-assembly friendly. No BGA, CSP/WLCSP, LGA, QFN, DFN, TDSON/SuperSO8, PowerPAK or exposed bottom thermal pads.

## 2. Signal groups from the CSV
A. Supply and ground:
- A8, A11: 24V line 30 supply.
- A14: 24V line 15 supply.
- A2, A5 and listed sensor/actuator returns: 0V references.
These must be measured with protected high-impedance voltage channels, while ground continuity/return testing is a separate function. Do not route ECU supply current through the ADC front end.
B. Analog / low-voltage reference points:
- A10: 3.3V K-line.
- B16: 5.1V oil-temperature sensor signal.
- B19: 4.9V split position.
- B27: 5.0V gear position.
- B29: 5.1V range position.
- B34: 8.1V clutch travel signal.
- B38: 5.0V sensor supply.
- Other pins listed at 1.7V, 3.4V, 4.3V, 4.5V, 4.6V.
The function labels differ: some are sensor signals, some are sensor supply, some are solenoid control/ground commands. Do not treat all as equivalent analog sensor outputs.
C. Rotation / pulse candidates:
- B01, B31, B43 and B45 carry rotation-related labels in the CSV.
- B06/A7 is tachograph communication.
These require a dedicated frequency/pulse measurement front end (high-impedance divider, series resistor, protected comparator/Schmitt input or timer capture). An ADC snapshot alone cannot establish frequency, duty cycle or pulse integrity.
D. CAN:
- A1 is labelled CAN-H, A4 CAN-L, but CSV reference values are 6.0V and 18.1V. These are atypical if interpreted as conventional CAN bus line voltages relative to ECU ground. Do not connect either to ADC or CAN transceiver until source documents, measurement reference and pin mapping are rechecked. Dedicated CAN interface is required; CAN diagnosis must be differential and bus-compatible.
E. Actuator/solenoid control:
- B02–B05, B17, B37, B42, B44, B46 etc. carry solenoid command labels, but listed static values are around 4.3–4.5V.
- B07/B12/B25/B35 are described as solenoid ground commands.
Treat these as control-state signals until verified. Do not energize coils or inject test current in this revision; coil driver testing remains a later phase.

## 3. ADS8688 candidate facts and correction
ADS8688IDBT is an 8-channel, 16-bit, 500kSPS aggregate, multiplexed SAR ADC with SPI; TSSOP-38 gull-wing package. It supports channel-independent ranges: ±10.24V, ±5.12V, ±2.56V, 0–10.24V and 0–5.12V; analog supply 4.75–5.25V; digital I/O 1.65–5.25V; 1MΩ constant resistive input impedance; integrated input overvoltage protection up to ±20V.
Official TI product and datasheet:
https://www.ti.com/product/ADS8688
https://www.ti.com/lit/ds/symlink/ads8688.pdf
Correction to earlier description: the device has integrated AFE and internal programmable ranges; external divider is needed only where source voltage exceeds selected range. Its ±20V input overvoltage protection is not an operating measurement range and must not be treated as a 24V protection solution.

## 4. Wide-range low-current divider study for 0–30V signals
To reduce loading on ECU pins compared with the earlier 270k/100k example, evaluate:
- R_TOP = 1.00MΩ, 0.1%, 0805, series from ECU pin to ADC node.
- R_BOTTOM = 330kΩ, 0.1%, 0805, ADC node to AGND.
- ADS8688 input resistance = 1.00MΩ in parallel with R_BOTTOM.
R_EQ = 330k || 1M = 248.12kΩ.
Total input resistance = 1M + 248.12k = 1.24812MΩ.
Loaded attenuation = 248.12k / (1M + 248.12k) = 0.19879.
At 30V, ADC input ≈5.964V.
At 24V, ADC input ≈4.771V.
At 18.7V, ADC input ≈3.719V.
At 8.1V, ADC input ≈1.610V.
At 5.1V, ADC input ≈1.014V.
At 1.7V, ADC input ≈0.338V.
For 0–10.24V ADC range, input-referred ideal LSB ≈ (10.24/65536)/0.19879 = 0.785mV/LSB.
Input current at 24V ≈19.2µA; at 30V ≈24.0µA.
This is an illustrative measurement divider only. It is not approved until ECU output impedance, required accuracy, resistor voltage rating, fault energy, ADC acquisition/settling and input fault behavior are validated. Do not use on CAN or pulse channels. Do not use on high-impedance sensor outputs without verifying loading error.
Potential failure mode: if R_BOTTOM opens, ADC input may rise toward the external pin voltage. Therefore add a defined fail-safe clamp/protection strategy and test open/short resistor faults; ADS8688 ±20V protection alone is not sufficient for a 24/30V fault.
Use two series top resistors if resistor working-voltage/pulse rating or fault-energy analysis requires it; select exact MPNs only after review.

## 5. Why a single divider cannot be the universal input circuit
- Sensor outputs may have high source impedance and need buffering or a higher-impedance divider.
- 24V supply lines require wide-range divider plus fault protection and independent power-line validation.
- Pulse/frequency channels need edge-preserving comparators/timer capture; a low-pass filter could erase pulses.
- CAN requires differential transceiver or dedicated differential measurement front end.
- Solenoid control signals require high-impedance state sensing; coil current testing is explicitly outside this phase.
- Ground pins require continuity/offset measurement separate from analog voltage scaling.
Therefore define channel types by function, not merely by the one CSV reference voltage.

## 6. Proposed acquisition architecture
1. Protected connector boundary, with per-channel series element and fault containment.
2. Channel-specific front end:
   - DC voltage channel: optional divider/buffer/filter → ADS8688.
   - Pulse/frequency channel: protected divider/comparator with hysteresis → ESP32 hardware timer capture; optional ADC monitor tap.
   - CAN: dedicated CAN transceiver / isolated or non-isolated bus interface as the system grounding design requires; termination selectable only if the test topology requires it, never permanently assume 120Ω.
   - Ground/continuity: low-current, current-limited measurement circuit, electrically separate from ADC voltage path.
   - Solenoid command status: high-impedance sensing, no coil actuation.
3. ADS8688 SPI to ESP32-S3 (exact module and pin assignment pending).
4. Firmware classifies each pin as voltage, frequency, CAN, ground, supply or command status; stores raw ADC code, calibrated voltage, status and timestamp.

## 7. Channel count and simultaneous observation
The CSV contains more than eight populated signal pins. ADS8688 has eight multiplexed channels, not simultaneous sample/hold for all channels. If the GS module signals must be observed at the same instant, one ADS8688 is insufficient.
For static/slow DC checks, one ADC can scan selected channels sequentially, or multiple ADCs can be daisy-chained/individually selected. For pulse signals, independent ESP32 timer capture inputs or dedicated hardware capture are required. For true simultaneous multi-channel transient capture, use multiple ADCs or a simultaneous-sampling ADC architecture.
Decision remains open until required diagnostic behavior is defined: static pin-voltage checklist vs dynamic waveform/frequency capture.

## 8. Bench validation sequence
1. Validate the CSV pin identities against the original pinout and wiring photos; resolve A1/A4 CAN values.
2. Measure each candidate signal with a calibrated DMM and oscilloscope under defined ECU states: unpowered, line 15 only, line 30 only, powered/idle, and commanded state where applicable.
3. Determine source impedance by a safe, controlled loading method approved for the ECU; do not inject current into unknown pins.
4. Prototype one DC channel on a small test coupon using 1M/330k and ADS8688 input loading; measure ratio at 1.7, 3.3, 5.1, 8.1, 18.7, 24 and 30V.
5. Test open/short of R_TOP/R_BOTTOM and input fault clamp behavior with a current-limited source; verify ADC pin stays within safe limits.
6. Verify settling and scan crosstalk with low and high source impedances.
7. Prototype frequency channel separately with pulse generator before connecting ECU.
8. Test CAN only with correct transceiver, bus simulator and verified pin mapping.
9. No real ECU test until current-limited protection, ground strategy and connector pinout are validated.
10. No PCB fabrication release until channel types, accuracy, timing and simultaneous capture requirements are fixed.

## 9. Open decisions
- Confirm exact GS1 pin mapping and suspicious CAN reference voltages.
- Determine whether values in CSV were measured relative to chassis, ECU ground, or another reference.
- Define min/max/nominal voltage and operating state for each signal.
- Define source impedance and allowable test loading.
- Define static vs dynamic measurement requirements.
- Decide how many channels must be sampled simultaneously.
- Freeze ESP32 module, display module, CAN interface and frequency capture channels.
- Finalize per-channel protection, filters and dividers.
- Keep all component packages compatible with manual assembly.

## 10. Status
- ADS8688 remains candidate for DC measurement, not universal input interface.
- 1MΩ/330kΩ divider replaces 270kΩ/100kΩ as a lower-loading study for 0–30V DC channels; still not released.
- CAN and pulse channels are separated from ADC path.
- Solenoid control lines are monitored only; no coil actuation in this phase.
- No ECU connection, no released BOM, no fabrication.
