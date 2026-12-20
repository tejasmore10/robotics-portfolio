/*
 * ESP32-CAM Live-Streaming Robot Car with 2-Axis Pan/Tilt (WebSocket)
 * -------------------------------------------------------------------
 * Target Board : AI-Thinker ESP32-CAM (OV2640, PSRAM enabled)
 * Libraries    : AsyncTCP, ESPAsyncWebServer, ESP32Servo, esp_camera
 * Mode         : Wi-Fi SoftAP + Async HTTP & dual WebSockets (/Camera, /CarInput)
 *
 * Refactored notes (relative to original `newCamera_Car_with_PanTilt_Control.ino`):
 *   - Credentials externalized via optional `secrets.h` (see `secrets.example.h`).
 *   - Guarded Serial debug prints with `#define ENABLE_SERIAL_DEBUG 0` because
 *     LEFT_MOTOR uses GPIO 1 (U0TXD) and GPIO 3 (U0RXD); calling Serial.printf()
 *     with Serial disabled or attached to an H-bridge risks unintended motor pulses.
 *   - Added explicit hardware upload warning: disconnect L298N power while flashing.
 *   - Clamped pan/tilt servo angles to [0, 180] and PWM values to [0, 255].
 *   - ESP32 Arduino Core v2.x API (`ledcSetup`/`ledcAttachPin`).
 */

#include "esp_camera.h"
#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ESP32Servo.h>
#include <sstream>
#include <vector>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  // Create a local `secrets.h` from `secrets.example.h` to override these defaults.
  const char* WIFI_AP_SSID     = "ESP32-CAM-RobotCar";
  const char* WIFI_AP_PASSWORD = "CHANGE_ME_MIN_8_CHARS";
#endif

// Set to 1 ONLY for bench debugging when GPIO 1/3 are disconnected from the motor driver.
#define ENABLE_SERIAL_DEBUG 0
#if ENABLE_SERIAL_DEBUG
  #define DBG_PRINTF(...) Serial.printf(__VA_ARGS__)
  #define DBG_PRINTLN(x)  Serial.println(x)
  #define DBG_PRINT(x)    Serial.print(x)
#else
  #define DBG_PRINTF(...) do {} while (0)
  #define DBG_PRINTLN(x)  do {} while (0)
  #define DBG_PRINT(x)    do {} while (0)
#endif

// Pan / Tilt servo pins
#define PAN_PIN  14
#define TILT_PIN 15

// On-board flash LED pin (AI-Thinker ESP32-CAM)
#define LIGHT_PIN 4

Servo panServo;
Servo tiltServo;

struct MotorPins {
  int pinEn;
  int pinIN1;
  int pinIN2;
};

// Shared enable PWM on GPIO 2; turn OFF L298N power switch during firmware upload!
std::vector<MotorPins> motorPins = {
  {2, 12, 13},  // RIGHT_MOTOR (EnA, IN1, IN2)
  {2,  1,  3},  // LEFT_MOTOR  (EnB, IN3, IN4) — shares UART0 TX/RX
};

// Motion commands
constexpr int CMD_STOP  = 0;
constexpr int CMD_UP    = 1;
constexpr int CMD_DOWN  = 2;
constexpr int CMD_LEFT  = 3;
constexpr int CMD_RIGHT = 4;

constexpr int RIGHT_MOTOR = 0;
constexpr int LEFT_MOTOR  = 1;

constexpr int DIR_FORWARD  =  1;
constexpr int DIR_BACKWARD = -1;
constexpr int DIR_STOP     =  0;

// PWM configuration (ESP32 Arduino Core v2.x)
constexpr int PWM_FREQ_HZ       = 1000;
constexpr int PWM_RESOLUTION    = 8;
constexpr int PWM_SPEED_CHANNEL = 2;
constexpr int PWM_LIGHT_CHANNEL = 3;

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

AsyncWebServer server(80);
AsyncWebSocket wsCamera("/Camera");
AsyncWebSocket wsCarInput("/CarInput");
uint32_t cameraClientId = 0;

const char* htmlHomePage PROGMEM = R"HTMLHOMEPAGE(
<!DOCTYPE html>
<html>
  <head>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
    <style>
    .arrows { font-size: 30px; color: red; }
    td.button {
      background-color: black;
      border-radius: 25%;
      box-shadow: 5px 5px #888888;
    }
    td.button:active {
      transform: translate(5px, 5px);
      box-shadow: none;
    }
    .noselect {
      -webkit-touch-callout: none;
      -webkit-user-select: none;
      user-select: none;
    }
    .slidecontainer { width: 100%; }
    .slider {
      -webkit-appearance: none;
      width: 100%;
      height: 15px;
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
      width: 25px;
      height: 25px;
      border-radius: 50%;
      background: red;
      cursor: pointer;
    }
    .slider::-moz-range-thumb {
      width: 25px;
      height: 25px;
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
        <td></td>
        <td class="button" ontouchstart='sendButtonInput("MoveCar","1")' ontouchend='sendButtonInput("MoveCar","0")' onmousedown='sendButtonInput("MoveCar","1")' onmouseup='sendButtonInput("MoveCar","0")'><span class="arrows">&#8679;</span></td>
        <td></td>
      </tr>
      <tr>
        <td class="button" ontouchstart='sendButtonInput("MoveCar","3")' ontouchend='sendButtonInput("MoveCar","0")' onmousedown='sendButtonInput("MoveCar","3")' onmouseup='sendButtonInput("MoveCar","0")'><span class="arrows">&#8678;</span></td>
        <td class="button" onclick='sendButtonInput("MoveCar","0")'></td>
        <td class="button" ontouchstart='sendButtonInput("MoveCar","4")' ontouchend='sendButtonInput("MoveCar","0")' onmousedown='sendButtonInput("MoveCar","4")' onmouseup='sendButtonInput("MoveCar","0")'><span class="arrows">&#8680;</span></td>
      </tr>
      <tr>
        <td></td>
        <td class="button" ontouchstart='sendButtonInput("MoveCar","2")' ontouchend='sendButtonInput("MoveCar","0")' onmousedown='sendButtonInput("MoveCar","2")' onmouseup='sendButtonInput("MoveCar","0")'><span class="arrows">&#8681;</span></td>
        <td></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Speed:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="255" value="150" class="slider" id="Speed" oninput='sendButtonInput("Speed",value)'></div></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Light:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="255" value="0" class="slider" id="Light" oninput='sendButtonInput("Light",value)'></div></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Pan:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="180" value="90" class="slider" id="Pan" oninput='sendButtonInput("Pan",value)'></div></td>
      </tr>
      <tr>
        <td style="text-align:left"><b>Tilt:</b></td>
        <td colspan=2><div class="slidecontainer"><input type="range" min="0" max="180" value="90" class="slider" id="Tilt" oninput='sendButtonInput("Tilt",value)'></div></td>
      </tr>
    </table>
    <script>
      var webSocketCameraUrl = "ws://" + window.location.hostname + "/Camera";
      var webSocketCarInputUrl = "ws://" + window.location.hostname + "/CarInput";
      var websocketCamera;
      var websocketCarInput;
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

      function initCarInputWebSocket() {
        websocketCarInput = new WebSocket(webSocketCarInputUrl);
        websocketCarInput.onopen = function() {
          sendButtonInput("Speed", document.getElementById("Speed").value);
          sendButtonInput("Light", document.getElementById("Light").value);
          sendButtonInput("Pan", document.getElementById("Pan").value);
          sendButtonInput("Tilt", document.getElementById("Tilt").value);
        };
        websocketCarInput.onclose = function() { setTimeout(initCarInputWebSocket, 2000); };
      }

      function sendButtonInput(key, value) {
        if (websocketCarInput && websocketCarInput.readyState === WebSocket.OPEN) {
          websocketCarInput.send(key + "," + value);
        }
      }

      window.onload = function() {
        initCameraWebSocket();
        initCarInputWebSocket();
      };
      document.getElementById("mainTable").addEventListener("touchend", function(event) {
        event.preventDefault();
      });
    </script>
  </body>
</html>
)HTMLHOMEPAGE";

void rotateMotor(int motorNumber, int motorDirection) {
  if (motorDirection == DIR_FORWARD) {
    digitalWrite(motorPins[motorNumber].pinIN1, HIGH);
    digitalWrite(motorPins[motorNumber].pinIN2, LOW);
  } else if (motorDirection == DIR_BACKWARD) {
    digitalWrite(motorPins[motorNumber].pinIN1, LOW);
    digitalWrite(motorPins[motorNumber].pinIN2, HIGH);
  } else {
    digitalWrite(motorPins[motorNumber].pinIN1, LOW);
    digitalWrite(motorPins[motorNumber].pinIN2, LOW);
  }
}

void moveCar(int inputValue) {
  DBG_PRINTF("MoveCar: %d\n", inputValue);
  switch (inputValue) {
    case CMD_UP:
      rotateMotor(RIGHT_MOTOR, DIR_FORWARD);
      rotateMotor(LEFT_MOTOR,  DIR_FORWARD);
      break;
    case CMD_DOWN:
      rotateMotor(RIGHT_MOTOR, DIR_BACKWARD);
      rotateMotor(LEFT_MOTOR,  DIR_BACKWARD);
      break;
    case CMD_LEFT:
      rotateMotor(RIGHT_MOTOR, DIR_FORWARD);
      rotateMotor(LEFT_MOTOR,  DIR_BACKWARD);
      break;
    case CMD_RIGHT:
      rotateMotor(RIGHT_MOTOR, DIR_BACKWARD);
      rotateMotor(LEFT_MOTOR,  DIR_FORWARD);
      break;
    case CMD_STOP:
    default:
      rotateMotor(RIGHT_MOTOR, DIR_STOP);
      rotateMotor(LEFT_MOTOR,  DIR_STOP);
      break;
  }
}

void handleRoot(AsyncWebServerRequest* request) {
  request->send_P(200, "text/html", htmlHomePage);
}

void handleNotFound(AsyncWebServerRequest* request) {
  request->send(404, "text/plain", "File Not Found");
}

void onCarInputWebSocketEvent(AsyncWebSocket* /*ws*/,
                              AsyncWebSocketClient* client,
                              AwsEventType type,
                              void* arg,
                              uint8_t* data,
                              size_t len) {
  switch (type) {
    case WS_EVT_CONNECT:
      DBG_PRINTF("CarInput WS #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
      break;
    case WS_EVT_DISCONNECT:
      DBG_PRINTF("CarInput WS #%u disconnected\n", client->id());
      moveCar(CMD_STOP);
      ledcWrite(PWM_LIGHT_CHANNEL, 0);
      panServo.write(90);
      tiltServo.write(90);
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
          DBG_PRINTF("Key [%s] Value [%d]\n", key.c_str(), valueInt);
          if (key == "MoveCar") {
            moveCar(valueInt);
          } else if (key == "Speed") {
            ledcWrite(PWM_SPEED_CHANNEL, constrain(valueInt, 0, 255));
          } else if (key == "Light") {
            ledcWrite(PWM_LIGHT_CHANNEL, constrain(valueInt, 0, 255));
          } else if (key == "Pan") {
            panServo.write(constrain(valueInt, 0, 180));
          } else if (key == "Tilt") {
            tiltServo.write(constrain(valueInt, 0, 180));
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
    DBG_PRINTF("Camera WS #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    cameraClientId = client->id();
  } else if (type == WS_EVT_DISCONNECT) {
    DBG_PRINTF("Camera WS #%u disconnected\n", client->id());
    if (client->id() == cameraClientId) {
      cameraClientId = 0;
    }
  }
}

void setupCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_4;
  config.ledc_timer   = LEDC_TIMER_2;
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
    DBG_PRINTF("Camera init failed with error 0x%x\n", err);
    return;
  }

  if (psramFound()) {
    heap_caps_malloc_extmem_enable(20000);
    DBG_PRINTLN("PSRAM initialized.");
  }
}

void sendCameraPicture() {
  if (cameraClientId == 0) {
    return;
  }

  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    DBG_PRINTLN("Frame buffer could not be acquired");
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
  panServo.attach(PAN_PIN);
  tiltServo.attach(TILT_PIN);
  panServo.write(90);
  tiltServo.write(90);

  ledcSetup(PWM_SPEED_CHANNEL, PWM_FREQ_HZ, PWM_RESOLUTION);
  ledcSetup(PWM_LIGHT_CHANNEL, PWM_FREQ_HZ, PWM_RESOLUTION);

  for (size_t i = 0; i < motorPins.size(); i++) {
    pinMode(motorPins[i].pinEn, OUTPUT);
    pinMode(motorPins[i].pinIN1, OUTPUT);
    pinMode(motorPins[i].pinIN2, OUTPUT);
    ledcAttachPin(motorPins[i].pinEn, PWM_SPEED_CHANNEL);
  }
  moveCar(CMD_STOP);

  pinMode(LIGHT_PIN, OUTPUT);
  ledcAttachPin(LIGHT_PIN, PWM_LIGHT_CHANNEL);
}

void setup() {
  setupPinModes();
#if ENABLE_SERIAL_DEBUG
  Serial.begin(115200);
#endif

  WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD);
  DBG_PRINT("AP IP address: ");
  DBG_PRINTLN(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handleNotFound);

  wsCamera.onEvent(onCameraWebSocketEvent);
  server.addHandler(&wsCamera);

  wsCarInput.onEvent(onCarInputWebSocketEvent);
  server.addHandler(&wsCarInput);

  server.begin();
  DBG_PRINTLN("HTTP server started");

  setupCamera();
}

void loop() {
  wsCamera.cleanupClients();
  wsCarInput.cleanupClients();
  sendCameraPicture();
}
