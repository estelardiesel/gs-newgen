# GS-NEWGEN — analog acquisition and ESP32 interface architecture (Rev J)

## 1. Purpose and constraints
Define the measurement subsystem around the previously considered ADS8688 and ESP32, while preserving offline operation and manual PCB assembly.
- Main ECU source remains external stabilized 24V, 30V continuous maximum at input jack.
- Analog measurements are low-voltage ECU pin signals, but exact minimum/maximum, polarity, source impedance and transient envelope must be transcribed from the verified GS1/GS2 pinout tables before finalizing each input network.
- Do not assume every ECU pin is 0–5V or that the ADS input can be connected directly.
- PCB 100% SMD. TSSOP-38, SOIC, MSOP, SOT-23 gull-wing accepted; no BGA/CSP/WLCSP/LGA/QFN/DFN/TDSON/PowerPAK or bottom-pad-only parts.
- Device remains fully offline; no Wi-Fi/Bluetooth dependency in current phase.

## 2. ADC candidate — ADS8688
Preferred ADC candidate: ADS8688IDBT (TSSOP-38 DBT, 0.5mm pitch, visible gull-wing leads).
Official TI product/datasheet:
https://www.ti.com/product/ADS8688
https://www.ti.com/lit/ds/symlink/ads8688.pdf
Key properties:
- 8 multiplexed single-ended channels, 16-bit SAR, aggregate throughput up to 500kSPS.
- SPI-compatible interface; digital I/O supply range 1.65–5.25V, allowing 3.3V interface to ESP32.
- AVDD 4.75–5.25V; use clean 5V analog supply.
- Internal 4.096V reference; reference decoupling must follow datasheet.
- Per-channel ranges: ±10.24V, ±5.12V, ±2.56V, 0–10.24V and 0–5.12V.
- Constant 1MΩ resistive input impedance.
- Integrated input overvoltage protection up to ±20V; this is not permission to apply 24V/30V directly. Normal full-scale range remains at most ±10.24V or 0–10.24V, and absolute/fault conditions need external network.
- Typical power consumption 65mW.
- TSSOP-38 is gull-wing and hand-solderable with flux, magnification and adequate courtyard; pitch is fine (0.5mm), so provide solder-mask-defined pads only per TI land pattern, no crowded neighboring parts.
Important: ADS8688 is 8 channels, not 8 simultaneous sample-and-hold channels; inputs are multiplexed. Total throughput 500kSPS shared across active channels. At 8-channel scan, theoretical maximum is 62.5kSPS/channel before firmware overhead and settling constraints.

## 3. SPI and digital interface
Use a dedicated SPI peripheral/bus segment for ADS8688:
- SCLK from ESP32-S3 (or selected ESP32 module), MOSI/SDI, MISO/SDO, CS_N, and optional BUSY/RESET.
- IOVDD = 3.3V_LOGIC; verify exact ADS8688 timing and VIH/VIL at 3.3V and ESP32 pin drive.
- AVDD = 5V_ANALOG, separately filtered from noisy 5V switching node with ferrite/RC only after current and stability review.
- Common reference ground returns at ADC analog star point. SPI return current should not flow through sensitive analog input returns.
- Series resistors 22–47Ω at ESP32 source for SCLK and MOSI as optional damping footprints; start DNI/0Ω and populate only if edge ringing/EMI is measured. CS may use 22–47Ω optional. Do not add arbitrary series resistance to MISO without timing check.
- Pull-up on CS_N to 3.3V (10kΩ preliminary) so ADC stays deselected during MCU reset.
- Hardware RESET/BUSY handling per datasheet. Do not assume pin polarity or timing without matching firmware driver.
- Place 100nF plus 1µF local AVDD decoupling and separate IOVDD decoupling exactly at supply pins; reference capacitors per datasheet typical application. Keep the reference/analog supply away from SW nodes.
- Firmware must read the correct command/response pipeline and observe BUSY/conversion timing. Verify register readback at power-up before enabling ECU power stage.

## 4. Analog input architecture — no direct 24/30V connection
Each ECU signal connector pin passes through a dedicated channel front end before ADS8688:
Connector → series protection element → optional range divider / filter → ADC input.
The ADS8688's ±20V integrated fault protection is not sufficient for a 30V signal, and 24V/30V must never be connected directly to an ADC channel.
The exact pin voltage envelope has not yet been supplied in a machine-readable verified table for this revision. Therefore no final divider, clamp, or gain is approved yet.
A conservative 0–30V engineering measurement option is studied below only as an illustrative wide-range channel, not the default for every ECU signal.

### 4.1 Illustrative 0–30V divider and ADC loading
ADS8688 input impedance is 1MΩ. Divider calculations must include this load; do not calculate as an unloaded divider.
Candidate values for a 0–30V unipolar channel:
- R_TOP = 270kΩ, 0.1%, 0805 (from connector to ADC node).
- R_BOTTOM = 100kΩ, 0.1%, 0805 (ADC node to AGND).
- ADS input impedance = 1MΩ in parallel with R_BOTTOM.
Effective lower leg: 100k || 1M = 90.909kΩ.
Loaded ratio: 90.909/(270+90.909) = 0.2519.
At 30V input, ADC pin ≈7.56V, below 10.24V full-scale.
Input resistance seen by ECU ≈360.9kΩ.
Nominal input-referred ADC LSB in 0–10.24V mode: (10.24/65536)/0.2519 ≈0.620mV/LSB, excluding gain/offset/noise and resistor tolerances.
The 270k resistor voltage/power rating and series stack should be checked against any fault voltage; use two series resistors if single resistor working-voltage rating is insufficient. This divider is not a transient-protection design.
Do not populate this divider on low-level channels without confirming signal range and source impedance; it may unnecessarily reduce resolution.

### 4.2 Low-voltage ECU channels
For channels known to remain within a small range (e.g. 0–5V or bipolar low-level signals), select a different per-channel range network after pinout review:
- Use the ADS8688's per-channel programmable input range to improve ADC span.
- Consider direct connection only if maximum normal and fault voltage, polarity, source impedance, and transient conditions are proven within ADS input limits.
- Add a series resistor and low-leakage protection only after leakage, capacitance and settling error are calculated.
- Do not place a generic Schottky clamp to 3.3V/5V on an ADS8688 analog input: its analog input front end supports ranges above AVDD and clamp current/leakage can distort measurements.
- If source impedance is high, or channel loading must be extremely low, consider a buffer stage. Buffer op amp must support input common-mode, output swing, 5V supply, stability with ADC input network, and hand-solderable SOIC/TSSOP package. Do not commit to eight buffers until pin source impedance and accuracy budget are known.

## 5. Input filtering and protection
- Each channel should have an optional series resistor footprint (initial study 1kΩ) and a capacitor footprint at ADC input (initial study 1nF–10nF C0G/X7R) to AGND. These are not final values; derive RC cutoff from signal dynamics and ADC acquisition behavior.
- ADS8688 is multiplexed. Channel-to-channel step changes and source impedance affect settling; validate the full scan sequence and discard/settle samples if required by datasheet.
- Place input protection at connector boundary. For the stable bench supply environment, use resistor networks and optional low-leakage clamp footprints; transient suppression must be coordinated to keep ADC pin below ±20V and normal signal below selected full-scale.
- Protect against accidental connection to 24V/30V by using a high-value divider or a hardware range-select architecture. Never rely on firmware range selection alone to protect the pin.
- Add optional 0Ω links or solder jumpers to isolate individual channels for fault finding; no exposed user-accessible jumper that could route raw 30V directly into ADC without clear mechanical keying/labeling.
- Keep AGND return separate from ECU power ground and switch currents; join at controlled analog star near ADC/power entry per complete ground strategy.
- Add test pads on connector side and ADC side of each input network, with safe probe spacing.

## 6. ESP32 and 3.3V domain
- ESP32 remains offline: disable Wi-Fi/Bluetooth in firmware and do not route antenna-dependent functions as a requirement.
- 3.3V_LOGIC supplies MCU, TFT logic and ADC digital I/O. Confirm exact ESP32 module peak current and TFT backlight current from selected module datasheets.
- Do not power TFT backlight directly from ESP32 GPIO. Use a dedicated transistor/current driver or display module's specified driver circuit.
- Add reset supervisor for 3.3V with open-drain output, threshold around 3.0–3.1V and suitable delay; exact part to be selected after module EN requirements.
- Keep ESP32 boot strap pins free of conflicting external pull states from ADC/TFT. Assign SPI chip-selects and BUSY/reset pins only after exact module pinout is frozen.
- Place ESP32 module/antenna region away from switching inductors and high-current loops even though radio is disabled; this also helps EMI margin.

## 7. TFT 3.5-inch display
The display controller/module MPN and interface voltage have not yet been frozen. The 3.5-inch diagonal alone is not enough to choose its power rail or SPI wiring.
Required data before schematic release:
- Exact module model/controller (e.g. ILI9488 or other; do not assume).
- Logic voltage (3.3V tolerant or 5V), SPI/parallel interface, pinout and connector.
- Backlight LED current and whether a constant-current driver is integrated.
- Touch controller presence (project requirement previously says no touch; maintain no-touch unless scope is changed).
- Peak 3.3V/5V current, display refresh rate, and flex/connector mechanical dimensions.
Use a connector/FFC footprint with mechanical retention; do not route display backlight through the analog ground return.

## 8. Test and calibration strategy
- ADC test fixture must provide traceable 0V, 1V, 2.5V, 5V, 10V and controlled negative levels within selected ADC ranges.
- Verify internal 4.096V reference and ADC offset/gain with precision DMM/source before ECU signals.
- Calibrate each channel's divider ratio independently; store calibration coefficients in nonvolatile memory with version/CRC.
- Verify cross-channel crosstalk, scan settling, noise, 50/60Hz pickup and SPI data integrity.
- Test input fault at each connector channel using current-limited source; do not test with real ECU until protection is validated.
- Validate no analog pin exceeds absolute maximum during all allowed input faults.
- Use oscilloscope with short ground spring to inspect analog ripple and SPI edges.

## 9. Open requirements before freezing analog front end
1. Import the verified GS1/GS2 pin-voltage table with minimum, nominal, maximum, polarity and ECU state (ignition, power-up, active).
2. Identify pins that are unused, CAN-H/CAN-L, supply, ground, PWM or analog outputs. CAN lines are not ordinary analog voltage outputs; if only static differential/common-mode voltage is required, define test state and use suitable differential measurement/protection. Do not attach a single-ended ADC channel to CAN pair and claim bus diagnostics.
3. Define required accuracy (e.g. percent or mV), update rate and whether transient waveform capture is needed.
4. Freeze exact ESP32 module and TFT module/connector.
5. Calculate each channel's divider/buffer/protection using source impedance, ADC input impedance and input fault energy.
6. Freeze ADC input range selection per channel, filter cutoff and firmware scan schedule.
7. Only then draw final schematic and PCB.

## 10. Status
- ADS8688IDBT, TSSOP-38: preferred ADC candidate, hand-solderable gull-wing; 8 muxed channels, 16-bit, 500kSPS aggregate, SPI, 3.3V-compatible IOVDD.
- ESP32 SPI interface: architecture defined, exact pin assignment pending selected module.
- ADS AVDD: 5V clean rail; IOVDD: 3.3V logic.
- 0–30V divider 270k/100k: illustrative only, calculated including 1MΩ ADC input load; not approved for ECU low-level pins.
- Input front-end: not frozen pending verified pin voltage/source impedance table.
- TFT: 3.5-inch, no touch, exact controller/module MPN pending.
- No raw 24/30V directly to ADC.
- No ECU connection, no PCB fabrication release.
