// M4 - Test 1: print the 2-bit state of both encoders whenever one of them changes.
// Turn a wheel by hand (motors not powered) and watch the Serial Monitor (115200).
// State = 2 bits: first digit = C1 pin, second digit = C2 pin.
// E1 = left wheel (C1 = GPIO 15, C2 = GPIO 16)
// E2 = right wheel (C1 = GPIO 17, C2 = GPIO 18)
// A line is printed only when a state changes, so there are no timestamps.
int lastE1 = -1, lastE2 = -1;

void setup() {
  Serial.begin(115200);
  pinMode(15, INPUT_PULLUP);
  pinMode(16, INPUT_PULLUP);
  pinMode(17, INPUT_PULLUP);
  pinMode(18, INPUT_PULLUP);
}

void printState(int s) {
  Serial.print((s >> 1) & 1);
  Serial.print(s & 1);
}

void loop() {
  int e1 = (digitalRead(15) << 1) | digitalRead(16);
  int e2 = (digitalRead(17) << 1) | digitalRead(18);
  if (e1 != lastE1 || e2 != lastE2) {
    Serial.print("E1: ");
    printState(e1);
    Serial.print("   E2: ");
    printState(e2);
    Serial.println();
    lastE1 = e1;
    lastE2 = e2;
  }
}
