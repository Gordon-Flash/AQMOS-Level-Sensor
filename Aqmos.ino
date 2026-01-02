// import used libraries
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "DHT.h"
#include <Wire.h>
#include <VL53L0X.h>
#include <ArduinoJson.h>


// definitions
#define DHTPIN D4         // pin of the arduino where the sensor is connected to
#define DHTTYPE DHT22     // define the type of sensor (DHT11 or DHT22)

// Zugangsdaten zum WLAN:
const char* ssid = "SSID_Name";
const char* password = "SSID_Passwd";  

// VL53LOX Sensor initialisieren
VL53L0X sensor;

// create web server
ESP8266WebServer webServer(80);

// create instance of DHT                          
DHT dht(DHTPIN, DHTTYPE, 6);

// variables for measured values
float temperature;
float humidity;
int distance;


// initialization
void setup() {
  Serial.begin(9600);
  Wire.begin(4,5);
  sensor.init();
  Serial.println("DHT11 & VL530X web server");

  // initialize measuring
  pinMode(DHTPIN, INPUT);
  dht.begin();

  Serial.println("Connecting to ");
  Serial.println(ssid);

  // connecting to local wi-fi network
  WiFi.begin(ssid, password);

  // check wi-fi staus until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
 
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("my IP: ");
  Serial.println(WiFi.localIP());
  uint8_t macAddr[6];
  WiFi.macAddress(macAddr);
  Serial.printf("mac address: %02x:%02x:%02x:%02x:%02x:%02x\n", macAddr[0], macAddr[1], macAddr[2], macAddr[3], macAddr[4], macAddr[5]);

  webServer.on("/", handle_OnConnect);              // default web page
  webServer.on("/param",HTTP_GET,sendData);         // /param to recieve the jason stream via http-request 

  webServer.begin();
  Serial.println("HTTP server started");

}

void loop() {
  webServer.handleClient();

}

void sendData(){
    // Read Sensor values
    temperature = dht.readTemperature();              // Gets the values of the temperature
    humidity = dht.readHumidity();                    // Gets the values of the humidity 
    distance = sensor.readRangeSingleMillimeters();
    
    StaticJsonDocument<300> JSONData;
    // Use the object just like a javascript object or a python dictionary
    JSONData["Temperature"] = temperature;
    JSONData["Humidity"] = humidity;
    JSONData["Distance"] = distance;
   
    // You can add more fields
    char data[300];
    // Converts the JSON object to String and stores it in data variable
    serializeJson(JSONData,data);
    // Set content type as application/json and send the data
  webServer.send(200,"application/json",data);
}

void handle_OnConnect() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  distance = sensor.readRangeSingleMillimeters();
  webServer.send(200, "text/html", buildHtml(temperature,humidity,distance));
}

void handle_NotFound(){
  webServer.send(404, "text/plain", "Not found");
}

String buildHtml(float _temperature,float _humidity,int _distance){
  String page = "<!DOCTYPE html> <html>\n";
  page +="<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\"/>\n";
  page +="<meta charset=\"UTF-8\"/>";
  page +="<meta http-equiv=\"refresh\" content=\"5\"/>";
  page +="<title>Aqmos Temperature, Humidity & Level Report</title>\n";
  page +="<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  page +="body{margin-top: 50px;} h1 {color: #444444;margin: 20px auto 30px;}\n";
  page +="h2 {color: #0d4c75;margin: 50px auto 20px;}\n";
  page +="p {font-size: 24px;color: #444444;margin-bottom: 10px;}\n";
  page +="</style>\n";
  page +="</head>\n";
  page +="<body>\n";
  page +="<div id=\"webpage\">\n";
  page +="<h2>Aqmos R2D2 - 32</h2><h1>Temperature, Humidity & Level Report</h1>\n";
 
  page +="<p>Temperature: ";
  page +=(int)_temperature;
  page +=" °C</p>";
  page +="<p>Humidity: ";
  page +=(int)_humidity;
  page +=" %</p>";
  page +="<p>Level: ";
  page +=(int)_distance;
  page +=" mm</p>";
 
  page +="</div>\n";
  page +="</body>\n";
  page +="</html>\n";
  return page;
}
