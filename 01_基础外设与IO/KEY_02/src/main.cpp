#include <Arduino.h>


#define D3  14  
#define D4  27 
#define D5  26
#define D6  33 
#define sw1 32
#define sw2 39
void init_IO()
{
  pinMode(D3,OUTPUT);
  pinMode(D4,OUTPUT);
  pinMode(D5,OUTPUT);
  pinMode(D6,OUTPUT);

  pinMode(sw1,INPUT_PULLUP);
  pinMode(sw2,INPUT_PULLUP);
}

void setup() {
  init_IO();
}
void scan_key()
{
  if(digitalRead(sw1) == LOW)
  {
    delay(2);
    if(digitalRead(sw1) == LOW)
    digitalWrite(D3,!digitalRead(D3));
    while(digitalRead(sw1) == LOW);
  }
    if(digitalRead(sw2) == LOW)
  {
    delay(2);
    if(digitalRead(sw2) == LOW)
    digitalWrite(D4,!digitalRead(D4));
    while(digitalRead(sw2) == LOW);
  }
}

void loop() {
  scan_key();
}
