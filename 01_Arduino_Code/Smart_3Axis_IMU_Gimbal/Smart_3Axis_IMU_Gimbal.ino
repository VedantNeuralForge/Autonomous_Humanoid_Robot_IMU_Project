/*
  Smart 3-Axis IMU Gimbal (All 3 Servos Active: X, Y, Z)
  Project: Implementation of Autonomous Humanoid Robot (3-Axis IMU & Servo Subsystem)
  Team: Prashant Kushwaha (BTAI26O1091), Vedant Ramje (BTAI26O1148), Priyanshu Gour (BTAI26O1093)
  Mentor: Dr. Tej Singh | MITS Gwalior (Centre for Artificial Intelligence)

  Target Hardware: Arduino Uno + MPU-6050 (GY-521) + 3 Servo Motors

  Wiring:
    MPU-6050        : VCC -> 5V | GND -> GND | SDA -> A4 | SCL -> A5 | AD0 -> GND (0x68)
    Servo X (Roll)  : Signal -> Pin 9  | Power -> 5V | GND -> GND
    Servo Y (Pitch) : Signal -> Pin 10 | Power -> 5V | GND -> GND
    Servo Z (Yaw)   : Signal -> Pin 11 | Power -> 5V | GND -> GND

  Note: If Arduino resets when all 3 servos move together, power the 3 servos
        from an external 5V supply and connect its GND to Arduino GND.

  Serial Monitor (115200 baud):
    Send 'z' or 'Z' (or 'c'/'C') anytime to re-set (0, 0, 0) to your current pose.
*/

#include <Wire.h>
#include <Servo.h>

const float TILT_LIMIT_DEG = 25.0;          // ±25° movement gives full 0° to 180° servo sweep
const int   HOME_POS       = 90;            // Neutral servo center position (90°)
const unsigned long RETURN_DELAY_MS = 1500; // Auto-return to 90° after 1.5s of no movement
const uint32_t LOOP_PERIOD_US = 5000;       // 200 Hz control loop

const int MPU_ADDR    = 0x68;
const int PIN_SERVO_X = 9;
const int PIN_SERVO_Y = 10;
const int PIN_SERVO_Z = 11;

Servo servoX;
Servo servoY;
Servo servoZ;

int posX = HOME_POS;
int posY = HOME_POS;
int posZ = HOME_POS;

// Raw sensor readings
int16_t raw_ax, raw_ay, raw_az;
int16_t raw_gx, raw_gy, raw_gz;

// Startup calibration & Instant (0, 0, 0) reference offsets
float gyroBiasX = 0, gyroBiasY = 0, gyroBiasZ = 0;
float tareAngleX = 0, tareAngleY = 0;

// Filtered angles relative to the locked (0, 0, 0) origin
float angleX = 0, angleY = 0, angleZ = 0;
float prevAngleX = 0, prevAngleY = 0, prevAngleZ = 0;

unsigned long lastLoopUs = 0;
unsigned long lastMovementTime = 0;

// Safe, sequential I2C 14-byte burst read
bool readMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14) != 14) return false;

  int16_t v[7];
  for (uint8_t i = 0; i < 7; i++) {
    uint8_t hi = Wire.read();
    uint8_t lo = Wire.read();
    v[i] = (int16_t)((hi << 8) | lo);
  }

  raw_ax = v[0]; raw_ay = v[1]; raw_az = v[2];
  // v[3] is internal chip temperature
  raw_gx = v[4]; raw_gy = v[5]; raw_gz = v[6];
  return true;
}

// Calibrate gyro bias and lock current pose as instant (0, 0, 0) reference
void calibrateAndSetOrigin() {
  Serial.println(F("\n[Calibrating] Hold sensor still in desired starting pose..."));
  const int samples = 400;
  long sumGx = 0, sumGy = 0, sumGz = 0;
  float sumAccX = 0, sumAccY = 0;
  int validCount = 0;

  for (int i = 0; i < samples; i++) {
    if (readMPU()) {
      sumGx += raw_gx;
      sumGy += raw_gy;
      sumGz += raw_gz;

      float ax = raw_ax / 16384.0;
      float ay = raw_ay / 16384.0;
      float az = raw_az / 16384.0;

      sumAccX += atan2(ay, sqrt(ax * ax + az * az)) * RAD_TO_DEG;
      sumAccY += atan2(-ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG;
      validCount++;
    }
    delay(4);
  }

  if (validCount < samples / 2) {
    Serial.println(F("[ERROR] MPU-6050 read failed during calibration! Check wiring."));
    return;
  }

  gyroBiasX = sumGx / (float)validCount;
  gyroBiasY = sumGy / (float)validCount;
  gyroBiasZ = sumGz / (float)validCount;

  // Save starting resting tilt so it permanently stays (0.0, 0.0)
  tareAngleX = sumAccX / (float)validCount;
  tareAngleY = sumAccY / (float)validCount;

  // Instant (0, 0, 0) origin locked
  angleX = 0.0;
  angleY = 0.0;
  angleZ = 0.0;
  prevAngleX = 0.0;
  prevAngleY = 0.0;
  prevAngleZ = 0.0;

  // Center all 3 servos to 90°
  posX = HOME_POS;
  posY = HOME_POS;
  posZ = HOME_POS;
  servoX.write(posX);
  servoY.write(posY);
  servoZ.write(posZ);

  lastLoopUs = micros();
  lastMovementTime = millis();

  Serial.println(F("[Ready] All 3 Axes Active! Origin locked to (0.0, 0.0, 0.0) | Range: +-25 deg\n"));
}

// Smoothly map [-25, +25] degrees to [0, 180] servo degrees
int angleToServo(float angleDeg) {
  float clamped = constrain(angleDeg, -TILT_LIMIT_DEG, TILT_LIMIT_DEG);
  return (int)round((clamped + TILT_LIMIT_DEG) * (180.0 / (2.0 * TILT_LIMIT_DEG)));
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000); // 400 kHz Fast I2C

  // Attach all 3 servo motors (X -> Pin 9, Y -> Pin 10, Z -> Pin 11)
  servoX.attach(PIN_SERVO_X);
  servoY.attach(PIN_SERVO_Y);
  servoZ.attach(PIN_SERVO_Z);

  servoX.write(HOME_POS);
  servoY.write(HOME_POS);
  servoZ.write(HOME_POS);

  // Configure MPU-6050 registers
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0x01); // Wake up, PLL Gyro X clock
  if (Wire.endTransmission(true) != 0) {
    Serial.println(F("[ERROR] MPU-6050 not found at 0x68! Check SDA(A4)/SCL(A5)/VCC/GND/AD0."));
    while (true) delay(1000);
  }

  // Digital Low-Pass Filter (~44 Hz) to reject servo vibrations
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x1A); Wire.write(0x03); Wire.endTransmission(true);
  // Gyro +-250 deg/s (131.0 LSB/deg/s) & Accel +-2g (16384.0 LSB/g)
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x1B); Wire.write(0x00); Wire.endTransmission(true);
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x1C); Wire.write(0x00); Wire.endTransmission(true);

  delay(100);
  calibrateAndSetOrigin();
}

void loop() {
  // Send 'z' in Serial Monitor to re-zero (0,0,0) anytime
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'z' || cmd == 'Z' || cmd == 'c' || cmd == 'C') {
      calibrateAndSetOrigin();
      while (Serial.available()) Serial.read();
    }
  }

  // Run control loop strictly at 200 Hz (every 5000 us)
  uint32_t now = micros();
  if (now - lastLoopUs < LOOP_PERIOD_US) return;
  float dt = (now - lastLoopUs) * 1e-6;
  lastLoopUs = now;

  if (!readMPU()) return;

  // 1. Angular rates in deg/s
  float rateX = (raw_gx - gyroBiasX) / 131.0;
  float rateY = (raw_gy - gyroBiasY) / 131.0;
  float rateZ = (raw_gz - gyroBiasZ) / 131.0;

  // Tiny gyro deadband on Z prevents drift when stationary so Z origin stays steady
  if (fabs(rateZ) < 0.5) rateZ = 0.0;

  // 2. Gravity-based tilt relative to the locked (0, 0) startup origin
  float ax = raw_ax / 16384.0;
  float ay = raw_ay / 16384.0;
  float az = raw_az / 16384.0;

  float rawAccelX = atan2(ay, sqrt(ax * ax + az * az)) * RAD_TO_DEG;
  float rawAccelY = atan2(-ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG;

  float accelAngleX = rawAccelX - tareAngleX;
  float accelAngleY = rawAccelY - tareAngleY;

  // 3. Complementary Filter (X & Y) + Gyro Integration (Z)
  angleX = 0.96 * (angleX + rateX * dt) + 0.04 * accelAngleX;
  angleY = 0.96 * (angleY + rateY * dt) + 0.04 * accelAngleY;
  angleZ = angleZ + rateZ * dt;

  // 4. Movement Detection across all 3 axes (X, Y, Z)
  float deltaX = fabs(angleX - prevAngleX);
  float deltaY = fabs(angleY - prevAngleY);
  float deltaZ = fabs(angleZ - prevAngleZ);

  bool isMoving = (deltaX > 0.6 || deltaY > 0.6 || deltaZ > 0.6);

  if (isMoving) {
    lastMovementTime = millis();
    prevAngleX = angleX;
    prevAngleY = angleY;
    prevAngleZ = angleZ;

    posX = angleToServo(angleX);
    posY = angleToServo(angleY);
    posZ = angleToServo(angleZ);

    servoX.write(posX);
    servoY.write(posY);
    servoZ.write(posZ);
  } else {
    // 5. Autonomous Return-to-Home (glides all 3 servos back to 90°, keeps (0,0,0) origin safe!)
    if (millis() - lastMovementTime > RETURN_DELAY_MS) {
      static unsigned long lastStepTime = 0;
      if (millis() - lastStepTime >= 15) {
        lastStepTime = millis();
        if (posX < HOME_POS) posX++; else if (posX > HOME_POS) posX--;
        if (posY < HOME_POS) posY++; else if (posY > HOME_POS) posY--;
        if (posZ < HOME_POS) posZ++; else if (posZ > HOME_POS) posZ--;

        servoX.write(posX);
        servoY.write(posY);
        servoZ.write(posZ);
      }
    }
  }

  // 6. Calm, easy-to-read Console Output (every 250 ms = 4 times/sec)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 250) {
    lastPrint = millis();
    float dispX = (fabs(angleX) < 0.3) ? 0.0 : angleX;
    float dispY = (fabs(angleY) < 0.3) ? 0.0 : angleY;
    float dispZ = (fabs(angleZ) < 0.3) ? 0.0 : angleZ;

    Serial.print(F("X: ")); Serial.print(dispX, 1); Serial.print(F("° | "));
    Serial.print(F("Y: ")); Serial.print(dispY, 1); Serial.print(F("° | "));
    Serial.print(F("Z: ")); Serial.print(dispZ, 1); Serial.print(F("° || Servos [X, Y, Z]: "));
    Serial.print(posX); Serial.print(F("°, "));
    Serial.print(posY); Serial.print(F("°, "));
    Serial.print(posZ); Serial.println(F("°"));
  }
}
