# GS-NEWGEN — power stage architecture and first MOSFET candidate (Rev F)

## 1. Scope and status
This is an engineering study, not a released schematic/BOM. Source: stabilized external 24V supply; jack may continuously receive up to 30V DC. ECU output target 24.0V, provisional 0.5A design ceiling (12W). Earlier observed ECU current around 140mA is not yet a guaranteed max and startup/inrush has not been characterized.
PCB remains 100% SMD, manually assembled. Prohibited for first boards: BGA, CSP/WLCSP, LGA, QFN, DFN, TDSON/SuperSO8, PowerPAK and bottom-pad-only packages. Preferred: SO-8 conventional gull-wing, MSOP, SSOP, SOT-23 only for low dissipation, passives 0805 and larger power passives.

## 2. Controller and package
Preferred controller candidate remains LTC3789IGN#PBF, 28-lead narrow SSOP (GN). Do not use the QFN/UFD version. The GN package has θJA listed as 80°C/W; thermal design must include its internal LDO and gate-drive consumption. Datasheet lists both EGN and IGN order codes at −40°C to +125°C, but Note 2 says E-grade guaranteed performance 0°C to 85°C while I-grade is guaranteed over −40°C to +125°C. IGN is preferred for full industrial guarantee.
Datasheet:
https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf

Pin mapping from LTC3789 GN pinout:
1 VFB; 2 SS; 3 SENSE+; 4 SENSE−; 5 ITH; 6 SGND; 7 MODE/PLLIN; 8 FREQ; 9 RUN; 10 VINSNS; 11 VOUTSNS; 12 ILIM; 13 IOSENSE+; 14 IOSENSE−; 15 TRIM; 16 SW2; 17 TG2; 18 BOOST2; 19 BG2; 20 EXTVCC; 21 INTVCC; 22 VIN; 23 BG1; 24 PGND; 25 BOOST1; 26 TG1; 27 SW1; 28 PGOOD.
Copy the official typical-application topology and pin connectivity, then adapt only values. Do not derive switch-node connections from pin names alone.

## 3. Proposed functional net architecture
Input path:
J1+ → F1 → LTC4367 protected back-to-back MOSFET stage → VIN_PROT.
J1− → PGND/SGND return architecture, with power and signal returns joined at the controller's recommended quiet/star point.
VIN_PROT branches independently to:
A) LTC3789 VIN and its local CIN network, supplying the 24V ECU buck-boost output.
B) auxiliary 5V converter input.
The 3.3V rail is derived from 5V through its own converter.
Do not route high-current ECU converter switching current through ESP32/ADC ground paths.

ECU buck-boost power stage:
- Input bridge switches QA/QB on the VIN_PROT side.
- Output bridge switches QD/QC on the VOUT_ECU side.
- One inductor between SW1 and SW2 exactly as LTC3789 Figure 1.
- RSENSE in series with the inductor current path and Kelvin sensed by SENSE+/SENSE−.
- RSENSE2 in the output-current-sense position shown in the LTC3789 Figure 7; IOSENSE+/− Kelvin-sense this resistor.
- Output bulk capacitors and load-side decoupling must remain on the correct sides of RSENSE2 per Figure 7.
- Output connector J_ECU provides +24V_PROTECTED and dedicated power return. Add a physical test point on both nets.
- RUN is hardware-default OFF until the board's supply protection and power-good logic are valid. MCU may request enable, but cannot override UV/OV protection.

## 4. First conventional SO-8 MOSFET candidate for QA–QD
Candidate: Diodes Incorporated DMT67M8LSS.
Official page: https://www.diodes.com/part/view/DMT67M8LSS
Published parameters:
- N-channel, 60V VDS.
- Conventional SO-8 package.
- RDS(on) max 8.4mΩ at VGS=4.5V; 6.6mΩ at 10V.
- Qg typical 20nC at VGS=4.5V.
- ID headline 14.8A at 25°C; this is not a board-level allowable current.
- Manufacturer marks 100% UIS production tested.
Why candidate: meets manual solderability preference, 60V rating and 4.5V RDS(on) test condition compatible with LTC3789's approximately 5.5V gate-drive rail.
Restrictions: 60V is a starting voltage class, not yet approved. Need measure switch-node ringing and prove margin under 30V input, hot-plug and switching conditions. Verify full datasheet SOA, transient thermal impedance, RDS(on) temperature multiplier, VGS(max), Qg/Qgd, Coss, reverse recovery and exact package drawing/land pattern. Confirm supply-chain availability and genuine source before procurement.
Do not use DMT67M8LSS for the LTC4367 input protection pair without separately checking gate leakage and linear SOA; the LTC4367 gate charge pump has only 35µA pull-up current and leakage can materially affect turn-on.
No MOSFET is approved for production in this revision.

## 5. Switching-frequency and inductor trade study
Earlier study assumed 400kHz and 100µH. With the DMT67M8LSS typical Qg=20nC, a first-order gate-charge estimate for four devices is:
I_GATE,AVG ≈ 4 × Qg × fSW.
At 400kHz: about 32mA typical.
At 200kHz: about 16mA typical.
This is a simplified estimate; actual gate activity depends on operating region and gate charge at the actual voltage. The LTC3789's internal 5.5V LDO must dissipate approximately (VIN−5.5V) × gate-drive current plus its own/control losses. At 30V input, 400kHz may create significant thermal burden in the SSOP controller (θJA 80°C/W). Start simulation and prototype evaluation at 200kHz, then compare 300/400kHz only after thermal analysis. Do not freeze frequency yet.
At VIN=30V, VOUT=24V, buck ripple:
ΔIL = VOUT/(fSW × L) × (1−VOUT/VIN).
For 200kHz and L=220µH: ΔIL ≈ 0.109A p-p (21.8% of 0.5A).
At minimum oscillator frequency 175kHz: ΔIL ≈ 0.125A p-p (25%).
Thus 220µH is a better first inductor candidate if 200kHz is chosen. Require Isat >=1.5A provisionally, Irms >=0.8A, shielded construction, documented DCR and core-loss curves. Check size and DCR; do not select MPN until simulation and transient load tests.
At VIN=24V the converter is at the buck/boost transition; the buck ripple equation above does not describe the transition. Simulate and measure that point separately. If the source can sag below 24V at the board, calculate boost operation using the official boost ripple and RSENSE equations before release.

## 6. Current sense and output limit
Do not confuse:
- RSENSE: inductor current-mode peak/valley sensing.
- RSENSE2: average output/input current regulation via IOSENSE.
The Rev E output-limit candidate remains RSENSE2=0.100Ω ±1%, ILIM=SGND (nominal 50mV). Estimated threshold based only on published comparator and shunt tolerance is approximately 0.475–0.530A. It is not an exact 0.500A trip and not a latched disconnect.
IOSENSE filter starting values: RF+=100Ω, RF−=182Ω, CF=1µF–2.2µF per official Figure 7 topology, pending full compensation analysis and stability testing.
RSENSE=0.15Ω remains provisional. Datasheet maximum current-sense thresholds are 107mV buck and 157mV boost. Recalculate RSENSE using worst-case threshold and ripple in all operating regions; do not retain 0.15Ω as final solely from nominal buck calculation.

## 7. LTC4367 input protection
Preferred controller candidate LTC4367IMS8#PBF, MSOP-8 only; no DFN. It controls two external back-to-back N-MOSFETs. Use its official reference topology, including UV/OV/SHDN resistor ladder, GATE, FAULT, and required gate-source components. Do not assume a simple 2-resistor divider; calculate all thresholds and interactions from the datasheet.
Official datasheet: https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4367.pdf
The 30V continuous maximum must pass. The OV worst-case threshold, including comparator min/max, resistor tolerance, temperature drift and overshoot, must disconnect before the protected rail can approach the LTC3789's 38V operating maximum. No 32–34V setting is frozen.
The controller disconnects; it is not a linear surge absorber. The pass MOSFETs must be checked for VDS and SOA during transients. SMBJ33A is not a standalone clamp below 40V.
The LTC4367's GATE pull-up current is only about 35µA and gate leakage matters. DMT67M8LSS is not selected for this position until leakage and turn-on time are checked. Keep Q_IN1/Q_IN2 open in BOM.

## 8. Thermal first-order checks
For DMT67M8LSS at 0.5A, using RDS(on)=8.4mΩ at 25°C and a provisional hot multiplier 1.5:
Pcond,fully-on = I² × RDS(hot) ≈ 0.5² × 12.6mΩ = 3.15mW per fully-on device.
This is only a conduction lower-bound illustration. Real loss includes duty ratio, switching overlap, Coss, gate-drive, reverse recovery, dead-time/body diode and layout parasitics. In boost/buck-boost, device currents may exceed output current. Calculate each QA–QD separately from the actual operating-region equations and thermal model.
For LTC3789 SSOP θJA=80°C/W, estimate controller dissipation from its own supply current and gate-drive loading; measure case/board temperature and infer junction temperature with datasheet thermal assumptions. The 100mA INTVCC peak rating is not a continuous thermal design target.

## 9. PCB implementation and test points
- U_ECU LTC3789IGN#PBF SSOP-28; U_IN_OV LTC4367IMS8#PBF MSOP-8.
- QA–QD candidate DMT67M8LSS SO-8 conventional; separate footprints and copper pours per switch.
- Q_IN1/Q_IN2 TBD conventional SO-8 only after gate-leakage/SOA qualification.
- Keep high di/dt loops (input ceramic → high-side/low-side MOSFETs → PGND; output bridge → COUT) compact.
- Minimize SW1/SW2 copper and keep away from ESP32, ADC, voltage references and analog measurement channels.
- Kelvin routes for RSENSE, RSENSE2, feedback and IOSENSE.
- Add test points: VIN_RAW, VIN_PROT, GND_POWER, SGND, INTVCC, SW1 (probe loop), SW2 (probe loop), VOUT_ECU, PGOOD, RUN, ITH, IOSENSE+, IOSENSE−, SENSE+, SENSE−, FAULT.
- Use 0805 for small passives; 2512 for shunts; power capacitors 1206/1210 or larger. Provide spacing for iron tip and visual inspection.
- The LTC3789 SSOP GN θJA=80°C/W; no thermal pad exists on GN. Copper and airflow still matter.

## 10. Bench validation gates
1. Verify input protector with programmable supply and electronic load; test 24V, 30V, OV/UV, reverse polarity fixture and controlled transient pulse. ECU disconnected.
2. Verify VIN_PROT overshoot at LTC3789 pins remains within operating limit with margin.
3. Populate power stage on a separate PCB with DMT67M8LSS candidates, current-limited supply and no ECU.
4. Test no-load and 140mA, 250mA, 500mA electronic loads at VIN=24V and 30V; also 27V.
5. Capture VGS/VDS, SW1/SW2, inductor current, VIN_PROT, VOUT and PGOOD.
6. Pay special attention to VIN=VOUT=24V transition; test load steps and startup/shutdown.
7. Validate 0.475–0.530A output-current limit envelope and short-circuit response with protected electronic load; check IOSENSE pin voltages remain inside datasheet limits.
8. Measure LTC3789, MOSFET, inductor, shunt and capacitor temperature after 30–60 minutes at maximum load and high ambient.
9. Test MCU reset/watchdog/brownout; hardware RUN must remain disabled unless explicitly enabled after rails valid.
10. Repeat at 200kHz first. Only consider 300/400kHz if thermal and EMI results support it.
11. ECU real connection only after all tests pass and a separate current-limited first-power procedure is approved.

## 11. Status
- LTC3789IGN#PBF SSOP-28: preferred controller candidate.
- LTC4367IMS8#PBF MSOP-8: preferred input protector candidate.
- DMT67M8LSS SO-8: first candidate for QA–QD, not yet approved.
- Initial switching-frequency evaluation: 200kHz.
- Inductor: 220µH provisional for 200kHz, subject to transition-mode analysis.
- RSENSE2=0.100Ω ±1%, ILIM=SGND: provisional current limit envelope 0.475–0.530A.
- RSENSE=0.15Ω: not approved; recalculate across buck/boost/transition.
- Input protection MOSFETs: no MPN selected.
- No fabrication release; no connection to actual ECU until bench validation.
