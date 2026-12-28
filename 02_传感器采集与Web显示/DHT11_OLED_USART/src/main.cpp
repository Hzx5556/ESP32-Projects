#include <Arduino.h>

// 添加三个IIC的头文件
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
//三个DHT相关的头文件
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#define DHTPIN 4 
#define DHTTYPE DHT11  
#define ain 35 
unsigned int adc_value = 0 ; 
float adc_volt = 0.0 ; 
DHT_Unified dht(DHTPIN,DHTTYPE); 
float temp = 0.0 ;
float hum =0.0 ; 
int light = 0 ; 
//构造oled对象
Adafruit_SSD1306 oled(128,64,&Wire);

void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(3);                   //字体： 1：6x8 2:12x16 3:18x24
}
void get_DHT11()
{
  dht.begin();
  sensors_event_t event ; 
  dht.temperature().getEvent(&event);
  temp = event.temperature;
  dht.humidity().getEvent(&event);
  hum = event.relative_humidity;
  Serial.printf("温度:%.1f,湿度:%.1f",temp,hum);
  Serial.println();
}

void setup() {
  init_oled();
  Serial.begin(115200);
  oled.print("OK!");
  oled.display();
}
void read_adc_to_value()
{
  adc_value = analogRead(ain);
  adc_volt = adc_value * (3.3 / 4095);
  light = adc_volt * 250 ; 
  oled.printf("lig: %d",light);
}
void loop() {
  get_DHT11();
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0,0);
  oled.printf("temp: %.1f",temp);
  oled.setCursor(0,16);
  oled.printf("hum: %.1f",hum);
  oled.setCursor(0,32);
  read_adc_to_value();

  oled.display();
  delay(500);
}
