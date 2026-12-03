# Implementation of Autonomous Humanoid Robot — 3-Axis Smart IMU & Servo Subsystem

> **B.Tech First-Year Project (July–Dec 2026)**  
> **Centre for Artificial Intelligence — Madhav Institute of Technology & Science (MITS), Deemed University, Gwalior**

A real-time, zero-external-library **3-Axis Inertial Motion-Tracking & Self-Centering Servo Control Subsystem** built on **Arduino Uno (`ATmega328P`)**, an **InvenSense `MPU-6050` (GY-521)** 6-DOF IMU, and **3× PWM Servo Motors** covering **Roll (`X`)**, **Pitch (`Y`)**, and **Yaw (`Z`)**.

---

## Key Features

- **200 Hz Non-Blocking Complementary Filter (`5000 µs` loop):** Blends `96%` gyroscope rate integration with `4%` accelerometer gravity vectors (`0.96 / 0.04`) plus the MPU-6050's internal `~44 Hz` Digital Low-Pass Filter (`0x1A = 0x03`) for smooth, low-drift tracking without matrix math.
- **Instant `(0.0°, 0.0°, 0.0°)` Origin Lock (`calibrateAndSetOrigin()`):** Samples `400` startup readings to compute `gyroBiasX/Y/Z` and resting slant offsets (`tareAngleX/Y`), so any starting surface becomes true zero permanently.
- **Ergonomic `±25°` High-Sensitivity Scaling:** Maps gentle `±25.0°` hand/torso tilts across the full `0°–180°` servo sweep (`Pins 9, 10, 11`) using float rounding (`angleToServo()`), triggered on `> 0.6°` motion.
- **Autonomous `1.5s` Self-Centering Failsafe:** After `1500 ms` of stillness, servos step smoothly (`1°` every `15 ms`) back to `90°` home center to prevent gear shock and motor stall heating without erasing the locked `(0, 0, 0)` origin.
- **AVR-Safe I2C & Yaw Drift Guard:** Sequential `hi` / `lo` byte reconstruction (`0x3B` 14-byte burst at `400 kHz`), `0.5°/s` Z-gyro deadband, `4 Hz` telemetry (`115200 baud` with `0.3°` display deadband), and runtime `'z'` / `'Z'` / `'c'` / `'C'` Serial re-zeroing.
- **Print & Presentation Deliverables Included:** Interactive 6-slide HTML showcase with 3D Canvas simulator, ISO A2 Portrait & 3D Landscape expo posters (`PDF` / `PNG` / `HTML`), ISO A3 poster, 15-page SDMS Academic Report, and Viva Cheat Sheet.

---

## Hardware & Pin Connections

| Component | Pin | Arduino Uno Pin | Role / Notes |
| :--- | :--- | :--- | :--- |
| **MPU-6050 (GY-521)** | `VCC` / `GND` / `AD0` | `5V` / `GND` / `GND` | Power & I2C address `0x68` |
| **MPU-6050 (GY-521)** | `SDA` / `SCL` | `A4` / `A5` | `400 kHz` Fast I2C Bus |
| **Servo X (Roll)** | Signal | `Pin 9` | `50 Hz` PWM (`0°–180°`) |
| **Servo Y (Pitch)** | Signal | `Pin 10` | `50 Hz` PWM (`0°–180°`) |
| **Servo Z (Yaw)** | Signal | `Pin 11` | `50 Hz` PWM (`0°–180°`) |

> **Power Safety Note:** When running all 3 servo motors simultaneously under load, power the servos from an **external `5V` supply** with its **`GND` tied directly to Arduino `GND`** to prevent USB brownouts or MCU resets.

---

## MPU-6050 Register Configuration

- `0x6B = 0x01` — Wake up IMU using PLL Gyro X clock reference
- `0x1A = 0x03` — Enable `~44 Hz` Digital Low-Pass Filter (suppresses servo vibration)
- `0x1B = 0x00` — Gyroscope range `±250°/s` (`131.0 LSB/deg/s`)
- `0x1C = 0x00` — Accelerometer range `±2g` (`16384.0 LSB/g`)

---

## Repository Structure

```text
Autonomous_Humanoid_Robot_IMU_Project/
├── README.md
├── README_PROJECT_INDEX.md
├── .gitignore
├── 01_Arduino_Code/
│   └── Smart_3Axis_IMU_Gimbal/
│       └── Smart_3Axis_IMU_Gimbal.ino           # Final 3-axis firmware (<Wire.h>, <Servo.h>)
├── 02_Project_Report/
│   ├── Project_Report_MITS_SDMS.pdf             # 15-page printable MITS SDMS report
│   ├── Project_Report_MITS_SDMS.html            # Editable report source
│   ├── Project_Report_Detailed_Markdown.md      # Technical architecture & equations
│   └── SDMS_Portal_Copy_Paste_Answers.txt       # Formatted SDMS portal responses (1.1–8.1)
├── 03_Expo_Presentation_PPT/
│   ├── Interactive_Expo_Presentation.html       # Offline 6-slide showcase & 3D gimbal simulator
│   └── Viva_Coding_QA_CheatSheet.md             # Plain-English + technical examiner Viva Q&A
├── 04_A2_Poster/
│   ├── A2_Landscape_3D_Poster_MITS.pdf          # ISO A2 Landscape 3D Expo poster (594×420 mm)
│   ├── A2_Landscape_3D_Poster_MITS.png          # High-res 3D Landscape A2 image
│   ├── A2_Landscape_3D_Poster_MITS.html         # Editable 3D Landscape A2 source
│   ├── A2_Showcase_Poster_MITS.pdf              # ISO A2 Portrait Expo poster (420×594 mm)
│   ├── A2_Showcase_Poster_MITS.png              # High-res Portrait A2 image
│   └── A2_Showcase_Poster_MITS.html             # Editable Portrait A2 source
├── 04_A3_Poster/
│   ├── A3_Showcase_Poster_MITS.pdf              # ISO A3 Portrait poster (297×420 mm)
│   ├── A3_Showcase_Poster_MITS.png              # High-res A3 image
│   └── A3_Showcase_Poster_MITS.html             # Editable A3 source
└── 05_Assets_And_Context/
    ├── PROJECT_MASTER_CONTEXT.md                # Complete technical spec & design history
    ├── hero_3d_gimbal_render.jpg                # Studio 3D humanoid gimbal & Uno illustration
    ├── mits_header_banner.png                   # Official MITS Gwalior header banner
    └── mits_circular_seal.png                   # Official MITS Gwalior seal
```

---

## Quick Start

1. Open `01_Arduino_Code/Smart_3Axis_IMU_Gimbal/Smart_3Axis_IMU_Gimbal.ino` in **Arduino IDE**. *(Uses built-in `Wire.h` and `Servo.h` only — no external libraries needed.)*
2. Wire the MPU-6050 (`A4/A5`, `0x68`) and 3 Servos (`Pins 9, 10, 11` + external `5V` common-ground power).
3. Select **Arduino Uno** and your COM port, then click **Upload**.
4. Open **Serial Monitor** at **`115200` baud**, keep the MPU-6050 still for ~2 seconds during startup calibration, and tilt within `±25°`. Send `'z'` or `'c'` anytime to re-lock `(0.0, 0.0, 0.0)`.
5. To view the interactive HTML presentation locally:
   ```powershell
   python -m http.server 8000
   ```
   Open `http://localhost:8000/03_Expo_Presentation_PPT/Interactive_Expo_Presentation.html` in Chrome.

---

## Team & Mentorship

| Name | Enrollment Number | Role / Contribution |
| :--- | :--- | :--- |
| **Prashant Kushwaha** | `BTAI26O1091` | Embedded Firmware, Sensor Fusion & System Architecture |
| **Vedant Ramje** | `BTAI26O1148` | Hardware Integration, Mechanical Gimbal Rig & Power Testing |
| **Priyanshu Gour** | `BTAI26O1093` | Calibration Testing, Documentation & Expo Showcase |

**Faculty Mentor:** **Dr. Tej Singh** — Centre for Artificial Intelligence, MITS (Deemed University), Gwalior  
**Academic Session:** July–Dec 2026 (`Artificial Intelligence | Semester 1`)
