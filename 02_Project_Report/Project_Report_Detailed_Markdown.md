# Implementation of Autonomous Humanoid Robot — Technical Report (Markdown)
**Subsystem:** 3-Axis Inertial Motion-Tracking & Self-Centering Servo Control  
**Institution:** Centre for Artificial Intelligence, Madhav Institute of Technology & Science (MITS), Gwalior  
**Team:** Prashant Kushwaha (`BTAI26O1091`), Vedant Ramje (`BTAI26O1148`), Priyanshu Gour (`BTAI26O1093`)  
**Mentor:** Dr. Tej Singh | **Session:** July–Dec 2026

---

## 1. System Overview & Pin Architecture
* **Controller:** Arduino Uno (`ATmega328P`, 16 MHz, 5V)
* **Sensor:** `MPU-6050` (`GY-521`, I2C `0x68`)
* **Actuators:** 3× PWM Servos (`0°–180°`, `50 Hz`)

| Device | Pin | Arduino Uno Pin | Purpose |
| :--- | :--- | :--- | :--- |
| **MPU-6050** | `VCC` / `GND` / `AD0` | `5V` / `GND` / `GND` | Power & I2C address `0x68` |
| **MPU-6050** | `SDA` / `SCL` | `A4` / `A5` | 400 kHz Hardware I2C bus |
| **Servo X (Roll)** | Signal | `Pin 9` | 50 Hz PWM Roll control |
| **Servo Y (Pitch)**| Signal | `Pin 10` | 50 Hz PWM Pitch control |
| **Servo Z (Yaw)**  | Signal | `Pin 11` | 50 Hz PWM Yaw control |

> **Power Safety:** When driving all 3 servos simultaneously under mechanical load, power the servos from an external `5V` supply with common `GND` connected to Arduino `GND`.

---

## 2. MPU-6050 Register & Control Configuration
* `0x6B = 0x01`: Wake up, PLL Gyro-X clock
* `0x1A = 0x03`: ~44 Hz Digital Low-Pass Filter (suppresses servo vibration)
* `0x1B = 0x00`: Gyro `±250°/s` (`131.0` LSB/deg/s)
* `0x1C = 0x00`: Accel `±2g` (`16384.0` LSB/g)
* **Control Loop:** `200 Hz` (`5000 µs` period via `micros()`)
* **Baud Rate & Telemetry:** `115200` baud, printed every `250 ms` (`4 Hz`) with `0.3°` display deadband
* **Re-Zero Command:** Send `'z'`, `'Z'`, `'c'`, or `'C'` in Serial Monitor

---

## 3. Mathematical Model
1. **Gravity Tilt Angles:**
   $$\theta_{\text{roll, acc}} = \text{atan2}\left(a_y, \sqrt{a_x^2 + a_z^2}\right) \times \frac{180}{\pi} - \theta_{\text{tare}, X}$$
   $$\theta_{\text{pitch, acc}} = \text{atan2}\left(-a_x, \sqrt{a_y^2 + a_z^2}\right) \times \frac{180}{\pi} - \theta_{\text{tare}, Y}$$
2. **Complementary Filter (X & Y) + Yaw Integration (Z):**
   $$\theta(t) = 0.96 \cdot \big(\theta(t-\Delta t) + \omega \cdot \Delta t\big) + 0.04 \cdot \theta_{\text{acc}}$$
   $$\theta_Z(t) = \theta_Z(t-\Delta t) + \omega_Z \cdot \Delta t \quad (\text{deadband: } |\omega_Z| < 0.5^\circ/\text{s} \rightarrow 0)$$
3. **Smooth `±25°` Servo Mapping:**
   $$\text{pos} = \text{round}\left(\frac{\text{constrain}(\theta, -25.0, +25.0) + 25.0}{50.0} \times 180.0\right)$$
4. **Auto-Return Failsafe:** If $|\Delta X|, |\Delta Y|, |\Delta Z| \le 0.6^\circ$ for `> 1500 ms`, steps `posX`, `posY`, `posZ` by `1°` every `15 ms` toward `90°` without erasing `tareAngleX/Y` or `angleZ`.
