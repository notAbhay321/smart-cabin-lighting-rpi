# Project Development & Engineering Log

This log captures the complete timeline of how the **Smart Cabin Lighting Controller** evolved from a desktop Simulink simulation into a Raspberry Pi hardware deployment.

---

## Timeline Summary

| Date | Milestone | Source Artifact | Clean Repo Location |
| :--- | :--- | :--- | :--- |
| **May 13, 2026** | Created initial Simulink + Stateflow model (`v1`) and verified 4 test cases | `AE_Project.slx.zip` | [models/v1_simulation/cabin_light_simulation.slx](../models/v1_simulation/cabin_light_simulation.slx) |
| **May 14, 2026** | System design presentation covering architecture, components, and test results | `Ae_REVIEW 1.pptx` | [docs/presentation/system_design_overview.pptx](presentation/system_design_overview.pptx) |
| **May 31, 2026** | Upgraded Simulink model with Raspberry Pi GPIO/PWM blocks & Ultrasonic test | `AE_Project_v3.slx` | [models/v2_raspberry_pi/smart_cabin_lighting_rpi.slx](../models/v2_raspberry_pi/smart_cabin_lighting_rpi.slx) |
| **Jun 1, 2026 (12:43 PM)** | Live hardware demo running External Mode with FC-51 IR & LDR sensor modules | `20260601_124323.mp4` | [media/hardware_demo.mp4](../media/hardware_demo.mp4) |
| **Jun 1, 2026 (03:37 PM)** | Generated final ARM Cortex-A C/C++ firmware via Embedded Coder (`ert.tlc`) | `AE_Project_v3_ert_rtw/` | [firmware/ert_rtw/](../firmware/ert_rtw/) |

---

## Stage-by-Stage Details

### 1. Phase 1 — Simulation Model (`v1`)
- **Model Metadata:** Created `2026-05-13`, Revision `1.5`, MATLAB `R2026a`.
- **Inputs:**
  - `IR` Constant (`0` = door open, `1` = door closed) -> `NOT` block -> `door_open` (`boolean`).
  - `LDR` Constant -> `Compare To Constant (< 1500)` -> `is_dark` (`boolean`).
- **Controller:** Stateflow `Chart` (`chart_25.xml`) with 4 states:
  - `ALL_OFF` (`interior_led = 0`, `ambient_pwm = 0`)
  - `INTERIOR_ON` (`interior_led = 1`, `ambient_pwm = 0`)
  - `AMBIENT_ON` (`interior_led = 0`, `ambient_pwm = 200`)
  - `BOTH_ON` (`interior_led = 1`, `ambient_pwm = 200`)
- **Result:** All 4 input combinations (`Open/Dark`, `Open/Bright`, `Closed/Dark`, `Closed/Bright`) verified cleanly in Simulink.

### 2. System Design Presentation (`system_design_overview.pptx`)
- Documented the core problem statement, components (`FC-51 IR`, `LDR + 10kΩ`, `220Ω` LEDs, `Raspberry Pi`, `MATLAB Simulink`), architecture diagram, Stateflow chart, and truth-table simulation results.
- Originally planned writing Phase 2 in Python using `RPi.GPIO` and reading an analog LDR through an ADC, plus a future 30-second auto-off delay timer after the door closes.

### 3. Live Hardware Testing Video (`20260601_124323.mp4`)
- **Recorded:** June 1, 2026 at 12:43 PM (`1920x1080`, `30 fps`, `53.2 s`; compressed to `1280x720` with audio in `media/hardware_demo.mp4` for smooth repository playback).
- **Setup shown on screen:**
  - Simulink running in **External Mode** connected to the Raspberry Pi (`Run on Hardware`).
  - In that intermediate test build (`AE_Project`), `GPIO 22` -> `NOT` fed `door_open`, `GPIO 17` fed `is_dark`, `GPIO 27` drove `interior_led`, and `GPIO 23` drove `ambient_pwm`.
  - Physically tested using an **FC-51 IR sensor module** in hand and a **digital LDR comparator module** near the laptop edge.
  - Simulink highlighted `INTERIOR_ON`, `AMBIENT_ON`, and `BOTH_ON` live in blue as the sensors were covered/triggered.

### 4. Final Hardware Model & Generated C Code (`v2` / `AE_Project_v3`)
- **Model Metadata:** Modified `2026-05-31`, Revision `1.28`, MATLAB `R2026a`, Target: `Raspberry Pi` (`ARM Cortex-A 32-bit`, `Linux RTOS`, `GNU GCC RPIUtils`).
- **Sample Time & Telemetry:** Fixed step `0.1 s` (`10 Hz`), XCP on TCP/IP External Mode (port `17725`).
- **Final Pinout & Signal Flow (from `AE_Project_v3.c`):**
  - `GPIO 22` (`LDR`) -> `Reshape` -> `is_dark`
  - `GPIO 17` (`IR`) -> `door_open`
  - `Chart` outputs `interior_led` (to `GPIO 27` digital write) and `ambient_active` (`uint8`)
  - `Sine Wave` (`Amp = 0.5`, `Bias = 0.5`, `Freq = 1000`, `Ts = 0.1 s`) * `Gain (255)` * `ambient_active` -> clamped `[0.0, 1.0]` -> `PWM` (`GPIO 23`, `500 Hz`)
  - **Experimental Ultrasonic Block:** `Trig = GPIO 25`, `Echo = GPIO 6`, `MW_UltrasonicRead` converted to cm (`* 100`) -> `Display`
- **Code Inspection Findings (documented for future improvement):**
  1. `EXT_PWMBlock_setDutyCycle` accepts `[0.0, 1.0]` rather than `0–255`. Removing the `255` gain allows the `Sine Wave` (`0.0` to `1.0`) to produce a true smooth breathing/dimming effect on `GPIO 23` instead of saturating at `1.0`.
  2. In `Chart`, adding direct diagonal transitions between `AMBIENT_ON` <-> `INTERIOR_ON` handles simultaneous flips of both `door_open` and `is_dark` in a single step.
  3. The ultrasonic distance reading (`GPIO 25` / `GPIO 6`) works independently and can be wired into the Stateflow chart later (for example, auto-triggering approach lighting when someone walks near the vehicle).
