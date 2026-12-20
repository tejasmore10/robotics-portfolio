/*
 * Bluetooth Controlled Robot Car — Arduino Uno / Nano + HC-05
 * -----------------------------------------------------------
 * Target Board : Arduino Uno / Nano (ATmega328P)
 * Motor Driver : L298N (or dual H-bridge with PWM on IN1-IN4)
 * Comms        : HC-05 / HC-06 Bluetooth module via Serial (9600 baud)
 * Features     : 8-direction drive, 11-step speed control ('0'-'9', 'q'),
 *                front/rear/parking LEDs, horn, active electronic braking.
 *
 * Refactored notes (relative to original `Arduino_Bluetooth_Car.ino`):
 *   - Replaced magic pin numbers (9, 8, 7, 4) with named constants.
 *   - Avoided cutting motor PWM when adjusting speed or toggling LEDs/horn.
 *   - Preserved all original pin mappings, PWM values, and serial commands.
 */

// H-bridge motor pins (PWM-capable on Arduino Uno/Nano)
constexpr uint8_t PIN_MOTOR_IN1 = 3;
constexpr uint8_t PIN_MOTOR_IN2 = 5;
constexpr uint8_t PIN_MOTOR_IN3 = 6;
constexpr uint8_t PIN_MOTOR_IN4 = 11;

// Auxiliary outputs
constexpr uint8_t PIN_LED_FRONT = 9;
constexpr uint8_t PIN_LED_BACK  = 8;
constexpr uint8_t PIN_HORN      = 7;
constexpr uint8_t PIN_LED_PARK  = 4;

// Drive & active braking configuration
constexpr uint8_t TURN_RADIUS_PWM = 0;      // Inner wheel PWM during arc turns (<= driveSpeed)
constexpr unsigned long BRAKE_TIME_MS = 45;
constexpr bool ENABLE_ACTIVE_BRAKE = true;

int driveSpeed = 204;  // PWM 0-255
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

  stopMotors();
  Serial.begin(9600);  // HC-05/HC-06 default baud rate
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

    // Lights & horn
    case 'W': digitalWrite(PIN_LED_FRONT, HIGH); break;
    case 'w': digitalWrite(PIN_LED_FRONT, LOW);  break;
    case 'U': digitalWrite(PIN_LED_BACK, HIGH);  break;
    case 'u': digitalWrite(PIN_LED_BACK, LOW);   break;
    case 'V': digitalWrite(PIN_HORN, HIGH);      break;
    case 'v': digitalWrite(PIN_HORN, LOW);       break;
    case 'X': digitalWrite(PIN_LED_PARK, HIGH);  break;
    case 'x': digitalWrite(PIN_LED_PARK, LOW);   break;

    // Speed control (PWM 0-255)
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
  // Shorting motor terminals via H-bridge HIGH-HIGH for a brief pulse
  digitalWrite(PIN_MOTOR_IN1, HIGH);
  digitalWrite(PIN_MOTOR_IN2, HIGH);
  digitalWrite(PIN_MOTOR_IN3, HIGH);
  digitalWrite(PIN_MOTOR_IN4, HIGH);
  delay(BRAKE_TIME_MS);
  stopMotors();
}
