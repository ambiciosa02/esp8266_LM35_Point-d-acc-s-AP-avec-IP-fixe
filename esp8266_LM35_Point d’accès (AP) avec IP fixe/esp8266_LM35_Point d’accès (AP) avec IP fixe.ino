#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

/* Paramètres WiFi créés par l’ESP8266 */
const char* ssid = "ESP8266_Temperature";
const char* password = "user123";

/* Adresse IP locale de l’ESP8266 */
IPAddress local_ip(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

/* Serveur Web sur le port 80 */
ESP8266WebServer server(80);

/* Broche du capteur LM35 (A0 sur ESP8266) */
const int LM35_PIN = A0;
float temperature = 0.0;

void setup() {
  Serial.begin(115200);

  // Démarrage du point d'accès Wi-Fi
  WiFi.softAPConfig(local_ip, gateway, subnet);
  WiFi.softAP(ssid, password);
  delay(100);

  Serial.println("Point d'accès Wi-Fi créé");
  Serial.println("Nom du réseau : " + String(ssid));
  Serial.print("Adresse IP : ");
  Serial.println(WiFi.softAPIP());

  // Routes HTTP
  server.on("/", handle_OnConnect);
  server.onNotFound(handle_NotFound);

  server.begin();
  Serial.println("Serveur HTTP lancé !");
}

void loop() {
  temperature = lireTemperature();
  server.handleClient();
}

float lireTemperature() {
  int analogValue = analogRead(LM35_PIN);     // Lecture analogique (0 - 1023)
  float voltage = analogValue * (3.3 / 1023.0); // Tension (3.3V pour ESP8266)
  float tempC = voltage * 100.0;              // LM35 : 10 mV/°C
  return tempC;
}

void handle_OnConnect() {
  server.send(200, "text/html", SendHTML(temperature));
}

void handle_NotFound() {
  server.send(404, "text/plain", "Page non trouvée");
}

String SendHTML(float temp){
  String html = "<!DOCTYPE html><html><head><title>Température</title></head><body>";
  html += "<h1>Température actuelle : ";
  html += String(temp);
  html += " °C</h1></body></html>";
  return html;
}
