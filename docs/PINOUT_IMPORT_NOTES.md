# GS1 pin mapping — import notes

The original mapping CSV was copied from the private legacy repository:
GS-PRO-1.0/docs/mapeamento-pinos-externos-gs1.csv

The CSV is preserved as source data at hardware/pinout/gs1_pin_mapping.csv.

Important:
- The source has 36 mapped external positions across connectors A and B.
- reference_voltage_v is a recorded reference value, not an approved min/max tolerance.
- Some listed functions mention CAN, tachograph, rotation sensors and solenoid commands. The user has confirmed that the tester's V1 purpose is to measure DC voltage returns only. This does not establish that those vehicle functions are electrically static under every operating condition; validate the specified bench test condition with instruments.
- Ground and ECU supply pins must not be treated as ordinary signal-return channels.
- A1 CAN-H = 6.0 V and A4 CAN-L = 18.1 V are unusual values for conventional CAN bus levels; preserve the source data but independently verify probe point, grounding, test condition and instrument readings before using them as acceptance criteria.
- Do not automatically mark any channel PASS/FAIL based on the nominal CSV value. Per-pin limits require repeatable measurements on known-good ECUs.
