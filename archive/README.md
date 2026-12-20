# Archive & Experimental Prototypes

This folder preserves early experimental drafts and standard reference tests separately from the main portfolio projects so the primary `projects/` directory stays clean, accurate, and technically credible.

> **Important:** The sketches inside `archive/prototypes/` are **incomplete drafts or sanity-check examples** and are **not** claimed as finished, working robots. Hardcoded Wi-Fi credentials present in the original files were sanitized.

| Sketch | Origin in Original Workspace | Technical Status & Notes |
| :--- | :--- | :--- |
| [`camera_car_draft`](prototypes/camera_car_draft/camera_car_draft.ino) | `Robotics/Camera_Car/Camera_Car.ino` | Incomplete prototype: GPIO assignments (`25, 26, 27, 32, 33, 4, 5`) collide with AI-Thinker ESP32-CAM camera pins; only `motor == "1"` is wired in `handleControl()`; no MJPEG stream handler. |
| [`esp32_cam_http_gripper_draft`](prototypes/esp32_cam_http_gripper_draft/esp32_cam_http_gripper_draft.ino) | `Robotics/sketch_jan29a/sketch_jan29a.ino` | Early HTTP button UI for pan/tilt + gripper + motors; includes `esp_camera.h` without initializing the camera or starting port `:81/stream`. |
| [`esp32s3_bt_camera_merge_draft`](prototypes/esp32s3_bt_camera_merge_draft/esp32s3_bt_camera_merge_draft.ino) | `Robotics/sketch_jan31a/sketch_jan31a.ino` | Attempted merge of ESP32-S3-EYE `CameraWebServer` and Arduino Uno Bluetooth Car logic; uses AVR pin numbers (`3, 5, 6, 11`) and serial baud `115200` (overriding commented `9600`). |
| [`esp32_bt_stream_stub_draft`](prototypes/esp32_bt_stream_stub_draft/esp32_bt_stream_stub_draft.ino) | `Robotics/sketch_jan31abc/sketch_jan31abc.ino` | ESP32 `BluetoothSerial` motor control test with an empty `/stream` placeholder route (camera not initialized). |
| [`arduino_blink_test`](prototypes/arduino_blink_test/arduino_blink_test.ino) | `Robotics/Blink/Blink.ino` | Standard public-domain Arduino `Blink` sketch used for basic board verification. |

## Items Excluded From Active Tree (Preserved in `_backup_original/`)

- **`Robotics/Camera_Car_with_PanTilt_Control/Camera_Car_with_PanTilt_Control.ino`**: Verified to be a copy of `AsyncWebSocket.h` (from `ESPAsyncWebServer`) accidentally saved with a `.ino` extension.
- **Duplicate copies**: Exact SHA-256 duplicates of sketches, camera headers, and library `.zip` archives are cataloged in [`docs/AUDIT_AND_REFACTOR_REPORT.md`](../docs/AUDIT_AND_REFACTOR_REPORT.md).
