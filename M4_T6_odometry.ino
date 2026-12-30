// M4 Test 6 - position (x, y) and heading over serial. Robot moved by hand, USB only, no motors.
// Distance from encoders: forward ticks = (E1 - E2) / 2 (E1 is positive forward, E2 is negative forward).
// Heading from the MPU-6050 gyro Z axis (counter-clockwise positive).
#include <Wire.h>
#include <math.h>

#define SDA_PIN 8
#define SCL_PIN 9
const uint8_t MPU_ADDR = 0x68;
#define ENC1_C1 15
#define ENC1_C2 16
#define ENC2_C1 17
#define ENC2_C2 18

const float TICKS_PER_MM = 1.17;   // from the 1 m motor runs
const float HEADING_SIGN = 1.0;    // +1: counter-clockwise gives positive heading

volatile long enc1Count = 0;
volatile long enc2Count = 0;
float gyroZOffset = 0.0;
float headingDeg = 0.0;
float posX = 0.0;
float posY = 0.0;
long lastE1 = 0;
long lastE2 = 0;
unsigned long lastT = 0;
unsigned long lastPrint = 0;

void IRAM_ATTR readEncoder1() { if (digitalRead(ENC1_C2) == HIGH) enc1Count++; else enc1Count--; }
void IRAM_ATTR readEncoder2() { if (digitalRead(ENC2_C2) == HIGH) enc2Count++; else enc2Count--; }

bool initMPU() {
  Wire.begin(SDA_PIN, SCL_PIN);
  delay(100);
  Wire.beginTransmission(MPU_ADDR);
  if (Wire.endTransmission() != 0) return false;
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x6B); Wire.write(0x00); Wire.endTransmission(true);
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x1B); Wire.write(0x00); Wire.endTransmission(true);
  return true;
}
int16_t readRawGyroZ() {
  Wire.beginTransmission(MPU_ADDR); Wire.write(0x47); Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, (uint8_t)2, (uint8_t)true);
  int16_t hi = Wire.read();
  int16_t lo = Wire.read();
  return (hi * 256) + (lo & 0xFF);
}

void resetPose() {
  noInterrupts(); lastE1 = enc1Count; lastE2 = enc2Count; interrupts();
  posX = 0.0; posY = 0.0; headingDeg = 0.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(ENC1_C1, INPUT_PULLUP); pinMode(ENC1_C2, INPUT_PULLUP);
  pinMode(ENC2_C1, INPUT_PULLUP); pinMode(ENC2_C2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC1_C1), readEncoder1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC2_C1), readEncoder2, RISING);

  delay(1500);
  if (!initMPU()) {
    Serial.println("GYRO NOT FOUND");
    while (true) delay(1000);
  }
  Serial.println("Keep robot STILL - calibrating gyro...");
  long sum = 0;
  int n = 0;
  while (400 > n) { sum += readRawGyroZ(); delay(3); n++; }
  gyroZOffset = sum / 400.0;
  resetPose();
  lastT = micros();
  Serial.println("READY. Move the robot by hand. Type r + Enter to reset x,y,heading.");
}

void loop() {
  if (Serial.available() && Serial.read() == 'r') { resetPose(); Serial.println("RESET"); }

  unsigned long nowT = micros();
  float dt = (nowT - lastT) / 1000000.0;
  lastT = nowT;

  float gz = (readRawGyroZ() - gyroZOffset) / 131.0;
  headingDeg += HEADING_SIGN * gz * dt;

  noInterrupts(); long e1 = enc1Count; long e2 = enc2Count; interrupts();
  long d1 = e1 - lastE1;
  long d2 = e2 - lastE2;
  lastE1 = e1;
  lastE2 = e2;

  float fwdTicks = (d1 - d2) / 2.0;
  float dMM = fwdTicks / TICKS_PER_MM;
  float rad = headingDeg * PI / 180.0;
  posX += dMM * cos(rad);
  posY += dMM * sin(rad);

  if (millis() - lastPrint > 200) {
    lastPrint = millis();
    float h = headingDeg;
    while (h > 180.0) h -= 360.0;
    while (-180.0 > h) h += 360.0;
    Serial.printf("x=%.0f mm  y=%.0f mm  heading=%.1f deg   (E1=%ld E2=%ld)\n", posX, posY, h, e1, e2);
  }
  delay(5);
}
