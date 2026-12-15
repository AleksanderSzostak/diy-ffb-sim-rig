#include <esp_now.h>
#include <WiFi.h>

// MAC address of the receiving ESP32 - run mac_finder on it and paste the result here
uint8_t broadcastAddress[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

typedef struct struct_message {
  double wartosc;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {

}

const double tolerance = 0.05;
const int testNumber = 5;
const int anPin = 32;

double lastVoltage = 0;
double tests[testNumber];

void setup() {
  Serial.begin(115200);
  pinMode(anPin, INPUT);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Blad inicjalizacji ESP-NOW");
    return;
  }

esp_now_register_send_cb((esp_now_send_cb_t)OnDataSent);
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Nie udalo sie dodac Peera");
    return;
  }
}

void loop() {
  for(int i = 0; i < testNumber; i++){
    int rawADC = analogRead(anPin);
    tests[i] = (rawADC / 4095.0) * 3.3; 
    delay(2);
  }
  

  for(int i = 0; i < testNumber; i++){
    for(int j = i + 1; j < testNumber; j++) {
      if(tests[i] > tests[j]) {
        double temp = tests[i];
        tests[i] = tests[j];
        tests[j] = temp;
      }
    }
  }
  
  double medianValue = tests[testNumber / 2]; 
  

  double sum = 0;
  int validSamples = 0;
  for(int i = 0; i < testNumber; i++){
    if(tests[i] >= medianValue * (1 - tolerance) && tests[i] <= medianValue * (1 + tolerance)){
      sum += tests[i];
      validSamples++;
    }
  }
  
  double tempAvg = (validSamples > 0) ? (sum / validSamples) : medianValue;
  

  if(tempAvg < lastVoltage * (1 - tolerance) || tempAvg > lastVoltage * (1 + tolerance)){
    lastVoltage = tempAvg;
    
    myData.wartosc = lastVoltage;
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    
    Serial.print("Wykryto zmiane! Wysyłam: ");
    Serial.println(lastVoltage, 2);
  }
  
  delay(50);
}