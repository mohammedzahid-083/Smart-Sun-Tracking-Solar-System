# Smart Sun Tracking Solar System

Dual-axis automatic sun tracking solar system developed as part of the **VTU Project-Based Learning Skill Lab** at **Gopalan College of Engineering and Management (GCEM), Bengaluru** (Department of Computer Science and Engineering, Academic Year 2026–2027).

## Project Objective

Fixed solar photovoltaic (PV) panels lose energy capture as the sun changes position in both azimuth (horizontal) and elevation (vertical) throughout the day. This project uses an **ESP32** microcontroller, **four LDR light sensors**, and **two positional servo motors** to continuously sense directional differences in light intensity and orient the solar panel toward the stronger light source within safe software-enforced angular limits.

## Team Members

| USN | Name |
| :--- | :--- |
| `1GD25CS083` | MOHAMMED ZAHID |
| `1GD25CS126` | SAMIULLA |
| `1GD25CS032` | GOKUL SINGH N |
| `1GD24CS010` | BK SHREYAS |

- **Guide:** JAYKUMAR, Assistant Professor, Department of CSE
- **University:** Visvesvaraya Technological University (VTU)

## Components & Tools Used

- **Microcontroller:** ESP32 (`ESP-WROOM-32` DevKit)
- **Light Sensors:** 4 × Light Dependent Resistors (LDRs)
- **Actuators:** 2 × Positional micro servo motors (`SG90` 9g) for horizontal and vertical axes
- **Solar Module:** Compact solar photovoltaic (PV) panel *(electrical rating not specified)*
- **Circuit & ICs:** Directly connected circuit arrangement (no PCB used) including `10 kΩ` resistors, `TDA2822` 8-pin DIP IC (in 8-pin socket), and associated connecting components *(exact pin-level role of the IC in the updated ESP32 setup is kept unassumed pending bench verification)*
- **Power Supply:** `ICR-14500` `600 mAh` `3.7 V` Li-ion cell, `TP4056` USB-C charging module, and rocker ON/OFF switch
- **Structure & Wiring:** PVC pipe vertical column, pan-tilt mount, wooden base, and jumper wires
- **Software Tool:** Arduino IDE with the `<ESP32Servo.h>` library and `115200` baud Serial Monitor

## ESP32-Based System Architecture

```text
Sunlight
   │
   ▼
4-LDR Sensor Array ──► Direct Circuit / IC Connections ──► ESP32 Microcontroller
                                                             │  (SAR ADC + Averaging + tol = 50)
                                                             ├──► Horizontal Servo (10°–170°)
                                                             └──► Vertical Servo   (20°–160°)
                                                                       │
                                                                       ▼
                                                                 Solar PV Panel
                                                         (Updated Sensor Alignment Feedback)
```

- **Four LDR Sensors:** Detect light intensity from opposing directions (`TOP_LEFT`, `TOP_RIGHT`, `BOTTOM_LEFT`, `BOTTOM_RIGHT` in software) so the ESP32 can compare top vs. bottom and left vs. right illumination.
- **Two Servo Motors:** One servo controls **horizontal (azimuth)** alignment (`10°` to `170°`), and the second controls **vertical (elevation/tilt)** alignment (`20°` to `160°`).
- **Directly Connected Circuit:** Components and ICs are wired directly using jumper wires; no PCB was designed or fabricated.

## Software Pin Definitions (Source Code)

| Signal | ESP32 GPIO | Purpose |
| :--- | :---: | :--- |
| `TOP_LEFT` | `32` | Analog LDR input (ADC1) |
| `TOP_RIGHT` | `33` | Analog LDR input (ADC1) |
| `BOTTOM_LEFT` | `34` | Analog LDR input (ADC1) |
| `BOTTOM_RIGHT` | `35` | Analog LDR input (ADC1) |
| `HORIZONTAL_SERVO_PIN` | `18` | Horizontal servo PWM (`50 Hz`, `500–2400 µs`) |
| `VERTICAL_SERVO_PIN` | `19` | Vertical servo PWM (`50 Hz`, `500–2400 µs`) |

## Working Principle & Operation

1. **Initialization (`setup()`):** Starts Serial communication at `115200` baud, configures both servos to `50 Hz` (`500–2400 µs` pulse range) using `ESP32Servo`, and moves both axes to the neutral center position `(90°, 90°)`.
2. **Analog Sampling (`loop()`):** Reads all four LDR channels using `analogRead()`.
3. **Directional Averaging:** Computes `topAverage`, `bottomAverage`, `leftAverage`, and `rightAverage`.
4. **Difference & Deadband Check:** Computes `verticalDifference = topAverage - bottomAverage` and `horizontalDifference = leftAverage - rightAverage`, comparing each absolute difference against `tolerance = 50` to suppress jitter under minor light fluctuations.
5. **Bounded Stepping:** Adjusts `horizontalPosition` (`10°–170°`) and `verticalPosition` (`20°–160°`) in `1°` steps (`stepSize = 1`) via `constrain()` and writes the updated angles to the servos.
6. **Telemetry & Loop Delay:** Prints all four LDR values and both servo angles over Serial (`115200` baud), waits `100 ms`, and repeats continuously.

## Repository Structure

```text
Smart-Sun-Tracking-Solar-System/
├── README.md
├── .gitignore
└── src/
    └── smart_sun_tracking_solar_system/
        └── smart_sun_tracking_solar_system.ino
```

## How to Build & Upload (Arduino IDE)

1. Open **Arduino IDE** and install the **ESP32** board support package and the **ESP32Servo** library.
2. Open `src/smart_sun_tracking_solar_system/smart_sun_tracking_solar_system.ino`.
3. Select your **ESP32** board and COM port, then click **Upload**.
4. Open the **Serial Monitor** at **`115200` baud** to view real-time LDR readings and servo angles.

## Hardware–Software Verification Note

The source code in this repository matches **Appendix B** of the Skill Lab report verbatim. Before closed-loop outdoor operation, verify on the live hardware:
- Physical wire-to-GPIO continuity matches GPIOs `32–35` (LDRs) and `18–19` (servos).
- Sensor-circuit polarity (brighter light increases vs. decreases `analogRead()` values) and physical LDR placement align with the quadrant averaging and servo step directions (`+=` / `-=`).
- Live ESP32 Serial Monitor test logs and quantitative output measurements are not fabricated or claimed here and remain pending bench documentation.
