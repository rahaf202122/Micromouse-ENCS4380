// M4 - Test 2: drive 18 cm using encoder ticks, 5 runs (MAR3EE, ESP32-S3)
// Motor 1 (GPIO 10/11) = RIGHT wheel, read by E2 (17/18)
// Motor 2 (GPIO 12/13) = LEFT wheel,  read by E1 (15/16)
// Start a run: press BOOT (GPIO0), robot waits 3 s, then drives and stops.
// Results of up to 5 runs are saved in flash. To read them: power from USB only
// (battery disconnected), open Serial Monitor at 115200, press RST.
// Send 'c' in the Serial Monitor to clear the saved runs.
#include <Preferences.h>

#define M1_IN1 10
#define M1_IN2 11
#define M2_IN3 12
#define M2_IN4 13
#define E1_C1 15
#define E1_C2 16
#define E2_C1 17
#define E2_C2 18
#define BTN 0

const int M1_DIR = 1;
const int M2_DIR = -1;

const float TICKS_PER_MM = 1.15;      // from M5 (about 1033 ticks for 90 cm); adjust if needed
const float TARGET_MM    = 180.0;     // 18 cm
const long  TARGET_TICKS = (long)(TARGET_MM * TICKS_PER_MM);

const int BASE_SPEED = 100;           // PWM (max 165 on 9 V battery)
const int SLOW_SPEED = 70;            // last part of the run
const long SLOW_ZONE = 40;            // ticks before the target
const float KP = 3.0;                 // correction per tick of difference
const int MAX_PWM = 165;
const unsigned long TIMEOUT_MS = 5000;

volatile long ticksL = 0;             // E1
volatile long ticksR = 0;             // E2
void IRAM_ATTR isrL() { ticksL++; }
void IRAM_ATTR isrR() { ticksR++; }

Preferences prefs;

void driveMotor(int p1, int p2, int s, int dir) {
  s = constrain(s * dir, -255, 255);
  if (s > 0)      { analogWrite(p1, s); analogWrite(p2, 0); }
  else if (s < 0) { analogWrite(p1, 0); analogWrite(p2, -s); }
  else            { analogWrite(p1, 0); analogWrite(p2, 0); }
}
void setRight(int s) { driveMotor(M1_IN1, M1_IN2, s, M1_DIR); }
void setLeft(int s)  { driveMotor(M2_IN3, M2_IN4, s, M2_DIR); }
void brake() {
  analogWrite(M1_IN1, 255); analogWrite(M1_IN2, 255);
  analogWrite(M2_IN3, 255); analogWrite(M2_IN4, 255);
}
void stopMotors() { setRight(0); setLeft(0); }

void printSaved() {
  int n = prefs.getInt("n", 0);
  Serial.println("T2 saved runs (ticks):");
  Serial.print("target ticks = "); Serial.println(TARGET_TICKS);
  Serial.println("run,right_E2,left_E1,avg,est_mm");
  for (int i = 0; i < n; i++) {
    long r = prefs.getInt(("r" + String(i)).c_str(), 0);
    long l = prefs.getInt(("l" + String(i)).c_str(), 0);
    float avg = (r + l) / 2.0;
    Serial.print(i + 1); Serial.print(",");
    Serial.print(r); Serial.print(",");
    Serial.print(l); Serial.print(",");
    Serial.print(avg, 1); Serial.print(",");
    Serial.println(avg / TICKS_PER_MM, 1);
  }
  Serial.println("Press BOOT to run (battery on, USB off). Send c to clear.");
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN, INPUT_PULLUP);
  pinMode(E1_C1, INPUT_PULLUP); pinMode(E1_C2, INPUT_PULLUP);
  pinMode(E2_C1, INPUT_PULLUP); pinMode(E2_C2, INPUT_PULLUP);
  pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN3, OUTPUT); pinMode(M2_IN4, OUTPUT);
  stopMotors();
  attachInterrupt(digitalPinToInterrupt(E1_C1), isrL, RISING);
  attachInterrupt(digitalPinToInterrupt(E2_C1), isrR, RISING);
  prefs.begin("t2", false);
  delay(1500);
  printSaved();
}

void loop() {
  if (Serial.available() && Serial.read() == 'c') {
    prefs.putInt("n", 0);
    Serial.println("Cleared.");
  }
  if (digitalRead(BTN) != LOW) return;

  int n = prefs.getInt("n", 0);
  if (n >= 5) return;                    // 5 runs are stored; clear first
  delay(3000);                           // time to take the hand away
  noInterrupts(); ticksL = 0; ticksR = 0; interrupts();

  unsigned long t0 = millis();
  while (millis() - t0 < TIMEOUT_MS) {
    long l, r;
    noInterrupts(); l = ticksL; r = ticksR; interrupts();
    long avg = (l + r) / 2;
    if (avg >= TARGET_TICKS) break;
    int base = (TARGET_TICKS - avg < SLOW_ZONE) ? SLOW_SPEED : BASE_SPEED;
    int diff = (int)(KP * (r - l));       // right is the faster wheel: speed up left
    setRight(constrain(base - diff / 2, 40, MAX_PWM));
    setLeft(constrain(base + diff / 2, 40, MAX_PWM));
    delay(10);
  }
  brake();
  delay(300);
  stopMotors();
  delay(700);                             // let the robot settle, count last ticks

  long l, r;
  noInterrupts(); l = ticksL; r = ticksR; interrupts();
  prefs.putInt(("r" + String(n)).c_str(), (int)r);
  prefs.putInt(("l" + String(n)).c_str(), (int)l);
  prefs.putInt("n", n + 1);
  while (digitalRead(BTN) == LOW) delay(20);   // wait for button release
}
