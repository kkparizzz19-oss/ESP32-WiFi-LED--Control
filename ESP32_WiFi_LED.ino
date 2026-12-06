#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-LED";
const char* password = "12345678";

WebServer server(80);

const int ledPin = 2;

void handleRoot() {
  String page = "<h1>ESP32 LED Control</h1>";
  page += "<a href='/on'><button>LED ON</button></a>";
  page += "<a href='/off'><button>LED OFF</button></a>";
  server.send(200, "text/html", page);
}

void handleOn() {
  digitalWrite(ledPin, HIGH);
  handleRoot();
}

void handleOff() {
  digitalWrite(ledPin, LOW);
  handleRoot();
}

void setup() {
  pinMode(ledPin, OUTPUT);

  WiFi.softAP(ssid, password);

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
