# Third-Party Dependencies

Rather than committing bulky `.zip` archives of external libraries to Git history, install the required libraries via the **Arduino Library Manager** or from their official upstream repositories.

| Library | Version in Original Workspace | License | Purpose | Upstream Source |
| :--- | :--- | :--- | :--- | :--- |
| **AsyncTCP** | `3.3.2` | `LGPL-3.0` | Asynchronous TCP library for ESP32 WebSocket/HTTP servers | [ESP32Async/AsyncTCP](https://github.com/ESP32Async/AsyncTCP) |
| **ESPAsyncWebServer** | `3.6.0` | `LGPL-3.0` | Async HTTP & WebSocket server for ESP32-CAM live streaming and control | [ESP32Async/ESPAsyncWebServer](https://github.com/ESP32Async/ESPAsyncWebServer) |
| **ESP32Servo** | *(Install latest compatible with ESP32 core)* | `LGPL-2.1` | Hardware timer PWM servo control on ESP32 | [madhephaestus/ESP32Servo](https://github.com/madhephaestus/ESP32Servo) |
| **Servo** | Built-in (Arduino AVR) | `LGPL-2.1` | Standard servo control library for Arduino Uno/Nano | Bundled with Arduino IDE |
| **BluetoothSerial** | Built-in (ESP32 Arduino core) | `LGPL-2.1` | Classic Bluetooth SPP serial communication on ESP32 | Bundled with `arduino-esp32` |
| **esp_camera** | Built-in (ESP32 Arduino core) | `Apache-2.0` | OV2640 / OV3660 camera driver for ESP32-CAM | Bundled with `arduino-esp32` |

> **ESP32 Arduino Core Compatibility Note:**  
> Several ESP32 sketches in this portfolio use `ledcSetup()` and `ledcAttachPin()`, which belong to the **ESP32 Arduino Core v2.x** API (`2.0.x`). If compiling on **ESP32 Arduino Core v3.x**, migrate those calls to `ledcAttach(pin, freq, resolution)` and `ledcWrite(pin, duty)`.

> **Note on Original Archives:**  
> The original `AsyncTCP-master.zip` and `ESPAsyncWebServer-master.zip` files (and unpacked copies) are preserved untouched in the gitignored `_backup_original/` snapshot.
