/*
 * Pick and Place Robot — Variant: Dual-Servo Base (Horn Active)
 * -------------------------------------------------------------
 * Earlier iteration prior to `pick_and_place_dual_servo.ino`.
 * In this revision, 'V'/'v' still control the horn output (pin 7), while
 * speed digits '0'-'7' were repurposed to drive `gripperServo` (pin 12).
 *
 * Refactored notes (relative to original `newcodeforgripper.ino`):
 *   - Fixed formatting & replaced magic pin numbers with constants.
 *   - Fixed malformed commented-out block (`break;8* /`).
 *   - Removed redundant `pinMode` on servo pins.
 *   - Preserved original behavior and command mapping.
 */

#include <Servo.h>

constexpr uint8_t PIN_MOTOR_IN1 = 3;
constexpr uint8_t PIN_MOTOR_IN2 = 5;
constexpr uint8_t PIN_MOTOR_IN3 = 6;
constexpr uint8_t PIN_MOTOR_IN4 = 11;

constexpr uint8_t PIN_LED_FRONT = 9;
constexpr uint8_t PIN_LED_BACK  = 8;
constexpr uint8_t PIN_HORN      = 7;
constexpr uint8_t PIN_LED_PARK  = 4;

constexpr uint8_t PIN_SERVO_1 = 12;
constexpr uint8_t PIN_SERVO_2 = 13;

constexpr uint8_t TURN_RADIUS_PWM = 0;
constexpr unsigned long BRAKE_TIME_MS = 45;
constexpr bool ENABLE_ACTIVE_BRAKE = true;

Servo gripperServo;
Servo auxServo;

int driveSpeed = 204;
char lastCommand = '\0';

void setup() {
  gripperServo.attach(PIN_SERVO_1);
  auxServo.attach(PIN_SERVO_2);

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

    case 'W': digitalWrite(PIN_LED_FRONT, HIGH); break;
    case 'w': digitalWrite(PIN_LED_FRONT, LOW);  break;
    case 'U': digitalWrite(PIN_LED_BACK, HIGH);  break;
    case 'u': digitalWrite(PIN_LED_BACK, LOW);   break;
    case 'V': digitalWrite(PIN_HORN, HIGH);      break;
    case 'v': digitalWrite(PIN_HORN, LOW);       break;
    case 'X': digitalWrite(PIN_LED_PARK, HIGH);  break;
    case 'x': digitalWrite(PIN_LED_PARK, LOW);   break;

    // Preserved original angle mapping ('2' and '3' both write 40 deg)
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

void moveForward()   { analogWrite(PIN_MOTOR_IN1, driveSpeed); analogWrite(PIN_MOTOR_IN3, driveSpeed); }
void moveBackward()  { analogWrite(PIN_MOTOR_IN2, driveSpeed); analogWrite(PIN_MOTOR_IN4, driveSpeed); }
void turnLeft()      { analogWrite(PIN_MOTOR_IN3, driveSpeed); analogWrite(PIN_MOTOR_IN2, driveSpeed); }
void turnRight()     { analogWrite(PIN_MOTOR_IN4, driveSpeed); analogWrite(PIN_MOTOR_IN1, driveSpeed); }
void forwardLeft()   { analogWrite(PIN_MOTOR_IN1, TURN_RADIUS_PWM); analogWrite(PIN_MOTOR_IN3, driveSpeed); }
void forwardRight()  { analogWrite(PIN_MOTOR_IN1, driveSpeed); analogWrite(PIN_MOTOR_IN3, TURN_RADIUS_PWM); }
void backwardRight() { analogWrite(PIN_MOTOR_IN2, driveSpeed); analogWrite(PIN_MOTOR_IN4, TURN_RADIUS_PWM); }
void backwardLeft()  { analogWrite(PIN_MOTOR_IN2, TURN_RADIUS_PWM); analogWrite(PIN_MOTOR_IN4, driveSpeed); }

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
