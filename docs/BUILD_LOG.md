# Engineering Build Log (Jan 29 – Feb 2, 2025)

This log documents the **actual iterative build & debugging sequence** reconstructed directly from the original project sketch timestamps and source evolution (preserved in `_backup_original/`). No synthetic test metrics or unverified claims are included.

---

## Development Timeline

```mermaid
flowchart LR
    D1["Jan 29\nReference study &\nESP32-CAM bundle"] --> D2["Jan 30\nCameraWebServer &\nAR2/AR3 gripper STL"]
    D2 --> D3["Jan 31\nBT car (Uno & ESP32),\nPan/Tilt WS tests"]
    D3 --> D4["Feb 1\nCamera board tuning\n& Pan/Tilt turret"]
    D4 --> D5["Feb 2\nPick & Place gripper\niterations (4 revs)"]
```

### Day 1 — Jan 29, 2025: Reference Architecture & Power Planning
- Collected the ESP32-CAM 2-axis pan/tilt robot car reference package (`06 Installation.png` + HTTP reference sketches `01`–`05`).
- Studied dual buck-converter power separation (two `XL4015` 5 V rails for ESP32-CAM and servos, isolated 12 V rail for the `L298N` motor driver) and the ESP32 hardware timer collision workaround (two dummy `Servo` objects reserving timer 0/1).

### Day 2 — Jan 30, 2025: Base Camera Streaming & Mechanical Gripper Sourcing
- Brought up the base `CameraWebServer` sketch on ESP32-CAM (later consolidated to `CAMERA_MODEL_AI_THINKER`).
- Sourced the 5-part 3D-printable AR2/AR3 9g micro-servo geared parallel gripper STLs (Cults3D `#212705`, `CC BY-NC-SA`).
- Downloaded `AsyncTCP` (`3.3.2`) and `ESPAsyncWebServer` (`3.6.0`) to evaluate WebSocket video streaming instead of blocking HTTP MJPEG streams.

### Day 3 — Jan 31, 2025: Wireless Mobility & Integration Prototypes
- **Bluetooth Drive (Uno + HC-05):** Built `Arduino_Bluetooth_Car.ino` with 8-direction movement, 11 PWM speed presets, lighting/horn outputs, and active `HIGH-HIGH` dynamic braking (`45 ms`).
- **Bluetooth Drive (ESP32 `"CUBIT"`):** Tested native ESP32 `BluetoothSerial` with dedicated `LEDC` PWM (`5 kHz`, 8-bit) on `GPIO 16`/`17` (`try1.ino`).
- **WebSocket Pan/Tilt & Car Trials:** Iterated on `Pan_Tilt_Camera.ino` and `newCamera_Car_with_PanTilt_Control.ino` (dual WebSockets `/Camera` and `/CarInput`, touch slider UI in `PROGMEM`).
- **Early Prototypes (archived honestly):** Tested HTTP-only motor+gripper control (`sketch_jan29a.ino`), an ESP32-S3-EYE + Bluetooth merge draft (`sketch_jan31a.ino`), a `BluetoothSerial` + stream stub (`sketch_jan31abc.ino`), and a draft `Camera_Car.ino` (which revealed camera-pin collisions on GPIOs `25, 26, 27, 32, 33, 4, 5`).
- Verified board bring-up with standard Arduino `Blink`.

### Day 4 — Feb 1, 2025: Board Selection & Turret Refinement
- Tested alternate `CameraWebServer` camera board definitions (`ESP_EYE`, `ESP32_CAM_BOARD`, `AI_THINKER`) to match the OV2640 pinout.
- Finalized the standalone 2-axis WebSocket pan/tilt turret (`Pan_Tilt_Camera.ino`).

### Day 5 — Feb 2, 2025: Pick & Place Gripper Firmware Evolution (4 Revisions)
1. **`01:34` — Digital Gripper (`legacy_digital_gripper.ino`):** Added pin `10` digital HIGH/LOW gripper output onto the Bluetooth car base (had duplicate `case 'V'`/`'v'` labels — fixed during portfolio refactor).
2. **`02:20` / `09:50` — Single-Servo Gripper (`pick_and_place_single_servo.ino`):** Switched pin `10` to `Servo.h` with preset angles (`0°`, `45°`, `60°`, `120°`, `135°`, `180°`). During code review, fixed an unconditional `brakeOn()` call that killed motor drive right after every command.
3. **`20:23` — Dual-Servo Base (`dual_servo_base_gripper.ino`):** Expanded to two servo objects on `D12` and `D13`, repurposing `0`–`7` for claw angle presets while keeping the horn active.
4. **`23:09` — Dual-Servo Claw + Lift (`pick_and_place_dual_servo.ino`):** Mapped `V`/`v` to incremental vertical lift (`±15°` within `0°–90°`) and `0`–`7` to claw opening presets (`0°–120°`). During code review, fixed boundary clamping so `liftAngle` is constrained *before* calling `write()`.

---

## Key Hardware & Firmware Lessons Captured

- **ESP32-CAM `UART0` Conflict:** Driving the L298N with `GPIO 1`/`3` requires turning motor power OFF while flashing and silencing `Serial.printf()` during runtime.
- **ESP32 Camera vs. Servo Timers:** Camera XCLK and `ESP32Servo` compete for LEDC timers unless timers are explicitly separated (or shifted with dummy servo allocations).
- **ATmega328P `Timer1` Interaction:** Attaching `Servo.h` disables PWM on `D9`/`D10` — placing motor PWM on `D3`, `D5`, `D6`, `D11` (`Timer0`/`Timer2`) avoids losing motor speed control.
- **Credential Hygiene:** Hardcoded test hotspot credentials should always live in a gitignored `secrets.h` file with a committed `secrets.example.h` template.
- **Browser Streaming Stability:** Binary WebSocket JPEG streams leak memory unless `URL.revokeObjectURL()` frees the previous frame blob.
