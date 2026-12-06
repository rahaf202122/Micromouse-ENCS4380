void setup(){ 
  Serial.begin(115200); 
  pinMode(19,OUTPUT); 
  }
  
void loop(){
   Serial.println("hello"); 
   digitalWrite(19,!digitalRead(19));
   delay(500); }