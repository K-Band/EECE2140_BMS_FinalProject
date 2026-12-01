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