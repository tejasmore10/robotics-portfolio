# 01 — Pick and Place Robot (Bluetooth + Servo Gripper)

An Arduino-based mobile pick-and-place robot combining a differential-drive chassis, Bluetooth serial teleoperation (HC-05/HC-06), and a 3D-printable geared micro-servo gripper mechanism (plus a dual-servo lift/claw firmware revision).

![AR2/AR3 9g Micro-Servo Gripper Reference](images/gripper_reference_cults3d.png)

> *Image above: Reference listing for the third-party 3D-printable gripper STL files (Cults3D Design `#212705`, **CC BY-NC-SA** — see [`cad/ar2-ar3-9g-gripper-stl/ATTRIBUTION.md`](cad/ar2-ar3-9g-gripper-stl/ATTRIBUTION.md)). Replace with photographs of your assembled build when ready.*

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`firmware/pick_and_place_dual_servo/`](firmware/pick_and_place_dual_servo/pick_and_place_dual_servo.ino) | Primary 2-servo firmware: gripper claw (`D12`) + incremental vertical lift (`D13`) + DC drive |
| [`firmware/pick_and_place_single_servo/`](firmware/pick_and_place_single_servo/pick_and_place_single_servo.ino) | 1-servo gripper firmware (`D10`) with 11-step speed control |
| [`firmware/variants/dual_servo_base_gripper/`](firmware/variants/dual_servo_base_gripper/dual_servo_base_gripper.ino) | Earlier dual-servo revision (horn active on `V`/`v`, gripper angle presets on `0`–`7`) |
| [`firmware/variants/legacy_digital_gripper/`](firmware/variants/legacy_digital_gripper/legacy_digital_gripper.ino) | Earliest digital HIGH/LOW gripper revision on `D10` (kept for engineering history) |
| [`cad/ar2-ar3-9g-gripper-stl/`](cad/ar2-ar3-9g-gripper-stl/) | 5 STL parts for the 9g micro-servo parallel geared gripper (`Base_AR2`, `Claw`, `Connector`, `Connector_Gear`, `Servo_Connector_Gear`) |
| [`images/gripper_reference_cults3d.png`](images/gripper_reference_cults3d.png) | Reference screenshot of the Cults3D 3D model listing and license |

## Features (Verified in Firmware)

- **8-direction chassis control** (`F`, `B`, `L`, `R`, `G`, `I`, `H`, `J`) plus stop (`S`) over UART at `9600` baud
- **Active electronic braking** on stop transition (45 ms H-bridge `HIGH-HIGH` pulse, configurable via `ENABLE_ACTIVE_BRAKE`)
- **Servo actuation** using Arduino's `Servo.h`:
  - *Dual-servo firmware*: incremental lift angle (`0°–90°`, `15°` step on `V`/`v`) and preset claw positions (`0°–120°` on `0`–`7`)
  - *Single-servo firmware*: preset claw angles (`0°`, `45°`, `60°`, `120°`, `135°`, `180°`) and 11-step PWM drive speed (`0`–`9`, `q`)
- **Auxiliary outputs** (dual-servo & legacy variants): front LED, rear LED, parking LED, and horn output

## Hardware Requirements

*(Component list inferred strictly from firmware pin definitions and STL assets)*

- **Controller:** Arduino Uno or Nano (`ATmega328P`)
- **Wireless Module:** HC-05 or HC-06 Bluetooth SPP module (`9600` baud default)
- **Motor Driver:** Dual H-bridge driver accepting PWM on `IN1`–`IN4` (e.g., L298N with jumpers removed)
- **Motors:** 2× DC gear motors (or 4× wired in left/right parallel pairs)
- **Actuators:** 1× or 2× 9g micro-servos (e.g., SG90) — **power servos from a regulated external 5 V supply with common GND**, not from the Arduino 5 V pin under load
- **3D-Printed Parts:** Included STL set in [`cad/ar2-ar3-9g-gripper-stl/`](cad/ar2-ar3-9g-gripper-stl/)
- **Optional Peripherals:** Front/rear/parking LEDs (with current-limiting resistors) and buzzer/horn

## Wiring & Pin Mapping

| Arduino Pin | Dual-Servo Firmware (`pick_and_place_dual_servo`) | Single-Servo Firmware (`pick_and_place_single_servo`) | Notes |
| :--- | :--- | :--- | :--- |
| `D0` (RX) | HC-05 `TX` | HC-05 `TX` | **Disconnect while uploading code via USB** |
| `D1` (TX) | HC-05 `RX` (via voltage divider) | HC-05 `RX` (via voltage divider) | Use a 5 V → 3.3 V divider on HC-05 RX |
| `D3` (PWM) | Motor `IN1` | Motor `IN1` | Timer2 PWM |
| `D4` | `PIN_LED_PARK` | — | Digital output |
| `D5` (PWM) | Motor `IN2` | Motor `IN2` | Timer0 PWM |
| `D6` (PWM) | Motor `IN3` | Motor `IN3` | Timer0 PWM |
| `D7` | `PIN_HORN` | — | Active in `dual_servo_base_gripper` & legacy variants |
| `D8` | `PIN_LED_BACK` | — | Digital output |
| `D9` | `PIN_LED_FRONT` | — | Digital output only when `Servo.h` uses Timer1 |
| `D10` | — | `PIN_GRIPPER_SERVO` | Servo PWM signal |
| `D11` (PWM) | Motor `IN4` | Motor `IN4` | Timer2 PWM |
| `D12` | `PIN_SERVO_GRIPPER` | — | Claw open/close servo |
| `D13` | `PIN_SERVO_LIFT` | — | Lift/elevation servo |

> **Timer1 Conflict Note (ATmega328P):** `Servo.h` uses Timer1, which disables `analogWrite()` PWM on `D9` and `D10`. All motor pins (`D3, D5, D6, D11`) use Timer0/Timer2 and keep full PWM speed control; `D9` still supports digital `HIGH`/`LOW`.

## Bluetooth Command Protocol (`9600` baud)

### Chassis Motion (All Variants)

| Command | Action |
| :---: | :--- |
| `F` / `B` | Forward / Backward |
| `L` / `R` | Spin Left / Spin Right |
| `G` / `I` | Forward-Left / Forward-Right arc |
| `H` / `J` | Backward-Left / Backward-Right arc |
| `S` | Stop (triggers 45 ms active brake when enabled) |

### Gripper, Lift & Auxiliary Commands

| Command | `pick_and_place_dual_servo` | `pick_and_place_single_servo` |
| :---: | :--- | :--- |
| `V` / `v` | Lift up / down (`±15°`, clamped `0°–90°`) | Gripper open (`180°`) / close (`0°`) |
| `X` / `x` | Parking LED ON / OFF | Gripper preset `135°` / `45°` |
| `P` / `p` | — | Gripper half-open (`120°`) / half-close (`60°`) |
| `W` / `w` | Front LED ON / OFF | — |
| `U` / `u` | Rear LED ON / OFF | — |
| `0`–`7` | Gripper angle presets (`0°`–`120°`) | Drive speed PWM (`100`–`216`) |
| `8`, `9`, `q` | Unused | Drive speed PWM (`229`, `242`, `255`) |

## System Architecture

```mermaid
flowchart LR
    Phone["Smartphone App\n(Bluetooth RC Controller)"] -- "9600 baud ASCII\n(F,B,L,R,S,V,v,0-7)" --> HC05["HC-05 / HC-06\nBluetooth Module"]
    HC05 -- "UART (D0/D1)" --> UNO["Arduino Uno / Nano\n(ATmega328P)"]
    UNO -- "PWM (D3,D5,D6,D11)" --> L298N["L298N Dual H-Bridge"]
    L298N --> M1["Left DC Motor(s)"]
    L298N --> M2["Right DC Motor(s)"]
    UNO -- "Servo PWM (D12 / D10)" --> S1["Claw Servo (SG90)\nGeared AR2/AR3 Gripper"]
    UNO -- "Servo PWM (D13)" --> S2["Lift Servo (SG90)\n0°–90° (15° step)"]
    PSU["External Regulated\n5V + Motor Supply\n(Common GND)"] --> L298N
    PSU --> S1
    PSU --> S2
```

## Working Principle

1. A smartphone Bluetooth terminal/RC controller app sends single-character ASCII commands at `9600` baud to the HC-05 module.
2. The Arduino reads incoming bytes in `loop()` and updates either the H-bridge PWM outputs or the servo target angles.
3. For the mechanical gripper, the servo rotates `Servo_Connector_Gear.stl`, which meshes with `Connector_Gear.stl` to pivot both `Claw.stl` fingers symmetrically via parallel `Connector.stl` links mounted to `Base_AR2.stl`.
4. Note: Check physical end-stops before driving servos to `0°` or `180°` so the gear train does not stall.

## Setup & Upload

1. Open the desired `.ino` file in **Arduino IDE** (e.g., `firmware/pick_and_place_dual_servo/pick_and_place_dual_servo.ino`).
2. Select **Board:** `Arduino Uno` (or `Arduino Nano`).
3. **Disconnect the HC-05 `TX`/`RX` lines** from `D0`/`D1` before clicking **Upload**.
4. Reconnect the HC-05 module, power the motors/servos from an external supply with shared ground, pair with your Bluetooth RC app at `9600` baud.

## Engineering Review & Refactors Applied

- **Fixed compile error** in `legacy_digital_gripper.ino` (original root `griper_code.ino`): merged duplicate `case 'V':` / `case 'v':` labels in the same `switch`.
- **Fixed critical motion bug** in `pick_and_place_single_servo.ino` (original `Robotics/griper_code/griper_code.ino`): `brakeOn()` previously executed unconditionally after *every* serial command, immediately stopping the motors after commanding forward/reverse/turn. It now triggers only on `'S'` state transitions.
- **Fixed servo angle overshoot** in `pick_and_place_dual_servo.ino` (original `updowngriper.ino`): `liftAngle` is now clamped with `constrain(..., 0, 90)` *before* calling `liftServo.write()`, preventing writes of `105°` or `-15°`.
- **Eliminated redundant motor stops** on non-motion commands (LEDs, horn, servo angle updates) and replaced magic pin numbers with `constexpr` constants.
- **Preserved behavior note:** In the dual-servo variants, original code mapped both `'2'` and `'3'` to `40°`. This mapping is preserved pending physical calibration of your gripper.

## Future Improvements

- Add a non-blocking servo ramping helper (`millis()`) to reduce mechanical shock and peak stall current during pick/place strokes.
- Migrate HC-05 communication to `SoftwareSerial` so USB serial remains free for live telemetry and flashing without unplugging wires.
- Add limit switches or current sensing for closed-loop grip confirmation.
- Calibrate `0`–`7` claw preset angles and verify whether `'2'` and `'3'` should step monotonically (e.g., `30°` / `45°`).
- Add original wiring schematics and photos/GIFs of the assembled pick-and-place robot.

## License & 3D Model Attribution

- Firmware & documentation: **MIT License** (see root [`LICENSE`](../../LICENSE)).
- 3D STL files in [`cad/ar2-ar3-9g-gripper-stl/`](cad/ar2-ar3-9g-gripper-stl/): **CC BY-NC-SA** (*No AI*) — third-party Cults3D Design `#212705`. See [`ATTRIBUTION.md`](cad/ar2-ar3-9g-gripper-stl/ATTRIBUTION.md).
