#include <esp_now.h>
#include <WiFi.h>

typedef struct struct_message {
  double wartosc;
} struct_message;

struct_message myData;

void OnDataRecv(const esp_now_recv_info_t *recv_info, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print(myData.wartosc);
  Serial.print("V");
  Serial.println("");
}
 
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    return;
  }
  
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {}