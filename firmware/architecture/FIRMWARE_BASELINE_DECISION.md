# Firmware baseline decision — V1 offline

## Existing repository baseline
The repository currently contains a PlatformIO project using the Arduino framework and TFT_eSPI. The V1 firmware work should preserve this build baseline until a deliberate migration decision is approved. Do not silently claim ESP-IDF or LVGL integration: neither is currently the configured build environment.

## Offline policy
- Wi-Fi disabled in production V1.
- Bluetooth disabled in production V1.
- No network, cloud, account, NTP or internet dependency.
- All diagnostics and display functions operate locally.
- Four physical buttons are the proposed control scheme: BACK, NEXT, CONFIRM, START_TEST.
- GPIO assignments are pending the frozen TFT/controller and PCB pin map.

## Display baseline caveat
Current PlatformIO configuration contains TFT_eSPI with ILI9488 and 320x480 settings. This is not yet a frozen hardware selection. Confirm the exact 3.5-inch TFT module, controller IC, resolution, orientation, voltage levels and interface before assigning GPIOs or releasing the PCB.

## Next implementation sequence
1. Preserve PlatformIO/Arduino baseline and compile existing native tests.
2. Add an explicit offline policy header.
3. Keep acquisition and display update paths non-blocking.
4. Freeze TFT module/controller and button GPIO allocation.
5. Integrate physical SPI adapter only after verifying ADS8688 timing and CS routing.
6. Verify 50-point full scan <=2 seconds on hardware.

## Important analog warning
The current firmware/include/voltage_scaling.h contains a preliminary 220 kΩ / 100 kΩ divider model. It is not an approved production front-end: GS source impedance is unknown, ADC loading and protection leakage must be verified, and input protection has not been validated. Do not use this preliminary gain as a manufacturing value or connect a live GS based solely on that calculation.
