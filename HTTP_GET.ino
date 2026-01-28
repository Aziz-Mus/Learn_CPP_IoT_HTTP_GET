#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "iot";
const char* pass = "1234567890";

const unsigned long interval = 2000;
unsigned long start = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.print("Menyambung ke WiFi...");

  WiFi.begin(ssid,pass);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start ) < 10000) {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected!");
    Serial.print("Alamat IP : ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.print("Gagal koneksi ke WiFi");
  }
}

void loop() {
  if (millis() - start > interval) {
    HTTPClient http;
    http.begin("http://jsonplaceholder.typicode.com/todos/1");
    int Respon = http.GET();
    if (Respon > 0) {
      String ambil = http.getString();
      Serial.print(ambil); 
    } else {
      Serial.print("Error");
      Serial.println(Respon);
    }
    start = millis();
  }
} 
