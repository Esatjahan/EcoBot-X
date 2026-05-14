# EcoBot-X

EcoBot-X is a low-cost IoT-enabled autonomous robotic platform designed for lightweight waste collection and environmental monitoring in semi-structured environments.

The system integrates:

- ESP32-based control
- Autonomous and manual operation modes
- Ultrasonic obstacle avoidance
- IR-based waste detection
- Servo-based pickup mechanism
- Metal detection support
- Soil moisture monitoring
- OLED local status display
- Blynk IoT monitoring and supervision

## Hardware Overview

The prototype was developed using low-cost and widely available components to support reproducibility and campus-scale deployment.

## Approximate Prototype Cost

| Component | Approximate Cost (BDT) |
|---|---:|
| ESP32 Development Board | 700 |
| Motor Driver | 250 |
| DC Motors and Wheels | 700 |
| Servo Motors | 900 |
| Ultrasonic Sensor | 150 |
| IR Sensors | 150 |
| Metal Detection Module | 300 |
| Soil Moisture Sensor | 150 |
| OLED Display | 350 |
| Battery and Power Module | 900 |
| Chassis and Mechanical Parts | 1000 |
| Miscellaneous Components | 400 |
| **Total Approximate Cost** | **5950 BDT** |

## Repository Structure

```text
EcoBot-X/
├── firmware/
│   └── EcoBotX.ino
├── docs/
├── images/
└── README.md


Notes
Users should configure their own WiFi and Blynk credentials.
Sensor thresholds may require recalibration depending on deployment conditions.
Additional circuit diagrams and hardware images may be added in future revisions.
Reproducibility

This repository is provided to support reproducibility of the EcoBot-X prototype presented in the associated research work.

License

MIT License

