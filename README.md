# Light-Tracking Turret

An Arduino Uno project implementing a light-tracking turret.
The system uses two photoresistors (LDRs) in a differential voltage-divider configuration to detect light direction and a servo motor (SG90) to align the turret with the light source.

## Key Features & Architecture
* **Platform:** Arduino Uno developed with VS Code and PlatformIO.
* **Non-blocking timing:** Uses `millis()` instead of `delay()` for responsive and fixed-interval sampling.

## Hardware Pinout (Current Setup)

| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Left Photoresistor (LDR) | `A0` | Voltage divider with 10 kΩ resistor to GND |
| Right Photoresistor (LDR) | `A1` | Voltage divider with 10 kΩ resistor to GND |
| SG90 Servo Motor (Signal) | `D9` | Software-constrained to 15°-165°; powered via 5V and GND |

## Wiring & Schematic

### Breadboard Layout
![Breadboard Wiring](hardware/breadboard_wiring.png)

### Electrical Schematic
![Circuit Schematic](hardware/schematic.png)