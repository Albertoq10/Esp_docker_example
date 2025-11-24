/* 
  Cliente ESP32 - Pot -> Servidor Flask (Docker)
 
*/

#include <WiFi.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>

//const char* ssid     = "iPhoneBETO";
//const char* password = "12345678";

//casa
const char* ssid     = "MN2";
const char* password = "B06916969";

// Usa un pin de ADC1 para poder leer con WiFi activo
const int POT_PIN = 32;  

WiFiClient wifi;

void setup() {
  Serial.begin(230400);

  // WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the WiFi network");
  Serial.print("IP address (ESP32): ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {

    int raw = analogRead(POT_PIN);      //ejemplo pot      
    float voltage = (raw / 4095.0f) * 3.3f;  

    // JSON
    StaticJsonDocument<128> doc;
    doc["pot_value"] = raw;
    doc["voltage"]   = voltage;

    String json_string;
    serializeJson(doc, json_string);

    Serial.print("Enviando JSON -> ");
    Serial.println(json_string);

    // envio a  flask
    HTTPClient http;

//tamnien recuerda cambiar wifi para que se conecte esp32
//revisar en command prompt la ip de pc
    //http.begin("http://172.20.10.3:5000/sensor_values"); //aqui va la IP de PC, red de telefono
    http.begin("http://192.168.68.100:5000/sensor_values"); //aqui va la IP de PC, red de casa
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(json_string);
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.print("HTTP ");
      Serial.println(httpResponseCode);
      Serial.println(response);
    } else {
      Serial.print("Error on sending POST Request: ");
      Serial.println(httpResponseCode);
    }
    http.end();

  } else {
    Serial.println("Error in WiFi connection");
  }

  delay(1000);  // para actualizar cada segundo
}
