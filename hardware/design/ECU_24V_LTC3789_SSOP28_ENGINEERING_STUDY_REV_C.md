# REVISION STATUS — READ REV D BEFORE DESIGN OR PROCUREMENT

This Rev C is retained as the first-pass electrical study only. It is superseded and supplemented by `ECU_24V_LTC3789_MOSFET_AND_CURRENT_LOOP_REV_D.md`, which corrects the IOSENSE filter/compensation requirements, clarifies the difference between inductor-current sensing and output-current regulation, and defines MOSFET leakage/SOA/layout gates. Values in this document (100µH, 0.15Ω, 0.10Ω) remain preliminary and are not released for BOM purchase or PCB fabrication.

---

# GS-NEWGEN — ECU 24V buck-boost design study (Rev C: LTC3789 SSOP-28)

## 1. Design direction update
The LTC3789IGN#PBF is now the preferred controller candidate over LTC3780 for this 24V ECU rail.
Reasons:
- LTC3789 operates from 4V to 38V and has 40V absolute maximum VIN; LTC3780 is 4V to 36V and 36V absolute maximum.
- LTC3789 regulates VOUT 0.8V to 38V; 24V is comfortably within its range.
- LTC3789 is available in 28-lead narrow SSOP (GN package), with gull-wing leads and no exposed thermal pad; θJA listed as 80°C/W.
- It integrates an input/output average-current regulation loop using IOSENSE pins and a selectable 50mV / 100mV / 140mV threshold via ILIM. This may allow the fixed ECU output-current limit to be implemented in the converter itself, avoiding a separate output eFuse if the complete protection behavior is validated.
- The 28-lead QFN version is explicitly excluded. Use only LTC3789IGN#PBF SSOP-28; both temperature ranges need checking. The I-grade is preferred because the datasheet guarantees specifications over the full −40°C to 125°C range; E-grade has narrower guaranteed performance.
Official sources:
https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf
https://www.analog.com/en/products/ltc3789.html

## 2. Input transient coordination — critical
LTC3789 VIN operating maximum is 38V; absolute maximum is 40V. The source is 24V nominal and 30V maximum continuous. This leaves only 8V between continuous maximum and operating maximum.
A TVS such as SMBJ33A does NOT clamp at 33V; 33V is its reverse standoff voltage and its clamping voltage at rated pulse current is much higher. Therefore, the existing generic TVS33A candidate must not be described as protecting the LTC3789 VIN below 40V.
Required architecture:
- Define an overvoltage disconnect threshold above 30V continuous but below 38V operating limit, with tolerance and transient overshoot margin.
- Use a high-side surge-stopper / overvoltage disconnect controller and external MOSFET(s) in a manual-solderable package, or a properly coordinated upstream source/transient protection solution.
- A fast TVS may still be used for very fast edges, but it is not by itself the 40V clamp. Its VRWM, dynamic clamp at actual surge current, source impedance and MOSFET/controller SOA must be coordinated.
- Do not connect the ECU buck-boost controller directly to an unqualified 30V jack until this protection is designed.
- Test VIN pin waveform with an oscilloscope under plug/unplug, cable inductance, source startup/shutdown and specified surge tests. Maintain margin below 38V operating and never exceed 40V absolute.
Candidate overvoltage protection parts are not selected in this revision.

## 3. Load envelope and output requirements
- VIN continuous: 24–30V DC.
- VOUT: 24.0V regulated.
- Previous observed ECU operating current: approximately 140mA; not a guaranteed maximum and no startup/inrush characterization is available.
- Converter sizing envelope: 0.5A continuous (12W) provisional.
- Fixed output current limit: target 0.5A provisional, but not frozen until ECU inrush and all normal states are measured.
- ECU_EN must be hardware-default OFF during startup, MCU reset, brownout, watchdog timeout and loss of control power.
- PGOOD and current-limit/fault state should be reported to ESP32.
- Do not connect a real ECU until the bench power stage and current-limit behavior are validated with electronic load/fixture.

## 4. Operating region
For the specified range, VIN is never intentionally below VOUT:
- VIN=30V: buck region, ratio VOUT/VIN=0.8.
- VIN=27V: buck region, ratio≈0.889.
- VIN=24V: buck-boost transition region (VIN≈VOUT).
The equal-input/output point must be tested specifically; do not assume ordinary buck ripple equations exactly describe transition-mode waveforms.

## 5. First-pass inductor calculation (buck-region bound)
Use the LTC3789 datasheet buck ripple equation at VIN(MAX)=30V:
ΔIL = VOUT × (VIN−VOUT) / (f × L × VIN)
Target ripple: 30% of 0.5A = 0.15A p-p.
Select f=400kHz as a calculation starting point:
Lmin = 24×(30−24) / (400kHz × 30 × 0.15A)
Lmin = 80µH.
Select standard candidate L=100µH to provide margin.
At VIN=30V, f=400kHz, L=100µH:
ΔIL ≈ 0.12A p-p, about 24% of 0.5A.
Inductor peak at 0.5A load in buck mode ≈0.56A. This is not the maximum current under fault or crossover. Set preliminary Isat ≥1.5A and Irms ≥0.8A to provide useful margin while current-limit/crossover behavior is confirmed. Prefer shielded SMD with DCR target ≤150mΩ, accessible solder terminals and manufacturer curves for Isat vs temperature. Do not freeze an MPN before loss/size checks.

## 6. Inductor current sense resistor RSENSE — first-pass candidate
For LTC3789 buck mode:
IOUT(MAX,BUCK)=90mV/RSENSE + ΔIL/2.
With ΔIL≈0.12A and a desired converter capacity of at least 0.5A:
RSENSE(MAX)=2×90mV/(2×0.5A−0.12A)≈0.2045Ω.
The datasheet recommends choosing RSENSE below this value with 20–30% margin. A preliminary candidate 0.15Ω yields:
IOUT(MAX,BUCK)≈90mV/0.15Ω + 0.06A = 0.66A.
This is the converter's inductor-current protection threshold, not the independent ECU output-current limit. At VIN≈VOUT the buck-boost region uses the peak-sense threshold (nominal 140mV); check the corresponding peak-current limit and waveform with the selected inductor. Use low-inductance shunt, Kelvin traces, adequate pulse rating and tolerance. Do not finalize RSENSE until the crossover and fault conditions are simulated/measured.

## 7. Independent fixed output-current regulation using LTC3789 IOSENSE
The LTC3789 has a separate average input/output current loop:
- R_SENSE2 is placed between the output bulk capacitor and the output decoupling/load capacitor as shown in the official datasheet application figures.
- IOSENSE+ and IOSENSE− measure the drop across this resistor with Kelvin routing.
- ILIM pin selects 50mV (ILIM=SGND), 100mV (floating), or 140mV (ILIM=INTVCC).
- If selecting the 50mV range and target output current 0.5A, first-pass R_SENSE2=50mV/0.5A=0.10Ω.
- At 0.5A, resistor dissipation is I²R=0.025W and drop is 50mV. Use a suitably rated low-inductance 2512 or larger resistor; a 0.1Ω part rated 0.5W provides ample thermal margin, subject to pulse/derating and layout.
- The 50mV threshold has datasheet tolerance; compute worst-case current threshold from min/max electrical characteristics and resistor tolerance.
- This loop regulates current by pulling down ITH; it is not a separate hard-disconnect latch. Evaluate response to short, restart, output collapse and prolonged current limiting. The controller also has short-circuit protection and current foldback, but verify system-level behavior.
- This hardware loop is independent of firmware and is preferable to an MCU-controlled current limit. Add a separate hardware RUN/enable interlock so the output remains OFF unless test conditions are satisfied.
- This may eliminate the separate LTC4368 output breaker, reducing component count and avoiding its 24V hot-swap caveat. Do not remove all secondary protection until short-circuit, reverse current, hot-plug, and output disconnect behavior are validated.
- If a latched-off response is required by risk analysis, add a discrete comparator/latch or external breaker with suitable package and ratings.

## 8. Output feedback
V_FB nominal reference = 0.8V.
For VOUT=24.0V:
VOUT=0.8×(1+Rtop/Rbottom), so Rtop/Rbottom=29.
Example: Rbottom=10.0kΩ and Rtop=290kΩ gives nominal 24.0V. Use 0.1% or 1% resistors after tolerance budget, Kelvin sense from output capacitor/load node as datasheet requires, and verify input bias/error. Confirm resistor voltage ratings and noise filtering. This is a candidate divider only.

## 9. Four MOSFET selection requirements
LTC3789 drives four external N-channel MOSFETs from approximately 5.5V INTVCC. The datasheet explicitly requires logic-level MOSFETs.
For hand assembly, use conventional SO-8 gull-wing parts only; exclude DFN, QFN, PowerPAK, LFPAK, TOLL, LGA and bottom-pad-only packages.
Initial selection envelope:
- VDS rating: 60V minimum; consider 80V if available in conventional SO-8 with acceptable RDS(on)/Qg. Actual transient clamp and SW-node overshoot must be measured.
- RDS(on): target ≤30mΩ at VGS=4.5V or the actual gate drive; do not use threshold voltage as proof of full enhancement.
- Total gate charge Qg: target ≤20–25nC at relevant VGS to control switching loss and INTVCC loading.
- Qgd/Crss: lower is better for switching loss and dv/dt susceptibility.
- Verify SOA, avalanche rating, body-diode recovery, Coss, thermal impedance, and copper requirements.
- For first prototype, using one identical MPN for Q1–Q4 simplifies procurement and assembly, but verify each switch's different conduction/switching loss using the LTC3789 datasheet equations.
- Do not choose MOSFETs by drain-current headline rating alone.
No MPN is frozen yet. SO-8 standard leaded footprint must be checked against the exact manufacturer package drawing.

## 10. Capacitors and layout constraints
- Input ceramic and bulk capacitance sized for 30V bus, ripple RMS and surge clamp coordination; voltage rating ≥50V, preferably 63V for bulk parts where available.
- Output bulk capacitance rated ≥35V; 50V preferred for transient margin.
- Use low-ESR capacitors with manufacturer ripple-current and DC-bias curves.
- Bootstrap capacitors and EXTVCC/INTVCC bypassing exactly per LTC3789 datasheet.
- Keep the four MOSFETs, inductor, current shunt and CIN/COUT commutation loops compact.
- Minimize SW1/SW2 copper area; never route switching nodes under ESP32, ADS8688, reference or analog input networks.
- Separate PGND high-current return from SGND/sense return; join at the recommended quiet point. Kelvin route both RSENSE and RSENSE2.
- Keep feedback and IOSENSE traces away from gate and switch nodes.
- Use wide copper and thermal vias only where they do not violate hand-assembly/inspection constraints.

## 11. Bench validation sequence
1. Build a dedicated power-stage test PCB, not the final main PCB.
2. Populate controller, MOSFETs, inductor, shunts, capacitors and input overvoltage protection.
3. Power from a programmable supply with current limit; no ECU connected.
4. Test VIN=24, 27, 30V at no load, 140mA, 250mA and 500mA.
5. Capture VOUT, SW1/SW2, inductor current, VIN at controller pins and gate waveforms.
6. Test VIN=24V crossover, load steps and startup/shutdown repeatedly.
7. Test the 0.5A output current loop with electronic load, including controlled overload and short-circuit fixture; confirm worst-case trip/limit current and temperature.
8. Test MCU reset/watchdog/brownout and verify hardware RUN stays OFF.
9. Measure MOSFET, inductor, shunt, controller and capacitor temperatures after 30–60 minutes at 500mA.
10. Repeat after input transient protection tests. No ECU connection until all results pass.

## 12. Decision status
Preferred candidate: LTC3789EGN#PBF, SSOP-28. LTC3780 remains secondary fallback only if the input transient strategy guarantees VIN below its 36V absolute maximum with margin.
Preliminary values: 100µH inductor, 0.15Ω inductor RSENSE, 0.10Ω output-current sense resistor with ILIM=SGND/50mV, 400kHz, and 24V feedback divider 290kΩ/10kΩ. These are engineering starting points, not released BOM values.
The input surge stopper/disconnect and transient coordination remain open and are a hard design gate. No manufacturing release and no real ECU connection yet.
