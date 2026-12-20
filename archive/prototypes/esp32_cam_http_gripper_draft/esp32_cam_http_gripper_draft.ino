/* ARCHIVED PROTOTYPE DRAFT
 * Early HTTP server + gripper draft (camera not initialized; GPIO 18/19 conflict with AI-Thinker ESP32-CAM Y3/Y4).
 */

#include "esp_camera.h"
#include <WiFi.h>
#include <ESP32Servo.h>

// WiFi Hotspot Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";  // Set your own password

WiFiServer server(80);

// Motor & Servo Pins
#define MOTOR_L1 16
#define MOTOR_L2 17
#define MOTOR_R1 18
#define MOTOR_R2 19
#define PAN_SERVO 12
#define TILT_SERVO 13
#define GRIP_OPEN 14
#define GRIP_ROTATE 15

Servo panServo, tiltServo, gripOpen, gripRotate;

void setup() {
  Serial.begin(115200);
  
  // Initialize WiFi AP Mode
  WiFi.softAP(ssid, password);
  server.begin();
  Serial.println("WiFi AP Started");
  Serial.println(WiFi.softAPIP());

  // Initialize Motors & Servos
  pinMode(MOTOR_L1, OUTPUT);
  pinMode(MOTOR_L2, OUTPUT);
  pinMode(MOTOR_R1, OUTPUT);
  pinMode(MOTOR_R2, OUTPUT);

  panServo.attach(PAN_SERVO);
  tiltServo.attach(TILT_SERVO);
  gripOpen.attach(GRIP_OPEN);
  gripRotate.attach(GRIP_ROTATE);
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;
  
  String request = client.readStringUntil('\r');
  client.flush();

  if (request.indexOf("/F") != -1) moveForward();
  if (request.indexOf("/B") != -1) moveBackward();
  if (request.indexOf("/L") != -1) turnLeft();
  if (request.indexOf("/R") != -1) turnRight();
  if (request.indexOf("/S") != -1) stopMovement();
  
  if (request.indexOf("/PT_U") != -1) panServo.write(90);
  if (request.indexOf("/PT_D") != -1) tiltServo.write(90);
  
  if (request.indexOf("/GR_O") != -1) gripOpen.write(120);
  if (request.indexOf("/GR_C") != -1) gripOpen.write(60);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();
  
  client.println("<html><body>");
  client.println("<h1>ESP32-CAM Robot Control</h1>");
  client.println("<button onclick=\"location.href='/F'\">Forward</button>");
  client.println("<button onclick=\"location.href='/B'\">Backward</button>");
  client.println("<button onclick=\"location.href='/L'\">Left</button>");
  client.println("<button onclick=\"location.href='/R'\">Right</button>");
  client.println("<button onclick=\"location.href='/S'\">Stop</button>");
  
  client.println("<h2>Camera Pan-Tilt</h2>");
  client.println("<button onclick=\"location.href='/PT_U'\">Pan Up</button>");
  client.println("<button onclick=\"location.href='/PT_D'\">Tilt Down</button>");
  
  client.println("<h2>Gripper Control</h2>");
  client.println("<button onclick=\"location.href='/GR_O'\">Open</button>");
  client.println("<button onclick=\"location.href='/GR_C'\">Close</button>");
  
  client.println("<br><img src='http://" + WiFi.softAPIP().toString() + ":81/stream' width='320' height='240'>");
  
  client.println("</body></html>");
  client.stop();
}

void moveForward() {
  digitalWrite(MOTOR_L1, HIGH);
  digitalWrite(MOTOR_L2, LOW);
  digitalWrite(MOTOR_R1, HIGH);
  digitalWrite(MOTOR_R2, LOW);
}

void moveBackward() {
  digitalWrite(MOTOR_L1, LOW);
  digitalWrite(MOTOR_L2, HIGH);
  digitalWrite(MOTOR_R1, LOW);
  digitalWrite(MOTOR_R2, HIGH);
}

void turnLeft() {
  digitalWrite(MOTOR_L1, LOW);
  digitalWrite(MOTOR_L2, HIGH);
  digitalWrite(MOTOR_R1, HIGH);
  digitalWrite(MOTOR_R2, LOW);
}

void turnRight() {
  digitalWrite(MOTOR_L1, HIGH);
  digitalWrite(MOTOR_L2, LOW);
  digitalWrite(MOTOR_R1, LOW);
  digitalWrite(MOTOR_R2, HIGH);
}

void stopMovement() {
  digitalWrite(MOTOR_L1, LOW);
  digitalWrite(MOTOR_L2, LOW);
  digitalWrite(MOTOR_R1, LOW);
  digitalWrite(MOTOR_R2, LOW);
}
