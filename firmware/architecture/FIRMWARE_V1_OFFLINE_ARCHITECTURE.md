# GS-NEWGEN — firmware architecture V1 offline

## Operating mode
V1 operates fully offline. Wi-Fi and Bluetooth are disabled in normal firmware operation. No cloud dependency, account, network time or internet connection is required for testing.

## Hardware architecture
- MCU: ESP32 family module, exact variant to be approved before PCB release.
- Display: 3.5-inch TFT, no touch; exact module/controller and interface pending selection.
- ADC: seven ADS8688 devices in final architecture, providing 56 physical ADC inputs; 50 are assigned to measurement points and remaining inputs are reserved/terminated per TI recommendations.
- Pilot board: one ADS8688 and eight analog inputs.
- Input range: 0–28 V DC at GS harness; analog front-end scales and protects each input before ADC.
- Display resolution: 0.1 V. This is display quantization, not an accuracy specification.
- Full scan target: all assigned points within 2 seconds.

## Firmware layers
1. Board support: GPIO, SPI, timers, reset and display interface.
2. ADS8688 driver: initialization, register access, range configuration, channel conversion and status/error checks.
3. Acquisition scheduler: deterministic scan order, per-device chip select, timestamps and timeout handling.
4. Calibration: per-channel gain/offset coefficients, calibration version and validity flags.
5. Diagnostics: thresholds, open/short/overrange/ADC communication fault states where electrically detectable.
6. UI: home, live scan, result summary, channel detail, settings and service/calibration.
7. Storage: optional local nonvolatile configuration/history; no network storage.

## Scan scheduler
- Maintain an explicit table mapping logical measurement IDs to ADC device, ADC channel, GS connector pin and signal class.
- Do not infer physical pin mapping from ADC channel number. Load only reviewed mapping data.
- Scan all active points in a deterministic sequence.
- Capture raw code, converted voltage, timestamp and quality flags.
- Apply per-channel calibration after ADC range conversion.
- Round only for display to 0.1 V; retain higher precision internally.
- Mark stale values if a channel misses its scan deadline.
- Measure complete-scan duration and expose it in diagnostics.
- Target <= 2000 ms from scan start to completion under nominal load.

## Fault handling
- ADC not responding: flag its eight-channel group as acquisition fault; never show old values as current/OK.
- ADC reset or SPI timeout: retry a bounded number of times, then show device fault.
- Out-of-range: flag overrange/underrange; do not clamp silently to a normal value.
- Calibration absent/invalid: show "not calibrated" or service warning, not a green pass.
- Brownout/power-good loss: stop acquisition, mark results invalid and restart into safe idle state.
- Invalid/missing channel mapping: inhibit test start.

## UI behavior
- Idle screen: GS-NEWGEN identity, supply status and "Iniciar teste".
- Scan screen: progress, elapsed time, live channel values and device status.
- Summary: number of normal, abnormal and unavailable channels.
- Detail: logical GS pin, measured voltage, expected range, tolerance and status.
- Service: calibration, firmware version, test self-check and ADC communication diagnostics.
- Physical controls required because TFT is non-touch; exact button count/layout to be confirmed.

## Real-time and throughput
A 2-second scan target is a system-level requirement, not guaranteed by ADC sample-rate headline alone. Measure SPI transaction time, conversion/acquisition settling, mux switching, display refresh interference and firmware overhead on hardware. UI rendering must not block acquisition; use bounded tasks or a cooperative state machine with buffered display updates.

## Security and service
- No Wi-Fi/Bluetooth services in V1 production build.
- Firmware update via wired service interface may be added after interface decision.
- Store calibration with version, checksum and channel identity.
- Provide factory reset/service mode with explicit physical action.

## Acceptance tests
1. Cold boot and brownout recovery.
2. All seven ADCs detected and configured.
3. Repeated complete scans meet <=2.0 s.
4. Voltage accuracy tested at representative points across 0–28 V using traceable reference equipment.
5. Per-channel calibration persistence and checksum.
6. Fault injection: disconnected ADC, SPI timeout, invalid map, overrange, supply sag.
7. TFT updates do not cause missed scans.
8. Verify radio interfaces remain disabled in V1.

## Open decisions
- Exact ESP32 module variant and display controller.
- Button count and wired service port.
- Per-pin expected voltage limits and pass/fail tolerances.
- Final reviewed GS physical pin map.
- Calibration accuracy target and reference method.
