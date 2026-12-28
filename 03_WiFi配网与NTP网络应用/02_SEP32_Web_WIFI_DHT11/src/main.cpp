#include "WiFiUser.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <string>
const int resetPin = 32;                    //设置重置按键引脚,用于删除WiFi信息
int connectTimeOut_s = 10;                 //WiFi连接超时时间，单位秒
Adafruit_SSD1306 oled(128,64,&Wire);
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 8 * 3600;
const int daylightOffset_sec = 0;
void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(3);                   //字体： 1：6x8 2:12x16 3:18x24
}
void printLocaltime()
{
  configTime(gmtOffset_sec,daylightOffset_sec,ntpServer);
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo))
  {
    Serial.println("Failed to obtain time");
    return ; 
  }
  //Serial.println(&timeinfo,"%F %T %A") ;

  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0,0);
  oled.print(&timeinfo,"%F");
  oled.setTextSize(3);
  oled.setCursor(0,20);

  oled.print(&timeinfo,"%T");
  oled.setTextSize(2);
  oled.setCursor(35,45);
  oled.print(&timeinfo,"%A");
  oled.display();
}
void setup() 
{
  init_oled();
  pinMode(resetPin, INPUT_PULLUP);     //按键上拉输入模式(默认高电平输入,按下时下拉接到低电平)
  Serial.begin(115200);                //波特率
  
  LEDinit();                           //LED用于显示WiFi状态
  connectToWiFi(connectTimeOut_s);     //连接wifi，传入的是wifi连接等待时间15s
}
 
void loop() 
{
  if (!digitalRead(resetPin)) //长按5秒(P0)清除网络配置信息
  {
    delay(5000);              //哈哈哈哈，这样不准确
    if (!digitalRead(resetPin)) 
    {
      Serial.println("\n按键已长按5秒,正在清空网络连保存接信息.");
      oled.clearDisplay();
      oled.setCursor(0,0);
      oled.printf("restart!!! bye ");
      oled.display();
      restoreWiFi();     //删除保存的wifi信息
      ESP.restart();              //重启复位esp32
      Serial.println("已重启设备.");
    }
  }
  checkDNS_HTTP();                  //检测客户端DNS&HTTP请求，也就是检查配网页面那部分
  checkConnect(true);               //检测网络连接状态，参数true表示如果断开重新连接
  if(WiFi.status() == WL_CONNECTED)
  { printLocaltime();}
 
  delay(30); 
}