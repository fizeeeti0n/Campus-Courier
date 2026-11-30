# CampusCourier: An Autonomous Indoor Delivery Robot for University Laboratories

**Course:** CSE 438: Robotics Lab (Spring 2026)  
**Institution:** Department of Computer Science and Engineering, University of Asia Pacific (UAP)  
**Supervised By:** Dr. Nazmun Nahid, Assistant Professor, Dept. of CSE, UAP  

---

Project demo video: https://drive.google.com/file/d/1dnfzHVIHKYAXpMDj2J-6MUq7AQGL4oUF/view?usp=sharing

## Overview

**CampusCourier** is a low-cost autonomous indoor delivery robot designed to automate the repetitive transportation of documents, electronic components, hand tools, and laboratory samples between rooms in university buildings. Built on a differential-drive acrylic chassis powered by an **Arduino Uno R3**, the robot follows designated corridor guide lines using a 5-channel infrared (IR) reflectance array with Proportional-Derivative (PD) steering control and halts safely when an **HC-SR04** ultrasonic sensor detects obstacles ahead.

---

## Key Features

- **Priority-Driven Embedded Control Loop:** Ultrasonic collision checking executes every $100\text{ ms}$ ahead of line-tracking routines, immediately stopping the robot if an obstacle is detected within $15\text{ cm}$.
- **PD Line-Following Control:** Uses weighted IR sensor readings ($w = [-4, -2, 0, +2, +4]$) and tuned gains ($K_p = 10.0$, $K_d = 15.0$) for smooth trajectory correction and damped oscillation.
- **Line-Loss Recovery & Junction Handling:** Automatically pivots toward the last seen line direction (`lastError`) when the track is lost and drives straight across wide markers/junctions when all 5 sensors detect the line.
- **Onboard Courier Compartment:** Dedicated payload box mounted on the upper deck for carrying lightweight laboratory items.
- **Budget-Conscious Design:** Engineered completely with accessible off-the-shelf hardware totaling **3,000 BDT**.

---

## Hardware Architecture & Pin Mapping

### Pin Configuration (`campus-courier.ino`)

| Subsystem | Arduino Uno R3 Pin(s) | Function |
| :--- | :--- | :--- |
| **IR Sensor Array (S1–S5)** | `A0, A1, A2, A3, A4` | Left-to-right floor line reflectance inputs (`S1` far left to `S5` far right) |
| **Ultrasonic Sensor (HC-SR04)** | `D3` (Trig), `D2` (Echo) | Forward distance measurement ($15\text{ cm}$ obstacle stop threshold) |
| **Right Motor Channel (L298N)** | `D11` (`ENA`), `D10` (`IN1`), `D9` (`IN2`) | PWM speed control and direction |
| **Left Motor Channel (L298N)** | `D6` (`ENB`), `D8` (`IN3`), `D7` (`IN4`) | PWM speed control and direction |

### Bill of Materials & Project Budget

| Item | Qty | Unit Cost (BDT) | Total (BDT) |
| :--- | :---: | :---: | :---: |
| Arduino Uno R3 | 1 | 920 | 920 |
| 5-channel IR line sensor array | 1 | 310 | 310 |
| HC-SR04 ultrasonic sensor | 1 | 140 | 140 |
| L298N motor driver | 1 | 195 | 195 |
| DC motors with wheels | 2 | 125 | 250 |
| Acrylic chassis kit | 1 | 400 | 400 |
| 18650 Li-ion cells, holder, charger | 1 set | 380 | 380 |
| Buck converter | 1 | 100 | 100 |
| Jumper wires | 1 set | 120 | 120 |
| **Total** | | | **3,000** |

*(Note: Miscellaneous fasteners, switch, and courier box housing were sourced from existing lab/personal supplies to keep total expenditure within 3,000 BDT.)*

---

## Repository Structure

```text
CampusCourier/
├── campus-courier.ino              # Arduino C/C++ firmware (PD line following + ultrasonic stop)
├── CampusCourier_Final_Report.tex  # Final CSE 438 lab project LaTeX report
├── Delivery_Robot_Survey.pdf       # Survey 1: Pre-design user needs questionnaire
├── presentations/                  # Individual defense slide decks
└── README.md                       # Project documentation
```

---

## Getting Started

1. **Hardware Setup:** Wire the 5-channel IR array, HC-SR04 ultrasonic sensor, L298N motor driver, buck converter, and 18650 battery pack according to the pin mapping table above.
2. **Firmware Upload:**
   - Open `campus-courier.ino` in the **Arduino IDE**.
   - Select **Board:** `Arduino Uno` and the corresponding serial port.
   - Verify `LINE_IS_HIGH` (`true` for black line returning `HIGH`, `false` if inverted) and upload the sketch.
3. **Calibration:**
   - Adjust `baseSpeed` (`120`), `Kp` (`10.0`), and `Kd` (`15.0`) if running on surfaces with different friction or track curvature.
   - Set `DEBUG_SERIAL = true` temporarily to inspect live 5-bit sensor readings at `9600` baud.

---

## Team Contributions

- **Ahanaf Shahriar Nafiz (ID: 23101110):**
  - Conducted the literature review on indoor autonomous delivery robots and line-guided navigation methods.
  - Defined the problem statement, core concept, and line-following + ultrasonic obstacle avoidance architecture.
  - Wrote the Arduino firmware in C/C++, implementing weighted IR scanning, PD steering control, PWM speed limiting, line-loss search, and priority ultrasonic obstacle checking, and integrated all modules into a unified control loop.

- **Rutaiba Islam Arpa (ID: 23101107):**
  - Built the physical prototype, including the acrylic chassis assembly, DC motors, and onboard courier box.
  - Wired and integrated the hardware subsystems (Arduino Uno R3, L298N motor driver, buck converter, battery pack, ultrasonic sensor, and IR line sensor array).
  - Conducted user-needs interviews with 5 university laboratory participants to identify target items, key features, and operational concerns, mapping those findings to the hardware design.
