# Viva & Examiner Defense Cheat Sheet (3-Axis Smart IMU Gimbal)

---

## PART A: SHORT CONVERSATIONAL VERSION (PLAIN ENGLISH — EASY TO REMEMBER)

### Explain the Whole Code in 4 Simple Lines:
> *"Sir, my code basically does 4 simple things:*
> 1. **When powered on**, it centers all 3 motors to **90°** and remembers the sensor's starting position as **(0, 0, 0)**.
> 2. **200 times every second**, it reads the gyro and mixes the gyro + accelerometer readings so the angle stays smooth and never drifts.
> 3. **When I tilt or twist within ±25°**, it scales that small movement to **0°–180°** and moves the X, Y, and Z motors together.
> 4. **When I hold still for 1.5 seconds**, a timer slowly glides all 3 motors back to **90°** while keeping the original (0, 0, 0) reference saved."*

### Quick "Why?" Answers:
* **Why mix Gyro + Accelerometer (`0.96` and `0.04`)?**  
  *"Gyro reacts fast but slowly drifts away. Accelerometer never drifts, but shakes with vibration. Mixing them 96% + 4% gives us smooth and accurate angles."*
* **Why didn't you use `delay()` for the 1.5-second wait?**  
  *"`delay()` freezes the Arduino completely. Using `millis()` works like a background stopwatch, so the sensor keeps reading while waiting."*
* **Why move back 1° at a time instead of jumping to `90°`?**  
  *"Jumping suddenly puts stress on the motor gears and can cause a power drop. Stepping 1° every 15 milliseconds makes a smooth, safe return."*
* **Why `±25°` instead of `±60°`?**  
  *"Tilting a wrist 60° is hard. With `±25°`, a small, comfortable hand movement gives full motor rotation."*

---

## PART B: DETAILED TECHNICAL VERSION (FOR DEEP QUESTIONS)

### 1. Complementary Filter (`angleX = 0.96 * (angleX + rateX * dt) + 0.04 * accelAngleX;`)
> *"That is a discrete-time Complementary Filter running at 200 Hz. It acts as a high-pass filter on the gyroscope (96% weight for fast response) and a low-pass filter on the accelerometer (4% weight to anchor against long-term drift). We chose it over a Kalman filter because an 8-bit 16 MHz ATmega328P handles it effortlessly inside 5 ms without matrix inversions."*

### 2. Instant `(0, 0, 0)` Origin Lock (`calibrateAndSetOrigin()`)
> *"During startup, `calibrateAndSetOrigin()` takes 400 samples to save both gyro bias (`gyroBiasX/Y/Z`) and resting table slant (`tareAngleX/Y`), and subtracts them in every loop. Even when servos auto-return to 90°, `tareAngleX/Y` remain locked in memory and `angleZ` is not cleared—plus a `0.5°/s` deadband suppresses yaw drift. Typing `'z'` in the Serial Monitor re-zeros anytime."*

### 3. Bitwise Byte Assembly (`(int16_t)((hi << 8) | lo)`)
> *"The MPU-6050 produces 16-bit signed readings, while I2C transmits 8-bit bytes. Reading `hi` and `lo` sequentially avoids AVR compiler evaluation-order byte swaps, then shifts `hi` left 8 bits and ORs with `lo`."*

### 4. Smooth `±25°` Float Scaling (`angleToServo()`)
> *"Arduino's integer `map()` truncates decimals, causing ~3.6° jumps across a narrow `±25°` range. Using `round((constrain(angleDeg, -25.0, 25.0) + 25.0) * (180.0 / 50.0))` achieves smooth 1° servo steps."*

### 5. Python-to-Arduino Quick Comparison
| Arduino C++ | Python Equivalent | Purpose |
| :--- | :--- | :--- |
| `setup()` | `__init__` / initial setup | Runs once on power-on |
| `loop()` | `while True:` | Repeats at `200 Hz` (`5000 µs`) |
| `micros()` / `millis()` | `time.perf_counter()` / `time.time()*1000` | Non-blocking timers |
| `constrain(x, -25, 25)` | `max(-25, min(x, 25))` | Clamps angle within `±25°` |
| `fabs(x)` | `abs(x)` | Floating-point absolute value |
