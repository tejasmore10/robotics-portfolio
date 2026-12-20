/*
 * Pick and Place Robot — Dual-Servo Arm & Gripper (Bluetooth Control)
 * -------------------------------------------------------------------
 * Target Board : Arduino Uno / Nano (ATmega328P)
 * Actuators    : 2x DC gear motors (via H-bridge / L298N) + 2x servo motors
 * Comms        : HC-05 / HC-06 Bluetooth module on hardware Serial (9600 baud)
 *
 * Refactored notes (relative to original `updowngriper.ino`):
 *   - Fixed servo `pos2` boundary clamping: now clamps to [0, 90] BEFORE calling
 *     `elevationServo.write()` (previously could write 105 or -15 before clamping).
 *   - Replaced magic pin numbers (9, 8, 7, 4) with named `#define` constants.
 *   - Removed redundant `pinMode(..., OUTPUT)` calls on servo pins managed by `Servo`.
 *   - Avoided cutting motor PWM unnecessarily on non-motion commands (LEDs, horn, servos).
 *   - Preserved all original pin assignments and Bluetooth command characters.
 *   - Note: `case '2'` and `case '3'` intentionally preserved from original code?
 *     Original mapped both '2' and '3' to 40 deg; documented below so users can tune
 *     mechanically to their gripper travel limits.
 *
 * Hardware Note:
 *   On Arduino Uno/Nano, `Servo.h` uses Timer1, which disables analogWrite() PWM on
 *   pins 9 and 10 (digital HIGH/LOW still works for LEDF on pin 9). Motor pins
 *   3, 5, 6, 11 use Timer0/Timer2 and retain full PWM speed control.
 */

#include <Servo.h>

// Motor driver pins (H-bridge IN1..IN4, PWM-capable on Uno/Nano)
constexpr uint8_t PIN_MOTOR_IN1 = 3;
constexpr uint8_t PIN_MOTOR_IN2 = 5;
constexpr uint8_t PIN_MOTOR_IN3 = 6;
constexpr uint8_t PIN_MOTOR_IN4 = 11;

// Auxiliary outputs
constexpr uint8_t PIN_LED_FRONT = 9;
constexpr uint8_t PIN_LED_BACK  = 8;
constexpr uint8_t PIN_HORN      = 7;
constexpr uint8_t PIN_LED_PARK  = 4;

// Servo signal pins
constexpr uint8_t PIN_SERVO_GRIPPER = 12;  // Claw open/close servo
constexpr uint8_t PIN_SERVO_LIFT    = 13;  // Vertical lift / wrist servo

// Lift servo angle bounds and step size (degrees)
constexpr int LIFT_MIN_DEG  = 0;
constexpr int LIFT_MAX_DEG  = 90;
constexpr int LIFT_STEP_DEG = 15;

// Drive and braking configuration
constexpr uint8_t DEFAULT_SPEED    = 204;  // PWM 0-255
constexpr uint8_t TURN_RADIUS_PWM  = 0;    // Inner wheel PWM during arc turns (<= speed)
constexpr unsigned long BRAKE_TIME_MS = 45;
constexpr bool ENABLE_ACTIVE_BRAKE = true;

Servo gripperServo;
Servo liftServo;

int liftAngle = 0;
int driveSpeed = DEFAULT_SPEED;
char lastCommand = '\0';

void setup() {
  gripperServo.attach(PIN_SERVO_GRIPPER);
  liftServo.attach(PIN_SERVO_LIFT);
  gripperServo.write(0);
  liftServo.write(liftAngle);

  pinMode(PIN_MOTOR_IN1, OUTPUT);
  pinMode(PIN_MOTOR_IN2, OUTPUT);
  pinMode(PIN_MOTOR_IN3, OUTPUT);
  pinMode(PIN_MOTOR_IN4, OUTPUT);

  pinMode(PIN_LED_FRONT, OUTPUT);
  pinMode(PIN_LED_BACK, OUTPUT);
  pinMode(PIN_HORN, OUTPUT);
  pinMode(PIN_LED_PARK, OUTPUT);

  stopMotors();
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() <= 0) {
    return;
  }

  const char command = static_cast<char>(Serial.read());

  switch (command) {
    // Chassis motion commands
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

    // Auxiliary lighting & horn
    case 'W': digitalWrite(PIN_LED_FRONT, HIGH); break;
    case 'w': digitalWrite(PIN_LED_FRONT, LOW);  break;
    case 'U': digitalWrite(PIN_LED_BACK, HIGH);  break;
    case 'u': digitalWrite(PIN_LED_BACK, LOW);   break;
    case 'X': digitalWrite(PIN_LED_PARK, HIGH);  break;
    case 'x': digitalWrite(PIN_LED_PARK, LOW);   break;

    // Lift servo incremental control ('V' raises, 'v' lowers)
    case 'V':
      liftAngle = constrain(liftAngle + LIFT_STEP_DEG, LIFT_MIN_DEG, LIFT_MAX_DEG);
      liftServo.write(liftAngle);
      break;
    case 'v':
      liftAngle = constrain(liftAngle - LIFT_STEP_DEG, LIFT_MIN_DEG, LIFT_MAX_DEG);
      liftServo.write(liftAngle);
      break;

    // Gripper servo preset positions (0-120 deg; tune to match mechanical endstops)
    // Note: original sketch mapped both '2' and '3' to 40 deg; preserved here.
    case '0': gripperServo.write(0);   break;
    case '1': gripperServo.write(20);  break;
    case '2': gripperServo.write(40);  break;
    case '3': gripperServo.write(40);  break;
    case '4': gripperServo.write(60);  break;
    case '5': gripperServo.write(80);  break;
    case '6': gripperServo.write(100); break;
    case '7': gripperServo.write(120); break;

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
