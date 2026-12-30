// M4 Test 5 - prints the table saved by M4_T5_test.ino (motors do not run).
#include <Preferences.h>

const int N_LEVELS = 6;
const int LEVEL_PWM[N_LEVELS] = {50, 80, 110, 140, 155, 165};
long isr1[N_LEVELS];
long isr2[N_LEVELS];
long hw1[N_LEVELS];
long hw2[N_LEVELS];
bool ok = false;

void printTable() {
  Serial.println("pwm,E1_isr,E1_pcnt,E1_diff,E2_isr,E2_pcnt,E2_diff");
  int i = 0;
  while (N_LEVELS > i) {
    Serial.print(LEVEL_PWM[i]); Serial.print(",");
    Serial.print(isr1[i]);      Serial.print(",");
    Serial.print(hw1[i]);       Serial.print(",");
    Serial.print(hw1[i] - isr1[i]); Serial.print(",");
    Serial.print(isr2[i]);      Serial.print(",");
    Serial.print(hw2[i]);       Serial.print(",");
    Serial.println(hw2[i] - isr2[i]);
    i++;
  }
  Serial.println("END");
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Preferences prefs;
  prefs.begin("m4t6", true);
  if (prefs.getUInt("n", 0) == N_LEVELS) {
    prefs.getBytes("i1", isr1, sizeof(isr1));
    prefs.getBytes("i2", isr2, sizeof(isr2));
    prefs.getBytes("h1", hw1, sizeof(hw1));
    prefs.getBytes("h2", hw2, sizeof(hw2));
    ok = true;
  }
  prefs.end();
}

void loop() {
  if (ok) printTable();
  else Serial.println("NO DATA SAVED");
  delay(8000);
}
