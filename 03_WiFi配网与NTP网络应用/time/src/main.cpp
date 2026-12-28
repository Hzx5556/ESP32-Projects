#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <string>

const char * ID = "YOUR_WIFI_SSID" ; 
const char * password = "YOUR_WIFI_PASSWORD" ; 

#define D3 14 
#define D4 27 
#define D5 26 
#define D6 33 
#define sw1 32
#define sw2 39 
Adafruit_SSD1306 oled(128,64,&Wire);
void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(3);                   //字体： 1：6x8 2:12x16 3:18x24
  Serial2.begin(115200);
  Serial.begin(115200);
}
void init_io()
{
  pinMode(D3,OUTPUT);
  pinMode(D4,OUTPUT);
  pinMode(D5,OUTPUT);
  pinMode(D6,OUTPUT);
  pinMode(12,OUTPUT);
  pinMode(sw1,INPUT_PULLUP);
  pinMode(sw2,INPUT_PULLUP);

}
void wifi_connect()
{
    WiFi.mode(WIFI_STA) ;
    WiFi.setAutoReconnect(true);
    WiFi.begin(ID,password) ; 
    while(!WiFi.isConnected())
    {
        digitalWrite(D6,!digitalRead(D6));
        delay(200);
        Serial.print(".") ;
    }
    digitalWrite(D6,HIGH);
    Serial.println("Wifi_connect_successful!!");
}
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 8 * 3600;
const int daylightOffset_sec = 0;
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
  char timeStr[20];
  char dateStr[20];
  char dayStr[20]; 
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);  
  strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", &timeinfo);
  strftime(dayStr, sizeof(dayStr), "%A", &timeinfo); 
  //Serial.printf("Now time %s\n", timeStr);  
  //Serial.printf("Now date %s\n", dateStr); 
  //Serial.printf("Day of the week: %s\n", dayStr); 
  //Serial2.printf("Now time %s", timeStr);  
  //Serial2.printf("Now date %s", dateStr); 
  //Serial2.printf("Day of the week: %s\n", dayStr); 
  Serial2.printf("Now date %s;Now time %s;Day of the week:%s\n", dateStr,timeStr,dayStr); 
}
void setup() {
  init_oled();
  init_io();
  wifi_connect();
}
unsigned int count =  0 ; 

void loop() {
  printLocaltime();
  digitalWrite(D3,(!digitalRead(D3)));
  delay(1000);
  count ++ ; 
  if (count == 6000)
  {
    oled.fillScreen(1);
    count = 0 ; 
    oled.display();
  }
  
}

