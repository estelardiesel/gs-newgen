# GS-NEWGEN — LTC3789 SSOP-28 pin-level connectivity and thermal design (Rev G)

## 1. Scope and important correction
This revision converts the Rev F block architecture into pin-level connectivity rules for the LTC3789IGN#PBF, narrow SSOP-28 GN. It is a connectivity specification, not yet a KiCad schematic or released netlist. The official datasheet Figure 1 and Typical Application remain authoritative for switch connections and component orientation.
Official datasheet: https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf

## 2. Verified SSOP-28 GN pin map
This map is specifically for GN SSOP-28. Do not reuse the UFD/QFN pin numbers.
1 VFB
2 SS
3 SENSE+
4 SENSE−
5 ITH
6 SGND
7 MODE/PLLIN
8 FREQ
9 RUN
10 VINSNS
11 VOUTSNS
12 ILIM
13 IOSENSE+
14 IOSENSE−
15 TRIM
16 SW2
17 TG2
18 BOOST2
19 BG2
20 EXTVCC
21 INTVCC
22 VIN
23 BG1
24 PGND
25 BOOST1
26 TG1
27 SW1
28 PGOOD

Package facts: 28-lead narrow SSOP; θJA=80°C/W; no exposed thermal pad. The I-grade is guaranteed across −40°C to +125°C. Do not use UFD QFN pinout or footprint.
Source: LTC3789 datasheet Rev C, pin configuration and Note 2.

## 3. Power bridge functional mapping from official Figure 1
- Switch A = input-side high-side N-MOSFET QA. Gate TG1 (pin 26), bootstrap BOOST1 (pin 25), switch node SW1 (pin 27).
- Switch B = input-side low-side synchronous N-MOSFET QB. Gate BG1 (pin 23); source return to PGND (pin 24); drain joins SW1.
- Switch D = output-side high-side N-MOSFET QD. Gate TG2 (pin 17), bootstrap BOOST2 (pin 18), switch node SW2 (pin 16).
- Switch C = output-side low-side synchronous N-MOSFET QC. Gate BG2 (pin 19); source return to PGND (pin 24); drain joins SW2.
- Inductor L connects between SW1 and SW2 through the series current-sense resistor RSENSE in the exact position/orientation shown in the typical application schematic.
The datasheet's operational sequence confirms buck mode: D held ON, C OFF, A/B PWM; boost mode: A ON, B OFF, C/D PWM; transition region: all four switches PWM in interleaved sequence.
Do not infer drain/source orientation only from switch labels; copy the official application schematic's N-MOSFET symbol orientation and body diode direction exactly.

## 4. Pin-level connectivity schedule
1 VFB: connect to feedback divider from VOUT_ECU to SGND; 0.8V nominal regulation reference. Divider ratio for 24V: Rtop/Rbottom=29. Candidate 290kΩ/10kΩ, 0.1–1%, verify resistor voltage rating/noise and exact quiet ground point.
2 SS: capacitor to SGND. Datasheet internal pull-up current approximately 3µA; choose C_SS only after desired output ramp and load startup are defined. Keep optional DNI footprint for alternate ramp.
3 SENSE+: Kelvin connection to positive side of RSENSE per Figure 1.
4 SENSE−: Kelvin connection to negative side of RSENSE per Figure 1.
5 ITH: compensation network to SGND per typical application. Do not invent R/C values; calculate from output capacitance, ESR, load and control-loop model. Add a nearby test point with high-impedance probe note.
6 SGND: quiet analog reference. Return feedback, compensation, FREQ, ILIM, IOSENSE filter reference and small-signal capacitors here. Connect SGND to PGND at the datasheet-recommended quiet/star point, not through a high-current switch loop.
7 MODE/PLLIN: tie to SGND for forced continuous mode, or INTVCC for pulse-skipping; external clock if synchronized. For initial bench tests, select mode intentionally and provide a jumper/0Ω option rather than floating.
8 FREQ: set with resistor to SGND or voltage per datasheet. The low-frequency nominal point is 200kHz at VFREQ=0V, with 175–225kHz production range. Do not hard-short FREQ to ground without following recommended connection; provide R_FREQ footprint and calculate using the datasheet.
9 RUN: hardware enable. Must default LOW with a physical pull-down; release only when VIN_PROT is valid and auxiliary rails/safety interlock are good. MCU may request enable through an open-drain transistor or logic gate, but cannot override LTC4367 FAULT. RUN ON threshold typical 1.22V, shutdown below 0.5V; use exact threshold/tolerance in logic design.
10 VINSNS: connect to drain of top input-side MOSFET QA / input bridge sense point exactly as specified by datasheet.
11 VOUTSNS: connect to VOUT_ECU.
12 ILIM: tie to SGND for 50mV average current threshold; never float unintentionally. If output current regulation is used, keep the 0.1Ω RSENSE2 and filter topology per datasheet Figure 7.
13 IOSENSE+: Kelvin to the appropriate RSENSE2 terminal per Figure 7.
14 IOSENSE−: Kelvin to the other RSENSE2 terminal per Figure 7. Preserve polarity and filter topology; do not swap.
15 TRIM: connect to SGND for normal operation; never leave floating.
16 SW2: output-side switching node; connect to QD/QC midpoint and inductor end as official Figure 1.
17 TG2: gate of QD, output-side high-side MOSFET.
18 BOOST2: bootstrap capacitor to SW2; bootstrap diode from INTVCC to BOOST2 as in typical application.
19 BG2: gate of QC, output-side low-side MOSFET.
20 EXTVCC: do not connect to 24V. Preferred thermal strategy under study is an auxiliary regulated rail in 6.5–8V range, with startup sequencing and backfeed reviewed. The internal LDO switches from VIN when EXTVCC rises above 4.8V and back to VIN below 4.5V. If no qualified auxiliary rail exists, leave the pin configured exactly as datasheet permits and include worst-case thermal analysis at VIN=30V. A 5V rail is not assumed adequate for guaranteed 5.5V INTVCC regulation.
21 INTVCC: decouple to PGND with at least 4.7µF low-ESR capacitor placed close to pins; observe maximum 6V absolute and 100mA peak rating. This pin powers drivers and control.
22 VIN: connect to VIN_PROT with local high-frequency ceramic and bulk input capacitors, short loop to PGND. Must stay below 38V operating and 40V absolute; input protector overshoot gate remains mandatory.
23 BG1: gate of QB, input-side low-side MOSFET.
24 PGND: high-current driver/power ground; connect to low-side MOSFET source returns and capacitor returns per official layout.
25 BOOST1: bootstrap capacitor to SW1; bootstrap diode from INTVCC to BOOST1 as in typical application.
26 TG1: gate of QA, input-side high-side MOSFET.
27 SW1: input-side switching node; connect to QA/QB midpoint and inductor end as official Figure 1.
28 PGOOD: open-drain output; pull up to 3.3V through resistor for ESP32 input, with common ground and logic-level verification. PGOOD indicates VFB within ±10% window after mask timer; it is not proof of current limit or overcurrent safety.

## 5. EXTVCC thermal design is a critical open item
The earlier simple estimate 4 × Qg × fSW is only a first-order gate-charge estimate. The datasheet explicitly warns dynamic supply current rises with gate charge and frequency. In SSOP GN, θJA=80°C/W and the datasheet provides a thermal example where 28mA at 24V leads to a 125°C junction from 70°C ambient. At 30V the internal LDO dissipation may be worse.
The controller's internal 5.5V LDO powered from VIN can create substantial heat. The datasheet states that when EXTVCC exceeds 4.8V, the VIN-fed LDO turns off; when EXTVCC falls below 4.5V, it turns back on. It recommends powering EXTVCC from a regulated output during normal operation to reduce junction temperature.
For GS-NEWGEN, do not connect EXTVCC to 24V (absolute max 14V). Evaluate a separate 6.5–8V auxiliary buck rail from VIN_PROT, or another safe rail within 6.5–14V. The 5V rail cannot be presumed to provide regulated 5.5V INTVCC. The auxiliary rail must be valid under startup and fault cases; evaluate backfeed and sequencing. Until this is resolved, LTC3789 thermal design is not closed and 200kHz remains only an initial test frequency.

## 6. Power-stage and sensing layout constraints
- Place VIN ceramic capacitors adjacent to QA/QB bridge and PGND return; minimize commutation loop.
- Place output capacitors adjacent to QD/QC bridge and PGND return.
- Keep SW1/SW2 copper short and away from analog inputs, ESP32, ADS8688 and reference.
- Place bootstrap diodes/capacitors adjacent to controller pins and their switch nodes.
- Kelvin-route RSENSE and RSENSE2 directly from resistor pads; no shared power copper.
- SGND and PGND join at one deliberate low-impedance quiet point according to the ADI layout guidance.
- No high-current return through ADC ground or TFT/ESP32 ground trace.
- Test points: VIN_RAW, VIN_PROT, SGND, PGND, INTVCC, EXTVCC, SW1, SW2 (probe ground spring only), VOUT_ECU, RUN, PGOOD, ITH, SENSE+, SENSE−, IOSENSE+, IOSENSE−, FAULT.

## 7. Open decisions before KiCad schematic release
1. Minimum guaranteed voltage of the external 24V supply under full instrument load. The present requirement gives 24V nominal and 30V continuous maximum, but no minimum tolerance.
2. Whether the ECU supply must remain regulated at 24V if the source falls below 24V; if yes, boost operation is a required operating condition.
3. Auxiliary EXTVCC rail design (recommended 6.5–8V) and thermal validation.
4. Exact R_FREQ and operating mode.
5. Exact ITH compensation from the application circuit and loop analysis.
6. RSENSE calculation across buck/transition/boost worst case; 0.15Ω is not approved.
7. Confirm MOSFET DMT67M8LSS SOA, Coss/Crss, temperature derating and 60V VDS margin after measurement.
8. Complete LTC4367 OV/UV ladder and input MOSFET selection.
9. Complete ERC, LTspice and bench test plan.
No real ECU connection and no PCB fabrication release until all gates pass.

## 8. Manufacturing requirement
Entire PCB 100% SMD, hand-assembly friendly. The LTC3789 must be SSOP-28 GN, never UFD QFN. All MOSFETs must have visible gull-wing leads (SO-8 conventional preferred). No BGA, CSP/WLCSP, LGA, QFN, DFN, TDSON/SuperSO8 or PowerPAK on first prototype.
