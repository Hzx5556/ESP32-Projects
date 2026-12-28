#include <Arduino.h>

// 添加三个IIC的头文件
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
//构造oled对象
Adafruit_SSD1306 oled(128,64,&Wire);
void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(1);                   //字体： 1：6x8 2:12x16 3:18x24
}
void setup() {
  init_oled();
}

void loop() {
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(2,2);
  oled.print("OLED OK");
  oled.display();


}
