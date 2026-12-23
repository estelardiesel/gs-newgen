# GS-NEWGEN — universal GS1/GS2 adapter and model selection architecture Rev N

## 1. User-confirmed functional scope
The device automates the existing bench procedure: connect to the external ECU connector, power the GS using the stabilized 24V source, measure static DC voltage at the mapped pins, compare with the corresponding table and identify abnormal readings. It must avoid opening the ECU to reach internal connector pins.
The same main unit supports GS1 and GS2. User confirmed that the external connector used by GS1 and GS2 is physically the same. Therefore the preferred architecture is one common mating connector/adapter assembly, with GS1/GS2 selected in firmware. This establishes connector compatibility, but electrical pin-to-function equivalence must still be cross-checked before assuming every wire mapping is identical.
No frequency, pulse capture, CAN protocol analysis, coil actuation, current testing of solenoids or continuity injection in this version.

## 2. System partition
A. Main unit:
- ESP32 and firmware.
- 3.5-inch TFT, no touch.
- Static voltage acquisition ADC and analog mux network.
- Input protection and power sequencing.
- 24V regulated external supply input; jack continuous maximum 30V.
- Local offline tables for GS1 and GS2.
B. Common external adapter:
- One mating connector arrangement compatible with both GS1 and GS2, based on the user's confirmation of identical connector format.
- Individually routed measurement wires for all 50 numbered positions shown in the GS2 table, after physical pin numbering/orientation is verified.
- The GS1 source currently uses connector groups A/B; reconcile these labels with the common physical connector drawing before PCB/harness pin assignment.
- Do not assume connector mechanical identity proves electrical function identity; validate pin-to-function mapping for both models.
- Dedicated ECU reference-ground conductor(s), only where confirmed.
- Separate power conductors for line 30 and line 15, routed independently from measurement traces.
- Passive coded identification resistor or resistor network to identify adapter type.
- Mechanical keying/label to prevent cross-connection.
No adapter connector pin assignment or MPN is finalized until mating connector series, gender, keying and pinout are verified from physical sample/photos/drawing.

## 3. Model identification and mismatch prevention
Because the physical connector is the same, a passive resistor in the common adapter cannot reliably identify whether the attached ECU is GS1 or GS2. Remove automatic GS1/GS2 adapter-ID identification from the initial design. The user selects GS1 or GS2 on the TFT and confirms the selection before ECU power is enabled. Show the selected model persistently on the screen. Add a confirmation prompt: "Confirme: módulo GS1/GS2 conectado". Do not claim automatic model detection. A future identification method would require a genuinely model-specific electrical feature, not just the shared connector.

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
GS1 source currently available in estelardiesel/GS-PRO-1.0: docs/mapeamento-pinos-externos-gs1.csv. GS2 reference values are now supplied by the user in a 50-position table and transcribed to data/reference/gs2_static_voltage_reference.csv. The GS2 table contains voltage references only, not internal pin functions or min/max acceptance windows. Pin 16 is marked OSCILA and pins 13, 18, 41 and 48 are marked X. The image's physical orientation/numbering must be checked against the actual connector before harness routing. Reconcile GS1 A/B connector labels with the common connector arrangement.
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
- Same physical connector format for GS1 and GS2: user-confirmed.
- One common external adapter assembly: preferred; exact wiring pending pinout reconciliation.
- Model selection on TFT: confirmed.
- Automatic resistor-based adapter identification: removed because connector is common; manual profile confirmation required.
- Static DC voltage measurement only: frozen.
- GS1 mapping source: available in GS-PRO-1.0 CSV.
- GS2 50-position voltage reference table: transcribed from user-provided image; internal pin functions and tolerance limits remain open.
- Connector MPNs, physical keying, channel count and exact pin assignments: open.
- No BOM release, no schematic release, no PCB fabrication.


## 12. User clarification — identical connectors, hardware revision is the only model difference
The user explicitly clarified that the GS1 and GS2 connectors are exactly the same; the only difference is the GS hardware (HW) version. This supersedes earlier assumptions about model-specific adapters.
Design consequence:
- Use one common external connector interface and one common adapter/harness assembly for both GS hardware versions.
- Do not create separate GS1 and GS2 mating connectors or adapter harnesses.
- Do not use a resistor ID to identify GS1 vs GS2; the physical connector is identical and does not encode HW revision.
- The operator selects the installed GS hardware profile (GS1 HW or GS2 HW) on the TFT. Firmware loads the corresponding voltage reference table.
- The same physical pin positions are used by the common harness; profile-specific expected voltages and any profile-specific labels/status rules are stored in software.
- The GS2 50-position voltage table is stored in data/reference/gs2_static_voltage_reference.csv. The GS1 source table remains docs/mapeamento-pinos-externos-gs1.csv in GS-PRO-1.0.
- Before routing the final harness, perform a one-time reconciliation of connector numbering/orientation and the legacy GS1 A/B labels against the common physical connector drawing. This is a documentation/numbering cross-check, not a reason to create separate adapters.
- A selected profile must be shown persistently on screen and confirmed by the operator before the scan. No automatic HW detection is claimed.
