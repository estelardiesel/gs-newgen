# Firmware — ADS8688 pipeline acquisition state machine (Design Rev A)

## Purpose
Define an explicit driver state model for the ADS8688 conversion pipeline before binding the code to ESP32 SPI hardware.

## Per-device state
- `configuredRange[channel]`: range programmed for each physical input.
- `pendingChannel`: channel selected for the next conversion.
- `pendingSampleChannel`: channel associated with the conversion currently being read.
- `sampleValid`: false after power-up/reset until a complete valid frame has been completed.
- `lastRawCode[channel]`, `lastTimestamp[channel]`, `qualityFlags[channel]`.

## Frame transaction
1. Assert the selected ADC CS low. This starts acquisition/conversion of the channel selected in the preceding frame.
2. Clock the required serial frame, reading the conversion result for the previously selected channel while writing the channel/range command for the next frame.
3. Deassert CS only after the required final SCLK edge and setup/hold timing.
4. Observe CS-high interval and allow SDO to return to high impedance before selecting another ADC.
5. Associate the received raw code with `pendingSampleChannel`, never with the channel command just transmitted.
6. Set `pendingSampleChannel = pendingChannel` and update `pendingChannel` to the next scheduled input only after successful frame completion.
7. After reset or any configuration change, execute the datasheet-required pipeline priming/discard sequence and mark the first uncertain result invalid.

## Multi-device SPI topology
For seven devices, do not tie all SDO pins directly to a shared MISO node. The preferred hardware concept uses a CS decoder, buffered SCLK/SDI fan-out, and an 8:1 mux selecting one independent SDO line. This follows the TI guidance that an unbuffered star is limited to four devices. See hardware/design/ADS8688_SEVEN_DEVICE_SPI_INTERCONNECT_REV_B.md.

## Required safeguards
- One active-low CS at a time.
- For the seven-device design, disable the CS decoder before changing address lines; update the 8:1 SDO mux to the same ADC; then enable only the selected CS after settling.
- A failed/timeout frame invalidates the affected sample and does not advance the channel association as if successful.
- No stale reading may be shown as a fresh measurement.
- Keep SPI frame construction, channel selection, and raw result association unit-testable without ESP32 hardware.

## Native test cases
1. Reset: first frame cannot be published as a valid sample until pipeline is primed.
2. Channel order: command for channel N+1 must not relabel the result from channel N.
3. Range change: first sample after reconfiguration is invalid until the pipeline is re-primed.
4. SPI timeout: sample invalid; scheduler reports device fault.
5. Device switching: CS outputs are mutually exclusive and decoder is disabled during address changes.
6. End of scan: channel 7 result is collected before wrapping to channel 0.
7. Full scan: all 8 channels have fresh timestamps and no duplicated/missing channel IDs.

## Timing values from TI datasheet SBAS582C
- SCLK maximum: 17 MHz.
- Acquisition time minimum: 1150 ns.
- Conversion time maximum: 850 ns.
- CS high time minimum: 30 ns.
- CS falling to SCLK falling setup: 30 ns.
- SDO returns to 3-state after CS high; t_DZ_CSDO maximum 10 ns.
Use conservative initial SPI clock during bring-up; confirm timing on hardware with logic analyzer.

## Acceptance criteria
- Unit tests prove sample/channel association and pipeline priming.
- Logic-analyzer capture agrees with TI serial timing diagram.
- Eight distinct DC levels are read and assigned to the correct physical channels.
- No channel marked valid after timeout, reset, or range change until primed.
- 1000 repeated eight-channel scans show no channel order corruption.

## Reference
https://www.ti.com/lit/ds/symlink/ads8688.pdf

Status: firmware design specification; hardware driver implementation remains pending protocol-frame verification and board bring-up.
