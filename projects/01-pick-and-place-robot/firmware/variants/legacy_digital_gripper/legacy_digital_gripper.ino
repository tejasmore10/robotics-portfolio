/*
 * Pick and Place Robot — Variant: Legacy Digital Gripper Control
 * --------------------------------------------------------------
 * Earliest gripper control iteration using digital HIGH/LOW on pin 10.
 * Kept for engineering history; for hobby servos (SG90), use
 * `pick_and_place_single_servo.ino` or `pick_and_place_dual_servo.ino`.
 *
 * Refactored notes (relative to original root `griper_code/griper_code.ino`):
 *   - COMPILE ERROR FIX: Removed duplicate `case 'V':` and `case 'v':` labels
 *     that prevented the original sketch from compiling, merging horn + gripper
 *     actions into single `case 'V'` / `case 'v'` branches.
 *   - Replaced magic pin numbers with named constants.
 */

constexpr uint8_t PIN_MOTOR_IN1 = 3;
constexpr uint8_t PIN_MOTOR_IN2 = 5;
constexpr uint8_t PIN_MOTOR_IN3 = 6;
constexpr uint8_t PIN_MOTOR_IN4 = 11;

constexpr uint8_t PIN_LED_FRONT = 9;
constexpr uint8_t PIN_LED_BACK  = 8;
constexpr uint8_t PIN_HORN      = 7;
constexpr uint8_t PIN_LED_PARK  = 4;
constexpr uint8_t PIN_GRIPPER   = 10;  // Digital output (for relay/solenoid/driver)

constexpr uint8_t TURN_RADIUS_PWM = 0;
constexpr unsigned long BRAKE_TIME_MS = 45;
constexpr bool ENABLE_ACTIVE_BRAKE = true;

int driveSpeed = 204;
char lastCommand = '\0';

void setup() {
  pinMode(PIN_MOTOR_IN1, OUTPUT);
  pinMode(PIN_MOTOR_IN2, OUTPUT);
  pinMode(PIN_MOTOR_IN3, OUTPUT);
  pinMode(PIN_MOTOR_IN4, OUTPUT);
  pinMode(PIN_LED_FRONT, OUTPUT);
  pinMode(PIN_LED_BACK, OUTPUT);
  pinMode(PIN_HORN, OUTPUT);
  pinMode(PIN_LED_PARK, OUTPUT);
  pinMode(PIN_GRIPPER, OUTPUT);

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
    case 'V':
      digitalWrite(PIN_HORN, HIGH);
      digitalWrite(PIN_GRIPPER, HIGH);  // Open gripper
      break;
    case 'v':
      digitalWrite(PIN_HORN, LOW);
      digitalWrite(PIN_GRIPPER, LOW);   // Close gripper
      break;
    case 'X': digitalWrite(PIN_LED_PARK, HIGH);  break;
    case 'x': digitalWrite(PIN_LED_PARK, LOW);   break;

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
