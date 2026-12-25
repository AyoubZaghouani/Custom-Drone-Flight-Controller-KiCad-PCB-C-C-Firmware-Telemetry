#include <Wire.h>
#include <math.h>

const int MPU = 0x68;

// Raw sensor values
int16_t AcX, AcY, AcZ;
int16_t GyX, GyY, GyZ;

// Orientation angles
float roll = 0;
float pitch = 0;
float yaw = 0;

// Complementary filter parameters
float alpha = 0.98;
unsigned long prevTime = 0;

void setup() {
  Wire.begin();
  Serial.begin(115200);

  // Wake up MPU6050
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  prevTime = millis();

  // Header for Serial Plotter / Python
  Serial.println("Roll Pitch Yaw");
}

void loop() {
  // Read MPU6050
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14, true);

  AcX = Wire.read()<<8 | Wire.read();
  AcY = Wire.read()<<8 | Wire.read();
  AcZ = Wire.read()<<8 | Wire.read();

  Wire.read(); Wire.read(); // skip temperature

  GyX = Wire.read()<<8 | Wire.read();
  GyY = Wire.read()<<8 | Wire.read();
  GyZ = Wire.read()<<8 | Wire.read();

  // Convert gyro to deg/s
  float gx = GyX / 131.0;
  float gy = GyY / 131.0;
  float gz = GyZ / 131.0;

  // Convert accel to g
  float ax = AcX / 16384.0;
  float ay = AcY / 16384.0;
  float az = AcZ / 16384.0;

  // Compute accelerometer angles
  float rollAcc  = atan2(ay, az) * 180 / PI;
  float pitchAcc = atan2(-ax, sqrt(ay*ay + az*az)) * 180 / PI;

  // Delta time
  unsigned long currentTime = millis();
  float dt = (currentTime - prevTime) / 1000.0;
  prevTime = currentTime;

  // Complementary filter
  roll  = alpha * (roll  + gx*dt) + (1 - alpha) * rollAcc;
  pitch = alpha * (pitch + gy*dt) + (1 - alpha) * pitchAcc;
  yaw   += gz * dt; // yaw from gyro only

  // Send to Serial
  Serial.print(roll);  Serial.print(" ");
  Serial.print(pitch); Serial.print(" ");
  Serial.println(yaw);

  delay(20);
}
