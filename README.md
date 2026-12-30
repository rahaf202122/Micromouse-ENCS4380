# ENCS4380 Micromouse Project - Team T12 (MAR3EE)

Autonomous robot navigation for ENCS4380 Interfacing Techniques, Birzeit University,
first semester 2026/27.

The maze solver is written once in C (`solver.c`) and talks to the mouse only through
the course HAL (`mouse_hal.h`). The same file runs in the mms simulator now and on our
ESP32 robot in later milestones.

## Repository contents

| File / folder | What it is | Written by |
| --- | --- | --- |
| `solver.c` | Our maze solver | Team T12 |
| `mazes/T12_C_small6.txt`, `.goal` | Our maze that a wall follower cannot solve | Team T12 |
| `mouse_hal.h` | The HAL interface (do not modify) | Instructor |
| `hal_sim.c`, `main_sim.c`, `mm_common.c`, `mm_internal.h` | Simulator HAL, logging and map dump | Instructor |
| `example_wallfollow.c` | HAL usage example (not a solution) | Instructor |
| `mazes/practice*.txt`, `.goal` | Practice mazes | Instructor |
| `esp32/micromouse/` | Arduino sketch for the robot (later milestones) | Instructor / Team T12 |
| `Makefile` | Simulator build | Instructor |

## Build and run in mms

Linux / Moodle VM:

```
make
```

In mms, add a mouse with:

- Directory: this folder
- Build command: `gcc -O2 -std=c99 -Wall -Wextra -o solver main_sim.c hal_sim.c mm_common.c solver.c`
- Run command: `./solver` (Windows: build with `-o solver.exe` and run `solver.exe` with its full path)

To test a goal that is not in the centre, copy the maze's `.goal` file to `mm_goal.txt`
in this folder. Delete `mm_goal.txt` afterwards.

## M1 - Simulation (tag `M1`)

### What the solver does

1. **Map and position.** One byte per cell for walls and one for the sides we have seen,
   using `MM_WALL(dir)` bits. A wall is always written on both cells that share it.
   The solver tracks x, y and heading after every move.
2. **Sensing.** `mm_sense()` is relative (left / front / right); it is converted to
   absolute walls using the current heading.
3. **Flood fill.** BFS with a queue (no recursion, the ESP32 stack is small). Every cell
   gets its number of steps to the target, shown on the maze with `mm_label()`.
4. **Explore, return, speed run.** The mouse explores to the goal, re-flooding at every
   cell, then returns to the start, then races to the goal on the shortest proven path,
   driving straight stretches with one `mm_forward(n)`.
5. **Unknown cells.** Unknown sides count as open while exploring (to try the shortest
   path) and as walls in the speed run (so it never hits a surprise wall).
6. **Wrong readings.** A new reading always replaces an old one, and if a move is
   blocked the wall is recorded and the next flood routes around it.
7. **Map dump.** `mm_map_begin()` / `mm_map_cell()` / `mm_map_end()` after every run;
   sides never seen are reported as unknown.

### Testing

- Tested on `practice4_1`, `practice8_1`, `practice8_2`, `practice8_offcentre`
  (with `mm_goal.txt`), `practice16_1` and our own maze: goal reached, back at the start,
  speed run completed, 0 wrong walls in the map dump.
- Builds with `-Wall -Wextra` and no warnings on Windows (MinGW) and Linux
  (Ubuntu 24.04, gcc 13.3).
- Every function was tested in mms on its own; all test screenshots are on our Trello
  board (list M1).

### Our maze: `mazes/T12_C_small6.txt`

6x6, goal (2,2)-(3,3). The goal is an island with one entrance and an open ring around
it, so its walls do not touch the outer frame. A left-hand wall follower loops around it
and never reaches the goal. Our flood-fill solver reaches it in 7 steps, and its speed run
(7 cells) equals the true shortest path.

## How we worked

All four of us wrote the solver together in shared-screen sessions.
We took turns typing: each member wrote parts of the code while the others
reviewed and tested, so everyone contributed to every part
(movement, map, flood fill and strategy).
Each function was tested in mms on its own before being merged, and every test
screenshot is on our Trello M1 card.

AI use: Claude was used as a tutor (explaining concepts and reviewing code) and helped
write and merge parts of the solver, with the instructor's approval. Every function was
explained, tested in mms and logged on Trello by the team.


---


## M2 - 3D chassis (tag `M2`)

Our chassis is designed from scratch in Onshape, about 10 x 11 cm so the robot can turn inside the 16.8 cm corridor, and printed in PLA.

### CAD (Onshape, with full version history)
- Document: https://cad.onshape.com/documents/ba38378e59dc0428abdb1bb8/w/28595387b292d96d0a47c6dc
- Final version "V1 - M2 final": https://cad.onshape.com/documents/ba38378e59dc0428abdb1bb8/v/d1ca0911d7cb907f83306d51

### Files
- **T12_MAR3EE_Lower_Chassis.stl**: lower plate, 100 x 110 x 3 mm
- **T12_MAR3EE_Upper_Deck.stl**: upper deck
- **MAR3EE_Lower_Chassis_Drawing.pdf**: dimensioned drawing of the lower plate
- **T12_MAR3EE_M2_Parts_Measurements.docx**: part measurements, mass budget and bill of materials
- **mass_properties.png**: mass properties and centre of mass from Onshape

### Design summary
- Footprint 100 x 110 mm. Wheel cutouts 48 mm long, waist 68 mm.
- Standoff holes 5 mm diameter at 88 x 98 mm (M3 x 45 mm nylon spacers hold the upper deck).
- Ball caster holes 3.2 mm, 22 mm apart. IMU holes 3 mm, 16 mm apart.
- Four motor-bracket holes at 38 x 19 mm. Power switch opening 13.5 x 8.5 mm.
- Wheelbase (axle to caster mount) about 38 mm.

### Centre of mass
Computed in Onshape (mass properties, PLA 1.24 g/cm3). For the chassis alone, the centre of mass is about on the wheel axle line, at a height of about 27.5 mm. We will check it on the finished robot with a balance test after printing.

### Mass budget
- Purchased parts on the robot: 263 g (see the parts file, section 4).
- Printed body, screws and nuts are added after weighing.
- Lower plate: about 34 g (27,690 mm3 x 1.24 g/cm3).

### Bill of materials
About 380 NIS paid (about 408 NIS with three estimated items), roughly $130 in total, under the $200 limit (see the parts file, section 5).

### M2 submission links
- **Git repository:** https://github.com/rahaf202122/Micromouse-ENCS4380
- **Git tag:** `M2`
- **CAD (Onshape, version "V1 - M2 final"):** https://cad.onshape.com/documents/ba38378e59dc0428abdb1bb8/v/d1ca0911d7cb907f83306d51
- **Trello board (list "M2"):** https://trello.com/b/pUZjuA6m/encs4380-t12-mar3ee
- **Main M2 card:** https://trello.com/c/y07CeUmY
- **Files:** dimensioned drawing (PDF), parts measurements, mass budget and BOM (Word). Both are in this repository.
## M3 - Schematic

The schematic was drawn in KiCad 10. After the first version, the robot hardware changed, so we made an updated schematic that matches the final robot. Both versions are kept in the repository.

### Files
- **hardware/M3_update_ESP32-S3/**: updated schematic for the final robot (KiCad files and PDF)
- **hardware/T12_MAR3EE_M3.kicad_sch** and **.pdf**: first version, based on the ESP32 DevKit
- **hardware/MAR3EE – M3 Pin Table & Design Notes (Team T12).pdf**: pin table and design notes for the first version
-  **hardware/M3_update_ESP32-S3/T12_MAR3EE_M3_Pin_Table_UPDATED.pdf**: updated pin table and design notes for the final robot

### What changed from the first version
- **Controller:** ESP32 DevKit replaced with an ESP32-S3 CAM on an expansion board.
- **Power:** 9V rechargeable battery with an LM2596 buck converter set to about 3.3V, replacing the 18650 batteries and boost module.
- - **Motor driver:** DRV8833 is powered from the 3.3V output of the LM2596 (its supply range is 2.7V to 10.8V).
- **Sensors:** an I2C Expansion Board now distributes power, SDA and SCL to the sensors.
- **Removed:** buzzer, LED, push buttons, and the external resistors and capacitors.

### Pin table (final robot)

| Signal | GPIO |
| --- | --- |
| I2C SDA | 8 |
| I2C SCL | 9 |
| ToF left XSHUT | 4 |
| ToF front XSHUT | 5 |
| ToF right XSHUT | 6 |
| Right motor (DRV8833 IN1, IN2) | 10, 11 |
| Left motor (DRV8833 IN3, IN4) | 12, 13 |
| Left encoder (C1, C2) | 15, 16 |
| Right encoder (C1, C2) | 17, 18 |

### Design notes
- The three VL53L0X sensors share the same default I2C address (0x29). Each one has its own XSHUT pin, so they can be started one at a time and given different addresses.
- The MPU-6050 uses address 0x68, so it does not conflict with the ToF sensors.
- The encoder inputs use the internal pull-ups of the ESP32-S3.

### Electrical rules check
The updated schematic passes the KiCad ERC with 0 errors and 7 warnings.



## M4 – Encoders

The objective of this milestone was to measure wheel movement using the encoders and use the measurements for accurate robot positioning.

### 1. Encoder Signals and Direction

- Created `M4_T1_encoder_states.ino` to read the two channels of both wheel encoders.
- Printed encoder state changes to the Serial Monitor while rotating the wheels manually.
- Used the readings to observe the encoder signal changes and direction.

### 2. Encoder Counting: GPIO Interrupts and PCNT

- Implemented encoder counting using GPIO interrupts.
- Created `M4_T5_test.ino` to compare GPIO interrupt counts with the ESP32 hardware pulse counter (PCNT).
- Tested the counters at different PWM values.
- Created `M4_T5_print.ino` to display the stored comparison results, including the count differences.

### 3. Ticks per Millimeter and Distance Measurement

- Created `M4_T3_drive_1m.ino` to test encoder-based movement over a 1-meter distance.
- Created `M4_T2_drive_18cm.ino` to test movement over one cell (180 mm).
- Stored movement results to support repeated testing and calibration.

### 4. Wheel Speed vs. PWM

The milestone requires measuring and plotting wheel speed against PWM for both motors, identifying the dead zone, and comparing the left and right motors. This task still needs its calibration results and plot to be documented in the repository.

### 5. Odometry

- Created `M4_T6_odometry.ino` to estimate the robot's position and heading.
- Used encoder readings to calculate forward displacement.
- Used the MPU6050 gyroscope to estimate heading.
- Printed the calculated position and heading through the Serial Monitor.

### Practical Testing

The robot was tested at different movement distances and PWM speed settings. These tests helped us observe the motors' behavior and work on improving movement consistency and encoder-based distance measurement.

### M4 Source Files

| File | Purpose |
|---|---|
| `M4_T1_encoder_states.ino` | Encoder signal-state reading |
| `M4_T2_drive_18cm.ino` | Encoder-based 180 mm movement |
| `M4_T3_drive_1m.ino` | Encoder-based 1 m movement |
| `M4_T5_test.ino` | GPIO Interrupt vs. PCNT testing |
| `M4_T5_print.ino` | Printing encoder count comparison results |
| `M4_T6_odometry.ino` | Position and heading estimation |

**Remaining documentation:** The M4 submission also requires a calibration table, a wheel-speed-vs-PWM plot, and the interrupt-vs-PCNT comparison. The corresponding results should be added when available.
---
## Team T12

- Sewar Masri
- Samar Humidan
- Yasmeen Mousa
- Rahaf Salahat
