const int BTN1 = 13;  
const int BTN2 = 18;   
const int LED1 = 19;   
const int BZ   = 33;   

void setup() {
  Serial.begin(115200);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);

  pinMode(LED1, OUTPUT);
  pinMode(BZ, OUTPUT);
}

void loop() {
  bool p1 = !digitalRead(BTN1);   
  bool p2 = !digitalRead(BTN2);  

  digitalWrite(LED1, p1 || p2);

  digitalWrite(BZ, p1 && p2);

  Serial.printf("BTN1=%d BTN2=%d\n", p1, p2);
  delay(100);
}