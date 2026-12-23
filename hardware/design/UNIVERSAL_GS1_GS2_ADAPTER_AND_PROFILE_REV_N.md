# GS-NEWGEN — universal GS1/GS2 adapter and model selection architecture Rev N

## 1. User-confirmed functional scope
The device automates the existing bench procedure: connect to the external ECU connector, power the GS using the stabilized 24V source, measure static DC voltage at the mapped pins, compare with the corresponding table and identify abnormal readings. It must avoid opening the ECU to reach internal connector pins.
The same main unit supports GS1 and GS2 using interchangeable external adapter harnesses. User confirmed selection of GS1/GS2 profile.
No frequency, pulse capture, CAN protocol analysis, coil actuation, current testing of solenoids or continuity injection in this version.

## 2. System partition
A. Main unit:
- ESP32 and firmware.
- 3.5-inch TFT, no touch.
- Static voltage acquisition ADC and analog mux network.
- Input protection and power sequencing.
- 24V regulated external supply input; jack continuous maximum 30V.
- Local offline tables for GS1 and GS2.
B. Interchangeable adapter:
- Model-specific mating connector(s) and pinout.
- Individually routed measurement wires for every pin included in that model's validated pin table.
- Dedicated ECU reference-ground conductor(s), only where confirmed.
- Separate power conductors for line 30 and line 15, routed independently from measurement traces.
- Passive coded identification resistor or resistor network to identify adapter type.
- Mechanical keying/label to prevent cross-connection.
No adapter connector pin assignment or MPN is finalized until mating connector series, gender, keying and pinout are verified from physical sample/photos/drawing.

## 3. Model identification and mismatch prevention
Use both physical and electrical safeguards:
1. Different keyed connectors or mechanically incompatible adapter housings for GS1 and GS2 wherever possible.
2. Adapter ID resistor between ID and adapter return; main unit reads it through a protected 3.3V ADC/GPIO divider.
3. Firmware requires ID and selected profile to agree. If mismatch, do not energize line 15/line 30 and do not start scan.
4. If ID is open, short, outside window or unknown, show "ADAPTADOR NÃO IDENTIFICADO" and inhibit ECU power.
5. Manual profile selection remains available for service/configuration only after explicit confirmation; mismatch must never be silently overridden.
6. Define ID values only after choosing resistor values and tolerance windows; reserve a unique code for GS1, GS2, open, short and future adapters.

## 4. Power routing and safety
The external stabilized 24V supply powers the ECU through dedicated line 30 and switched line 15 conductors in the adapter. These are not routed through the analog mux or ADC.
The main unit must:
- Validate input polarity and voltage before enabling ECU supply.
- Limit or protect against short circuit and overcurrent using the already designed input protection/power stage.
- Keep line 30 and line 15 paths physically separated from high-impedance analog measurement traces.
- Use the verified ECU reference return. Do not assume chassis, sensor ground and logic ground are interchangeable.
- Prevent the analog input network or USB/debug connection from back-powering ECU pins when the instrument is off.
- Interlock ECU power enable with valid adapter ID, selected model, input-valid and fault-free state.
The known 90–110mA operating consumption previously reported is a preliminary reference only; confirm actual current at 24V for both GS1 and GS2 and across startup before sizing current limits. Do not use this value as a hard cutoff without measuring inrush and tolerance.

## 5. Static voltage acquisition
Use a common acquisition architecture for both profiles:
- Each pin has its own protected high-impedance voltage-sensing branch.
- Conditioned channels are scanned sequentially through analog multiplexers into an ADC.
- Main unit computes external pin voltage using per-channel scaling coefficients.
- Firmware loads model-specific pin labels, internal pin mapping, nominal/reference voltage and approved min/max limits.
- No dynamic waveform/frequency capture.
- CAN-labelled pins are measured only as static voltage relative to the validated ECU reference. Do not infer bus health or decode CAN.
- Rotation-labelled pins are measured only as static voltage. Do not infer frequency.
- Solenoid/control pins are observed only at high impedance. No load or coil actuation.

## 6. Channel count and adapter wiring
Do not assume 32 channels is sufficient until both GS1 and GS2 CSVs and connector drawings are reconciled. Count all unique pins that must be measured, including supply/ground if included in scan. Remove only explicitly unused pins and duplicate electrical nets after confirmation.
One 16:1 mux bank per 16 measurement channels is an architectural placeholder, not a fixed selection. Each channel requires its own input protection before mux. Raw ECU voltage must never be routed to a mux input.
Static measurements can be sequential; simultaneous sample capture is not required.
If the pin count exceeds planned mux capacity, expand banks or use additional ADC/mux sections after actual pin count is known.

## 7. Firmware model profiles
Store model data as structured records:
- model_id: GS1 or GS2
- adapter_id expected window
- connector_id / external_pin
- internal_pin
- signal_label
- reference_voltage
- acceptance_min and acceptance_max (nullable until validated)
- scaling_gain and offset
- scan_order
- enabled flag
A reference voltage from a single CSV observation is not automatically an acceptance threshold. Until min/max limits are validated, display the reading and reference difference with status "REFERÊNCIA — LIMITE NÃO VALIDADO", not OK/FAIL.
At scan start verify adapter ID, profile and power status. Show progress and sequential reading. At end show summary of pins outside approved windows and pins without validated limits.

## 8. Data sources and outstanding GS2 information
GS1 source currently available in estelardiesel/GS-PRO-1.0:
docs/mapeamento-pinos-externos-gs1.csv
A GS2 mapping CSV or verified pinout was not located in the repository search performed for this revision. Do not create or infer GS2 pin labels, voltage values, connector pinout or acceptance windows. GS2 profile remains a placeholder until its source table and connector drawing are supplied/located.
Also needed:
- Physical photos/drawings of both external connectors and adapter mating parts.
- Confirmed ground/reference pins.
- Confirmed line 30/line 15 supply routing for each model.
- Actual count of populated measurement pins per model.
- Voltage reference values measured with a calibrated DMM in defined power states.
- Min/max acceptance bands from service documentation or repeatable bench characterization.

## 9. Hand-assembly and PCB constraints
All PCB components SMD. Use visible gull-wing leads and accessible solder joints. Prefer 0805 passives; 1206 for higher voltage/power where needed. TSSOP/SOIC/SOT-23 accepted if hand-solderable. No BGA/CSP/WLCSP/LGA/QFN/DFN/PowerPAK/TDSON or bottom-pad-only packages. Connector footprints must be through-hole only if the user later explicitly allows it; current board component rule remains 100% SMD, so select SMD board connectors or cable-mounted external connectors with SMD board interface.
Provide test points for VIN, line30, line15, ECU reference, 5V, 3V3, ADC reference and mux output.
Separate high-current ECU supply returns from analog measurement ground; define the single controlled reference connection after grounding review.

## 10. Validation sequence
1. Verify physical mating connectors and pinout for GS1 and GS2.
2. Confirm adapter keying prevents wrong-model mating.
3. Test adapter ID detection with open, short, resistor tolerance extremes and both valid codes.
4. Verify mismatch inhibits line 15/line 30.
5. Test power routing with current-limited electronic load, ECU disconnected.
6. Verify no power reaches ECU until adapter and profile agree.
7. Compare static pin readings against calibrated DMM at the same reference point and ECU power state.
8. Validate every channel's scaling, leakage/loading and scan settling.
9. Confirm pin status logic only uses approved min/max bands.
10. Only then test on a real GS module and release PCB.

## 11. Status
- Universal main unit for GS1 and GS2: confirmed.
- Interchangeable model-specific external adapters: architecture selected.
- Model selection on TFT: confirmed.
- Passive adapter ID and mismatch interlock: proposed, recommended.
- Static DC voltage measurement only: frozen.
- GS1 mapping source: available in GS-PRO-1.0 CSV.
- GS2 mapping source: not yet located; profile remains unpopulated.
- Connector MPNs, physical keying, channel count and exact pin assignments: open.
- No BOM release, no schematic release, no PCB fabrication.
