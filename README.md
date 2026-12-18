
# Smart Parking Assistant using Arduino Uno

A real-time ultrasonic distance monitoring and parking alert system built using Arduino Uno, HC-SR04, a 16×2 LCD, and a piezo buzzer.

The system measures the distance between a vehicle and a nearby obstacle, displays the measured distance on an LCD, and generates audio warnings based on proximity. The objective is to implement a simple, low-cost parking assistance system using basic embedded hardware and sensor interfacing.

## Overview

Parking in confined spaces often requires accurate distance estimation and timely feedback to avoid collisions. This project implements a basic parking assistance mechanism using ultrasonic sensing and threshold-based alert generation.

The HC-SR04 measures the distance to an obstacle by transmitting an ultrasonic pulse and calculating the time taken for its echo to return. The Arduino processes the measured pulse duration, calculates the distance, and updates the LCD and buzzer accordingly.

The complete circuit was designed and tested using Autodesk Tinkercad Circuits.

## System Architecture

```text
       HC-SR04 Ultrasonic Sensor
                  |
                  | Echo / Trigger
                  |
             Arduino Uno
                  |
         +--------+--------+
         |                 |
         |                 |
      16x2 LCD          Piezo Buzzer
   Distance Display    Audio Warning
```

## Hardware Components

| Component | Specification / Purpose |
|---|---|
| Arduino Uno R3 | ATmega328P-based microcontroller |
| HC-SR04 | Ultrasonic distance measurement |
| 16×2 LCD | Character-based visual interface |
| Piezo Buzzer | Audio alert generation |
| 10kΩ Potentiometer | LCD contrast adjustment |
| 220Ω Resistor | LCD backlight current limiting |
| Breadboard | Prototyping and circuit assembly |
| Jumper Wires | Electrical interconnections |

## Working Principle

The HC-SR04 generates an ultrasonic burst when its TRIG pin receives a short HIGH pulse. The ECHO pin remains HIGH for the duration required for the transmitted sound wave to travel to an obstacle and return.

The Arduino measures the echo duration using `pulseIn()` and calculates the distance based on the approximate speed of sound in air.

The distance is calculated as:

\[
d = \frac{t \times 0.0343}{2}
\]

Where:

- \(d\) = Distance in centimetres
- \(t\) = Echo pulse duration in microseconds
- \(0.0343\) = Approximate speed of sound in cm/µs
- Division by 2 accounts for the round-trip propagation time

The measured distance is displayed on the LCD. A threshold-based control mechanism determines the corresponding parking alert.

## Alert Logic

| Distance Range | Condition | Buzzer Response |
|---|---|---|
| > 100 cm | SAFE | OFF |
| 51–100 cm | SLOW | Intermittent low-frequency tone |
| 21–50 cm | WARNING | Faster intermittent tone |
| ≤ 20 cm | STOP | Continuous high-frequency tone |

The alert thresholds can be modified in the Arduino sketch depending on the required parking clearance.

## Software Implementation

The firmware is developed using Arduino IDE and Embedded C++.

The program performs the following operations:

1. Initializes the ultrasonic sensor, LCD, buzzer, and serial interface.
2. Generates a trigger pulse for ultrasonic measurement.
3. Reads the echo pulse duration.
4. Calculates the obstacle distance.
5. Displays the distance and status on the LCD.
6. Generates the corresponding buzzer alert.
7. Repeats the measurement cycle continuously.

The LCD is interfaced using the `LiquidCrystal` library in 4-bit communication mode to reduce GPIO usage.



##Stimulation Circuit
https://www.tinkercad.com/things/aXaNjfmLp3n/editel?returnTo=%2Fdashboard&sharecode=yHNEZva--A9FA1wNjYrduM-lPCl6-eZPcHvjBpulq90


## Simulation

The complete circuit is implemented in Autodesk Tinkercad Circuits.

Simulation is used to verify sensor response, LCD output, and buzzer operation under different obstacle distances before physical hardware implementation.

## Limitations

- Distance measurement depends on the reflective properties and orientation of the obstacle.
- Ultrasonic sensing may be affected by environmental conditions and sensor placement.
- The alert mechanism uses fixed distance thresholds rather than adaptive control.
- The current implementation is a prototype and is not intended to replace automotive-grade parking assistance systems.

## Future Scope

Potential extensions include:

- Multi-sensor distance measurement for wider obstacle coverage.
- Adaptive buzzer frequency based on distance.
- Wireless monitoring using ESP32 or Bluetooth modules.
- IoT-based parking status monitoring.
- Integration with automated parking slot detection systems.

## Repository Structure

```text
Smart-Parking-Assistant/
│
├── SmartParkingAssistant.ino
├── circuit/
│   └── smart_parking_circuit.png
├── README.md
└── LICENSE
```

## Author

**Srijita Patra**

B.Tech | Electronics & Communication Engineering

Interests: Embedded Systems, Robotics, IoT, and Intelligent Hardware Design.

---

A practical implementation of ultrasonic sensing, GPIO interfacing, and real-time embedded control.
