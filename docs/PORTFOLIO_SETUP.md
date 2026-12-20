# Portfolio Publishing & Recruiter-Polish Checklist

Follow these steps when you are ready to publish this portfolio to GitHub (nothing has been initialized or pushed automatically).

## 1. Review Before Initializing Git

- [x] Confirm `_backup_original/` is ignored by `.gitignore` (or move `_backup_original/` outside this folder to keep the workspace smaller).
- [x] Update the copyright holder name in [`../LICENSE`](../LICENSE) to **Tejas More** (`https://github.com/tejasmore10`).
- [ ] Review all READMEs and replace any placeholder notes with **verified** details from your physical builds (e.g., actual battery pack voltage, chassis type, microcontroller board revisions).

## 2. Optional High-Impact Additions (Strong Recruiter Signal!)

- [ ] Add **real hardware photographs** (chassis top/bottom view, wiring close-up, gripper assembly) inside each project's `images/` folder and embed them in the project `README.md`.
- [ ] Record a short **5–10 second demo GIF or video link** showing:
  - Pick-and-place robot grasping and moving an object
  - ESP32-CAM live video streaming with pan/tilt motion
  - Bluetooth robot car driving smoothly
- [ ] Add **original schematics** (KiCad / Fritzing / EasyEDA export) matching your exact tested wiring, especially for Project 01 and Project 02.
- [ ] Compile-test every sketch you advertise as primary inside Arduino IDE with your target board selected, and optionally add a brief "Tested On" note stating the exact Arduino IDE / board package version used.

## 3. Publish to GitHub (When Approved)

Run these commands from the repository root (`c:\antigravity dev`):

```powershell
git init
git status          # Double-check that _backup_original/ and secrets.h do NOT appear!
git add .
git commit -m "Initial commit: structured robotics and embedded systems portfolio"
git branch -M main
git remote add origin https://github.com/tejasmore10/<your-repo-name>.git
git push -u origin main
```

> **Quick Security Verification:** Before your first push, verify no personal Wi-Fi credentials appear in staged files:
> ```powershell
> git grep -n -E "WIFI_PASSWORD = \"[^\"]+\"|password = \"[^\"]+\""
> ```
> Only placeholder values (e.g., `YOUR_WIFI_PASSWORD`, `CHANGE_ME_MIN_8_CHARS`) should appear.

## 4. Recommended GitHub Repository Settings

- **Description:** `Arduino, ESP32 & ESP32-CAM robotics portfolio: pick-and-place gripper robot, Bluetooth RC cars, and WebSocket FPV pan-tilt camera rover.`
- **Topics:** `robotics`, `arduino`, `esp32`, `esp32-cam`, `embedded-systems`, `iot`, `websocket`, `bluetooth`, `mechatronics`, `cpp`
- **Pin** this repository on your GitHub profile and link it in your resume & LinkedIn Projects section.
