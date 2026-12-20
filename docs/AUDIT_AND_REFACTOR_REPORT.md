# Engineering Audit & Refactor Report

This document summarizes the recursive audit, deduplication, security sanitization, bug fixes, and restructuring applied to transform the original unstructured robotics folder into a recruiter-ready GitHub portfolio.

---

## 1. Backup Integrity

Before modifying or moving any file, a complete snapshot of the original workspace was copied to `_backup_original/` (gitignored):

- **Original file count:** `120` files
- **Backup file count:** `120` files (100% verified match)
- **Zero original files permanently deleted.**

---

## 2. Exact Duplicates & Mislabeled Files Identified (SHA-256)

| Finding | Files Involved | Resolution |
| :--- | :--- | :--- |
| **Mislabeled sketch (content != folder name)** | `onlyArduino_Bluetooth_Car/onlyArduino_Bluetooth_Car.ino` == `Robotics/griper_code/griper_code.ino` (`D3235B631CB1`) | Placed once in Project 01 as `pick_and_place_single_servo.ino` |
| **Mislabeled C++ header as `.ino`** | `Robotics/Camera_Car_with_PanTilt_Control/Camera_Car_with_PanTilt_Control.ino` | Verified to be `AsyncWebSocket.h` from `ESPAsyncWebServer`; excluded from active projects (kept in `_backup_original/`) |
| **Exact duplicate Bluetooth car** | `Robotics/Arduino_Bluetooth_Car/Arduino_Bluetooth_Car.ino` == `Robotics/onlyArduino_Bluetooth_Car/onlyArduino_Bluetooth_Car.ino` (`816A39154522`) | Consolidated into Project 02 as `arduino_uno_hc05_car.ino` |
| **Exact duplicate Pan/Tilt turret** | `Robotics/Pan_Tilt_Camera/Pan_Tilt_Camera.ino` == `Robotics/Pan_Tilt_Camera new/Pan_Tilt_Camera new.ino` (`A3EA88B03EF4`) | Consolidated into Project 04 as `esp32_cam_pantilt_turret.ino` |
| **Duplicate library archives** | `codes/*.zip` == `Robotics/*.zip` (`AsyncTCP-master.zip`, `ESPAsyncWebServer-master.zip`) | Removed from active tree; replaced with [`third_party/DEPENDENCIES.md`](../third_party/DEPENDENCIES.md) |
| **3× duplicate camera web server headers** | `app_httpd.cpp`, `camera_index.h`, `camera_pins.h` across 3 directories | Kept one clean copy inside Project 05 (`esp32_cam_web_server/`) |
| **4× divergent `CameraWebServer.ino` copies** | Root (no board defined), `Robotics/CameraWebServer` (`AI_THINKER`), nested copy (2 boards defined), `newCameraWebServer` (`ESP_EYE`) | Standardized on `CAMERA_MODEL_AI_THINKER` in Project 05 |

---

## 3. Exposed Credentials Sanitized

| Original Credential Pattern | Affected Sketches | Action Taken |
| :--- | :--- | :--- |
| Hardcoded personal Wi-Fi SSID & password *(redacted)* | `CameraWebServer.ino` (×3), `newCameraWebServer.ino`, `sketch_jan29a.ino`, `sketch_jan31a.ino` | Replaced with `secrets.h` (`#if __has_include`) + `secrets.example.h` (or placeholder macros in archived drafts) |
| Weak default SoftAP passwords *(redacted)* | `newCamera_Car_with_PanTilt_Control.ino`, `Pan_Tilt_Camera.ino`, `sketch_jan31abc.ino` | Replaced with `secrets.h` + `secrets.example.h` (or placeholder macros in archived drafts) |

> **Recommendation:** If the original hardcoded hotspot password was a real active password, rotate it before sharing anything derived from earlier local copies.

---

## 4. Verified Code Bugs Fixed

| File | Severity | Bug in Original Code | Fix Applied |
| :--- | :---: | :--- | :--- |
| `legacy_digital_gripper.ino` (root `griper_code.ino`) | **Compile Error** | Duplicate `case 'V':` and `case 'v':` labels inside the same `switch (command)` | Merged horn + gripper control into single `case 'V'` and `case 'v'` branches |
| `pick_and_place_single_servo.ino` (`Robotics/griper_code/`) | **Critical Logic Bug** | `brakeOn()` ran unconditionally after *every* command (including `'F'`, `'B'`, `'L'`, `'R'`), pulsing all pins `HIGH` for 45 ms and immediately calling `Stop()` | Triggered `applyActiveBrake()` only on `'S'` state transitions |
| `pick_and_place_dual_servo.ino` (`Robotics/updowngriper/`) | **Servo Overshoot Bug** | `if (pos2 <= 90) { pos2 += 15; myservo2.write(pos2); }` wrote `105°` (and `-15°` downward) *before* clamping `pos2` | Replaced with `constrain(liftAngle ± 15, 0, 90)` *before* `liftServo.write()` |
| `esp32_cam_car_pantilt_ws.ino` | **Hardware/UART Safety** | `Serial.printf()` called while `Serial.begin()` was commented out and `LEFT_MOTOR` shared `GPIO 1`/`3` (UART0) | Guarded all debug prints with `#define ENABLE_SERIAL_DEBUG 0` |
| `esp32_cam_car_pantilt_ws.ino` & `esp32_cam_pantilt_turret.ino` | **Web UI / Stability** | No `URL.revokeObjectURL()` (browser memory leak during streaming); no `readyState` check; unclamped WS integer inputs | Added blob URL cleanup, `readyState === WebSocket.OPEN` guard, `constrain()` bounds on angles/PWM, and mouse event support |
| `dual_servo_base_gripper.ino` (`newcodeforgripper.ino`) | **Cleanup / Syntax** | Malformed comment closing `break;8*/`, redundant `pinMode` on servo pins, magic pin numbers | Fixed formatting/comments, removed redundant `pinMode`, used `constexpr` constants |
| `arduino_uno_hc05_car.ino` & `pick_and_place_*.ino` | **Motor Glitch / Readability** | Called `Stop()` before non-motion commands (speed/LEDs/horn); magic pin numbers (`9, 8, 7, 4`) inside helper functions | Scoped `stopMotors()` to motion commands only; replaced magic numbers with named `constexpr` constants |

---

## 5. Archived Incomplete Prototypes

Moved to [`archive/prototypes/`](../archive/README.md) with honest technical status notes so recruiters can distinguish polished projects from early experiments:
- `Camera_Car.ino` → GPIO collisions with ESP32-CAM camera pins; only `motor == "1"` implemented; no `/stream` handler.
- `sketch_jan29a.ino` → HTTP UI referencing `:81/stream`, but camera never initialized; GPIO 18/19 conflict.
- `sketch_jan31a.ino` → Partial merge of ESP32-S3-EYE `CameraWebServer` with AVR pins (`3, 5, 6, 11`).
- `sketch_jan31abc.ino` → `BluetoothSerial` motor test with empty `/stream` stub.
- `Blink.ino` → Standard public-domain Arduino sanity check.

---

## 6. Third-Party Assets & License Hygiene

- **Gripper STLs** (`projects/01-pick-and-place-robot/cad/ar2-ar3-9g-gripper-stl/`): Documented as **Cults3D Design `#212705`**, **CC BY-NC-SA** (*No AI*), excluded from MIT claims via `ATTRIBUTION.md` and root `LICENSE`.
- **Extracted RAR Bundle**: Unpacked `06 Installation.png` (attributed `UTEH STR` reference diagram) and split the `.txt` file into 5 organized reference sketches under Project 03.
- **Vendor Libraries**: Replaced committed `.zip` archives (`AsyncTCP v3.3.2`, `ESPAsyncWebServer v3.6.0`, both `LGPL-3.0`) with upstream links in [`third_party/DEPENDENCIES.md`](../third_party/DEPENDENCIES.md).
