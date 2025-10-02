#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// --- Cấu hình DHT ---
#define DHTPIN 26        // GPIO4
#define DHTTYPE DHT11   // đổi thành DHT22 nếu bạn dùng DHT22
DHT dht(DHTPIN, DHTTYPE);

// --- WiFi ---
const char* WIFI_SSID = "ACTIVE3";
const char* WIFI_PASS = "1234567890";

// --- ThingSpeak ---
// const char* BASE_URL = "http://api.thingspeak.com/update?api_key=YX2Z6USK2RL5WEWV"; // write API key

char* BASE_URL = "https://api.thingspeak.com/channels/3071896/feeds.json?api_key=N0Y8SOXJIGDRCU8V"; // read API key

float temperatureStored = 0;
float humidityStored = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();

  // Kết nối WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Dang ket noi WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nDa ket noi!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Đọc cảm biến DHT11
  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(BASE_URL);
    int code = http.GET();

    if(code == 200){
      String payload = http.getString();

      DynamicJsonDocument doc(1024);
      deserializeJson(doc, payload.c_str());

      // Lấy dữ liệu mới nhất
      float temperature = doc["feeds"][0]["field1"];
      float humidity    = doc["feeds"][0]["field2"];

      Serial.print("Temp: "); Serial.print(temperatureStored); Serial.print(" C, ");
      Serial.print("Humidity: "); Serial.print(humidityStored); Serial.println(" %");

      // Lưu vào biến tạm trong ESP32
      temperatureStored = temperature;
      humidityStored = humidity;

    } else {
      Serial.printf("HTTP error: %d\n", code);
    }
    http.end();
  } else {
    Serial.println("Mat ket noi WiFi!");
  }

  delay(15000); // đọc mỗi 15s
}