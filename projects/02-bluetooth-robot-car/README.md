# 02 — Bluetooth Controlled Robot Car (Arduino Uno & ESP32)

Two standalone Bluetooth SPP robot car firmware implementations targeting different microcontroller platforms:

1. **Arduino Uno / Nano + HC-05** (`arduino_uno_hc05_car`) — 8-direction drive, 11-step speed control, front/rear/parking LEDs, horn, and active electronic braking.
2. **ESP32 ("CUBIT")** (`esp32_bluetooth_car`) — Uses the ESP32's built-in Classic Bluetooth (`BluetoothSerial`) and hardware LEDC PWM channels with no external Bluetooth module required.

## Repository Layout

| Path | Target MCU | Bluetooth | Highlights |
| :--- | :--- | :--- | :--- |
| [`firmware/arduino_uno_hc05_car/`](firmware/arduino_uno_hc05_car/arduino_uno_hc05_car.ino) | Arduino Uno / Nano | External HC-05 / HC-06 (`9600` baud) | 8 directions, 11 speed levels, lights, horn, active brake |
| [`firmware/esp32_bluetooth_car/`](firmware/esp32_bluetooth_car/esp32_bluetooth_car.ino) | ESP32 Dev Module | Built-in `BluetoothSerial` (`"CUBIT"`) | Dedicated `ENA`/`ENB` LEDC PWM (5 kHz, 8-bit) |

## Hardware & Pin Mapping

### Variant A: Arduino Uno / Nano + HC-05

| Arduino Pin | Connected To | Function |
| :--- | :--- | :--- |
| `D0` (RX) | HC-05 `TX` | Bluetooth UART receive (*disconnect during USB upload*) |
| `D1` (TX) | HC-05 `RX` (via voltage divider) | Bluetooth UART transmit (step down 5 V → 3.3 V) |
| `D3` (PWM) | L298N `IN1` | Motor A forward PWM |
| `D5` (PWM) | L298N `IN2` | Motor A reverse PWM |
| `D6` (PWM) | L298N `IN3` | Motor B forward PWM |
| `D11` (PWM) | L298N `IN4` | Motor B reverse PWM |
| `D9` | Front LED (+ resistor) | Headlights |
| `D8` | Back LED (+ resistor) | Tail lights |
| `D7` | Buzzer / Horn driver | Horn |
| `D4` | Parking LED (+ resistor) | Parking/hazard lights |

### Variant B: ESP32 (`"CUBIT"`)

| ESP32 GPIO | Connected To | Function |
| :--- | :--- | :--- |
| `GPIO 16` | L298N `ENA` | Right motor PWM (LEDC channel 0, 5 kHz, 8-bit) |
| `GPIO 17` | L298N `ENB` | Left motor PWM (LEDC channel 1, 5 kHz, 8-bit) |
| `GPIO 18` | L298N `IN1` | Motor direction 1 |
| `GPIO 19` | L298N `IN2` | Motor direction 2 |
| `GPIO 21` | L298N `IN3` | Motor direction 3 |
| `GPIO 22` | L298N `IN4` | Motor direction 4 |

> **Power Note:** Always power DC motors from a separate battery pack wired to the motor driver's power input, and connect the battery GND to the Arduino/ESP32 GND.

## Bluetooth Command Protocol

| Character | Arduino Uno + HC-05 | ESP32 (`CUBIT`) |
| :---: | :--- | :--- |
| `F` / `B` | Forward / Backward | Forward / Backward |
| `L` / `R` | Spin Left / Spin Right | Pivot Left / Pivot Right |
| `G` / `I` | Forward-Left / Forward-Right arc | — |
| `H` / `J` | Backward-Left / Backward-Right arc | — |
| `S` | Stop (+ 45 ms active brake) | Stop |
| `W` / `w` | Front LED ON / OFF | — |
| `U` / `u` | Rear LED ON / OFF | — |
| `V` / `v` | Horn ON / OFF | — |
| `X` / `x` | Parking LED ON / OFF | — |
| `0`–`9` | PWM speed `100, 140, 153, 165, 178, 191, 204, 216, 229, 242` | PWM speed `100, 110, …, 190` |
| `q` | Max PWM speed (`255`) | Max PWM speed (`255`) |

## System Architecture

```mermaid
flowchart LR
    subgraph Uno["Variant A: Arduino Uno + HC-05"]
        P1["Phone App"] -- "9600 baud SPP" --> HC05["HC-05"] --> MCU1["Arduino Uno"]
        MCU1 -- "D3,D5,D6,D11 PWM" --> DRV1["L298N H-Bridge"] --> MOT1["DC Motors"]
        MCU1 -- "D4,D7,D8,D9" --> AUX["LEDs + Horn"]
    end
    subgraph E32["Variant B: ESP32 ('CUBIT')"]
        P2["Phone App"] -- "Classic BT SPP" --> MCU2["ESP32 Dev Module"]
        MCU2 -- "GPIO 16/17 LEDC PWM\nGPIO 18,19,21,22 Dir" --> DRV2["L298N H-Bridge"] --> MOT2["DC Motors"]
    end
```

## Working Principle

- **Arduino Uno + HC-05:** Single-byte commands arrive over hardware UART at `9600` baud from a standard Bluetooth RC Controller app. Switching between `F`/`B`/`L`/`R` modulates H-bridge `IN1`–`IN4` via `analogWrite()`. On `'S'`, all four H-bridge inputs are pulled `HIGH` for `45 ms` to momentarily short the motor windings (dynamic braking), then dropped to `0`.
- **ESP32:** Uses the built-in Classic Bluetooth SPP profile advertised as `"CUBIT"`. Direction bits (`IN1`–`IN4`) are driven digitally while motor speed is controlled smoothly via 5 kHz, 8-bit LEDC hardware PWM on `ENA`/`ENB`.

## Setup & Upload

### Arduino Uno / Nano
1. Open [`firmware/arduino_uno_hc05_car/arduino_uno_hc05_car.ino`](firmware/arduino_uno_hc05_car/arduino_uno_hc05_car.ino).
2. Disconnect HC-05 from `D0`/`D1`, select board `Arduino Uno`, and upload.
3. Reconnect HC-05, pair on your phone, and connect using a Bluetooth RC app (`9600` baud).

### ESP32 (`CUBIT`)
1. Install the **ESP32 board package** (Arduino-ESP32 **v2.x** recommended — `ledcSetup()` / `ledcAttachPin()` API; see note in [`third_party/DEPENDENCIES.md`](../../third_party/DEPENDENCIES.md) for v3.x migration).
2. Open [`firmware/esp32_bluetooth_car/esp32_bluetooth_car.ino`](firmware/esp32_bluetooth_car/esp32_bluetooth_car.ino).
3. Select `ESP32 Dev Module` and upload.
4. Pair your phone with Bluetooth device **`CUBIT`**.

## Engineering Review & Refactors Applied

- Deduplicated identical copies (`Robotics/Arduino_Bluetooth_Car` and `Robotics/onlyArduino_Bluetooth_Car`).
- Identified and resolved the mislabeled root `onlyArduino_Bluetooth_Car/` file (which actually contained single-servo gripper firmware and belonged in Project 01).
- Replaced magic pin numbers (`9, 8, 7, 4`) and single-letter channel macros (`R`, `L`) with self-documenting `constexpr` constants.
- Updated Arduino Uno command handling so changing speed or toggling LEDs/horn does not briefly kill motor PWM.

## Future Improvements

- Add a communication watchdog timeout (auto-stop motors if no heartbeat arrives within e.g. 500 ms after Bluetooth disconnect).
- Add ultrasonic obstacle avoidance (HC-SR04) or emergency-stop interlock.
- Add real wiring diagrams and photos/videos of the chassis and driver layout.
- Port ESP32 variant to Arduino-ESP32 v3.x `ledcAttach()` API.

## License

MIT License — see root [`LICENSE`](../../LICENSE).
