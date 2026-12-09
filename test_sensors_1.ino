#include <Wire.h>
#include <VL53L0X.h>

#define XSHUT_PIN 4   // XSHUT control pin

VL53L0X sensor;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("ESP32 is working!");

  // Keep sensor OFF
  pinMode(XSHUT_PIN, OUTPUT);
  digitalWrite(XSHUT_PIN, LOW);
  delay(100);

  // Turn sensor ON
  digitalWrite(XSHUT_PIN, HIGH);
  delay(10);  // allow sensor to boot

  // Start I2C
  Wire.begin();

  // Initialize VL53L0X
  if (!sensor.init()) {
    Serial.println("Failed to initialize VL53L0X!");
    while (1);
  }

  sensor.startContinuous();
  Serial.println("VL53L0X initialized!");
}

void loop() {
  uint16_t distance = sensor.readRangeContinuousMillimeters();

  if (sensor.timeoutOccurred()) {
    Serial.println("Sensor timeout!");
  } else {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" mm");
  }

  delay(100);
}