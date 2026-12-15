#include <Keyboard.h>
#define inputPIN 2
void setup() {
Keyboard.begin();
pinMode(inputPIN,INPUT);
Serial.begin(9600);
}

void loop() {
if(digitalRead(inputPIN) == HIGH){
  Keyboard.write(KEY_F20);
  delay(200);
}else if(digitalRead(inputPIN) == LOW){
  
}
}
