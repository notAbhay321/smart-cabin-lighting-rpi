# Smart Cabin Lighting Controller (Raspberry Pi + Simulink)

![Platform](https://img.shields.io/badge/Platform-Raspberry%20Pi-C51A4A?logo=raspberrypi&logoColor=white)
![Design](https://img.shields.io/badge/Model-Simulink%20%26%20Stateflow-0076A8)
![Codegen](https://img.shields.io/badge/Firmware-Embedded%20Coder%20C-5C6BC0)
![Control](https://img.shields.io/badge/Logic-4--State%20FSM%20%2B%20PWM-2E7D32)

An automatic car cabin lighting system built with **MATLAB Simulink / Stateflow** and deployed directly onto a **Raspberry Pi**. It detects whether a car door is open and whether the surroundings are dark, then automatically controls both a bright **Interior LED** and a soft **Ambient LED** without needing manual switches.

<p align="center">
  <img src="media/demo_preview.gif" alt="Live Hardware Demo Preview" width="680">
</p>

> **Full Hardware Demo Video (53s, 720p with audio):** [media/hardware_demo.mp4](media/hardware_demo.mp4)  
> **Architecture & Design Slides:** [docs/presentation/system_design_overview.pptx](docs/presentation/system_design_overview.pptx)  
> **Full Chronological Project Log:** [docs/PROJECT_LOG.md](docs/PROJECT_LOG.md)

---

## How It Works (In Simple Words)

In modern cars, cabin lights should react naturally to what is happening around the car:

1. **Door Sensor (IR Module):** Checks whether a door is open or closed.
2. **Light Sensor (LDR Module):** Checks whether it is bright outside or dark.
3. **Smart Decision Logic (Stateflow):** Combines both sensor readings into **4 clear states**:
   - **Everything is bright and door is closed** -> Both lights stay **OFF** (`ALL_OFF`).
   - **Door opens in daylight** -> Only the main **Interior LED** turns **ON** (`INTERIOR_ON`).
   - **It is dark and door is closed** -> Soft **Ambient LED** turns **ON** (`AMBIENT_ON`).
   - **Door opens in the dark** -> **Both** Interior and Ambient lights turn **ON** (`BOTH_ON`).
4. **Raspberry Pi Outputs:** Drives the Interior LED (`ON/OFF`) and Ambient LED (`500 Hz PWM`) in real time while sending live state updates back to Simulink on the laptop (**External Mode**).

### Behavior Truth Table

| Door Status (`door_open`) | Surrounding Light (`is_dark`) | Active State | Interior LED | Ambient LED |
| :--- | :--- | :--- | :--- | :--- |
| Closed (`0`) | Bright (`0`) | `ALL_OFF` | OFF (`0`) | OFF |
| Open (`1`) | Bright (`0`) | `INTERIOR_ON` | ON (`1`) | OFF |
| Closed (`0`) | Dark (`1`) | `AMBIENT_ON` | OFF (`0`) | ON (PWM) |
| Open (`1`) | Dark (`1`) | `BOTH_ON` | ON (`1`) | ON (PWM) |

---

## System Architecture & State Machine

The full pipeline connects physical sensors to Simulink preprocessing, a 4-state Stateflow chart, and LED output pins:

![System Architecture](docs/images/system_architecture.png)

### Stateflow Logic Diagram

```mermaid
stateDiagram-v2
    [*] --> ALL_OFF
    ALL_OFF : interior_led = 0, ambient_active = 0
    INTERIOR_ON : interior_led = 1, ambient_active = 0
    AMBIENT_ON : interior_led = 0, ambient_active = 1
    BOTH_ON : interior_led = 1, ambient_active = 1

    ALL_OFF --> AMBIENT_ON : [~door_open && is_dark]
    ALL_OFF --> INTERIOR_ON : [door_open && ~is_dark]
    ALL_OFF --> BOTH_ON : [door_open && is_dark]

    INTERIOR_ON --> ALL_OFF : [~door_open && ~is_dark]
    INTERIOR_ON --> BOTH_ON : [door_open && is_dark]

    AMBIENT_ON --> ALL_OFF : [~door_open && ~is_dark]
    AMBIENT_ON --> BOTH_ON : [door_open && is_dark]

    BOTH_ON --> INTERIOR_ON : [door_open && ~is_dark]
    BOTH_ON --> AMBIENT_ON : [~door_open && is_dark]
```

<p align="center">
  <img src="docs/images/stateflow_chart.png" alt="Simulink Stateflow Chart" width="760">
</p>

---

## Hardware Components & Raspberry Pi Pinout

### Components Used

- **Raspberry Pi** (main controller running generated C code on Linux RTOS)
- **FC-51 IR Sensor Module** (detects door open / object proximity via digital `DO` pin)
- **LDR Light Sensor Module** (digital comparator output indicating dark vs bright conditions)
- **2x LEDs + 220 Ω Resistors** (Interior cabin LED + Ambient mood LED, current-limited for GPIO safety)
- **HC-SR04 Ultrasonic Sensor** *(experimental distance-monitoring block added in the final model)*

### GPIO Pin Mapping (Final Deployment Model)

Pin mapping verified directly from [smart_cabin_lighting_rpi.slx](models/v2_raspberry_pi/smart_cabin_lighting_rpi.slx) and [AE_Project_v3.c](firmware/ert_rtw/AE_Project_v3.c):

| Component | Direction | Raspberry Pi GPIO | Signal / Notes |
| :--- | :--- | :--- | :--- |
| **IR Sensor (`DO`)** | Input | `GPIO 17` | Digital read -> `door_open` |
| **LDR Sensor (`DO`)** | Input | `GPIO 22` | Digital read -> `is_dark` |
| **Interior LED** | Output | `GPIO 27` | Digital `ON/OFF` via `220 Ω` resistor |
| **Ambient LED** | Output | `GPIO 23` | Hardware PWM (`500 Hz`) via `220 Ω` resistor |
| **Ultrasonic Trigger** *(exp.)* | Output | `GPIO 25` | `10 µs` trigger pulse (`0.1 s` sample time) |
| **Ultrasonic Echo** *(exp.)* | Input | `GPIO 6` | Echo pulse converted to `cm` (`Gain = 100`) |

> **Note:** During the earlier live hardware video test, `GPIO 22` (with a `NOT` block) was used for the IR sensor and `GPIO 17` for the LDR sensor. In the final cleaned model (`v2`), the pins and active polarity were aligned directly to `GPIO 17` (IR) and `GPIO 22` (LDR).

---

## Project Stages: From Simulation to Real Hardware

### Phase 1 — Desktop Simulation (`v1`)

Before touching any hardware, I built and tested the Stateflow logic purely in Simulink using constant test inputs (`IR` with a `NOT` gate, and `LDR < 1500` threshold comparison). All 4 test scenarios passed with zero errors, as shown in [system_design_overview.pptx](docs/presentation/system_design_overview.pptx).

<p align="center">
  <img src="docs/images/simulink_simulation_v1.png" alt="Simulink Phase 1 Simulation Model" width="760">
</p>

| Test Case | Simulink `IR` | Simulink `LDR` | `door_open` | `is_dark` | `interior_led` | `ambient_pwm` | Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `0` | `800` | `1` (Open) | `1` (Dark) | `1` | `200` | Passed |
| 2 | `0` | `2000` | `1` (Open) | `0` (Bright) | `1` | `0` | Passed |
| 3 | `1` | `800` | `0` (Closed) | `1` (Dark) | `0` | `200` | Passed |
| 4 | `1` | `2000` | `0` (Closed) | `0` (Bright) | `0` | `0` | Passed |

### Phase 2 — Raspberry Pi Deployment & Live Demo (`v2`)

Originally, I planned to rewrite the logic manually in Python (`RPi.GPIO`) with an external ADC for an analog LDR voltage divider. During hardware implementation, I upgraded to a cleaner **Model-Based Design** workflow:

- Replaced the simulation constants with **Simulink Raspberry Pi Support Package** GPIO & PWM blocks ([smart_cabin_lighting_rpi.slx](models/v2_raspberry_pi/smart_cabin_lighting_rpi.slx)).
- Used **Simulink Embedded Coder (`ert.tlc`)** to automatically generate C code ([AE_Project_v3.c](firmware/ert_rtw/AE_Project_v3.c)) running on the Raspberry Pi at a `0.1 s` (`10 Hz`) step rate.
- Used a digital comparator LDR module directly on GPIO instead of adding an external ADC chip.
- Ran **External Mode (XCP over TCP/IP)** so every real-world hand trigger on the IR and LDR sensors showed live blue state transitions inside Simulink.

<p align="center">
  <img src="docs/images/simulink_raspberry_pi_v2.png" alt="Final Raspberry Pi Simulink Model" width="520">
</p>

### Live Hardware Demo Snapshots

Snapshots from [media/hardware_demo.mp4](media/hardware_demo.mp4) showing real IR and LDR sensor modules triggering live Stateflow transitions on the Raspberry Pi:

![Hardware Demo Snapshots](docs/images/hardware_demo_snapshots.png)

---

## Repository Structure

```text
.
├── README.md                                  # Project overview, wiring, demo, and key takeaways
├── .gitignore                                 # Excludes Simulink build caches and raw temp files
├── docs/
│   ├── PROJECT_LOG.md                         # Full chronological engineering & design evolution log
│   ├── presentation/
│   │   └── system_design_overview.pptx        # Architecture and simulation overview slides
│   └── images/
│       ├── system_architecture.png            # High-level input -> Stateflow -> output diagram
│       ├── simulink_simulation_v1.png         # Phase 1 desktop simulation diagram
│       ├── stateflow_chart.png                # 4-state Stateflow machine
│       ├── simulink_raspberry_pi_v2.png       # Final Raspberry Pi deployment block diagram
│       └── hardware_demo_snapshots.png        # 4-panel key moments from the hardware demo video
├── models/
│   ├── v1_simulation/
│   │   └── cabin_light_simulation.slx         # Phase 1 simulation-only Simulink model
│   └── v2_raspberry_pi/
│       └── smart_cabin_lighting_rpi.slx       # Final Raspberry Pi hardware deployment model
├── firmware/
│   └── ert_rtw/                               # Auto-generated ARM Cortex-A C/H code & Makefile
│       ├── AE_Project_v3.c                    # Core step logic, Stateflow C code, GPIO & PWM calls
│       ├── AE_Project_v3.h
│       ├── AE_Project_v3_data.c
│       ├── ert_main.c                         # Linux RTOS task loop & XCP External Mode server
│       └── ...
└── media/
    ├── demo_preview.gif                       # Fast-loading animated preview of live sensor testing
    └── hardware_demo.mp4                      # Full 53s hardware demo video (720p with audio)
```

---

## What I Understood from This Project

Building this project from a simple block diagram to working hardware taught me several practical engineering lessons:

1. **State machines make control logic clean and bug-free:**
   Instead of writing tangled `if/else` checks, modeling the cabin light with 4 clear states (`ALL_OFF`, `INTERIOR_ON`, `AMBIENT_ON`, `BOTH_ON`) made every combination of door and light inputs easy to understand, test, and explain.
2. **Simulating first saves hardware debugging time:**
   Verifying all 4 test cases in desktop Simulink before wiring anything confirmed my logic worked. When I later moved to the Raspberry Pi, any issue I saw was immediately isolated to wiring or sensor polarity rather than logic mistakes.
3. **Model-Based Design bridges simulation and real C firmware:**
   Instead of manually rewriting my Simulink chart in Python, **Embedded Coder** compiled my exact Stateflow model straight into C code (`AE_Project_v3.c`) for the Raspberry Pi. **External Mode** let me watch live states change on the laptop while holding the real sensors.
4. **Real hardware often changes the initial design:**
   In the initial design slides, I planned an analog LDR voltage divider with an ADC and Python code. In practice, using a digital LDR comparator module connected straight to GPIO and deploying directly from Simulink made the system simpler, faster to build, and easier to monitor.
5. **Signal polarity and scaling details really matter:**
   - Many IR modules output `0` (`LOW`) when an obstacle/door is detected, so matching active-LOW vs active-HIGH polarity (with or without a `NOT` block) is essential.
   - Simulink's Raspberry Pi PWM block expects a duty cycle between `0.0` and `1.0`. Multiplying a `0–1` sine wave by a `255` gain (a habit from 8-bit Arduino `analogWrite`) causes the generated C code to clamp values to `1.0`, keeping the LED near full brightness instead of smoothly breathing — a great catch discovered by reading the generated C code.
6. **Check simultaneous input transitions:**
   If both `door_open` and `is_dark` flip at the exact same instant (for example, moving from `AMBIENT_ON` directly to `INTERIOR_ON`), adding direct diagonal transitions makes switching instantaneous instead of waiting for an intermediate state condition.
7. **Always protect hardware pins and keep timing realistic:**
   Using `220 Ω` resistors protects both the LEDs and the Raspberry Pi's 3.3V GPIO pins from excessive current, while running the control loop at `0.1 s` (`10 Hz`) is plenty fast for human-scale door and lighting changes without overloading the processor.

---

## Author

Built by **Abhay V H** — [GitHub (@notAbhay321)](https://github.com/notAbhay321)
