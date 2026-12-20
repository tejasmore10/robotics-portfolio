#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>
#include <Servo.h>

// WiFi credentials
const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";

// Create server on port 80
WebServer server(80);

// Servo objects
Servo panServo;
Servo tiltServo;
Servo gripperServo1;
Servo gripperServo2;

// Motor control pins
const int motor1Pin1 = 12; // IN1
const int motor1Pin2 = 13; // IN2
const int motor2Pin1 = 14; // IN3
const int motor2Pin2 = 27; // IN4
const int motor3Pin1 = 26; // IN5
const int motor3Pin2 = 25; // IN6
const int motor4Pin1 = 33; // IN7
const int motor4Pin2 = 32; // IN8

void setup() {
  Serial.begin(115200);
  
  // Initialize camera
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_sscb_sda = 26;
  config.pin_sscb_scl = 27;
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;
  config.jpeg_quality = 10;
  config.fb_count = 1;

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Connect to WiFi
  WiFi.softAP(ssid, password);
  Serial.println("WiFi connected");

  // Set up motor pins
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  pinMode(motor3Pin1, OUTPUT);
  pinMode(motor3Pin2, OUTPUT);
  pinMode(motor4Pin1, OUTPUT);
  pinMode(motor4Pin2, OUTPUT);

  // Attach servos
  panServo.attach(15); // Pan servo
  tiltServo.attach(2); // Tilt servo
  gripperServo1.attach(4); // Gripper servo 1
  gripperServo2.attach(5); // Gripper servo 2

  // Set up web server routes
  server.on("/", HTTP_GET, handleRoot);
  server.on("/control", HTTP_GET, handleControl);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  String html = "<html><body>";
  html += "<h1>ESP32-CAM Robot Control</h1>";
  html += "<h2>Control Motors</h2>";
  html += "<button onclick=\"fetch('/control?motor=1&action=forward')\">Motor 1 Forward</button>";
  html += "<button onclick=\"fetch('/control?motor=1&action=backward')\">Motor 1 Backward</button>";
  html += "<button onclick=\"fetch('/control?motor=1&action=stop')\">Motor 1 Stop</button>";
  html += "<h2>Control Servos</h2>";
  html += "<button onclick=\"fetch('/control?servo=pan&action=left')\">Pan Left</button>";
  html += "<button onclick=\"fetch('/control?servo=pan&action=right')\">Pan Right</button>";
  html += "<button onclick=\"fetch('/control?servo=tilt&action=up')\">Tilt Up</button>";
  html += "<button onclick=\"fetch('/control?servo=tilt&action=down')\">Tilt Down</button>";
  html += "<button onclick=\"fetch('/control?servo=gripper1&action=open')\">Gripper 1 Open</button>";
  html += "<button onclick=\"fetch('/control?servo=gripper1&action=close')\">Gripper 1 Close</button>";
  html += "<button onclick=\"fetch('/control?servo=gripper2&action=open')\">Gripper 2 Open</button>";
  html += "<button onclick=\"fetch('/control?servo=gripper2&action=close')\">Gripper 2 Close</button>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleControl() {
  String motor = server.arg("motor");
  String action = server.arg("action");
  String servo = server.arg("servo");

  if (motor == "1") {
    if (action == "forward") {
      digitalWrite(motor1Pin1, HIGH);
      digitalWrite(motor1Pin2, LOW);
    } else if (action == "backward") {
      digitalWrite(motor1Pin1, LOW);
      digitalWrite(motor1Pin2, HIGH);
    } else {
      digitalWrite(motor1Pin1, LOW);
      digitalWrite(motor1Pin2, LOW);
    }
  }

  if (servo == "pan") {
    if (action == "left") {
      panServo.write(0); // Adjust angle as needed
    } else if (action == "right") {
      panServo.write(180); // Adjust angle as needed
    }
  }

  if (servo == "tilt") {
    if (action == "up") {
      tiltServo.write(0); // Adjust angle as needed
    } else if (action == "down") {
      tiltServo.write(180); // Adjust angle as needed
    }
  }

  if (servo == "gripper1") {
    if (action == "open") {
      gripperServo1.write(0); // Adjust angle as needed
    } else if (action == "close") {
      gripperServo1.write(90); // Adjust angle as needed
    }
  }

  if (servo == "gripper2") {
    if (action == "open") {
      gripperServo2.write(0); // Adjust angle as needed
    } else if (action == "close") {
      gripperServo2.write(90); // Adjust angle as needed
    }
  }

  server.send(200, "text/plain", "OK");
}
