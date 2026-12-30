// M4 Test 5 - GPIO interrupt (ISR) vs hardware pulse counter (PCNT), both counting the same encoder signal.
// Starts only after the BOOT button is pressed; saves results in flash; print them with M4_T5_print.ino.
#include <Preferences.h>
#include "driver/pulse_cnt.h"

#define M1_IN1 10
#define M1_IN2 11
#define M2_IN3 12
#define M2_IN4 13
#define ENC1_C1 15
#define ENC1_C2 16
#define ENC2_C1 17
#define ENC2_C2 18
#define BOOT_BTN 0

const int M1_DIR = 1;
const int M2_DIR = -1;
const int N_LEVELS = 6;
const int LEVEL_PWM[N_LEVELS] = {50, 80, 110, 140, 155, 165};
const int SETTLE_MS = 500;
const int WINDOW_MS = 1000;

volatile long enc1Count = 0;
volatile long enc2Count = 0;
pcnt_unit_handle_t pcnt1 = NULL;
pcnt_unit_handle_t pcnt2 = NULL;

long isr1[N_LEVELS];
long isr2[N_LEVELS];
long hw1[N_LEVELS];
long hw2[N_LEVELS];

void IRAM_ATTR readEncoder1() { if (digitalRead(ENC1_C2) == HIGH) enc1Count++; else enc1Count--; }
void IRAM_ATTR readEncoder2() { if (digitalRead(ENC2_C2) == HIGH) enc2Count++; else enc2Count--; }

void setMotor1(int speed) {
  speed = constrain(speed * M1_DIR, -255, 255);
  if (speed > 0)       { analogWrite(M1_IN1, speed); analogWrite(M1_IN2, 0); }
  else if (speed != 0) { analogWrite(M1_IN1, 0);     analogWrite(M1_IN2, -speed); }
  else                 { analogWrite(M1_IN1, 0);     analogWrite(M1_IN2, 0); }
}
void setMotor2(int speed) {
  speed = constrain(speed * M2_DIR, -255, 255);
  if (speed > 0)       { analogWrite(M2_IN3, speed); analogWrite(M2_IN4, 0); }
  else if (speed != 0) { analogWrite(M2_IN3, 0);     analogWrite(M2_IN4, -speed); }
  else                 { analogWrite(M2_IN3, 0);     analogWrite(M2_IN4, 0); }
}
void stopAll() { setMotor1(0); setMotor2(0); }

// PCNT: same logic as the ISR (rising edge of C1, direction from the level of C2)
void setupPcnt(pcnt_unit_handle_t *unit, int pinC1, int pinC2) {
  pcnt_unit_config_t unitCfg = {};
  unitCfg.low_limit = -30000;
  unitCfg.high_limit = 30000;
  pcnt_new_unit(&unitCfg, unit);

  pcnt_chan_config_t chCfg = {};
  chCfg.edge_gpio_num = pinC1;
  chCfg.level_gpio_num = pinC2;
  pcnt_channel_handle_t chan = NULL;
  pcnt_new_channel(*unit, &chCfg, &chan);
  pcnt_channel_set_edge_action(chan, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_HOLD);
  pcnt_channel_set_level_action(chan, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

  pcnt_unit_enable(*unit);
  pcnt_unit_clear_count(*unit);
  pcnt_unit_start(*unit);
}

void measure(int idx, int pwm) {
  setMotor1(pwm);
  setMotor2(pwm);
  delay(SETTLE_MS);
  noInterrupts(); enc1Count = 0; enc2Count = 0; interrupts();
  pcnt_unit_clear_count(pcnt1);
  pcnt_unit_clear_count(pcnt2);
  delay(WINDOW_MS);
  noInterrupts(); long a = enc1Count; long b = enc2Count; interrupts();
  int c = 0; int d = 0;
  pcnt_unit_get_count(pcnt1, &c);
  pcnt_unit_get_count(pcnt2, &d);
  isr1[idx] = abs(a);
  isr2[idx] = abs(b);
  hw1[idx] = abs(c);
  hw2[idx] = abs(d);
}

void setup() {
  Serial.begin(115200);
  pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN3, OUTPUT); pinMode(M2_IN4, OUTPUT);
  stopAll();
  pinMode(ENC1_C1, INPUT_PULLUP); pinMode(ENC1_C2, INPUT_PULLUP);
  pinMode(ENC2_C1, INPUT_PULLUP); pinMode(ENC2_C2, INPUT_PULLUP);
  setupPcnt(&pcnt1, ENC1_C1, ENC1_C2);
  setupPcnt(&pcnt2, ENC2_C1, ENC2_C2);
  attachInterrupt(digitalPinToInterrupt(ENC1_C1), readEncoder1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC2_C1), readEncoder2, RISING);
  pinMode(BOOT_BTN, INPUT_PULLUP);

  while (digitalRead(BOOT_BTN) == HIGH) delay(20);   // wait for BOOT press
  delay(3000);                                       // hands off

  Preferences prefs;
  prefs.begin("m4t6", false);
  prefs.clear();
  prefs.end();

  int i = 0;
  while (N_LEVELS > i) {
    measure(i, LEVEL_PWM[i]);
    i++;
  }
  stopAll();

  prefs.begin("m4t6", false);
  prefs.putBytes("i1", isr1, sizeof(isr1));
  prefs.putBytes("i2", isr2, sizeof(isr2));
  prefs.putBytes("h1", hw1, sizeof(hw1));
  prefs.putBytes("h2", hw2, sizeof(hw2));
  prefs.putUInt("n", N_LEVELS);
  prefs.end();

  int k = 0;
  while (3 > k) {            // 3 short jerks = finished and saved
    setMotor1(70); setMotor2(70);
    delay(300);
    stopAll();
    delay(400);
    k++;
  }
}

void loop() {}
