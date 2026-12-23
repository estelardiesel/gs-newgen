# GS-NEWGEN — acquisition channel budget and shared GS1/GS2 hardware Rev O

## 1. Confirmed user requirements
- GS1 and GS2 use exactly the same external connector(s); only the GS module hardware revision differs.
- One common main PCB and one common external harness/adapter assembly serve both.
- Operator selects GS1 HW or GS2 HW on the TFT; firmware loads that profile's reference table. No resistor-based adapter identification and no automatic HW detection.
- Function is limited to static DC pin-voltage measurement and comparison with the reference table, automating the current multimeter workflow so the ECU need not be opened.
- Supply: stabilized external 24V; continuous maximum at input jack 30V.
- PCB 100% SMD and manually solderable. No BGA/CSP/WLCSP/LGA/QFN/DFN/PowerPAK/TDSON or bottom-pad-only packages.
- No frequency measurement, pulse capture, CAN protocol analysis, coil actuation or continuity injection.

## 2. Channel count derived from source tables
GS1 source: estelardiesel/GS-PRO-1.0, docs/mapeamento-pinos-externos-gs1.csv. It contains 35 mapped external-pin records across connector labels A and B, each with a reference voltage.
GS2 source: user-provided 50-position image, transcribed in data/reference/gs2_static_voltage_reference.csv:
- 50 numbered positions.
- 4 positions marked X / unused: 13, 18, 41, 48.
- 45 numeric static reference values.
- 1 position marked OSCILA: pin 16; retain as a special repeated static-reading channel, but do not compare it to a single fixed OK/FAIL threshold.
Thus 46 GS2 positions are electrically relevant for voltage observation (45 fixed-reference + 1 oscillating); 4 X positions are not measured.
Three 16:1 multiplexers provide 48 channels, sufficient for 46 GS2 observed positions with 2 spare channels. The physical adapter preserves all 50 numbered positions; X positions are left unpopulated/unrouted to the analog acquisition. This is a channel-budget decision, not final connector pinout.
GS1 has 35 mapped positions; its 35 measurement entries can be mapped into the same 48-channel acquisition bank. Do not infer the exact correspondence between legacy GS1 A/B labels and GS2 1–50 numbering until connector drawings/orientation are cross-checked.

## 3. Recommended static acquisition topology
- One 16-bit ADC candidate (ADS8688IDBT, TSSOP-38) used for sequential DC conversion.
- Three 16:1 analog multiplexer candidates (CD74HC4067 in SOIC-24 gull-wing variants), powered at 3.3V for direct ESP32 logic compatibility, subject to datasheet validation.
- Share the four address-select lines across all three muxes.
- Use each mux's independent active-low enable (or device-specific enable) so only one mux is active at a time. Their common analog outputs may be joined only if the inactive mux outputs are guaranteed high-impedance by the exact datasheet and bench test. Otherwise use a dedicated 3:1 analog selector.
- ESP32 selects bank and channel, waits for settling, triggers ADC conversion, optionally discards first conversion if testing shows charge memory, then reads stable sample(s).
- Static scan can be deliberately slow; prioritise reliable readings over throughput.
- ADC's 8 input channels are not all required; use one selected ADC input for the mux output unless later test justifies separate channels.

## 4. Per-pin input circuit
Each measured ECU pin has an independent high-impedance DC sensing branch and fault-limiting components before its mux input. Never connect raw 24/30V to mux or ADC.
The 1MΩ / 120kΩ divider remains a candidate study for 0–30V static inputs:
- ADC selected input impedance 1MΩ in the preliminary ADS8688 model.
- Effective lower resistance = 120k || 1M = 107.14kΩ.
- Loaded divider ratio ≈0.09677.
- 30V produces ≈2.903V at mux/ADC node.
- 24V produces ≈2.323V.
- 5V produces ≈0.484V.
These are first-order calculations; exact transfer must include the selected mux, ADC input model, protection leakage, resistor tolerance and source impedance.
Do not freeze the divider or clamp circuit yet. A bottom resistor open can allow the node to rise above mux rails. Instrument-off backfeed and single-component faults must be tested. Select low-leakage protection; do not simply place a generic TVS or diode clamp on a high-impedance node without calculating its leakage.
Because the user needs multimeter-equivalent workshop screening rather than laboratory metrology, target practical repeatability adequate to distinguish abnormal pins. Final displayed resolution and acceptance bands will be established by direct comparison with the user's DMM and known-good modules. Do not infer acceptance bands from nominal values alone.

## 5. Reference and ground handling
- Confirm one approved ECU reference ground pin/lead for voltage measurements; do not assume chassis ground, power return and sensor grounds are interchangeable.
- The GS1 table lists several grounds; GS2 table lists 0V pins. Validate which are suitable as the common measurement reference.
- Do not measure a ground pin relative to itself and then call that a ground integrity test. This product phase only reads static voltage relative to the selected verified reference.
- Route line 30 and line 15 supply conductors separately from the high-impedance measurement network. ECU current must not flow through mux/ADC ground paths.

## 6. Firmware profiles and result handling
Profiles:
- GS1_HW: load GS1 reference records and GS1 external-pin labels.
- GS2_HW: load GS2 1–50 records, with X pins disabled and pin 16 flagged OSCILA.
At startup, operator selects profile and confirms it. Keep selected profile visible during scan.
For each pin show external pin ID, measured voltage, reference voltage and difference. Until min/max acceptance bands are validated, use statuses such as "REFERÊNCIA", "ABAIXO/ACIMA DA REFERÊNCIA — REVISAR" only if a provisional comparison tolerance is explicitly configured; otherwise show numeric difference and "LIMITE NÃO VALIDADO". Do not label a pin defective solely because it differs slightly from one recorded nominal.
For GS2 pin 16, display repeated readings and a variation indicator; no static fixed threshold.
For X positions, show "NÃO UTILIZADO", no reading.
Scan is sequential, not simultaneous. The display should indicate progress, e.g. 17/46.

## 7. BOM/channel implications
- U_MUX1, U_MUX2, U_MUX3: three 16:1 mux devices, SOIC-24 gull-wing candidate only.
- U_ADC: one ADS8688 TSSOP-38 candidate.
- 48 independent per-pin front-end footprints are the maximum channel capacity. The actual populated channel count is profile-driven; GS2 requires 46, GS1 source has 35.
- Two spare channels remain for future documented signals.
- Do not populate adapter-ID resistor circuitry; connector is identical and profile selection is manual.
- Mux exact MPN/package, output-enable behavior, leakage and analog range must be verified before schematic release.

## 8. Validation plan before PCB release
1. Confirm physical connector count, keying, numbering orientation and common mating connector part.
2. Build a cross-reference sheet between GS1 connector A/B pin labels and GS2 1–50 numbering.
3. Confirm which pins are supply lines 30/15 and which ground is the approved measurement reference.
4. Prototype one input channel with protection, divider, mux and ADC.
5. Compare readings against the same calibrated DMM at 0, 1.6–5V, 8V, 18V, 24V and 30V.
6. Compare at the actual ECU pin source impedance; confirm the tester does not materially change the pin voltage.
7. Test mux leakage and channel-to-channel settling with adjacent channels at 0V and 24V.
8. Test top/bottom resistor open/short, reversed input, 30V fault, instrument powered off while ECU remains powered, and no backfeed into 3.3V/5V rails.
9. Validate all 46 GS2 observation channels and all 35 GS1 mapped channels using known-good modules and the same bench conditions as the multimeter procedure.
10. Define practical per-pin acceptance windows from service data or repeated known-good/known-fault measurements before enabling automatic OK/FAIL.
11. Only then release schematic, final BOM and PCB.

## 9. Status
- Same physical connector(s) and same harness for GS1/GS2: user-confirmed.
- Only module hardware revision differs: user-confirmed.
- Manual profile selection on TFT: retained.
- GS2 table: 50 positions; 4 X; 45 numeric references; 1 OSCILA.
- GS1 table: 35 mapped external-pin records across labels A/B.
- Three 16:1 muxes = 48 measurement channels: recommended capacity.
- ADC: one ADS8688 candidate, sequential static reading.
- 1MΩ/120kΩ divider: study only, not released.
- Final connector crosswalk, reference ground, protection network and acceptance bands remain open.
- No fabrication release.


## Status update
The channel-count architecture remains valid, but the mux and per-channel divider candidates are superseded by `hardware/design/LOW_LEAKAGE_MUX_AND_HIGH_IMPEDANCE_INPUT_REV_P.md` (ADG706 and high-impedance fault-tolerant divider).
