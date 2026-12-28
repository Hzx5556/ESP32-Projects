#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Arduino.h>
#include <time.h>


#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
const unsigned char hanzi[][32] =          // 温湿度光照开关灯泡初始化中
{
  {0x00,0x08,0x43,0xFC,0x32,0x08,0x12,0x08,
      0x83,0xF8,0x62,0x08,0x22,0x08,0x0B,0xF8,
      0x10,0x00,0x27,0xFC,0xE4,0xA4,0x24,0xA4,
      0x24,0xA4,0x24,0xA4,0x2F,0xFE,0x20,0x00},

 {0x00,0x08,0x47,0xFC,0x34,0x08,0x14,0x08,
      0x87,0xF8,0x64,0x08,0x24,0x08,0x0F,0xF8,
      0x11,0x20,0x21,0x20,0xE9,0x24,0x25,0x28,
      0x23,0x30,0x21,0x24,0x3F,0xFE,0x20,0x00},

  {0x01,0x00,0x00,0x84,0x3F,0xFE,0x22,0x20,
      0x22,0x28,0x3F,0xFC,0x22,0x20,0x23,0xE0,
      0x20,0x00,0x2F,0xF0,0x22,0x20,0x21,0x40,
      0x20,0x80,0x43,0x60,0x8C,0x1E,0x30,0x04},

  { 0x01,0x00,0x21,0x08,0x11,0x0C,0x09,0x10,
      0x09,0x20,0x01,0x04,0xFF,0xFE,0x04,0x40,
      0x04,0x40,0x04,0x40,0x04,0x40,0x08,0x40,
      0x08,0x42,0x10,0x42,0x20,0x3E,0x40,0x00},

{0x00,0x04,0x7D,0xFE,0x44,0x44,0x44,0x44,
      0x44,0x84,0x44,0x94,0x7D,0x08,0x44,0xFC,
      0x44,0x84,0x44,0x84,0x44,0x84,0x7C,0xFC,
      0x00,0x00,0x24,0x88,0x62,0x46,0x82,0x42},

 {0x00,0x08,0x7F,0xFC,0x08,0x20,0x08,0x20,
      0x08,0x20,0x08,0x20,0x08,0x24,0xFF,0xFE,
      0x08,0x20,0x08,0x20,0x08,0x20,0x08,0x20,
      0x10,0x20,0x10,0x20,0x20,0x20,0x40,0x20},

 {0x10,0x10,0x08,0x18,0x04,0x20,0x04,0x48,
      0x7F,0xFC,0x01,0x00,0x01,0x00,0x01,0x04,
      0xFF,0xFE,0x01,0x00,0x02,0x80,0x02,0x80,
      0x04,0x40,0x08,0x30,0x30,0x0E,0xC0,0x04},
      
{0x10,0x00,0x10,0x04,0x17,0xFE,0x10,0x20,
      0x54,0x20,0x58,0x20,0x50,0x20,0x90,0x20,
      0x10,0x20,0x10,0x20,0x10,0x20,0x28,0x20,
      0x24,0x20,0x44,0x20,0x80,0xA0,0x00,0x40},

{0x01,0x00,0x41,0x04,0x31,0xFE,0x12,0x04,
      0x82,0x24,0x67,0xF4,0x2A,0x24,0x02,0x24,
      0x0A,0x24,0x13,0xE4,0xE2,0x14,0x22,0x08,
      0x22,0x02,0x22,0x02,0x21,0xFE,0x20,0x00},

{0x20,0x00,0x10,0x00,0x10,0x04,0x05,0xFE,
      0xFC,0x44,0x08,0x44,0x10,0x44,0x34,0x44,
      0x58,0x44,0x94,0x44,0x10,0x44,0x10,0x84,
      0x10,0x84,0x11,0x04,0x12,0x28,0x14,0x10},

{0x10,0x40,0x10,0x40,0x10,0x40,0x10,0x80,
      0xFC,0x88,0x25,0x04,0x27,0xFE,0x24,0x02,
      0x24,0x04,0x49,0xFE,0x29,0x04,0x11,0x04,
      0x29,0x04,0x45,0x04,0x85,0xFC,0x01,0x04},

{0x08,0x80,0x08,0x80,0x08,0x80,0x10,0x88,
      0x10,0x98,0x30,0xA0,0x50,0xC0,0x90,0x80,
      0x11,0x80,0x12,0x80,0x14,0x80,0x10,0x80,
      0x10,0x82,0x10,0x82,0x10,0x7E,0x10,0x00},

{0x01,0x00,0x01,0x00,0x01,0x04,0x7F,0xFE,
      0x41,0x04,0x41,0x04,0x41,0x04,0x41,0x04,
      0x7F,0xFC,0x41,0x04,0x01,0x00,0x01,0x00,
      0x01,0x00,0x01,0x00,0x01,0x00,0x01,0x00}
};
#define D3 14 
#define D4 27 
#define D5 26 
#define D6 33 
#define sw1 32
#define sw2 39 

#define DHTPIN 4
#define DHTTYPE DHT11
#define ADCPIN 35
float temp = 0.0 ; 
float humi = 0.0 ; 
unsigned int light = 0 ; 
unsigned int led_stat = 0 ; 
DHT_Unified dht(DHTPIN,DHTTYPE); 
Adafruit_SSD1306 oled(128,64,&Wire);
void get_sersor_data()
{
  sensors_event_t event ; 
  dht.temperature().getEvent(&event);
  temp = event.temperature;
  dht.humidity().getEvent(&event); 
  humi = event.relative_humidity;
  light = analogRead(ADCPIN)/3; 
  
}
void init_oled()
{
  Wire.begin(21,22,100000);              //初始化IIC
  oled.begin(SSD1306_SWITCHCAPVCC,0x3C); //初始化OLED
  oled.clearDisplay();                   //清空显示内存
  oled.setTextColor(SSD1306_WHITE);      //设置显示颜色
  oled.setTextSize(3);                   //字体： 1：6x8 2:12x16 3:18x24
  oled.drawBitmap(16,32,hanzi[9],16,16,1);
  oled.drawBitmap(32,32,hanzi[10],16,16,1);
  oled.drawBitmap(48,32,hanzi[11],16,16,1);
  oled.drawBitmap(64,32,hanzi[12],16,16,1);
  oled.display();
}
void oled_upsensordata()
{
  oled.setTextSize(2);    
  oled.clearDisplay();  
  oled.drawBitmap(0,0,hanzi[0],16,16,1);
  oled.drawBitmap(32,0,hanzi[2],16,16,1);
  oled.drawBitmap(0,16,hanzi[1],16,16,1);
  oled.drawBitmap(32,16,hanzi[2],16,16,1);
  oled.drawBitmap(0,32,hanzi[3],16,16,1);
  oled.drawBitmap(32,32,hanzi[4],16,16,1);
  oled.drawBitmap(0,48,hanzi[5],16,16,1);
  oled.drawBitmap(32,48,hanzi[6],16,16,1);

  oled.setCursor(48,0);
  oled.printf(":%.1f",temp);
  oled.setCursor(48,16);
  oled.printf(":%.1f",humi);
  oled.setCursor(48,32);
  oled.printf(":%d",light);
  oled.setCursor(48,48);
  oled.printf(":%d",led_stat);
  oled.display();
}
const char *wifi_Name = "YOUR_WIFI_SSID"; 
const char *wifi_password = "YOUR_WIFI_PASSWORD"; 

const char *mqtt_server_address = "mqtt.nlecloud.com"; 
const int mqtt_server_port = 1883; 
const char *mqtt_clientID = "YOUR_DEVICE_ID"; 
const char *mqtt_user_name = "YOUR_CLOUD_USER_ID"; 
const char *mqtt_user_password = "YOUR_MQTT_PASSWORD"; 
const char *mqtt_PubTopic = "/sys/YOUR_CLOUD_USER_ID/YOUR_DEVICE_ID/sensor/datas";
const char *mqtt_SubTopic = "/sys/YOUR_CLOUD_USER_ID/YOUR_DEVICE_ID/sensor/cmdreq";

WiFiClient Esp32TcpClient ; 
PubSubClient mqtt(Esp32TcpClient) ;
JsonDocument doc ; 

void mqtt_publish_payload()
{
  String publish_Payload ="{\"datatype\":1,\"datas\":{\"light\":0,\"temp\":0,\"humi\":0,\"led_d3\":0},\"msgid\":123}";

 digitalWrite(D4,HIGH);
 deserializeJson(doc,publish_Payload);
  doc["datas"]["light"] = light ; 
  doc["datas"]["temp"] = temp ; 
  doc["datas"]["humi"] = humi ; 
  doc["datas"]["led_d3"] = led_stat ; 
  publish_Payload.clear();
  serializeJson(doc,publish_Payload);
  Serial.println(publish_Payload) ;
  mqtt.publish(mqtt_PubTopic,publish_Payload.c_str());
  digitalWrite(D4,LOW);
}
unsigned int oled_stat = 0; /////////////////////////////////////////////////////////////1.22，屏幕保护功能

void mqtt_recv_callback(char *topic, uint8_t *payload, unsigned int length)
{
  deserializeJson(doc,payload); 
  if(doc["apitag"] == "oled")              
  {
    if (doc["data"] == 1)                                 
    {
      oled_stat =  1 ; 
      oled.ssd1306_command(0XAF); //开启屏幕显示

    }
    else{
      oled_stat = 0 ;
      oled.ssd1306_command(0XAE); //关闭屏幕显示
    }

  }

  if(doc["apitag"] == "led_d3")              
  {
    if (doc["data"] == 1)                                 
    {
      digitalWrite(D3, HIGH);     
      digitalWrite(12, HIGH);                                  //更新灯光当前的状态为：点亮
      Serial.println("云平台远程控制:开灯");
            led_stat =  1 ; 
    }
    else if (doc["data"] == 0)               
    {
      digitalWrite(D3, LOW);   
      digitalWrite(12, LOW);                                      //更新灯光当前的状态为：熄灭
      Serial.println("云平台远程控制:关灯");
            led_stat =  0 ; 
    }
  }
  Serial.print("222");
}
void mqtt_subscribe_topic()
{
  mqtt.setCallback(mqtt_recv_callback);
  if(mqtt.subscribe(mqtt_SubTopic) == true)
  {
    Serial.println("订阅主题成功!");
  }
  else
  {
    Serial.println("订阅主题失败!");
  }

}
void mqtt_connect_iot_cloud()
{
  mqtt.setServer(mqtt_server_address,mqtt_server_port);
  if(!mqtt.connected())
  {
    Serial.println("正在连接MQTT服务器");
    if(mqtt.connect(mqtt_clientID,mqtt_user_name,mqtt_user_password) == false)
    {
      digitalWrite(D5,LOW);
      Serial.println("设备连接MQTT服务器失败!");
      return ; 
    }
    else
    {
      mqtt_subscribe_topic();
    }
    

  }
  digitalWrite(D5,HIGH);
  Serial.println("设备连接MQTT服务器成功!");
}
void connect_wifi()
{
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);

  WiFi.begin(wifi_Name ,wifi_password) ; 
  while(!WiFi.isConnected())
  {
    digitalWrite(D6,!digitalRead(D6));
    delay(200);
    Serial.print(".");
  }
  digitalWrite(D6,HIGH);
  Serial.println("WiFi连接成功!");
}
void scan_key()
{
  if (digitalRead(sw1)== LOW)
  {
    delay(2);
    if(digitalRead(sw1) == LOW)
    {
      if(led_stat == 1 )
      {
        digitalWrite(D3,LOW);
        digitalWrite(12,LOW);
        led_stat = 0 ; 
      }
      else
      {
        digitalWrite(D3,HIGH);
        digitalWrite(12,HIGH);
        led_stat = 1 ; 
      }
      while(digitalRead(sw1) == LOW);
    }
  }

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
  if(timeinfo.tm_hour == 0 && timeinfo.tm_min == 30  )
  {
    digitalWrite(D3,LOW);
    digitalWrite(12,LOW);
    led_stat = 0 ; 
    oled_stat = 0 ;
    oled.ssd1306_command(0XAE); //关闭屏幕显示
  }
  else if(timeinfo.tm_hour == 23 && timeinfo.tm_min == 0  )
  {
    digitalWrite(D3,HIGH);
    digitalWrite(12,HIGH);
    led_stat = 1 ; 

  }
  else if(timeinfo.tm_hour == 9 && timeinfo.tm_min == 0  )
  {
    oled_stat =  1 ; 
    oled.ssd1306_command(0XAF); //开启屏幕显示
  }
    else if(timeinfo.tm_hour == 6 && timeinfo.tm_min == 0  )
  {
    ESP.restart();
  }

  char timeStr[20];
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);  
  Serial.printf("Now time %s\n", timeStr);  
}
void setup() {
  Serial.begin(115200);
  dht.begin();
  init_oled();
  init_io();
  connect_wifi();
  mqtt_connect_iot_cloud();
}

unsigned int count = 0 ; 
unsigned int time_count = 0 ; 
void loop() {
  scan_key();
  if(mqtt.connected())
  {
    mqtt.loop();
    delay(5);
    count ++ ; 
    time_count++ ; 
    if(count  == 600)
    {
      get_sersor_data();
      oled_upsensordata();
      mqtt_publish_payload();
      count = 0 ;
    }
    if (time_count == 1000)
    {
      printLocaltime();
      time_count = 0 ;
    }
    
  }
  else{
    ESP.restart();
  }
  if(!WiFi.isConnected())
  {
    ESP.restart();
  }
}

