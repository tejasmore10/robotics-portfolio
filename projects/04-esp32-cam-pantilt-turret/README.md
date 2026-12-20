# 04 — ESP32-CAM 2-Axis Pan/Tilt Camera Turret

A standalone Wi-Fi live-streaming camera mount built on an **AI-Thinker ESP32-CAM** with two servo axes (pan and tilt) and PWM brightness control for the on-board flash LED, controlled through a browser-based dual-WebSocket interface.

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`firmware/esp32_cam_pantilt_turret/`](firmware/esp32_cam_pantilt_turret/esp32_cam_pantilt_turret.ino) | SoftAP WebSocket camera streamer + pan/tilt/LED controller |
| [`firmware/esp32_cam_pantilt_turret/secrets.example.h`](firmware/esp32_cam_pantilt_turret/secrets.example.h) | Template for gitignored SoftAP credentials |

## Key Features (Verified in Code)

- **Self-contained Wi-Fi SoftAP** with responsive HTML slider UI stored in `PROGMEM`
- **Dual WebSocket endpoints:**
  - `/Camera` — live binary JPEG frame stream (`FRAMESIZE_VGA`, quality `10`)
  - `/ServoInput` — real-time `Pan`, `Tilt`, and `Light` slider commands
- **Hardware timer isolation:** uses two dummy `Servo` attachments on GPIOs `12`/`13` to reserve LEDC timer 0/1 so the real pan/tilt servos do not disrupt the camera's PWM clock timer
- **Disconnect fail-safe:** re-centers both servos to `90°` and turns off the flash LED when the control WebSocket closes
- **Memory leak fix:** browser client revokes previous `URL.createObjectURL()` blob references each frame

## System Architecture

```mermaid
flowchart LR
    Browser["Web Browser UI\n(Pan / Tilt / Light Sliders)"]
    ESP["AI-Thinker ESP32-CAM\n(SoftAP · Dual WebSockets)"]
    PAN["Pan Servo (GPIO 14)"]
    TILT["Tilt Servo (GPIO 15)"]
    FLASH["Flash LED (GPIO 4 PWM)"]
    DUMMY["Dummy Servos (GPIO 12, 13)\nTimer Isolation Only"]

    Browser <-- "ws://.../Camera (JPEG)" --> ESP
    Browser <-- "ws://.../ServoInput" --> ESP
    ESP --> PAN
    ESP --> TILT
    ESP --> FLASH
    ESP -. "reserves LEDC T0/T1" .-> DUMMY
```

## Hardware & Pin Mapping

| Component | ESP32-CAM Pin | Notes |
| :--- | :--- | :--- |
| Pan Servo (`panServo`) | `GPIO 14` | Powered via external 5 V buck converter (common GND) |
| Tilt Servo (`tiltServo`) | `GPIO 15` | Powered via external 5 V buck converter (common GND) |
| On-board Flash LED | `GPIO 4` | LEDC channel `4`, 1 kHz, 8-bit PWM (`0–255`) |
| Dummy Servo 1 / 2 *(no physical load)* | `GPIO 12`, `GPIO 13` | Software timer-allocation placeholders only |

> **Power Note:** Do not power SG90 servos from the ESP32-CAM's 3.3 V or weak USB-TTL 5 V pin — brownouts will reset the module while streaming Wi-Fi video. Use a dedicated 5 V / 1–2 A regulator with common ground.

## Software & Libraries

- **ESP32 Arduino Core:** `v2.x` recommended (`ledcSetup` / `ledcAttachPin` API)
- **Board:** `AI Thinker ESP32-CAM` (PSRAM enabled)
- **Libraries:** `AsyncTCP` (`3.3.2`), `ESPAsyncWebServer` (`3.6.0`), `ESP32Servo` — see [`third_party/DEPENDENCIES.md`](../../third_party/DEPENDENCIES.md)

## Setup & Upload

1. Copy `secrets.example.h` to `secrets.h` (gitignored) and set your desired SoftAP SSID and WPA2 password (≥ 8 characters).
2. Open [`esp32_cam_pantilt_turret.ino`](firmware/esp32_cam_pantilt_turret/esp32_cam_pantilt_turret.ino) in Arduino IDE.
3. Flash via USB-to-TTL (`IO0` tied to `GND` during upload), then open Serial Monitor at `115200` baud to verify the SoftAP IP (typically `192.168.4.1`).
4. Connect to the SoftAP Wi-Fi and open `http://192.168.4.1/` in your browser.

## Engineering Review & Refactors Applied

- Deduplicated identical copies (`Robotics/Pan_Tilt_Camera` and `Robotics/Pan_Tilt_Camera new`).
- Externalized hardcoded SoftAP credentials via optional `secrets.h`.
- Clamped incoming `Pan`/`Tilt` angles to `[0, 180]` and `Light` duty cycle to `[0, 255]`.
- Added `URL.revokeObjectURL()` cleanup and WebSocket `readyState` checks in the embedded JavaScript UI.
- Scoped `cameraClientId = 0` reset check to the active camera client ID.

## Future Improvements

- Add a button to save/restore home angles or run a smooth sweep patrol mode.
- Add an external 3D-printed pan/tilt mount diagram or photos of your hardware build.
- Migrate to ESP32 Arduino Core v3.x `ledcAttach()` API.

## License

MIT License — see root [`LICENSE`](../../LICENSE).
