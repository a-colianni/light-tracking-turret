# Closed-Loop Light-Tracking Turret

An Arduino Uno project implementing a closed-loop light-tracking turret.
The system uses two photoresistors (LDRs) in a differential voltage-divider configuration to detect light direction and a servo motor (SG90) to align the turret with the light source.
A manual mode is also available, in which the turret is controlled by an analog joystick.
A 16x2 I2C LCD display shows the light error (in `AUTO` mode) or the servo angle (in `MANUAL` mode)

## Key Features & Software Architecture
* **Platform:** Arduino Uno developed with VS Code and PlatformIO.
* **Non-blocking timing:** Uses `millis()` instead of `delay()` to run two independent tasks: a fixed `30 ms` control/sampling loop and a `200 ms` LCD refresh cycle.
* **Dual Operating Modes (`AUTO` / `MANUAL`):** A state machine toggles between autonomous light tracking and manual joystick control on a button-press detection, with sampling interval debouncing.
* **Sensor Abstraction (`sensors`):** Reads dual LDR voltage dividers and computes the differential light error (`right - left`) with a configurable deadband (`LIGHT_ERROR_GUARDBAND`) to suppress sensor noise.
* **Reusable PID Controller (`PIDController`):** Dedicated C++ class implementing proportional, integral and derivative control.
* **Servo Control Module (`turret_servo`):** Wraps the SG90 servo with software angle limits (`15°` - `165°`), closed-loop PID correction in `AUTO` mode and deadband-filtered joystick velocity control in `MANUAL` mode.
* **Analog Joystick Module (`analog_joystick`):** Encapsulates joystick X-axis acquisition and active-low push-button reading (`INPUT_PULLUP`).
* **I2C LCD Display Module (`lcd_display`):** Drives a 16x2 I2C LCD (`0x27`) using `snprintf()` fixed buffers to avoid flicker. Line 1 shows the active mode; Line 2 shows the live light error in `AUTO` mode or the servo angle in `MANUAL` mode.

## Hardware Pinout (Current Setup)

| Component | Arduino Pin | Notes |
| :--- | :---: | :--- |
| Left Photoresistor (LDR) | `A0` | Voltage divider with 10 kΩ resistor to GND |
| Right Photoresistor (LDR) | `A1` | Voltage divider with 10 kΩ resistor to GND |
| SG90 Servo Motor (Signal) | `D9` | Software-constrained to 15°-165°; powered via 5V and GND |
| Analog Joystick (X-Axis / `VRx`) | `A2` | Analog input (`0`-`1023`, centered at ~`512`) |
| Analog Joystick (Button / `SW`) | `D2` | Configured as `INPUT_PULLUP` (active low) |
| 16x2 LCD Display (I2C `SDA`) | `A4` | Hardware I2C data line (address `0x27`) |
| 16x2 LCD Display (I2C `SCL`) | `A5` | Hardware I2C clock line |

## Wiring & Schematic

### Breadboard Layout
![Breadboard Wiring](hardware/breadboard_wiring.png)

**Notes:** 
- In the physical assembly, both LDRs are mounted on the SG90 servo horn so that they rotate with the turret.
- In the wiring diagram, the joystick module is represented using a 10 kΩ potentiometer (`VRx`) and a push-button (`SW`).

### Electrical Schematic
![Circuit Schematic](hardware/schematic.png)