#!/usr/bin/env python3
"""Validate ADS8688IDBT pin-map CSV: exact pin coverage 1..38, no duplicates."""
import csv, pathlib, sys
path = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "hardware/design/ADS8688IDBT_PIN_MAP.csv")
with path.open(newline="", encoding="utf-8") as f:
    rows = list(csv.DictReader(f))
pins = [int(row["pin"]) for row in rows]
expected = set(range(1, 39))
assert len(pins) == 38, f"Expected 38 rows, got {len(pins)}"
assert len(set(pins)) == 38, "Duplicate pin numbers found"
assert set(pins) == expected, f"Missing/extra pins: missing={sorted(expected-set(pins))}, extra={sorted(set(pins)-expected)}"
by_num = {int(r["pin"]): r for r in rows}
assert by_num[35]["name"] == "DNC", "Pin 35 must be DNC"
assert by_num[38]["name"] == "CS_N", "Pin 38 must be active-low CS"
assert by_num[34]["name"] == "DVDD" and by_num[9]["name"] == "AVDD"
assert by_num[12]["name"] == "AIN6P" and by_num[14]["name"] == "AIN7P"
print("ADS8688IDBT pin map OK: 38 unique pins, 1..38 covered.")
