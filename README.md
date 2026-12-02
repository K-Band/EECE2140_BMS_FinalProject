# BMS Simulator

A text-based C++ simulation of a lithium-ion battery management system (BMS). The reference cell is the LG 18650HG2 (3.0 Ah, NMC). The program models a series battery pack and tracks charging, energy use, state of charge (SOC), temperature, and warning/fault conditions through a menu-driven console interface.

**EECE 2140 Final Project, Group 07:** Drew Bancroft, Kavi Bandara, Anthony Wang

## Building and Running

Requirements: `g++` with C++17 support and `make`.

```bash
make          # builds the ./bms executable (compiles with -Wall -Wextra, no warnings)
./bms         # runs the simulator
make test     # builds and runs every test in tests/
make clean    # removes build files
```

Without `make` (for example on Windows without MinGW make):

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o bms
```

Run `./bms` from the repository root so relative paths such as `data/sample_load.csv` resolve.

## Example Session

Discharge a full 4-cell pack at 3 A, then check the SOC estimate:

```text
Select an option: 4

===== Discharge Cycle =====
1. Constant current
2. Pulsed current
3. CSV load profile
0. Return to main menu
Enter your choice: 1
Enter current (A): 3
Constant current has been set.

Starting discharge simulation...

===== Running Discharge =====

Discharge completed.
Battery reached the low-SOC limit (10.0%).

===== Discharge Finished =====
Time: 3240.0 s
Voltage: 12.9 V
Current: 3.0 A
SOC: 10.0%
Temperature: 26.8 C
SOC: [#-------------------]
Status: WARNING

Select an option: 5

--- SOC estimate vs. true SOC ---
True SOC:        10.00 %
Estimated SOC:    9.38 %
Error:           -0.62 %
```

The final WARNING is expected: the discharge stops when the pack reaches the low-SOC warning limit (10% by default, adjustable in option 7).

A sample drive-cycle style load profile is included: choose option 4, then 3, and enter `data/sample_load.csv`.

## Menu

| Option | Task | Description | Owner |
|---|---|---|---|
| 1 | T1 | Configure pack (cell count, capacity, resistance, starting SOC) | Kavi |
| 2 | T2 | Show voltage, SOC, and temperature of each cell | Kavi |
| 3 | T3 | Run a CC-CV charge and print a summary | Drew |
| 4 | T4 | Run a discharge (constant, pulsed, or CSV load) | Anthony |
| 5 | T5 | Show SOC estimate vs. true SOC | Drew |
| 6 | T6 | Show energy report (Wh in/out, efficiency, cycles) | Drew |
| 7 | T7 | View/change protection limits and reset a latched fault | Drew |
| 8 | T8 | View the event log | Anthony |
| 9 | T9 | Toggle per-step CSV logging | Anthony |
| 10 | T10 | Run the demo scenario (3 A discharge + event log) | Anthony |
| 0 | T0 | Exit (closes any open log file) | Anthony |

## Conventions

- Current is **positive when discharging** and **negative when charging**.
- SOC is stored as a fraction from 0.0 to 1.0 and shown as a percent.
- Units: volts, amps, amp-hours, seconds, degrees Celsius. Fixed 1 s time step.
- Protection limits for voltage are per cell. A FAULT latches, opens the contactor, and must be reset in option 7.

## Validation

Simulated results checked against hand calculations (LG HG2 pack: 4 cells, 3.0 Ah, 20 mOhm, 25 C ambient).

| Check | Hand calculation | Simulated | How to reproduce |
|---|---|---|---|
| Discharge time, 3 A from 100% to the 10% limit | 0.90 × 3.0 Ah ÷ 3 A = 0.90 h = 3240 s | 3240 s | Option 4 → 1 → 3 |
| SOC after 360 s at 3 A | 1 − (3 A × 360 s ÷ 3600) ÷ 3.0 Ah = 0.90 | 0.90 | `make test` (test_model) |
| Pack voltage at rest, full charge | 4 × 4.200 V = 16.800 V | 16.800 V | Option 1 (defaults) |
| Cell temperature at the end of a 3 A discharge | Steady state: 25 C + I²R / k = 25 + (3² × 0.0196) / 0.1 = 26.8 C | 26.8 C | Option 4 → 1 → 3, then option 2 |
| Cell terminal voltage at 10% SOC under 3 A | OCV − I·R = 3.278 V − 3 A × 0.0196 Ω = 3.219 V | 3.219 V | Option 4 → 1 → 3, then option 2 |

The resistance is 0.0196 Ω rather than 0.020 Ω because it drops about 1% per degree above 25 C, and the cell is near 26.8 C. The thermal time constant is C_th / k = 50 / 0.1 = 500 s, so a 3240 s discharge runs about 6.5 time constants and reaches steady state.

## Plotting a Run

Option 9 logs every time step to a CSV file, which can be charted in Excel or Google Sheets.

1. Run `./bms`, choose **9**, and enter `0` to log to `bms_log.csv`.
2. Run a charge (option 3) or discharge (option 4).
3. Choose **9** again to stop logging, then **0** to exit.
4. Open `bms_log.csv`. Its columns are:

| Column | Unit |
|---|---|
| Time | s |
| Voltage | V (pack) |
| Current | A (positive = discharge) |
| SOC | fraction 0–1 (true) |
| EstimatedSOC | fraction 0–1 (coulomb-counted with sensor noise) |
| Temperature | C (hottest cell) |
| Faulted | 0 or 1 |

5. Insert a line chart with **Time** on the x-axis and one of the other columns as the series. Useful charts: Voltage vs. Time, SOC and EstimatedSOC together vs. Time, and Temperature vs. Time.

Example: pack voltage, cell temperature, and SOC error over time for a 7A discharge on a default battery pack.

![Pack voltage vs. time](docs/figures/7ADisch_VvsT.png)
![Cell temperature vs. time](docs/figures/7ADisch_TempvsT.png)
![SOC Error vs. time](docs/figures/7ADisch_SocEvsT.png)

## Project Structure

```
EECE2140_BMS_FinalProject/
├── Makefile
├── README.md
├── include/                class headers + tasks.h + cell parameters
├── src/
│   ├── main.cpp            menu loop (switch statement)
│   ├── model_tasks.cpp     T1–T2 (Kavi)
│   ├── control_tasks.cpp   T3, T5–T7 (Drew)
│   ├── sim_tasks.cpp       T4, T8–T10, T0 (Anthony)
│   └── <class>.cpp         one source file per class
├── tests/                  test_model.cpp (Kavi), test_control.cpp (Drew), test_sim.cpp (Anthony)
├── data/                   input files (sample_load.csv)
└── docs/                   reports, Excel plan, class diagram
```

## System Design

![Class diagram](docs/class_diagram.png)

`main.cpp` creates one `Simulator` and passes it by reference to each task function. The `Simulator` owns one of every subsystem and runs the fixed time-step loop: each step it checks protection, applies the current to the pack (unless the contactor is open), updates the SOC estimator and energy tracker, re-checks protection, and logs the step.

## Development Workflow

- Each member edits their own task file and classes; shared files change through reviewed pull requests.
- Work on a feature branch and merge through a pull request reviewed by another member.
- `make` must build with zero warnings and `make test` must pass before a pull request is merged.
- Bugs found in testing are tracked as GitHub Issues.
- GitHub Actions builds every pull request with `-Wall -Wextra -Werror` and runs `make test`; a pull request can't merge unless this check passes.