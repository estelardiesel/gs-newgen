# STATUS UPDATE — LTC3780 superseded as primary candidate

This Rev B study is retained for comparison only. The preferred controller candidate is now LTC3789EGN#PBF in narrow SSOP-28, documented in `ECU_24V_LTC3789_SSOP28_ENGINEERING_STUDY_REV_C.md`. The LTC3789 offers 4–38V operating input, 40V absolute maximum, and an integrated programmable average output-current regulation loop. The input transient-protection requirement remains a hard design gate. Do not use this Rev B document as the current BOM/design baseline.

---

# GS-NEWGEN — LTC3780 24V ECU rail engineering study (Rev B)

## 1. Candidate and package
Selected candidate for detailed study: LTC3780EG#PBF, 24-lead plastic SSOP (G package), not the 32-lead QFN.
Verified from ADI datasheet Rev G:
- VIN operating range 4–36 V.
- VOUT regulation range 0.8–30 V.
- Non-inverting 4-switch synchronous buck-boost; supports VIN below/equal/above VOUT.
- 200–400 kHz.
- Four external N-channel MOSFETs and one inductor.
- PGOOD, soft-start, output overvoltage comparator, foldback current limit.
- 24-lead SSOP is gull-wing, no exposed thermal pad; package thermal resistance in datasheet is 130 °C/W (board dependent).
- LTC3780EG rated -40 to +85 °C; LTC3780IG -40 to +125 °C, both in same SSOP package. Temperature grade to be selected from actual operating environment.
Sources: ADI LTC3780 datasheet Rev G, pp.1–2; product page.
https://www.analog.com/media/en/technical-documentation/data-sheets/LTC3780.pdf
https://www.analog.com/en/products/ltc3780.html

## 2. Why this fits our supply requirement
The instrument jack accepts a regulated 24 V nominal source and 24–30 V continuous. The ECU rail must be 24.0 V regulated at VIN=24, 27 and 30 V. A buck-only stage cannot maintain 24 V when VIN=24 V, and direct feed would expose the ECU to 30 V. The 4-switch buck-boost is therefore the correct topology class.
Do not confuse the ECU 24V output with the 5V/3V3 electronics rails.

## 3. Provisional load envelope
Previously recorded measured/observed normal ECU current: approximately 140 mA. This is not a guaranteed maximum and does not characterize startup/inrush, solenoid states, fault states or unit variation.
Until those are measured, use a provisional design envelope:
- VOUT=24.0 V.
- Continuous current design target=0.5 A (12 W).
- Hardware current limit threshold remains TBD; it must be above measured normal inrush and below the safe current for the ECU, harness and connector.
- Do not assume 0.5 A is the final safe limit; it is a converter sizing envelope only.

Power budget:
- At 140 mA: POUT=3.36 W.
- At 0.5 A: POUT=12 W.
At assumed 90% efficiency:
- 140 mA load, VIN=24 V: IIN≈3.36/(0.9×24)=0.156 A.
- 0.5 A load, VIN=24 V: IIN≈12/(0.9×24)=0.556 A.
- 0.5 A load, VIN=30 V: IIN≈12/(0.9×30)=0.444 A.
These are estimates only; actual efficiency in the VIN≈VOUT crossover region must be measured.

## 4. Operating regions and key risk
- VIN=30 V: buck region, ratio approximately 24/30=0.8 (ideal duty estimate only).
- VIN=24 V: VIN equals VOUT; the controller transitions around buck/boost crossover. The controller supports this operating point, but ripple, switching pattern, efficiency and transient behavior must be validated experimentally.
- VIN=27 V: buck region, ideal duty≈24/27=0.889.
- Do not infer actual duty or inductor ripple from the simple buck relation in the transition region.

## 5. Main controller pins — SSOP-24 G package
Pin numbers verified from datasheet top-view drawing:
| Pin | Name | Function |
|---:|---|---|
| 1 | PGOOD | Open-drain power-good status |
| 2 | SS | Soft-start capacitor |
| 3 | SENSE+ | Positive current-sense input |
| 4 | SENSE− | Negative current-sense input |
| 5 | ITH | Current control / compensation |
| 6 | VOSENSE | Output voltage feedback |
| 7 | SGND | Signal ground |
| 8 | RUN | Enable / undervoltage control |
| 9 | FCB | Mode control |
| 10 | PLLFLTR | PLL filter |
| 11 | PLLIN | Synchronization input |
| 12 | STBYMD | Standby mode control |
| 13 | BOOST2 | Bootstrap supply for TG2 |
| 14 | TG2 | Gate drive for high-side MOSFET 2 |
| 15 | SW2 | Switching node 2 |
| 16 | BG2 | Gate drive for low-side MOSFET 2 |
| 17 | PGND | Power ground |
| 18 | BG1 | Gate drive for low-side MOSFET 1 |
| 19 | INTVCC | Internal gate-driver supply |
| 20 | EXTVCC | External driver supply input |
| 21 | VIN | Controller supply |
| 22 | SW1 | Switching node 1 |
| 23 | TG1 | Gate drive for high-side MOSFET 1 |
| 24 | BOOST1 | Bootstrap supply for TG1 |

Do not build a symbol from this table alone; verify pin functions and electrical types against the official package drawing and datasheet pin-function section before ERC.

## 6. External power stage
The canonical 4-switch topology has:
- Q1/Q2 input-side half bridge.
- Q3/Q4 output-side half bridge.
- One inductor between the two switching nodes.
- Input and output capacitor banks.
- Current-sense resistor in the location prescribed by the ADI reference design.
- Bootstrap capacitors for both high-side drivers.
- Gate resistors/bootstraps and local ceramic decoupling as specified by datasheet.
- Tight commutation loops and minimum SW copper.

Four MOSFETs are required. Select only after calculating:
- VDS rating with transient margin (not merely 30 V nominal).
- RDS(on) at actual VGS and hot junction.
- Gate charge/Qgd versus 200–400 kHz switching loss.
- SOA and avalanche capability.
- Package with visible gull-wing terminals (e.g., SO-8 only if thermal/current rating is demonstrated); avoid DFN/QFN.
- Thermal copper and current path.
No MOSFET MPN is frozen in this revision.

## 7. Current sensing and converter current limit
The LTC3780 senses inductor current using SENSE+ and SENSE− and an external resistor. The exact sense threshold, resistor calculation and foldback behavior must be taken from datasheet electrical characteristics and the chosen operating mode. Do not reuse the ECU output eFuse limit as the converter inductor-current limit.
The controller's foldback current limit is a converter protection feature, not a substitute for an independent fixed output current limit for the ECU.

## 8. Output voltage feedback
The LTC3780 VOSENSE reference is nominal 0.8 V. For a 24.0 V output, the divider ratio is:
VOUT = 0.8 × (1 + RTOP/RBOTTOM)
RTOP/RBOTTOM = 24/0.8 − 1 = 29.
Example only: RBOTTOM=10.0 kΩ, RTOP=290 kΩ gives nominal 24.0 V. Use series resistors if voltage rating/derating demands; account for reference tolerance, bias current, noise, and Kelvin sensing. Verify exact divider topology and compensation in the ADI design procedure before schematic release.

## 9. Independent ECU output protection
A fixed hardware current limit and output disconnect remain mandatory, independent of firmware. The converter's internal foldback does not guarantee a safe ECU harness current.
Candidate to investigate: LTC4368-1/-2 in 10-lead MSOP with external back-to-back N-MOSFETs and sense resistor. It provides adjustable UV/OV and bidirectional circuit breaker; forward trip is nominal +50 mV / Rsense. For a provisional 0.5 A threshold, first-order Rsense=50mV/0.5A=0.1Ω; resistor dissipation at 0.5A is 25mW. This is only arithmetic, not final design; threshold tolerance, inrush, MOSFET SOA, VOUT sensing, and the datasheet hot-swap limitation must be evaluated.
The LTC4368 datasheet explicitly notes that VOUT cannot be hot-swapped with supplies above 24 V. Our regulated rail is nominally 24 V, but overshoot and load connection sequence must be proven below the relevant limit. If that cannot be guaranteed, choose another architecture. Do not use TPS2662 VSON, because the user's PCB rule excludes VSON/DFN/QFN.
Sources:
https://www.analog.com/en/products/ltc4368.html
https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4368.pdf
https://www.ti.com/product/TPS2662

## 10. Bench characterization before current-limit selection
Use a programmable supply and electronic load; no ECU connected:
1. Record startup current profile of at least the intended set of ECU modules using a separately protected bench supply, if available.
2. Measure steady current in all operating states that the tester will exercise.
3. Capture inrush and transient current with suitable bandwidth and shunt/current probe.
4. Repeat multiple power cycles and module samples.
5. Establish maximum normal current plus margin.
6. Define current-limit threshold and trip time so normal inrush passes but wiring and ECU remain protected.
7. Validate short-circuit behavior using current-limited test fixture, not by shorting an ECU.
8. Verify the output is disabled during ESP32 reset, watchdog, brownout, firmware crash and power sequencing.

## 11. No manufacturing release
The LTC3780 SSOP-24 is the leading candidate for the ECU rail study because it supports equal input/output voltage and has a manually solderable gull-wing package. It is not yet a complete design. MOSFETs, inductor, sense network, compensation, output protection, connector and layout remain open. No PCB fabrication or ECU connection is authorized until calculations, simulation, ERC, bench testing and thermal validation pass.
