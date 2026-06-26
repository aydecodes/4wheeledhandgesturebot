#include <WiFi.h>
#include <ESPAsyncWebServer.h>

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MPU6050.h>

const char* ssid = "AyDee ESP32";
const char* pwd = "aydeepassword";

Adafruit_MPU6050 mpu;
AsyncWebServer server(80);

String ax(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(a.acceleration.x/9.80665);
}
String ay(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(a.acceleration.y/9.80665);
}
String az(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(a.acceleration.z/9.80665);
}

String gx(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(g.gyro.x);
}
String gy(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(g.gyro.y);
}
String gz(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(g.gyro.z);
}
String tmp(){
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  return String(temp.temperature);
}

void setup() {
  //Begin Serial Monitor
  Serial.begin(115200);
  Serial.println();

  //findig the MPU6050
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");


  //Server Setup
  Serial.print("Setting up the server...");

  WiFi.softAP(ssid,pwd);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);


  server.on("/ax", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ax().c_str());
  });
  server.on("/ay", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", ay().c_str());
  });
  server.on("/az", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", az().c_str());
  });
  
  server.on("/gx", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", gx().c_str());
  });
  server.on("/gy", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", gy().c_str());
  });
  server.on("/gz", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", gz().c_str());
  });

  server.on("/temp", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", tmp().c_str());
  });

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

void loop() {
  // put your main code here, to run repeatedly:

}
