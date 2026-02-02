#include <WiFi.h>
#include <HTTPClient.h>
#include "DHTesp.h"

// --- CONFIGURACIÓN DE RED ---
// Ingresa la red y contraseña de tu router
const char* ssid = "TU_SSID";
const char* password = "TU_CONTRASEÑA";

// --- CONFIGURACIÓN DEL SERVIDOR (Ubuntu VM) ---
// Cambia esto por la IP que te dio 'hostname -I' en tu Ubuntu
const char* serverName = "http://192.168.1.xxx/post_data.php";
const char* apiKey = "DataCenterSensor26"; // Debe ser igual a la del PHP

// --- CONFIGURACIÓN DEL SENSOR ---
int pinDHT = 15;
DHTesp dht;

// --- IDENTIFICACIÓN DEL NODO ---
String sensorName = "ESP32_HOME"; // Dale un nombre único a tu sensor
String ubicacion = "Escritorio"; // Asigna la ubicación deseada

void setup() {
  Serial.begin(115200);
  dht.setup(pinDHT, DHTesp::DHT22);

  // Conexión WiFi
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado");
  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Lectura del sensor
    TempAndHumidity data = dht.getTempAndHumidity();
    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("Error: No se pudo leer el sensor DHT22");
      delay(2000);
      return;
    }

    // Obtener datos de identidad
    String macAddr = WiFi.macAddress();
    String localIP = WiFi.localIP().toString();

    // Preparar la petición POST (Formato URL Encoded)
    http.begin(serverName);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    // Construimos la cadena de datos exactamente como la espera el PHP
    String httpRequestData = "api_key=" + String(apiKey) +
                             "&mac_address=" + macAddr +
                             "&ip=" + localIP +
                             "&nombre_sensor=" + sensorName +
                             "&ubicacion=" + ubicacion +
                             "&temperatura=" + String(data.temperature, 2) +
                             "&humedad=" + String(data.humidity, 2);

    // Enviar y recibir respuesta
    int httpResponseCode = http.POST(httpRequestData);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Código HTTP: " + String(httpResponseCode)); // Veremos 201 si es éxito
      Serial.println("Respuesta: " + response);
    } else {
      Serial.print("Error en el envío: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("WiFi desconectado. Reintentando...");
    WiFi.begin(ssid, password);
  }

  Serial.println("---- Esperando 15 segundos ----");
  delay(15000); // Frecuencia de envío para el Centro de Datos
}