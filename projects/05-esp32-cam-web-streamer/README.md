# 05 — ESP32-CAM Web Server & MJPEG Streamer

A clean, credential-sanitized consolidation of the **AI-Thinker ESP32-CAM** `CameraWebServer` firmware (based on Espressif's official example), providing HTTP camera controls and live MJPEG video streaming over an existing Wi-Fi network (Station Mode).

## Repository Layout

| Path | Description |
| :--- | :--- |
| [`firmware/esp32_cam_web_server/esp32_cam_web_server.ino`](firmware/esp32_cam_web_server/esp32_cam_web_server.ino) | Main entry sketch configured for `CAMERA_MODEL_AI_THINKER` |
| [`firmware/esp32_cam_web_server/app_httpd.cpp`](firmware/esp32_cam_web_server/app_httpd.cpp) | Espressif HTTP web server & MJPEG streaming handler |
| [`firmware/esp32_cam_web_server/camera_index.h`](firmware/esp32_cam_web_server/camera_index.h) | Compressed HTML/CSS/JS camera control interface |
| [`firmware/esp32_cam_web_server/camera_pins.h`](firmware/esp32_cam_web_server/camera_pins.h) | Camera GPIO pin definitions across supported ESP32-CAM boards |
| [`firmware/esp32_cam_web_server/secrets.example.h`](firmware/esp32_cam_web_server/secrets.example.h) | Template for gitignored Wi-Fi credentials |

## Features (Verified in Code)

- Configured for **AI-Thinker ESP32-CAM** (`OV2640` / `OV3660` with PSRAM detection)
- Automatically adapts buffer allocation & resolution when PSRAM is present (`fb_count = 2`, `CAMERA_GRAB_LATEST`) vs. absent (`FRAMESIZE_SVGA` in DRAM)
- Drops initial frame size to `QVGA` for smoother startup frame rate; adjustable via the web UI
- Disables Wi-Fi power-save sleep (`WiFi.setSleep(false)`) for more responsive streaming
- Built-in flash LED setup (`setupLedFlash(LED_GPIO_NUM)`) when defined in `camera_pins.h`

## Hardware Requirements

- AI-Thinker ESP32-CAM board (with PSRAM recommended)
- USB-to-TTL serial adapter (FTDI / CH340) supplying clean 5 V power
- 2.4 GHz Wi-Fi network

## Setup & Upload

1. Copy `firmware/esp32_cam_web_server/secrets.example.h` → `secrets.h` (gitignored) and enter your 2.4 GHz Wi-Fi SSID and password.
2. Open [`esp32_cam_web_server.ino`](firmware/esp32_cam_web_server/esp32_cam_web_server.ino) in Arduino IDE.
3. Select **Board:** `AI Thinker ESP32-CAM` (or `ESP32 Wrover Module` with **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)`).
4. Ground `IO0` during upload, flash, remove `IO0–GND` jumper, reset the board, and open Serial Monitor at `115200` baud to read the assigned IP address.
5. Open `http://<ESP32_IP>/` in your browser.

## Engineering Review & Consolidation Notes

- Consolidated **4 scattered copies** (`CameraWebServer/`, `Robotics/CameraWebServer/`, `Robotics/CameraWebServer/CameraWebServer/`, `Robotics/newCameraWebServer/`) and eliminated 3× duplicate copies of `app_httpd.cpp`, `camera_index.h`, and `camera_pins.h`.
- Fixed board macro inconsistencies found in the copies (one had *no* camera model uncommented, one enabled *two* models simultaneously, and one selected `CAMERA_MODEL_ESP_EYE`). Standardized on `CAMERA_MODEL_AI_THINKER`.
- **Removed exposed hardcoded Wi-Fi credentials** and migrated to the gitignored `secrets.h` pattern.

## License & Attribution

- Wrapper configuration & documentation: **MIT License** (see root [`LICENSE`](../../LICENSE)).
- Underlying `CameraWebServer` example files (`app_httpd.cpp`, `camera_index.h`, `camera_pins.h`) retain their original Espressif licensing.
