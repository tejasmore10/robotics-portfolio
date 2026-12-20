# Reference HTTP-Mode Sketches (Extracted from Original Archive)

These sketches were extracted from the original reference bundle:
`ESP32 _ ESP32 CAM Remote Control Robot Car with Live Streaming Video using Pan and Tilt Camera Mount (2 Axis) and Web Server.rar`
(preserved untouched inside `_backup_original/`).

| Folder / File | Purpose | Notes |
| :--- | :--- | :--- |
| [`01_servo_pantilt_test/`](01_servo_pantilt_test/01_servo_pantilt_test.ino) | Standalone 2-axis SG90 servo sweep test | Documents the 2 dummy servo workaround for ESP32 timer separation |
| [`02_motor_l298n_test/`](02_motor_l298n_test/02_motor_l298n_test.ino) | Standalone L298N DC motor driver test | Uses GPIO `2, 3` (Right) and `13, 12` (Left) |
| [`03_rc_car_pantilt_sta/`](03_rc_car_pantilt_sta/03_rc_car_pantilt_sta.ino) | Full RC car + Pan/Tilt + MJPEG stream (Station Mode) | Uses native `esp_http_server.h`; already uses placeholder credentials |
| [`04_rc_car_pantilt_ap_notes.txt`](04_rc_car_pantilt_ap_notes.txt) | Snippet showing how to convert Sketch 03 to SoftAP mode | Notes rather than a standalone sketch |
| [`05_rc_car_no_pantilt_sta/`](05_rc_car_no_pantilt_sta/05_rc_car_no_pantilt_sta.ino) | RC car + MJPEG stream without Pan/Tilt mount | Uses native `esp_http_server.h`; already uses placeholder credentials |

> **Attribution:** These reference sketches and the accompanying diagram ([`../../diagrams/esp32_cam_pantilt_wiring_reference.png`](../../diagrams/esp32_cam_pantilt_wiring_reference.png)) originate from the bundled tutorial reference package (marked `UTEH STR` in the diagram watermark) and cite Random Nerd Tutorials, `un0038998/CameraCarWithPanTiltControl`, and `ESP32Servo`.
