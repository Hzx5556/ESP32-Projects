#include <Arduino.h>

#define D3  14  
#define D4  27 
#define D5  26
#define D6  33 


void setup() {
  pinMode(D3,OUTPUT);
  pinMode(D4,OUTPUT);
  pinMode(D5,OUTPUT);
  pinMode(D6,OUTPUT);
}
void LED_bulink()
{
  digitalWrite(D3,HIGH);
  delay(500);
  digitalWrite(D4,HIGH);
  delay(500);
  digitalWrite(D5,HIGH);
  delay(500);
  digitalWrite(D6,HIGH);
  delay(500);

  digitalWrite(D3,LOW);
  delay(500);
  digitalWrite(D4,LOW);
  delay(500);
  digitalWrite(D5,LOW);
  delay(500);
  digitalWrite(D6,LOW);
  delay(500);
}
void loop() {
  LED_bulink();
}

