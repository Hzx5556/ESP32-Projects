#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <WiFi.h>


#define DHTPIN 4
#define DHTTYPE DHT11
#define ADCPIN 35

const char* ssid = "YOUR_AP_SSID";  
const char* password = "YOUR_WIFI_PASSWORD";

WiFiServer server(80); 
DHT_Unified dht(DHTPIN,DHTTYPE); 
float temp,light,humi = 0.0; 
void get_sersor_data()
{
  sensors_event_t event ; 
  dht.temperature().getEvent(&event);
  temp = event.temperature;
  dht.humidity().getEvent(&event); 
  humi = event.relative_humidity;
  light = analogRead(ADCPIN); 
  
}
void setup() {
  Serial.begin(115200);
  Serial.println("test"); 
  
  WiFi.softAP(ssid, password);  
  IPAddress myIP = WiFi.softAPIP();  
  Serial.print("AP IP address: ");  
  Serial.println(myIP);  
  
  server.begin(); 
}

void loop() {
  WiFiClient client =  server.available();
  get_sersor_data();
  if(client)
  {
    Serial.println("New client");
    while(client.connected())
    {
      if(client.available())
      {
        String line =  client.readStringUntil('\r');
        if(line == "")
        {
          break;
        } 
        if (line.endsWith("GET / HTTP/1.1")) 
        {  
          client.println("HTTP/1.1 200 OK");  
          client.println("Content-Type: text/html");  
          client.println("");  
          client.println("<!DOCTYPE HTML><html>");  
          client.println("<head><title>ESP32 DHT Temperature and Humidity</title></head>");  
          client.println("<body>");  
          client.print("Temperature: ");  
          client.print(temp);  
          client.print(" C ");  
          client.print("Humidity: ");  
          client.print(humi);  
          client.println("%");  
          client.println("</body></html>"); 
        }
      }
    }
    client.stop();
    Serial.println("Client disconnected");
  }
  printf("temp:%.1f,humi:%.1f\n",temp,humi);
  delay(1000);
}

