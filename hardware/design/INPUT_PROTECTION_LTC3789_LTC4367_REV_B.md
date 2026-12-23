# GS-NEWGEN — input protection coordination for LTC3789 (Rev B)

## 1. Why Rev A is not sufficient for the new power architecture
The LTC3789 operates up to 38V and has 40V absolute maximum VIN. The input source is specified at 24V nominal and up to 30V continuous. The prior SMBJ33A is not a 33V clamp: 33V is VRWM and the published maximum clamp is 53.3V at the specified pulse current. It cannot by itself protect the LTC3789 VIN pin below 40V.
Therefore, SMBJ33A must not be represented as the primary protection for the LTC3789 input. The same general warning applies to the previous TPS54360B input stage: TVS standoff voltage is not clamping voltage.
Source: ST SMBJ33A datasheet https://www.st.com/resource/en/datasheet/smbj33a.pdf
LTC3789 datasheet https://www.analog.com/media/en/technical-documentation/data-sheets/3789fc.pdf

## 2. Preferred protection architecture for evaluation
J1 → F1 → reverse/overvoltage protection stage → VIN_PROT → separate buck-boost and auxiliary buck branches.
Evaluate LTC4367 in 8-lead MSOP (no DFN) with two external back-to-back N-channel MOSFETs in standard SO-8 gull-wing packages:
- Candidate: LTC4367IMS8#PBF, 8-lead MSOP, −40°C to 85°C; or LTC4367HMS8#PBF if −40°C to 125°C grade is required.
- LTC4367 operating input range 2.5–60V; protection range −40V to +100V.
- Adjustable UV/OV thresholds.
- Reverse-supply protection and control of back-to-back N-MOSFETs.
- The LTC4367 disconnects the downstream load during overvoltage rather than linearly clamping it; the MOSFETs must be rated and checked for transient SOA and VDS.
- The LTC4367-1 variant has 500µs recovery after fault versus 32ms for standard variant. Select only after defining desired recovery behavior.
- This part is a protection controller, not a surge energy absorber by itself. The MOSFETs, input capacitance, source impedance and transient waveform determine stress.
Official sources:
https://www.analog.com/en/products/ltc4367.html
https://www.analog.com/media/en/technical-documentation/data-sheets/ltc4367.pdf

## 3. Overvoltage threshold target
The input must pass 30V continuous without nuisance trips but disconnect before the downstream VIN_PROT can approach the LTC3789 38V operating ceiling. Initial threshold study window: 32–34V.
This is not a selected threshold. Calculate actual divider values from LTC4367 OV threshold min/typ/max, resistor tolerance, temperature drift, source ripple and desired hysteresis. Target the highest worst-case trip threshold with at least several volts of margin below 38V. If the threshold tolerance cannot guarantee this, select a different downstream controller or add another protection stage.
Undervoltage threshold can prevent operation below the minimum source level needed for stable output. The input source is specified 24–30V; choose UV only after measuring source droop under full load.
No direct battery/vehicle harness connection is authorized. Current specification is a regulated external bench supply.

## 4. Fast transient coordination
- LTC4367 is designed to tolerate high-voltage supply events and disconnect the downstream load. Verify response time and downstream overshoot using its datasheet and bench waveform.
- A TVS may remain as a local fast-edge clamp if coordinated with source impedance, fuse, controller and MOSFET SOA. Do not assume SMBJ33A clamps below 40V.
- Select TVS VRWM above 30V continuous with its dynamic clamp and energy considered. A 33V VRWM device may clamp far above 40V, so use only if the LTC4367 pass stage and downstream capacitance can withstand the transient.
- Place the TVS close to the input connector with a short, wide return. Keep the LTC4367 sense/divider nodes away from switching currents.
- Place input bulk capacitance downstream of the disconnect MOSFET as required by LTC4367 application guidance; verify any capacitance on the upstream side does not compromise reverse/OV response.
- Test VIN at the LTC3789 pins with low-inductance probing during plug/unplug, source startup/shutdown, polarity reversal fixture, and defined transient pulses.
- Do not claim ISO 7637 or load-dump compliance unless the full test profile is performed.

## 5. Reverse polarity and fuse
The LTC4367 drives back-to-back N-MOSFETs for reverse input blocking. This may replace the series Schottky DREV and reduce normal voltage drop and heat.
Do not remove DREV from the PCB until the LTC4367 + MOSFET implementation is validated for reverse voltage, gate discharge, body diode orientation, and startup. Retain optional footprint or jumper strategy for first prototype.
F1 remains upstream near J1. Select fuse time-current curve, DC interrupt rating and I²t after measuring total instrument inrush and maximum current. The previous 1.5A slow-blow remains a candidate only.

## 6. MOSFET requirements for the input protection stage
- Standard SO-8 gull-wing only; no DFN/QFN/PowerPAK/LGA.
- VDS rating must exceed maximum transient seen across either device with margin; evaluate 60V vs 80V class only after defining surge profile.
- Check RDS(on) at actual gate voltage, VGS(max), Qg, body diode, avalanche, SOA during linear/turn-off stress and thermal impedance.
- Back-to-back topology means each MOSFET can see full input or transient voltage depending on condition; calculate both polarities and fault states.
- Gate resistor/clamp and gate-source discharge components must follow LTC4367 datasheet.
No MOSFET MPN selected.

## 7. Test gates
1. Validate OV and UV trip thresholds at 24, 30V and across component tolerances.
2. Verify downstream VIN_PROT remains below 38V operating limit with margin during all defined input transients.
3. Verify reverse polarity causes no damaging downstream voltage/current.
4. Measure MOSFET VDS, VGS, ID and temperature during OV events.
5. Verify recovery timing, latch/retry behavior and no oscillatory restart.
6. Verify 5V, 3V3 and ECU 24V outputs remain disabled/valid as intended.
7. Repeat with maximum total system load and at elevated ambient temperature.
8. Only after these pass, approve the LTC3789 input power stage.

## 8. Current status
LTC4367IMS8#PBF (MSOP-8) with back-to-back standard SO-8 N-MOSFETs is the preferred input protection candidate for evaluation. It is not released for purchase/fabrication. SMBJ33A is not an adequate stand-alone clamp for a 38V-operating / 40V-absolute controller. The 24–30V source remains an external regulated supply only.
