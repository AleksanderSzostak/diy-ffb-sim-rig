#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include "arduino_secrets.h"

WebServer server(80);

const char* ssid     = SECRET_SSID; 
const char* password = SECRET_PASS;

const String serverUrl = "http://192.168.178.51/lamp/";
const double tolerance = 0.05;
const int testNumber = 5;
const int LED_PIN = 2;
const int anPin = 32;

double lastVoltage = 0;
double tests[testNumber];

void handleRoot(){
  char message[30];
  snprintf(message,sizeof(message),"IP plytki: %s",WiFi.localIP().toString().c_str());
  server.send(200,"text/plain",message);
}
void handleLightOn(){
  digitalWrite(LED_PIN, HIGH);
  server.send(200,"text/plain","Status diody: ON");
}

void handleLightOff(){
  digitalWrite(LED_PIN, LOW);
  server.send(200,"text/plain","Status diody: OFF");
}

void sendPostIp(){
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(serverUrl+"lamp.php");
    http.addHeader("Content-Type","Text/plain");
    http.addHeader("Connection", "close");
    String message = WiFi.localIP().toString();
    int httpResponseCode = http.POST(message);
    http.end();
  }
}

void sendPostVol(){
  digitalWrite(1,HIGH);
  delay(100);
  digitalWrite(1,LOW);
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(serverUrl+"voltage.php");
    http.addHeader("Content-Type","application/json");
    char jsonBuffer[40];
    snprintf(jsonBuffer,sizeof(jsonBuffer),"{\"voltage\":%.2f}",(lastVoltage * 3.3) / 4095.0);
    int httpResponseCode = http.POST(jsonBuffer);

    http.end();
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(anPin, INPUT);
  WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  sendPostIp();
  server.on("/", handleRoot);
  server.on("/LightOn", handleLightOn);
  server.on("/LightOff", handleLightOff);
  server.begin();
  digitalWrite(LED_PIN,LOW);
}

void loop() {
  server.handleClient();
  for(int i = 0;i<testNumber;i++){
    tests[i] = analogRead(anPin);
    delay(2);
  }
  for(int i = 0;i<testNumber;i++){
    for(int j = i + 1; j < testNumber; j++) {
      if(tests[i] > tests[j]) {
        int temp = tests[i];
        tests[i] = tests[j];
        tests[j] = temp;
      }
    }
  }
  int medianValue = tests[testNumber / 2];
  
  double sum = 0;
  int validSamples = 0;
  for(int i = 0;i<testNumber;i++){
    if(tests[i] >= medianValue * (1-tolerance) && tests[i] <= medianValue * (1+tolerance)){
      sum +=tests[i];
      validSamples++;
    }
  }
  double tempAvg = (validSamples > 0) ? (sum / validSamples) : medianValue;
  if(tempAvg < lastVoltage * (1-tolerance) || tempAvg > lastVoltage * (1+tolerance)){
    lastVoltage = tempAvg;
    sendPostVol();
  }
  delay(50);
}