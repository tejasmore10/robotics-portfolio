/* ARCHIVED PROTOTYPE DRAFT
 * Early BluetoothSerial + placeholder /stream stub (camera not initialized).
 */

#include "BluetoothSerial.h"
#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>

BluetoothSerial SerialBT;
WebServer server(80);

#define IN1 12
#define IN2 13
#define IN3 14
#define IN4 15

// WiFi Credentials
const char* ssid = "ESP32-CAM";
const char* password = "CHANGE_ME_MIN_8_CHARS"; 

void startCameraServer() {
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", "<html><body><h1>ESP32-CAM Live Stream</h1><img src='/stream'></body></html>");
  });

  server.on("/stream", HTTP_GET, []() {
    server.send(200, "multipart/x-mixed-replace; boundary=frame", "");
  });

  server.begin();
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_CAR");  // Bluetooth Name

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Start WiFi in Access Point mode
  WiFi.softAP(ssid, password);
  startCameraServer();
}

void loop() {
  server.handleClient(); // Handle video streaming requests

  if (SerialBT.available()) {
    char command = SerialBT.read();
    if (command == 'F') {  // Forward
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else if (command == 'B') {  // Backward
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (command == 'L') {  // Left
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else if (command == 'R') {  // Right
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (command == 'S') {  // Stop
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
  }
}
