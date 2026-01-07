#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "SFR_8320";
const char* password = "takatitakite";
const char* serverUrl = "http://192.168.1.41:8080/api/Client/insertClient";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to WiFi");
  
  // Données du client à ajouter
  StaticJsonDocument<200> clientData;
  clientData["id"] = 0;
  clientData["nom"] = "Durand";
  clientData["prenom"] = "Paul";
  clientData["annee"] = 2024;

  sendPostRequest(clientData);
}

void loop() {
  // Nothing to do here
}

void sendPostRequest(JsonDocument& data) {
  WiFiClient client;
  HTTPClient http;
  
  Serial.print("[HTTP] Begin POST...\n");
  http.begin(client, serverUrl);
  http.addHeader("Content-Type", "application/json");

  // Convertir le document JSON en chaîne JSON
  String jsonString;
  serializeJson(data, jsonString);
  
  // Envoyer la requête POST
  int httpResponseCode = http.POST(jsonString);

  // Vérifier le code de réponse
  if (httpResponseCode > 0) {
    Serial.printf("[HTTP] POST response code: %d\n", httpResponseCode);
    String payload = http.getString();
    Serial.println(payload);
  } else {
    Serial.printf("[HTTP] POST request failed, error: %s\n", http.errorToString(httpResponseCode).c_str());
  }
  
  http.end();
}
