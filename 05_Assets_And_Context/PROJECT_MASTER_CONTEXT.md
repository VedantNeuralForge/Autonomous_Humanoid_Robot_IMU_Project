# PROJECT MASTER CONTEXT – COMPLETE TECHNICAL SUMMARY

## 1. PROJECT OVERVIEW
* **Registered SDMS Title:** `Implementation of Autonomous Humanoid Robot` (Session: `July-Dec 2026`, B.Tech AI Semester 1, Centre for Artificial Intelligence, MITS Deemed University, Gwalior).
* **Team Members:** `Prashant Kushwaha` (`BTAI26O1091`), `Vedant Ramje` (`BTAI26O1148`), `Priyanshu Gour` (`BTAI26O1093`).
* **Mentor:** `Dr. Tej Singh`.
* **Technical Scope Implemented:** 3-Axis Inertial Motion-Tracking & Self-Centering Servo Subsystem (`Arduino Uno + MPU-6050 + 3 PWM Servos`) with instant `(0, 0, 0)` origin lock, `±25°` high-sensitivity control, `1.5s` smooth auto-return to `90°`, offline interactive HTML expo presentation, printable 15-page MITS SDMS report (with embedded seal + cleaned student signatures), and static ISO A3 showcase poster.

## 2. HARDWARE CONFIGURATION
| Component | Specification | Status |
| :--- | :--- | :--- |
| **Microcontroller** | Arduino Uno (`ATmega328P`, 8-bit, 16 MHz, 5V, TWI/I2C, Timer 1 PWM) | Active |
| **IMU Sensor** | InvenSense `MPU-6050` (`GY-521`, 6-DOF Accel+Gyro, 16-bit ADCs, `0x68`) | Active |
| **3 Servo Motors** | `0°–180°` 50 Hz PWM hobby servos (model/brand: `NOT SPECIFIED`) | Active in final 3-axis firmware (Pins 9, 10, 11) |
| **Power Supply** | Shared `5V` rail; external `5V` supply + common `GND` recommended for 3 simultaneous servos | USB 5V tested for 2 servos; external 5V advised for 3 |

## 3. PIN CONNECTIONS
* **MPU-6050:** `VCC -> 5V`, `GND -> GND`, `AD0 -> GND` (`0x68`), `SDA -> A4`, `SCL -> A5`, `INT -> Unconnected`.
* **Servo X (Roll):** Signal `Pin 9`, `VCC -> 5V`, `GND -> GND`.
* **Servo Y (Pitch):** Signal `Pin 10`, `VCC -> 5V`, `GND -> GND`.
* **Servo Z (Yaw):** Signal `Pin 11`, `VCC -> 5V`, `GND -> GND`.

## 4. WORKING PRINCIPLE & 5. AXIS LOGIC
* **Bus & Registers:** `400 kHz` I2C; `0x6B=0x01` (PLL Gyro-X), `0x1A=0x03` (~44 Hz DLPF), `0x1B=0x00` (`±250°/s`, `131.0 LSB`), `0x1C=0x00` (`±2g`, `16384.0 LSB`).
* **Startup Origin Lock (`calibrateAndSetOrigin`):** Takes `400` samples (`4 ms` delay), computes `gyroBiasX/Y/Z` and `tareAngleX/Y`, locks `angleX/Y/Z = 0.0`, centers servos to `90°`, resets `lastLoopUs` and `lastMovementTime`.
* **200 Hz Complementary Filter (`5000 µs`):**
  * `angleX = 0.96 * (angleX + rateX * dt) + 0.04 * (atan2(ay, sqrt(ax²+az²))*RAD_TO_DEG - tareAngleX)`
  * `angleY = 0.96 * (angleY + rateY * dt) + 0.04 * (atan2(-ax, sqrt(ay²+az²))*RAD_TO_DEG - tareAngleY)`
  * `angleZ = angleZ + rateZ * dt` (with `|rateZ| < 0.5°/s -> 0.0` drift deadband; never cleared during auto-return).
* **Sensitivity & Auto-Return:** `TILT_LIMIT_DEG = 25.0` mapped smoothly via `round((constrain(angle, -25.0, 25.0) + 25.0) * (180.0 / 50.0))` when any axis delta `> 0.6°`. Idle `> 1500 ms` steps `posX/Y/Z` by `1°` every `15 ms` back to `90°`.
* **Console Telemetry:** `115200` baud, `4 Hz` (`250 ms`), `0.3°` display deadband; `'z'`/`'Z'`/`'c'`/`'C'` triggers re-zero.

## 6. DEVELOPMENT HISTORY & KEY FIXES
1. Fixed AVR C++ unspecified evaluation order `(Wire.read() << 8) | Wire.read()` using sequential `uint8_t hi, lo`.
2. Fixed post-calibration `dt` explosion (`~1.6s`) by resetting `lastLoopUs = micros()` inside calibration.
3. Switched sensitivity from `±60°` (coarse `(int)` map) to smooth float-rounded `±25°` across all 3 axes.
4. Upgraded final sketch from 2-axis (`ENABLE_Z_AXIS false`) to active 3-axis (`servoX, servoY, servoZ` on Pins `9, 10, 11`).
5. Added `tareAngleX/Y` startup locking & `4 Hz` calm serial display.
6. Removed QR code / mobile scanner feature completely per user instruction.
7. Built static MITS Gwalior A3 poster (zero animations, embedded official banner) and 15-page MITS SDMS A4 report (removed sample Tic-Tac-Toe/Prayansh/Archana content, added 3 cleaned student signatures + Dr. Tej Singh).

## 7. ARCHIVE FOLDER STRUCTURE (`D:\Autonomous_Humanoid_Robot_IMU_Project\`)
* `01_Arduino_Code\Smart_3Axis_IMU_Gimbal\Smart_3Axis_IMU_Gimbal.ino` — Canonical 3-axis Arduino firmware.
* `02_Project_Report\` — `Project_Report_MITS_SDMS.html`, `Project_Report_MITS_SDMS.pdf`, `Project_Report_Detailed_Markdown.md`, `SDMS_Portal_Copy_Paste_Answers.txt`.
* `03_Expo_Presentation_PPT\` — `Interactive_Expo_Presentation.html` (offline 6-slide PPT + independent pure-Canvas 3D simulator), `Viva_Coding_QA_CheatSheet.md`.
* `04_A3_Poster\` — `A3_Showcase_Poster_MITS.html`, `A3_Showcase_Poster_MITS.pdf`, `A3_Showcase_Poster_MITS.png` (`300 DPI`).
* `05_Assets_And_Context\` — `PROJECT_MASTER_CONTEXT.md`, MITS banner/seal PNGs, 3 cleaned transparent signature PNGs.
