# Autonomous IR Flame Tracking and Directional Water Suppression System

> An Arduino-based system that autonomously detects and tracks flames via IR sensing, locks a servo-driven nozzle to the flame's position, and activates a water pump for targeted suppression — minimizing collateral damage over conventional sprinklers.

**Event:** Electroutsav 2025 · SENSE Department, VIT Vellore · 8th November 2025  
**Project ID:** `25EUSBT2040HW` | **Subject:** BECE409E – Sensors Technology

---

## Team

| Name | Reg. No. |
|------|----------|
| Febin A S | 24BEC0394 |
| Aswin Menon | 24BEC0525 |
| Nidhi Ann Sijo | 24BEC0407 |
| Sreshta Prasad | 24BEC0272 |
| Abhikesh R | 24BEC0151 |

**Guide:** Dr. Zachariah C Alex, Professor (Higher Academic Grade), SENSE

---

## Demo & Event Photos

<table>
  <tr>
    <td align="center"><img src="media/event-photos/team_photo.jpeg" width="420"/><br/><sub>Team with prototype — Electroutsav 2025</sub></td>
    <td align="center"><img src="media/project-photos/hardware_setup.jpeg" width="280"/><br/><sub>Hardware setup at VIT Vellore lab (08/11/2025)</sub></td>
  </tr>
</table>

---

## Problem Statement

Traditional fire safety systems lack quick, targeted suppression. Standard sprinkler systems cause extensive collateral water damage and do not offer directional control. This project addresses the gap by building an affordable, localized, directional flame detection and suppression prototype.

---

## Objectives

1. Design a self-contained robotic platform that autonomously detects fire and maneuvers a suppression nozzle.
2. Achieve ≥90% accuracy in directing the water spray onto the flame target within **5 seconds** of detection.
3. Implement an active feedback control loop for continuous, accurate nozzle alignment during suppression.

---

## Hardware

| Component | Role |
|-----------|------|
| Arduino Nano (UNO R4 Minima) | Main microcontroller |
| IR Flame Sensor | Detects flame presence (active-LOW, digital) |
| Servo Motor × 2 | Pan (scan) + Nozzle (aim) |
| Relay Module | Switches the water pump ON/OFF |
| DC Water Pump | Suppression actuator |
| External DC Power Supply | Powers all components |

### Pin Map

| Pin | Component |
|-----|-----------|
| D11 | Flame Sensor (digital) |
| D9  | Scanning Servo |
| D10 | Nozzle/Fan Servo |
| D8  | Relay (Pump) |

---

## System Architecture

```
[IR Flame Sensor]
       │ digital read (active-LOW)
       ▼
[Arduino Nano / UNO R4 Minima]
  ├─ Scanning Servo (D9)  ──► sweeps PAN_MIN(20°) ↔ PAN_MAX(160°)
  ├─ Nozzle Servo  (D10)  ──► locks to flame angle on detection
  └─ Relay         (D8)   ──► energises DC Water Pump
```

**Control flow:**
- **Scanning state:** servo sweeps back and forth; pump is OFF.
- **Tracking state:** flame detected → nozzle servo moves to that angle → relay ON → pump fires water.
- Returns to scanning when flame is no longer detected.

---

## Software

- **Language:** C++ (Arduino)
- **IDE:** Arduino IDE
- **Library:** `Servo.h` (built-in)

### Key Parameters

```cpp
const int PAN_MIN = 20;   // degrees
const int PAN_MAX = 160;  // degrees
```

---

## How to Run

1. Clone this repo.
2. Open `src/fire_extinguisher.ino` in Arduino IDE.
3. Connect hardware as per the pin map above.
4. Select your board (Arduino Nano / UNO R4 Minima) and COM port.
5. Upload the sketch.
6. Open Serial Monitor at **115200 baud** to view debug output.

---

## Results

| Metric | Result |
|--------|--------|
| Detection latency | 1–2 seconds |
| Tracking accuracy | Consistent across full test sweep |
| Feedback loop improvement | Significant precision gain over open-loop |

**Limitation:** Limited pump range makes this a small-scale prototype only. A clear line-of-sight to the flame is required.

---

## Repository Structure

```
fire-extinguisher-robot/
├── src/
│   └── fire_extinguisher.ino        ← Arduino sketch
├── docs/
│   └── Fire_extinguisher_FINAL.pptx ← Project presentation
├── media/
│   ├── event-photos/
│   │   └── team_photo.jpeg          ← Team at Electroutsav 2025
│   └── project-photos/
│       └── hardware_setup.jpeg      ← Hardware build at VIT lab
└── README.md
```

---

## License

Developed for academic purposes at VIT Vellore under BECE409E – Sensors Technology.
