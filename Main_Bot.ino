#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "AyDee ESP32";
const char* pwd = "aydeepassword";

//server names
const char* serverax = "http://IP/ax";
const char* serveray = "http://IP/ay";
const char* serveraz = "http://IP/az";

const char* servergx = "http://IP/gx";
const char* servergy = "http://IP/gy";
const char* servergz = "http://IP/gz";

const char* servertp = "http://IP/tp";

#include <Wire.h>

//Variables to store received data
String ax, ay, az;
String gx, gy, gz;
String tmp;


//defining motor pins
int motor1pin1 = 27;
int motor1pin2 = 26;
int enable1pin = 25;

int motor2pin1 = 23;
int motor2pin2 = 22;
int enable2pin = 21;

//defining the PWM
const int freq = 30000;
const int resolution = 8; //steps in which we can change the duty cycle
int dutyCycle = 170; //for changing the motor speed, 170-255

unsigned long prevTime = 0;
const long interval = 5000;

//custom function to receive the sensor values to this ESP32
float httpGETRequest(const char* serverName){
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);

  int httpResponseCode = http.GET();

  String payload = "0";

  if (httpResponseCode>0){
    Serial.print("HTTP Response Code: ");
    Serial.println(httpResponseCode);
    payload = http.getString();
  }
  else{
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }

  http.end();

  return payload.toFloat();
}

void setup() {
  // put your setup code here, to run once:

  //DEFINE MOTOR PINS and HOW THEY WORK
  pinMode(motor1pin1, OUTPUT);
  pinMode(motor1pin2, OUTPUT);
  pinMode(enable1pin, OUTPUT);
  pinMode(motor2pin1, OUTPUT);
  pinMode(motor2pin2, OUTPUT);
  pinMode(enable2pin, OUTPUT);

  ledcAttach(enable1pin, freq, resolution);
  ledcWrite(enable1pin, dutyCycle);
  ledcAttach(enable2pin, freq, resolution);
  ledcWrite(enable2pin, dutyCycle);

  Serial.begin(115200);

  WiFi.begin(ssid,pwd);
  Serial.println("Connecting");
  while(WiFi.status()!= WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ")
  Serial.println(WiFi.localIP());

}

void loop() {
  unsigned long currTime = millis();

  if (currTime - prevTime >= interval){
    if (WiFi.status() == WL_CONNECTED){
      ax = httpGETRequest(serverax);
      ay = httpGETRequest(serveray);
      az = httpGETRequest(serveraz);
      
      gx = httpGETRequest(serverax);
      gy = httpGETRequest(serveray);
      gz = httpGETRequest(serveraz);
      
      tmp = httpGETRequest(servertp);
      
      
    }
  }

}
