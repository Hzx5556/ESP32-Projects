#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define D3 14 
#define D4 27 
#define D5 26 
#define D6 33 
#define sw1 32
#define sw2 39 

Servo myservo;
int servoPin = 25;
int door_stat = 0 ; 
const char *wifi_Name = "YOUR_WIFI_SSID"; 
const char *wifi_password = "YOUR_WIFI_PASSWORD"; 
void connect_wifi(){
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
}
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
 String publish_Payload = "{\"datatype\":1,\"datas\":{\"light\":111,\"door\":0},\"msgid\":123}";

 digitalWrite(D4,OUTPUT);
 deserializeJson(doc,publish_Payload);

 doc["datas"]["door"] = door_stat ; 

  publish_Payload.clear();
  serializeJson(doc,publish_Payload); 
  mqtt.publish(mqtt_PubTopic,publish_Payload.c_str());
  digitalWrite(D4,LOW);
}
void mqtt_recv_callback(char *topic, uint8_t *payload, unsigned int length)
{
  deserializeJson(doc,payload); 
  if(doc["apitag"] == "door")              
  {
    if (doc["data"] == 0)                                 
    {
      digitalWrite(D3, LOW);     
      Serial.println("云平台远程控制:关门");
      // 从0度转到150度
      for (int pos = 40; pos <= 180; pos += 1) {
        myservo.write(pos);              // 命令舵机转到指定角度
        delay(15);                       // 等待15毫秒让舵机转到指定位置
      }
      door_stat =0 ; 
    }
    else if (doc["data"] == 1)               
    {
      digitalWrite(D3, HIGH); 
      Serial.println("云平台远程控制:开门");
      for (int pos = 180; pos >= 42; pos -= 1) {
        myservo.write(pos);              // 命令舵机转到指定角度
        delay(15);                       // 等待15毫秒让舵机转到指定位置
      }
      door_stat =  1 ; 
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
void init_io()
{
  pinMode(D3,OUTPUT);
  pinMode(D4,OUTPUT);
  pinMode(D5,OUTPUT);
  pinMode(D6,OUTPUT);
}
void setup()
{
  init_io();
  Serial.begin(115200);
  myservo.attach(servoPin, 500, 2500); // 设置舵机控制脚位，并设置最小与最大脉宽
  connect_wifi();
  mqtt_connect_iot_cloud();
}
int count = 0 ; 
int restart_count = 0 ; 
void loop()
{
  if(mqtt.connected())
  {
    mqtt.loop();
    delay(5);
    count++;
    if(count == 1000)
    {
      mqtt_publish_payload();
      restart_count++;
      count = 0 ; 
    }
  }
  else{
    delay(5000);
    ESP.restart();
  }
  if(restart_count == 720)
  {
    restart_count = 0 ; 
    ESP.restart();
  }
}
void door_open_close()
{
    // 从0度转到180度
    for (int pos = 0; pos <= 180; pos += 1) {
      myservo.write(pos);              // 命令舵机转到指定角度
      delay(15);                       // 等待15毫秒让舵机转到指定位置
    }
  
    // 从180度转到0度
    for (int pos = 180; pos >= 0; pos -= 1) {
      myservo.write(pos);              // 命令舵机转到指定角度
      delay(15);                       // 等待15毫秒让舵机转到指定位置
    }
}
