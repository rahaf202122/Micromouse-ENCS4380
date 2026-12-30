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



## M4 – Encoders & Wheel Odometry

**Objective:** Implement and test wheel encoders to measure the distance traveled by each wheel, determine movement direction, control the robot's travel distance, and estimate its position and heading.

During M4, we worked on integrating the wheel encoders with the ESP32-S3 and performed multiple practical tests on the MAR3EE robot.

### 1. Encoder Signal Reading (T1)

- Connected and read both encoder channels for the left and right motors.
- Used GPIO 15 and 16 for the left encoder (E1), and GPIO 17 and 18 for the right encoder (E2).
- Implemented a program to monitor the two-bit encoder states through the Serial Monitor.
- Observed encoder state transitions while rotating the wheels manually to understand their signals and direction.

### 2. Encoder-Based Movement – 18 cm (T2)

- Implemented GPIO interrupt-based tick counting using `IRAM_ATTR` interrupt handlers and `volatile` counters.
- Used encoder feedback to control the robot's movement over a target distance of 180 mm (one maze cell).
- Added left and right motor speed correction to reduce differences between the two wheels.
- Tested the movement repeatedly and stored up to five test runs in ESP32 flash memory using Preferences.

### 3. Long-Distance Movement – 1 Meter (T3)

- Extended the encoder-based movement test to a 1-meter distance.
- Used the calibrated ticks-per-millimeter value to estimate the required encoder counts.
- Applied speed reduction near the target distance to improve stopping accuracy.
- Repeated the movement tests to observe the robot's behavior over a longer distance.

### 4. Interrupt vs Hardware PCNT Comparison (T5)

- Implemented two encoder counting methods:
  - GPIO Interrupt Service Routines (ISR).
  - ESP32 hardware Pulse Counter (PCNT).
- Compared the counts obtained from both methods for the left and right encoders.
- Tested six different PWM levels: 50, 80, 110, 140, 155, and 165.
- Stored the comparison results and implemented a separate program to print the results as a CSV-style table.

### 5. Odometry – Position and Heading (T6)

- Implemented an odometry system to estimate the robot's position (X, Y) and heading.
- Used encoder readings to calculate forward displacement.
- Integrated the MPU6050 gyroscope to estimate heading changes.
- Printed the calculated position and heading through the Serial Monitor.
- Tested the position tracking by manually moving the robot.

### 6. Practical Robot Testing and Improvements

We performed several practical experiments with the assembled robot to evaluate encoder-based movement under different conditions.

During testing, we:
- Tried different movement distances, including 180 mm and 1 meter.
- Experimented with different PWM speed values.
- Observed differences between the left and right motor speeds.
- Adjusted motor speed correction and braking behavior.
- Repeated movement tests to evaluate distance accuracy and stopping consistency.
- Used the collected encoder readings to refine the calibration values.

These experiments helped us understand the effect of motor speed differences, encoder readings, and stopping behavior on the robot's movement accuracy.

### 7. M4 Source Code Files

The repository currently contains six main M4 test programs:

| File | Description |
|---|---|
| `M4_T1_encoder_states.ino` | Encoder signal and state reading |
| `M4_T2_drive_18cm.ino` | Encoder-based 180 mm movement |
| `M4_T3_drive_1m.ino` | Encoder-based 1-meter movement |
| `M4_T5_test.ino` | GPIO ISR vs hardware PCNT comparison |
| `M4_T5_print.ino` | Printing encoder comparison results |
| `M4_T6_odometry.ino` | Position and heading estimation |

### Current Progress

M4 provided the foundation for encoder-based movement and odometry in MAR3EE. We implemented the main encoder-reading and counting methods, tested different movement distances and motor speeds, and worked on improving synchronization between the two wheels.

Further calibration and repeated accuracy testing are still needed to ensure that the robot consistently travels one 180 mm cell and stops within the required ±5 mm tolerance for five consecutive runs.

**Repository:** [Micromouse-ENCS4380 – Team T12](https://github.com/rahaf202122/Micromouse-ENCS4380)
---
## Team T12

- Sewar Masri
- Samar Humidan
- Yasmeen Mousa
- Rahaf Salahat
