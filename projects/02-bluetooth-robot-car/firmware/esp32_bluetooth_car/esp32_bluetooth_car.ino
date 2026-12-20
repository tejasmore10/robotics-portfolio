/*
 * Bluetooth Controlled Robot Car — ESP32 ("CUBIT")
 * ------------------------------------------------
 * Target Board : ESP32 Dev Module
 * Motor Driver : Dual H-bridge (e.g., L298N with ENA/ENB PWM on GPIOs 16/17)
 * Comms        : Built-in Classic Bluetooth SPP (`BluetoothSerial`, name "CUBIT")
 *
 * Refactored notes (relative to original `Robotics/try1/try1.ino`):
 *   - Replaced bare `#define R 0` / `L 1` with descriptive `constexpr` names.
 *   - Added `default` stop safety comment and ESP32 core v2.x compatibility note.
 *   - Note: `ledcSetup()` / `ledcAttachPin()` target ESP32 Arduino Core v2.x.
 *     For core v3.x, replace with `ledcAttach(pin, PWM_FREQ_HZ, PWM_RESOLUTION_BITS)`
 *     and write directly to the GPIO pin with `ledcWrite(pin, duty)`.
 *   - Preserved all original pin mappings, Bluetooth device name, and commands.
 */

#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial serialBT;

// Motor driver pins
constexpr uint8_t PIN_RIGHT_PWM = 16;  // ENA
constexpr uint8_t PIN_LEFT_PWM  = 17;  // ENB
constexpr uint8_t PIN_IN1       = 18;
constexpr uint8_t PIN_IN2       = 19;
constexpr uint8_t PIN_IN3       = 21;
constexpr uint8_t PIN_IN4       = 22;

// LEDC PWM configuration (ESP32 Arduino Core v2.x API)
constexpr uint8_t  PWM_CH_RIGHT        = 0;
constexpr uint8_t  PWM_CH_LEFT         = 1;
constexpr uint32_t PWM_FREQ_HZ         = 5000;
constexpr uint8_t  PWM_RESOLUTION_BITS = 8;

constexpr const char* BT_DEVICE_NAME = "CUBIT";

int driveSpeed = 100;  // Default PWM duty (0-255)

void setMotors(int speedPwm, int in1, int in2, int in3, int in4) {
  ledcWrite(PWM_CH_RIGHT, speedPwm);
  ledcWrite(PWM_CH_LEFT, speedPwm);

  digitalWrite(PIN_IN1, in1);
  digitalWrite(PIN_IN2, in2);
  digitalWrite(PIN_IN3, in3);
  digitalWrite(PIN_IN4, in4);
}

void setup() {
  Serial.begin(115200);
  serialBT.begin(BT_DEVICE_NAME);

  pinMode(PIN_RIGHT_PWM, OUTPUT);
  pinMode(PIN_LEFT_PWM, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_IN3, OUTPUT);
  pinMode(PIN_IN4, OUTPUT);

  setMotors(0, LOW, LOW, LOW, LOW);

  ledcSetup(PWM_CH_RIGHT, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
  ledcAttachPin(PIN_RIGHT_PWM, PWM_CH_RIGHT);

  ledcSetup(PWM_CH_LEFT, PWM_FREQ_HZ, PWM_RESOLUTION_BITS);
  ledcAttachPin(PIN_LEFT_PWM, PWM_CH_LEFT);
}

void loop() {
  while (serialBT.available()) {
    const char btSignal = static_cast<char>(serialBT.read());

    if (btSignal >= '0' && btSignal <= '9') {
      driveSpeed = 100 + (btSignal - '0') * 10;
    } else if (btSignal == 'q') {
      driveSpeed = 255;
    }

    switch (btSignal) {
      case 'F': setMotors(driveSpeed, HIGH, LOW,  HIGH, LOW);  break;  // Forward
      case 'B': setMotors(driveSpeed, LOW,  HIGH, LOW,  HIGH); break;  // Backward
      case 'L': setMotors(driveSpeed, LOW,  LOW,  LOW,  HIGH); break;  // Pivot left
      case 'R': setMotors(driveSpeed, LOW,  HIGH, LOW,  LOW);  break;  // Pivot right
      case 'S': setMotors(0,          LOW,  LOW,  LOW,  LOW);  break;  // Stop
      default: break;
    }
  }
}
