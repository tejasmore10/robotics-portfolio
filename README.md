# Robotics & Embedded Systems Portfolio — Tejas More

[![GitHub](https://img.shields.io/badge/GitHub-tejasmore10-181717?logo=github)](https://github.com/tejasmore10)
[![Platforms](https://img.shields.io/badge/Platforms-Arduino%20%7C%20ESP32%20%7C%20ESP32--CAM-00979D?logo=arduino)](https://github.com/tejasmore10)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

A curated, recruiter-ready portfolio of **Arduino**, **ESP32**, and **ESP32-CAM** robotics projects built by **[Tejas More](https://github.com/tejasmore10)** — covering differential-drive mobile robots, Bluetooth SPP teleoperation, geared servo gripper actuation (with 3D-printable STL files), and real-time Wi-Fi WebSocket FPV video streaming with 2-axis pan/tilt control.

> **Engineering Standard:** Every project folder follows Arduino IDE conventions, separates third-party dependencies and licenses cleanly, keeps Wi-Fi credentials out of Git via `secrets.example.h`, and documents the actual iterative build history ([`docs/BUILD_LOG.md`](docs/BUILD_LOG.md)) and verified bug fixes without fabricating benchmarks or unverified specs.

---

## Portfolio Overview Architecture

```mermaid
flowchart TB
    subgraph BT["Bluetooth SPP Track (9600 / Classic BT)"]
        P1["01 · Pick & Place Robot\nArduino Uno + HC-05 + 2x Servo Gripper"]
        P2A["02A · BT Robot Car\nArduino Uno + HC-05 + L298N"]
        P2B["02B · BT Robot Car 'CUBIT'\nESP32 BluetoothSerial + LEDC PWM"]
    end
    subgraph WIFI["ESP32-CAM Wi-Fi & Vision Track"]
        P3["03 · FPV Pan/Tilt Robot Car\nSoftAP + Dual WebSockets + L298N"]
        P4["04 · 2-Axis Pan/Tilt Turret\nSoftAP + Dual WebSockets + Flash PWM"]
        P5["05 · Web Camera Streamer\nSTA Mode + HTTP MJPEG Server"]
    end
    P5 --> P4 --> P3
    P2A --> P1
```

---

## Featured Projects

| # | Project | Platform | Comms / Control | Key Engineering Highlights |
| :-: | :--- | :--- | :--- | :--- |
| **01** | [**Pick and Place Robot**](projects/01-pick-and-place-robot/README.md) | Arduino Uno / Nano | Bluetooth SPP (HC-05) | Dual-servo claw + lift control, single-servo variant, active electronic braking, 5-part 3D-printable geared gripper STLs (`CC BY-NC-SA`) |
| **02** | [**Bluetooth Controlled Robot Car**](projects/02-bluetooth-robot-car/README.md) | Arduino Uno & ESP32 | Bluetooth SPP (HC-05 / `BluetoothSerial`) | Two platform implementations (`ATmega328P` & `ESP32` `"CUBIT"`), LEDC hardware PWM, lighting/horn, active H-bridge braking |
| **03** | [**ESP32-CAM Pan/Tilt Robot Car**](projects/03-esp32-cam-pan-tilt-robot-car/README.md) | AI-Thinker ESP32-CAM | Wi-Fi SoftAP + Dual WebSockets | Live binary JPEG streaming (`/Camera`), low-latency drive + pan/tilt UI (`/CarInput`), disconnect fail-safe, UART0/motor conflict mitigation, full reference wiring diagram |
| **04** | [**ESP32-CAM 2-Axis Pan/Tilt Turret**](projects/04-esp32-cam-pantilt-turret/README.md) | AI-Thinker ESP32-CAM | Wi-Fi SoftAP + Dual WebSockets | Standalone FPV pan/tilt camera mount, flash LED PWM dimmer, dummy-servo hardware timer isolation |
| **05** | [**ESP32-CAM Web Server & Streamer**](projects/05-esp32-cam-web-streamer/README.md) | AI-Thinker ESP32-CAM | Wi-Fi STA + HTTP / MJPEG | Consolidated, credential-sanitized `CameraWebServer` setup with PSRAM-aware frame buffer sizing |

---

## Portfolio Visuals

| Pick & Place Gripper Reference (Cults3D `#212705`) | ESP32-CAM Pan/Tilt Robot Car Wiring Reference |
| :---: | :---: |
| ![AR2/AR3 Micro-Servo Gripper](projects/01-pick-and-place-robot/images/gripper_reference_cults3d.png) | ![ESP32-CAM Pan-Tilt Wiring Diagram](projects/03-esp32-cam-pan-tilt-robot-car/diagrams/esp32_cam_pantilt_wiring_reference.png) |

*Note: Images above are the reference assets present in the workspace (see per-project attribution notes). See [`docs/MEDIA_GUIDE.md`](docs/MEDIA_GUIDE.md) for adding photos/GIFs of the assembled hardware.*

---

## Build Timeline & Engineering Notes

See the full day-by-day iteration log reconstructed from actual sketch timestamps and revisions in **[`docs/BUILD_LOG.md`](docs/BUILD_LOG.md)** (Jan 29 – Feb 2, 2025).

## More Hardware & Embedded Projects by Tejas More

- [smart-bin-esp8266](https://github.com/tejasmore10/smart-bin-esp8266) — ESP8266 smart waste bin with ultrasonic sensing, GPS, dashboard & Telegram alerts
- [colour-sorting-machine-arduino](https://github.com/tejasmore10/colour-sorting-machine-arduino) — Arduino Nano TCS3200 colour sorting machine with dual servos
- [automatic-car-gate-arduino](https://github.com/tejasmore10/automatic-car-gate-arduino) — Ultrasonic-triggered servo car gate
- [arduino-battery-tester](https://github.com/tejasmore10/arduino-battery-tester) — Voltage/capacity tester with MOSFET discharge load & OLED display
- [bluetooth-home-automation-arduino](https://github.com/tejasmore10/bluetooth-home-automation-arduino) — Bluetooth relay control with Arduino

---

## Technical Skills & Stack Demonstrated

- **Microcontrollers:** Arduino Uno / Nano (`ATmega328P`), ESP32 Dev Module, AI-Thinker ESP32-CAM (`OV2640` / PSRAM)
- **Embedded Firmware (C/C++):** Hardware timer management (`Timer0`/`Timer1`/`Timer2` on AVR, `LEDC` channels on ESP32), PWM motor speed & servo actuation, H-bridge active braking, non-collision pin allocation
- **Wireless & Networking:** Classic Bluetooth SPP (`HC-05`/`HC-06` UART, ESP32 `BluetoothSerial`), Wi-Fi SoftAP & Station modes, asynchronous HTTP & dual WebSocket servers (`AsyncTCP`, `ESPAsyncWebServer`)
- **Embedded Web UI:** Mobile touch/mouse RC interfaces in `PROGMEM`, binary JPEG blob rendering with `URL.revokeObjectURL()` leak prevention
- **Mechatronics & Power:** Dual-buck regulated power distribution (dual `XL4015` 5 V rails for logic/servos + 12 V motor rail), L298N motor driver interfacing, 3D-printable parallel geared gripper assembly (STL)
- **Software Engineering & Security Hygiene:** Credential isolation (`secrets.h` + `.gitignore`), SHA-256 deduplication, third-party license compliance (`MIT`, `LGPL-3.0`, `CC BY-NC-SA`), root-cause bug analysis

---

## Repository Structure

```text
.
├── README.md                          # Portfolio overview (this file)
├── LICENSE                            # MIT License (original code & docs; third-party notices included)
├── .gitignore                         # Ignores secrets.h, local backups, build outputs, archives
├── docs/
│   ├── BUILD_LOG.md                   # Real chronological build & iteration log (Jan 29 – Feb 2, 2025)
│   ├── AUDIT_AND_REFACTOR_REPORT.md   # Full audit: duplicates, fixed bugs, sanitized credentials
│   ├── MEDIA_GUIDE.md                 # Guide for adding real build photos and demo GIFs
│   └── PORTFOLIO_SETUP.md             # GitHub publishing & recruiter-polish checklist
├── projects/
│   ├── 01-pick-and-place-robot/       # Dual/single servo gripper + chassis + STL CAD + reference image
│   ├── 02-bluetooth-robot-car/        # Arduino Uno (HC-05) & ESP32 ("CUBIT") robot cars
│   ├── 03-esp32-cam-pan-tilt-robot-car/  # WebSocket FPV car + HTTP reference sketches + wiring diagram
│   ├── 04-esp32-cam-pantilt-turret/   # Standalone 2-axis WebSocket pan/tilt camera turret
│   └── 05-esp32-cam-web-streamer/     # Consolidated AI-Thinker CameraWebServer
├── archive/
│   ├── README.md                      # Explains experimental drafts & Blink sanity test
│   └── prototypes/                    # Early incomplete prototypes (sanitized, labeled honestly)
└── third_party/
    └── DEPENDENCIES.md                # Upstream links for AsyncTCP, ESPAsyncWebServer, ESP32Servo
```

---

## Quick Start

1. **Dependencies:** Install the required Arduino/ESP32 libraries listed in [`third_party/DEPENDENCIES.md`](third_party/DEPENDENCIES.md).
2. **Wi-Fi Credentials:** For ESP32-CAM projects (`03`, `04`, `05`), copy `secrets.example.h` → `secrets.h` inside the sketch folder and enter your own SSID/password. `secrets.h` is automatically ignored by Git.
3. **Arduino IDE:** Every `.ino` file resides inside a matching directory name, so double-clicking any sketch opens cleanly without prompting to move files.
4. **Hardware Safety Check:**
   - Disconnect HC-05 `TX`/`RX` from Arduino `D0`/`D1` while uploading sketches over USB.
   - Disconnect L298N power while flashing ESP32-CAM (`GPIO 1`/`3` share `UART0`).
   - Power DC motors and SG90 servos from dedicated regulated rails with a **common ground**.

---

## Engineering Audit Summary

During portfolio organization, the original unstructured workspace underwent a full recursive audit (120 files hashed and reviewed). Key highlights from [`docs/AUDIT_AND_REFACTOR_REPORT.md`](docs/AUDIT_AND_REFACTOR_REPORT.md):

- **Fixed compile error:** Removed duplicate `case 'V':` / `case 'v':` labels in the legacy digital gripper sketch.
- **Fixed critical runtime bug:** Stopped `brakeOn()` from firing unconditionally after *every* serial command in `pick_and_place_single_servo.ino`.
- **Fixed servo overshoot bug:** Clamped lift servo angle to `[0, 90]` *before* calling `write()` in `pick_and_place_dual_servo.ino`.
- **Guarded UART0 motor conflict:** Gated `Serial.printf()` behind `ENABLE_SERIAL_DEBUG` in `esp32_cam_car_pantilt_ws.ino`.
- **Fixed browser memory leaks:** Added `URL.revokeObjectURL()` and `readyState` checks to embedded WebSocket JS clients.
- **Removed exposed Wi-Fi credentials** across 6 sketches and introduced gitignored `secrets.h` support.
- **Eliminated duplicates & mislabeled files** (e.g., `AsyncWebSocket.h` accidentally saved as `.ino`, and root `onlyArduino_Bluetooth_Car.ino` which actually contained gripper code).
- **Backup safety:** Full untouched snapshot of all 120 original files preserved locally in `_backup_original/` (gitignored).

---

## License

- Original firmware modifications, organization, and documentation: **[MIT License](LICENSE)**.
- Third-party assets retain their original licenses:
  - AR2/AR3 9g micro-servo gripper STLs: **CC BY-NC-SA** (*No AI*), Cults3D `#212705` ([`ATTRIBUTION.md`](projects/01-pick-and-place-robot/cad/ar2-ar3-9g-gripper-stl/ATTRIBUTION.md)).
  - `AsyncTCP` & `ESPAsyncWebServer`: **LGPL-3.0** (`ESP32Async`).
  - Espressif `CameraWebServer` helper files & Arduino `Blink`: original upstream licenses.
