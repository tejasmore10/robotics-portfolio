# 03 — ESP32-CAM Live-Streaming Robot Car (2-Axis Pan/Tilt)

A Wi-Fi FPV robot car powered by an **AI-Thinker ESP32-CAM** featuring live JPEG video streaming and real-time differential-drive + 2-axis pan/tilt camera control directly from a mobile/desktop web browser over **dual WebSockets**.

![ESP32-CAM Pan-Tilt Robot Car Wiring Reference](diagrams/esp32_cam_pantilt_wiring_reference.png)

> *Wiring diagram above: Reference installation schematic extracted from the bundled project reference archive (`UTEH STR` watermark). Shows 3×18650 (12 V) supply, dual XL4015 5 V buck converters, L298N motor driver, 4× TT DC motors, 2× SG90 pan/tilt servos, and AI-Thinker ESP32-CAM. Note: verify exact pin assignments against the specific firmware variant you flash (table below).*

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`firmware/esp32_cam_car_pantilt_ws/`](firmware/esp32_cam_car_pantilt_ws/esp32_cam_car_pantilt_ws.ino) | Primary **WebSocket** firmware (SoftAP, low-latency binary JPEG stream on `/Camera` + control on `/CarInput`) |
| [`firmware/esp32_cam_car_pantilt_ws/secrets.example.h`](firmware/esp32_cam_car_pantilt_ws/secrets.example.h) | Template for local gitignored SoftAP Wi-Fi credentials |
| [`firmware/reference_http_mode/`](firmware/reference_http_mode/README.md) | Reference **HTTP MJPEG** sketches extracted from the original bundle (`01` servo test, `02` L298N test, `03` STA pan/tilt car, `04` AP notes, `05` no-pan/tilt car) |
| [`diagrams/esp32_cam_pantilt_wiring_reference.png`](diagrams/esp32_cam_pantilt_wiring_reference.png) | Full system wiring reference diagram |

## Key Features (Verified in Primary WebSocket Firmware)

- **Self-contained Wi-Fi SoftAP** — no external router needed in the field
- **Dual WebSocket architecture** using `ESPAsyncWebServer`:
  - `/Camera` — streams binary JPEG frames (`FRAMESIZE_VGA`, quality `10`)
  - `/CarInput` — low-latency `key,value` control messages (`MoveCar`, `Speed`, `Light`, `Pan`, `Tilt`)
- **Responsive touch + mouse web UI** embedded in `PROGMEM` with directional controls and range sliders
- **Fail-safe on disconnect** — stops both motors, zeroes the flash LED PWM, and centers pan/tilt servos to `90°` when the control client disconnects
- **Browser memory safety** — revokes prior `URL.createObjectURL()` blob handles on every frame update

## Hardware Components (Per Reference Wiring Diagram)

- AI-Thinker **ESP32-CAM** (OV2640, PSRAM enabled)
- **L298N** dual H-bridge motor driver module
- 4× DC gear motors (TT motors, left/right pairs wired in parallel)
- 2× **SG90** 9g micro-servos + 2-axis pan/tilt mount
- **2× XL4015** adjustable DC-DC buck converters, **both tuned to 5.0 V** before connecting loads:
  - Converter 1 → Dedicated 5 V rail for the SG90 servos
  - Converter 2 → Dedicated 5 V rail for the ESP32-CAM
- **7–12 V main battery pack** (diagram shows 3× 18650 Li-ion cells, 2 A+ recommended)
- **Power switch** isolating the L298N supply during code upload (critical — prevents motors spinning during flashing!)

## System Architecture & Signal Flow

```mermaid
flowchart TB
    Browser["Phone / Laptop Browser\n(Touch & Mouse Web UI)"]
    CAM["AI-Thinker ESP32-CAM\n(Wi-Fi SoftAP · AsyncWebServer)"]
    DRV["L298N Motor Driver\n(GPIO 2 PWM · 12,13,1,3 Dir)"]
    MOT["4x DC Gear Motors"]
    PAN["Pan Servo SG90 (GPIO 14)"]
    TILT["Tilt Servo SG90 (GPIO 15)"]
    LED["Flash LED (GPIO 4 PWM)"]
    BAT["3x 18650 Battery (12V)"]
    BUCK1["XL4015 Buck #1 → 5V"]
    BUCK2["XL4015 Buck #2 → 5V"]

    Browser <-- "ws://.../Camera (Binary JPEG)" --> CAM
    Browser <-- "ws://.../CarInput (key,value)" --> CAM
    CAM --> DRV --> MOT
    CAM --> PAN
    CAM --> TILT
    CAM --> LED
    BAT -- "Switched 12V" --> DRV
    BAT --> BUCK1 -- "5V Servos" --> PAN
    BUCK1 --> TILT
    BAT --> BUCK2 -- "5V Logic" --> CAM
```

## Pin Mapping Comparison

Notice that the **primary WebSocket firmware** and the **extracted reference HTTP sketches** map the L298N pins slightly differently:

| Function | Primary WebSocket Firmware (`esp32_cam_car_pantilt_ws.ino`) | Reference Diagram / HTTP Sketches (`02`, `03`, `05`) |
| :--- | :--- | :--- |
| Pan Servo (`LeftRight`) | `GPIO 14` | `GPIO 14` |
| Tilt Servo (`UpDown`) | `GPIO 15` | `GPIO 15` |
| On-board Flash LED | `GPIO 4` (PWM) | `GPIO 4` (PWM) |
| Motor Right / Enable | `GPIO 2` (shared `ENA`/`ENB` PWM), `IN1=12`, `IN2=13` | `IN1=3` (PWM), `IN2=2` (Dir) |
| Motor Left / Enable | `GPIO 2` (shared `ENA`/`ENB` PWM), `IN3=1`, `IN4=3` | `IN3=13` (Dir), `IN4=12` (PWM) |

> **Critical Hardware Safety Warning:**  
> `GPIO 1` and `GPIO 3` are ESP32 `UART0` TX/RX. **Always turn OFF the L298N power switch (or unplug those jumpers) while uploading firmware** to the ESP32-CAM. In the primary WebSocket sketch, `ENABLE_SERIAL_DEBUG` defaults to `0` so `Serial.printf()` cannot send spurious pulses to the motor driver.

## Software & Libraries

Install the following (details and upstream links in [`third_party/DEPENDENCIES.md`](../../third_party/DEPENDENCIES.md)):

- **ESP32 Arduino Core:** `v2.x` recommended (`ledcSetup` / `ledcAttachPin` API)
- **Board Setting:** `AI Thinker ESP32-CAM` (or `ESP32 Wrover Module` with PSRAM enabled and a partition scheme with ≥ 3 MB app space)
- **Libraries:** `AsyncTCP` (`3.3.2`), `ESPAsyncWebServer` (`3.6.0`), `ESP32Servo`

## Setup & Upload

1. Copy `firmware/esp32_cam_car_pantilt_ws/secrets.example.h` → `secrets.h` (automatically gitignored) and set your SoftAP SSID and password (minimum 8 characters for WPA2).
2. Open [`esp32_cam_car_pantilt_ws.ino`](firmware/esp32_cam_car_pantilt_ws/esp32_cam_car_pantilt_ws.ino) in Arduino IDE.
3. Turn **OFF** the L298N motor power switch, connect your USB-to-TTL programmer (with `IO0` pulled to `GND` for flashing mode), and click **Upload**.
4. Remove the `IO0–GND` jumper, reset the ESP32-CAM, turn motor power **ON**.
5. Connect your phone/laptop to the SoftAP network and navigate to `http://192.168.4.1/` (default ESP32 SoftAP IP).

## Engineering Review & Refactors Applied

- **Removed mislabeled file:** Original `Robotics/Camera_Car_with_PanTilt_Control/Camera_Car_with_PanTilt_Control.ino` was actually `AsyncWebSocket.h` accidentally saved as `.ino`; excluded from active projects (preserved in `_backup_original/`).
- **Externalized credentials:** Replaced hardcoded SoftAP credentials with optional `secrets.h` support.
- **Guarded UART0/motor conflict:** Added `#define ENABLE_SERIAL_DEBUG 0` to eliminate active `Serial.printf()` calls when `GPIO 1`/`3` drive the H-bridge.
- **Input clamping & web UI fixes:** Clamped servo angles to `[0, 180]` and PWM values to `[0, 255]`, added mouse event support alongside touch events, guarded `websocketCarInput.readyState === WebSocket.OPEN`, and revoked blob object URLs to stop browser memory leaks.
- **Extracted reference bundle:** Unpacked the `.rar` archive into clean standalone `.ino` sketches and extracted the installation diagram into `diagrams/`.

## Future Improvements

- Reconcile/standardize pin assignments between the WebSocket firmware and the wiring reference diagram (or add a dedicated KiCad/Fritzing schematic for the WebSocket variant).
- Add a software dead-man watchdog so motors stop if the WebSocket connection hangs without closing cleanly.
- Migrate `ledcSetup` / `ledcAttachPin` calls to ESP32 Arduino Core v3.x.
- Consider moving motor control to an I2C expander or dedicated companion MCU (Arduino/ESP32) to free UART0 for clean telemetry and debugging.

## License & Attribution

- Firmware refactor & documentation: **MIT License** (see root [`LICENSE`](../../LICENSE)).
- Reference wiring diagram & extracted HTTP-mode sketches retain credit to their original tutorial author (`UTEH STR` / Random Nerd Tutorials / `un0038998`).
