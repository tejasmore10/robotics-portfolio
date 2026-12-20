/*
 * Pick and Place Robot — Single-Servo Gripper (Bluetooth Control)
 * ---------------------------------------------------------------
 * Target Board : Arduino Uno / Nano (ATmega328P)
 * Actuators    : 2x DC gear motors (H-bridge / L298N) + 1x gripper micro-servo
 * Comms        : HC-05 / HC-06 Bluetooth module on hardware Serial (9600 baud)
 *
 * Refactored notes (relative to original `Robotics/griper_code/griper_code.ino`):
 *   - CRITICAL BUG FIX: Previously `brakeOn()` ran unconditionally after EVERY
 *     serial command (including 'F', 'B', 'L', 'R'), immediately short-braking
 *     and stopping the motors right after commanding motion. Active braking now
 *     runs ONLY when the stop command ('S') is received and state transitions.
 *   - Preserved all original pin assignments, speed levels, and servo preset angles.
 */

#include <Servo.h>

// Motor driver pins
constexpr uint8_t PIN_MOTOR_IN1 = 3;
constexpr uint8_t PIN_MOTOR_IN2 = 5;
constexpr uint8_t PIN_MOTOR_IN3 = 6;
constexpr uint8_t PIN_MOTOR_IN4 = 11;

// Gripper servo pin (Note: Servo.h uses Timer1 on Uno/Nano; motor pins use Timer0/2)
constexpr uint8_t PIN_GRIPPER_SERVO = 10;

// Drive & braking configuration
constexpr uint8_t TURN_RADIUS_PWM = 0;
constexpr unsigned long BRAKE_TIME_MS = 45;
constexpr bool ENABLE_ACTIVE_BRAKE = true;

Servo gripper;

int driveSpeed = 204;  // PWM 0-255
char lastCommand = '\0';

void setup() {
  pinMode(PIN_MOTOR_IN1, OUTPUT);
  pinMode(PIN_MOTOR_IN2, OUTPUT);
  pinMode(PIN_MOTOR_IN3, OUTPUT);
  pinMode(PIN_MOTOR_IN4, OUTPUT);

  gripper.attach(PIN_GRIPPER_SERVO);
  gripper.write(90);  // Initialize gripper in neutral position

  stopMotors();
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  const char command = static_cast<char>(Serial.read());

  switch (command) {
    // Motion commands
    case 'F': stopMotors(); moveForward();   break;
    case 'B': stopMotors(); moveBackward();  break;
    case 'L': stopMotors(); turnLeft();      break;
    case 'R': stopMotors(); turnRight();     break;
    case 'G': stopMotors(); forwardLeft();   break;
    case 'I': stopMotors(); forwardRight();  break;
    case 'H': stopMotors(); backwardLeft();  break;
    case 'J': stopMotors(); backwardRight(); break;
    case 'S':
      if (ENABLE_ACTIVE_BRAKE && lastCommand != 'S') {
        applyActiveBrake();
      } else {
        stopMotors();
      }
      break;

    // Gripper preset angles (tune mechanically before full-stroke operation)
    case 'V': gripper.write(180); break;  // Fully open
    case 'v': gripper.write(0);   break;  // Fully closed
    case 'X': gripper.write(135); break;  // Raise / wide open preset
    case 'x': gripper.write(45);  break;  // Lower / narrow preset
    case 'P': gripper.write(120); break;  // Half-open
    case 'p': gripper.write(60);  break;  // Half-closed

    // Speed levels (PWM duty cycle)
    case '0': driveSpeed = 100; break;
    case '1': driveSpeed = 140; break;
    case '2': driveSpeed = 153; break;
    case '3': driveSpeed = 165; break;
    case '4': driveSpeed = 178; break;
    case '5': driveSpeed = 191; break;
    case '6': driveSpeed = 204; break;
    case '7': driveSpeed = 216; break;
    case '8': driveSpeed = 229; break;
    case '9': driveSpeed = 242; break;
    case 'q': driveSpeed = 255; break;

    default:
      break;
  }

  lastCommand = command;
}

void moveForward() {
  analogWrite(PIN_MOTOR_IN1, driveSpeed);
  analogWrite(PIN_MOTOR_IN3, driveSpeed);
}

void moveBackward() {
  analogWrite(PIN_MOTOR_IN2, driveSpeed);
  analogWrite(PIN_MOTOR_IN4, driveSpeed);
}

void turnLeft() {
  analogWrite(PIN_MOTOR_IN3, driveSpeed);
  analogWrite(PIN_MOTOR_IN2, driveSpeed);
}

void turnRight() {
  analogWrite(PIN_MOTOR_IN4, driveSpeed);
  analogWrite(PIN_MOTOR_IN1, driveSpeed);
}

void forwardLeft() {
  analogWrite(PIN_MOTOR_IN1, TURN_RADIUS_PWM);
  analogWrite(PIN_MOTOR_IN3, driveSpeed);
}

void forwardRight() {
  analogWrite(PIN_MOTOR_IN1, driveSpeed);
  analogWrite(PIN_MOTOR_IN3, TURN_RADIUS_PWM);
}

void backwardRight() {
  analogWrite(PIN_MOTOR_IN2, driveSpeed);
  analogWrite(PIN_MOTOR_IN4, TURN_RADIUS_PWM);
}

void backwardLeft() {
  analogWrite(PIN_MOTOR_IN2, TURN_RADIUS_PWM);
  analogWrite(PIN_MOTOR_IN4, driveSpeed);
}

void stopMotors() {
  analogWrite(PIN_MOTOR_IN1, 0);
  analogWrite(PIN_MOTOR_IN2, 0);
  analogWrite(PIN_MOTOR_IN3, 0);
  analogWrite(PIN_MOTOR_IN4, 0);
}

void applyActiveBrake() {
  digitalWrite(PIN_MOTOR_IN1, HIGH);
  digitalWrite(PIN_MOTOR_IN2, HIGH);
  digitalWrite(PIN_MOTOR_IN3, HIGH);
  digitalWrite(PIN_MOTOR_IN4, HIGH);
  delay(BRAKE_TIME_MS);
  stopMotors();
}
