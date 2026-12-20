/*
 * ESP32-CAM 2-Axis Pan/Tilt Camera Turret (WebSocket Live Stream)
 * ---------------------------------------------------------------
 * Target Board : AI-Thinker ESP32-CAM (OV2640, PSRAM enabled)
 * Libraries    : AsyncTCP, ESPAsyncWebServer, ESP32Servo, esp_camera
 * Mode         : Wi-Fi SoftAP + Async HTTP & dual WebSockets (/Camera, /ServoInput)
 *
 * Design Note — Dummy Servos & Hardware Timers:
 *   Two dummy servos are attached on GPIOs 12 and 13 solely so ESP32Servo
 *   consumes LEDC timer 0 / 1 first, allowing panServo (GPIO 14) and tiltServo
 *   (GPIO 15) to allocate timers that do not collide with the camera XCLK timer.
 *
 * Refactored notes (relative to original `Pan_Tilt_Camera.ino`):
 *   - Externalized Wi-Fi SoftAP credentials via optional `secrets.h`.
 *   - Clamped Pan/Tilt angles to [0, 180] and flash LED PWM to [0, 255].
 *   - Fixed browser memory leak by revoking previous `URL.createObjectURL()`.
 *   - ESP32 Arduino Core v2.x API (`ledcSetup`/`ledcAttachPin`).
 */

#include "esp_camera.h"
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>
#include <sstream>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  // Create a local `secrets.h` from `secrets.example.h` to override these defaults.
  const char* WIFI_AP_SSID     = "ESP32-CAM-PanTilt";
  const char* WIFI_AP_PASSWORD = "CHANGE_ME_MIN_8_CHARS";
#endif

// Dummy servos shift ESP32Servo off camera PWM timer/channel 0 and 1
#define DUMMY_SERVO1_PIN 12
#define DUMMY_SERVO2_PIN 13

#define PAN_PIN   14
#define TILT_PIN  15
#define LIGHT_PIN  4

Servo dummyServo1;
Servo dummyServo2;
Servo panServo;
Servo tiltServo;

// AI-Thinker ESP32-CAM GPIO map
#define PWDN_GPIO_NUM  32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM   0
#define SIOD_GPIO_NUM  26
#define SIOC_GPIO_NUM  27
#define Y9_GPIO_NUM    35
#define Y8_GPIO_NUM    34
#define Y7_GPIO_NUM    39
#define Y6_GPIO_NUM    36
#define Y5_GPIO_NUM    21
#define Y4_GPIO_NUM    19
#define Y3_GPIO_NUM    18
#define Y2_GPIO_NUM     5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM  23
#define PCLK_GPIO_NUM  22

constexpr int PWM_LIGHT_CHANNEL = 4;

AsyncWebServer server(80);
AsyncWebSocket wsCamera("/Camera");
AsyncWebSocket wsServoInput("/ServoInput");
uint32_t cameraClientId = 0;

const char* htmlHomePage PROGMEM = R"HTMLHOMEPAGE(
<!DOCTYPE html>
<html>
  <head>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
    <style>
    .noselect { -webkit-user-select: none; user-select: none; }
    .slidecontainer { width: 100%; }
    .slider {
      -webkit-appearance: none;
      width: 100%;
      height: 20px;
      border-radius: 5px;
      background: #d3d3d3;
      outline: none;
      opacity: 0.7;
      transition: opacity .2s;
    }
    .slider:hover { opacity: 1; }
    .slider::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 40px;
      height: 40px;
      border-radius: 50%;
      background: red;
      cursor: pointer;
    }
    .slider::-moz-range-thumb {
      width: 40px;
      height: 40px;
      border-radius: 50%;
      background: red;
      cursor: pointer;
    }
    </style>
  </head>
  <body class="noselect" align="center" style="background-color:white">
    <table id="mainTable" style="width:400px;margin:auto;table-layout:fixed" CELLSPACING=10>
      <tr>
        <td colspan="3"><img id="cameraImage" src="" style="width:400px;height:250px"></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Pan:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="180" value="90" class="slider" id="Pan" oninput='sendButtonInput("Pan",value)'></div></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Tilt:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="180" value="90" class="slider" id="Tilt" oninput='sendButtonInput("Tilt",value)'></div></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Light:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="255" value="0" class="slider" id="Light" oninput='sendButtonInput("Light",value)'></div></td>
      </tr>
    </table>
    <script>
      var webSocketCameraUrl = "ws://" + window.location.hostname + "/Camera";
      var webSocketServoInputUrl = "ws://" + window.location.hostname + "/ServoInput";
      var websocketCamera;
      var websocketServoInput;
      var lastObjectUrl = null;

      function initCameraWebSocket() {
        websocketCamera = new WebSocket(webSocketCameraUrl);
        websocketCamera.binaryType = 'blob';
        websocketCamera.onclose = function() { setTimeout(initCameraWebSocket, 2000); };
        websocketCamera.onmessage = function(event) {
          var imageEl = document.getElementById("cameraImage");
          if (lastObjectUrl) URL.revokeObjectURL(lastObjectUrl);
          lastObjectUrl = URL.createObjectURL(event.data);
          imageEl.src = lastObjectUrl;
        };
      }

      function initServoInputWebSocket() {
        websocketServoInput = new WebSocket(webSocketServoInputUrl);
        websocketServoInput.onopen = function() {
          sendButtonInput("Pan", document.getElementById("Pan").value);
          sendButtonInput("Tilt", document.getElementById("Tilt").value);
          sendButtonInput("Light", document.getElementById("Light").value);
        };
        websocketServoInput.onclose = function() { setTimeout(initServoInputWebSocket, 2000); };
      }

      function sendButtonInput(key, value) {
        if (websocketServoInput && websocketServoInput.readyState === WebSocket.OPEN) {
          websocketServoInput.send(key + "," + value);
        }
      }

      window.onload = function() {
        initCameraWebSocket();
        initServoInputWebSocket();
      };
      document.getElementById("mainTable").addEventListener("touchend", function(event) {
        event.preventDefault();
      });
    </script>
  </body>
</html>
)HTMLHOMEPAGE";

void handleRoot(AsyncWebServerRequest* request) {
  request->send_P(200, "text/html", htmlHomePage);
}

void handleNotFound(AsyncWebServerRequest* request) {
  request->send(404, "text/plain", "File Not Found");
}

void onServoInputWebSocketEvent(AsyncWebSocket* /*ws*/,
                                AsyncWebSocketClient* client,
                                AwsEventType type,
                                void* arg,
                                uint8_t* data,
                                size_t len) {
  switch (type) {
    case WS_EVT_CONNECT:
      Serial.printf("Servo WS #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
      break;
    case WS_EVT_DISCONNECT:
      Serial.printf("Servo WS #%u disconnected\n", client->id());
      panServo.write(90);
      tiltServo.write(90);
      ledcWrite(PWM_LIGHT_CHANNEL, 0);
      break;
    case WS_EVT_DATA: {
      AwsFrameInfo* info = (AwsFrameInfo*)arg;
      if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
        std::string payload(reinterpret_cast<char*>(data), len);
        std::istringstream ss(payload);
        std::string key, value;
        std::getline(ss, key, ',');
        std::getline(ss, value, ',');
        if (!value.empty()) {
          const int valueInt = atoi(value.c_str());
          if (key == "Pan") {
            panServo.write(constrain(valueInt, 0, 180));
          } else if (key == "Tilt") {
            tiltServo.write(constrain(valueInt, 0, 180));
          } else if (key == "Light") {
            ledcWrite(PWM_LIGHT_CHANNEL, constrain(valueInt, 0, 255));
          }
        }
      }
      break;
    }
    default:
      break;
  }
}

void onCameraWebSocketEvent(AsyncWebSocket* /*ws*/,
                            AsyncWebSocketClient* client,
                            AwsEventType type,
                            void* /*arg*/,
                            uint8_t* /*data*/,
                            size_t /*len*/) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("Camera WS #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    cameraClientId = client->id();
  } else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("Camera WS #%u disconnected\n", client->id());
    if (client->id() == cameraClientId) {
      cameraClientId = 0;
    }
  }
}

void setupCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size   = FRAMESIZE_VGA;
  config.jpeg_quality = 10;
  config.fb_count     = 1;

  const esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }

  if (psramFound()) {
    heap_caps_malloc_extmem_enable(20000);
    Serial.println("PSRAM initialized.");
  }
}

void sendCameraPicture() {
  if (cameraClientId == 0) {
    return;
  }

  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Frame buffer could not be acquired");
    return;
  }

  wsCamera.binary(cameraClientId, fb->buf, fb->len);
  esp_camera_fb_return(fb);

  while (true) {
    AsyncWebSocketClient* clientPtr = wsCamera.client(cameraClientId);
    if (!clientPtr || !clientPtr->queueIsFull()) {
      break;
    }
    delay(1);
  }
}

void setupPinModes() {
  dummyServo1.attach(DUMMY_SERVO1_PIN);
  dummyServo2.attach(DUMMY_SERVO2_PIN);
  panServo.attach(PAN_PIN);
  tiltServo.attach(TILT_PIN);
  panServo.write(90);
  tiltServo.write(90);

  ledcSetup(PWM_LIGHT_CHANNEL, 1000, 8);
  pinMode(LIGHT_PIN, OUTPUT);
  ledcAttachPin(LIGHT_PIN, PWM_LIGHT_CHANNEL);
}

void setup() {
  setupPinModes();
  Serial.begin(115200);

  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handleNotFound);

  wsCamera.onEvent(onCameraWebSocketEvent);
  server.addHandler(&wsCamera);

  wsServoInput.onEvent(onServoInputWebSocketEvent);
  server.addHandler(&wsServoInput);

  server.begin();
  Serial.println("HTTP server started");

  setupCamera();
}

void loop() {
  wsCamera.cleanupClients();
  wsServoInput.cleanupClients();
  sendCameraPicture();
}
