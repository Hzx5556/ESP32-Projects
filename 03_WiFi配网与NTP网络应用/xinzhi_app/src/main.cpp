#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <Wire.h>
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
const unsigned char hanzi[][32] =          // 温湿度光照开关灯泡初始化中
{
  {0x00,0x04,0x7C,0xFE,0x44,0x84,0x48,0x84,
      0x48,0x84,0x50,0xFC,0x48,0x84,0x48,0x84,
      0x44,0x84,0x44,0xFC,0x44,0x84,0x68,0x84,
      0x51,0x04,0x41,0x04,0x42,0x14,0x44,0x08},
};
Adafruit_SSD1306 oled(128,64,&Wire);
void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(3);                   //字体： 1：6x8 2:12x16 3:18x24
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
String API = "YOUR_SENIVERSE_API_KEY" ; 
String WeatherURl = "" ; 
String city = "佛山" ; 
String url_xinzhi = "";
String Weather = "0";
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 8 * 3600;
const int daylightOffset_sec = 0;

HTTPClient http;
 
String GitURL(String api,String city)
{
  url_xinzhi =  "https://api.seniverse.com/v3/weather/now.json?key=";
  url_xinzhi += api;
  url_xinzhi += "&location=";
  url_xinzhi += city;
  url_xinzhi += "&language=zh-Hans&unit=c";
  return url_xinzhi;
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
  oled.setTextSize(1);
  oled.setCursor(0,0);
  oled.print(&timeinfo,"%F");
  oled.setCursor(70,0);
  oled.print(&timeinfo,"%T");
  oled.setCursor(0,10);
  oled.print(&timeinfo,"%A");
  oled.setCursor(60,10);
  oled.printf("city:china_foshan");
  //oled.display();
}
int temp = 0 ; 
int wea = 0 ; 
String  lastupdate ="lastupdate..ing" ; 
void ParseWeather(String url)
{  
  DynamicJsonDocument doc(1024); //分配内存,动�?
  http.begin(url);
 
  int httpGet = http.GET();
  if(httpGet > 0)
  {
    Serial.printf("HTTPGET is %d",httpGet);
    
    if(httpGet == HTTP_CODE_OK)
    {
      String json = http.getString();
      Serial.println(json);
      
      deserializeJson(doc, json);
      
      Weather = doc["results"][0]["now"]["text"].as<String>(); 

      JsonObject now = doc["results"][0]["now"] ; 
      wea = now["code"].as<int>();
      temp =  now["temperature"].as<int>();
      lastupdate = doc["results"][0]["last_update"].as<String>(); 

      Serial.print("天气:");
      Serial.println(wea);

      Serial.print("温度:");
      Serial.println(temp);

      Serial.print("上次更新时间:");
      Serial.println(lastupdate);

    }
    else
    {
      Serial.printf("ERROR1!!");
    }
  }
  else
  {
    Serial.printf("ERROR2!!");
  }
  http.end();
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
int sum = 0 ; 
unsigned int count = 0 ;
void setup() {
    Serial.begin(9600);
    init_io();
    wifi_connect();
    WeatherURl = GitURL(API,city) ; 
    init_oled();

}
void loop() {
    count ++ ;
    delay(500);
    digitalWrite(D3,!digitalRead(D3));
    if(count%2 == 0 )
    {
      printLocaltime();
      oled.setCursor(0,30);
      oled.printf("temp    :%d",temp);
      oled.setCursor(0,40);
      oled.print(lastupdate);
      if (wea == 9)
      {
        oled.drawBitmap(80,20,hanzi[0],16,16,1);
      }
      oled.display();

    }
    if (count == 60)
    {
    digitalWrite(D5,HIGH);
    ParseWeather(WeatherURl);
    Serial.println(Weather);
    Serial.print("执行次数");
    Serial.println(sum);
    sum ++;
    digitalWrite(D5,LOW);
    count = 0 ; 
    }
    
}


