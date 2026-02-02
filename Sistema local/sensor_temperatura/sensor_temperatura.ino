#include <WiFi.h>      
#include <WebServer.h>  
#include <HTTPClient.h>
#include "DHTesp.h"

WebServer server(80);

int pinDHT = 15;
DHTesp dht;

// Conexion WIFI
const char* ssid = "TU SSID";        
const char* password = "TU CONTRASEÑA";

void setup() {
  Serial.begin(115200);
  delay(1000);

  dht.setup(pinDHT, DHTesp::DHT22);

  Serial.println("Desconectamos antes de conectar el WiFi...");
  WiFi.disconnect(true);
  delay(1000);
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.mode(WIFI_STA);        
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Captura de temperatura y humedad
  TempAndHumidity data = dht.getTempAndHumidity();
  float temperatura = data.temperature;
  float humedad = data.humidity;
  Serial.println("Temperatura: " + String(temperatura, 2) + " °C");
  Serial.println("Humedad: " + String(humedad, 1) + " %");

  // Enviar datos al servidor
  if(WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://TU_IP_LOCAL/conexion.php?temp=" + String(temperatura) + "&hum=" + String(humedad);
    http.begin(url);
    int httpResponseCode = http.GET();
    if(httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Respuesta servidor: " + response);
    } else {
      Serial.println("Error enviando datos: " + String(httpResponseCode));
    }
    http.end();
  }

  Serial.println("----");
  delay(10000); // Se manda cada 10 segundos
  server.handleClient();
}