# GS-NEWGEN — auxiliary EXTVCC 8V supply design (Rev H)

## 1. Purpose and status
Design an independent auxiliary buck converter from VIN_PROT (regulated external supply nominal 24V, continuous maximum 30V) to provide 8V to LTC3789 EXTVCC. This reduces internal LDO dissipation in the LTC3789 SSOP-28 GN.
The 8V rail is not a system logic rail. It is dedicated to EXTVCC unless later current budget justifies other use. Do not feed ESP32 or ADC analog rails from it without separate regulation/filtering.
This is a candidate circuit study, not a released schematic/BOM.

## 2. Why EXTVCC is required
LTC3789 internal LDO produces INTVCC nominal 5.5V. When EXTVCC rises above 4.8V, the internal regulator changes its source from VIN to EXTVCC. The EXTVCC operating range for guaranteed INTVCC regulation is 6.5V to 14V; absolute maximum EXTVCC is 14V. Therefore, a regulated 8V rail is within the valid range and provides margin above the 6.5V minimum.
Never connect EXTVCC to 24V or 30V. The 5V logic rail is not acceptable as the preferred source because it is below the specified 6.5V minimum for the EXTVCC-fed regulator.
Source: LTC3789 datasheet, electrical characteristics and EXTVCC pin function:
https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf
Relevant datasheet values: EXTVCC switchover rising 4.8V typical (4.7V min); INTVCC regulated 5.2V min / 5.5V typ / 5.8V max for 6.5V < EXTVCC <14V.

## 3. Candidate controller: LMR51606-Q1
Preferred candidate: LMR51606XFQDBVRQ1 (FPWM, SOT-23-6, automotive grade).
Alternative for light-load efficiency: LMR51606XQDBVRQ1 (PFM, SOT-23-6).
Official product and datasheet:
https://www.ti.com/product/LMR51606-Q1
https://www.ti.com/lit/ds/symlink/lmr51606-q1.pdf
Verified properties:
- 4V to 65V recommended input range; input transient protection up to 70V.
- 0.6A continuous output rating.
- Fixed 400kHz.
- 0.8V feedback reference, 0.792V min / 0.808V max.
- Internal synchronous MOSFETs, internal compensation, soft start, cycle-by-cycle current limit, hiccup short-circuit protection and thermal shutdown.
- DBV SOT-23-6 package, 2.90mm × 2.80mm; six visible gull-wing terminals; no exposed thermal pad.
- AEC-Q100 grade 1, −40°C to +125°C ambient; junction range −40°C to +150°C.
This package is small but still hand-solderable with magnification and flux. Provide generous courtyard and test pads. Do not confuse with LM5164 HSOIC PowerPAD: LM5164 uses a bottom exposed PowerPAD and is rejected for this assembly rule.
The LMR51606-Q1 thermal table lists θJA 147.8°C/W on JEDEC board and effective 67.2°C/W on EVM; actual GS-NEWGEN PCB thermal behavior must be measured. SOT-23 copper layout is important.

## 4. Output setpoint calculation
LMR51606-Q1 feedback reference nominal 0.800V.
Equation: VOUT = VREF × (1 + RFBT/RFBB).
Select RFBB=10.0kΩ, RFBT=90.9kΩ, both 1%, 0805.
Nominal VOUT = 0.8 × (1 + 90.9/10) = 8.072V.
Feedback divider current = 0.8V / 10kΩ = 80µA.
Worst-case output setpoint should be calculated using VREF min/max (0.792–0.808V) and resistor tolerance:
- Low: 0.792 × (1 + 89.991/10.1) ≈ 7.85V.
- High: 0.808 × (1 + 91.809/9.9) ≈ 8.30V.
These are conservative independent-tolerance bounds; actual resistor pair matching/temperature coefficient can improve tracking. Both are within LTC3789 EXTVCC operating range 6.5–14V. Verify output startup overshoot on bench; keep maximum transient comfortably below 14V (target <10V).

## 5. Load budget and power
First-order gate-drive estimate for four DMT67M8LSS candidates at Qg=20nC typical and 200kHz:
I_GATE ≈ 4 × Qg × f = 16mA.
LTC3789 static input current is approximately 3mA typical (datasheet normal mode, excluding dynamic gate charge). First-order INTVCC load budget ≈19mA, not a guaranteed worst-case. Gate charge varies by MOSFET, VDS, VGS and operating mode; use measured EXTVCC/INTVCC current in bench testing.
At 5.5V × 19mA, internal controller/driver load is about 105mW.
If sourced from VIN=30V via internal LDO, first-order LDO loss is (30−5.5)×19mA ≈0.466W.
If sourced from EXTVCC=8V, first-order LDO loss is (8−5.5)×19mA ≈0.048W.
This rough estimate suggests ~90% reduction in LDO dissipation; actual controller dissipation also includes switching and internal losses and must be measured.
The 8V converter output power for 19mA is 0.152W. Even at 50mA it is 0.4W. The 0.6A rating provides ample electrical margin; do not design to the headline rating without thermal verification.

## 6. Preliminary passive selection and calculation
Use the TI design equations and 400kHz application examples as starting point. No passive MPN is released yet.
- L_AUX: 68µH shielded SMD, initial value. Estimate at VIN=30V, VOUT=8.07V, f=400kHz, ripple target around 0.2A:
  ΔIL = VOUT(VIN−VOUT)/(VIN×L×f) ≈ 0.21A p-p.
  Require Isat ≥1.5A provisionally; Irms ≥0.5A; DCR and core loss to be checked. Confirm the LMR51606 current-limit and inductor peak margin from the exact datasheet equations.
- CIN_HF: 2.2µF X7R, 100V, 1206 or larger, plus 100nF X7R 100V close to VIN/GND. TI recommends high-frequency input capacitance ≥2.2µF and voltage rating above max VIN; 100V gives derating margin at 30V.
- COUT: 22µF X7R, 25V, 1206/1210 or larger; check effective capacitance at 8.1V DC bias. A second 10µF/25V footprint may be fitted if load-step testing requires it.
- CBOOT: 100nF X7R, 16V or higher, between CB and SW, close to pins.
- RFBT=90.9kΩ 1%, RFBB=10.0kΩ 1%, 0805, close to FB.
- EN: do not float. Initial concept is enable from VIN_PROT through the datasheet-approved connection or a resistor divider/supervisor that ensures EXTVCC is not left enabled during input faults. Final EN threshold network remains open pending sequencing review.
- PGOOD is open-drain; optional pull-up to 3.3V and MCU status input. It is not the only hardware interlock.

## 7. Startup, sequencing and fault behavior
VIN_PROT powers the LMR51606 auxiliary buck as soon as the input protector enables. The LTC3789 initially powers INTVCC from VIN, then switches to EXTVCC once 8V rises above approximately 4.8V. This transition is expected and supported by the datasheet.
Potential startup issue: during the interval before 8V is valid, LTC3789 internal LDO can dissipate more power. Keep LTC3789 RUN held low until:
1) VIN_PROT is valid,
2) 8V_AUX is within an accepted window (target 7.5–8.5V),
3) auxiliary PGOOD is asserted,
4) the input protector FAULT signal indicates no fault.
Only then may MCU/hardware logic release RUN. A hardware AND/interlock must ensure firmware cannot override input UV/OV or power-good failure.
If 8V_AUX falls below 6.5V while LTC3789 is running, INTVCC regulation from EXTVCC is no longer guaranteed. Use PGOOD/fault logic to pull RUN low before this occurs; validate timing with a falling-supply test. Add an optional supervisor/comparator if PGOOD threshold does not provide adequate margin.
Do not tie LMR51606 PGOOD and LTC4367 FAULT directly together without open-drain polarity/pull-up review. Separate nets to logic.
During reverse polarity or OV disconnect, VIN_PROT falls; both the auxiliary rail and LTC3789 must shut down cleanly. Check discharge/backfeed paths, especially output capacitors and EXTVCC.
No ECU connection during these tests.

## 8. LMR51606-Q1 pin-level connection schedule
1 CB: 100nF bootstrap capacitor to SW.
2 GND: power ground; short return to CIN/COUT local ground.
3 FB: midpoint of 90.9kΩ/10.0kΩ feedback divider.
4 EN: controlled enable; never floating.
5 VIN: VIN_PROT, local 2.2µF/100V and 100nF/100V bypass.
6 SW: switch node to 68µH inductor; keep copper short.
Output node after inductor is 8V_AUX, with COUT to GND.
The exact reference application topology and pinout are on datasheet pages 3 and 15–21; follow the recommended layout, not a generic buck layout.

## 9. Layout and hand-assembly
- SOT-23-6 has six accessible gull-wing leads; use standard DBV footprint, no thermal pad.
- Place CIN directly between VIN pin 5 and GND pin 2.
- Place CBOOT directly between CB pin 1 and SW pin 6.
- Keep SW copper compact and away from FB divider and LTC3789 analog nodes.
- Place L_AUX close to SW; COUT close to inductor output and ground return.
- Place feedback resistors adjacent to FB pin and sense VOUT at the output capacitor.
- Use 0805 passives where practical; 1206/1210 for power capacitors.
- Provide 8V_AUX, VIN_PROT, PGOOD_AUX and GND test pads.
- Keep enough courtyard around SOT-23 for soldering iron access and visual inspection.
- No via-in-pad, no bottom-pad component, no BGA/CSP/WLCSP/LGA/QFN/DFN/PowerPAD/TDSON/SuperSO8.

## 10. Bench validation gates
1. Test LMR51606-Q1 alone at VIN=24V and 30V with electronic load 0, 20, 50 and 100mA; no LTC3789 initially.
2. Verify output DC setpoint, ripple, startup overshoot, short-circuit hiccup and recovery.
3. Verify 8V rail stays 7.5–8.5V at expected 20–50mA load.
4. Measure IC temperature at 30V input, 50mA output, 30–60min; compare with thermal estimate.
5. Test input interruptions and slow ramps; check for repeated startup oscillation.
6. Connect EXTVCC to LTC3789 only after 8V standalone validation; start with LTC3789 RUN held low.
7. Measure INTVCC and EXTVCC current, controller temperature at VIN=30V and 200kHz.
8. Simulate and test falling 8V rail; ensure RUN is disabled before EXTVCC falls below 6.5V.
9. Test 24V/30V input, no load and representative electronic loads, with ECU disconnected.
10. No fabrication release until simulation, ERC, thermal and bench gates pass.

## 11. Status
- LMR51606XFQDBVRQ1 (FPWM) SOT-23-6: preferred candidate, not approved for purchase/fabrication.
- LMR51606XQDBVRQ1 (PFM) SOT-23-6: alternate candidate.
- VOUT target 8.072V nominal from 90.9kΩ / 10.0kΩ at VREF=0.8V.
- L_AUX 68µH; CIN 2.2µF/100V + 100nF/100V; COUT 22µF/25V; CBOOT 100nF/16V: provisional.
- Estimated EXTVCC load 19mA first-order; validate actual current.
- LTC3789 RUN interlocked to VIN_PROT, PGOOD_AUX and LTC4367 FAULT.
- No released BOM, no fabrication, no ECU connection.
