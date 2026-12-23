# GS-NEWGEN — 5V and 3V3 auxiliary rails, Rev I

The 5V rail candidate is LMR50410Y5FQDBVRQ1 (fixed 5V FPWM, 4–36V input, 1A headline, SOT-23-6 DBV gull-wing). The 3V3 rail candidate is TLV62568DBVT (2.5–5.5V input, adjustable 1A headline, SOT-23-5 DBV gull-wing), powered from 5V_LOGIC. Both are candidates only; package and thermal constraints must be validated.

5V converter preliminary values: L=4.7uH, Isat>=1.5A, CIN=2.2uF X7R >=50V plus 100nF, COUT=10uF X7R 10/16V, CB=100nF. At 30V input, 5V duty=0.167 and Ton≈79.4ns at 2.1MHz; datasheet minimum on-time is 60ns, so input OV coordination and switching waveform validation are mandatory. Initial continuous load target <=400mA until thermal testing; 1A headline is not a board thermal guarantee.

3V3 converter preliminary values: Rbottom=100k, Rtop=450k for VFB=0.6V; L=2.2uH; CIN=4.7uF X7R 10V; COUT=22uF X7R 6.3/10V (datasheet recommends 10–47uF). Initial continuous target <=600mA, transient test to 800mA. DBV SOT-23-5 has five gull-wing leads and no bottom thermal pad. No PG pin on this variant; use a separate 3V3 reset supervisor if needed.

Previous TPS54360B PowerPAD and TPS54202H DDC/THN candidates are rejected for first hand-soldered board. The 5V rail's actual load budget must be measured, including 3V3 buck input power and any direct 5V display/backlight loads. If 5V total exceeds 400mA continuous or thermal results are poor, select a larger gull-wing SOIC/HSOIC device. Keep analog and digital returns controlled, isolate ECU power return, and provide test points for VIN_PROT, 8V_AUX, 5V_LOGIC, 3V3_DIGITAL and RESET_3V3.

Test separately at 24V and 30V input; load 5V at 50/100/250/400/600mA and 3V3 at 100/300/500/600/800mA. Measure ripple, startup overshoot, inductor current, load-step response and temperature for 30–60min. No BOM/fabrication release until actual ESP32/TFT/ADC current budget and thermal margins are established.