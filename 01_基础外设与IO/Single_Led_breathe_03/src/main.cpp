#include <Arduino.h>

#define D3  14  
#define D4  27 
#define D5  26
#define D6  33 

void init_PWM()
{
  ledcSetup(1,128,8);
  ledcAttachPin(D3,1);  
}
void led_breathe()
{
  int i ; 
  for(i = 0 ; i <= 255 ; i ++ )
  {
    ledcWrite(1,i);
    delay(5);
  }
    for(i = 0 ; i <= 255 ; i ++ )
  {
    ledcWrite(1,255 - i);
    delay(5);
  }
}
void setup() {
  init_PWM();

}

void loop() {
    led_breathe();
}
