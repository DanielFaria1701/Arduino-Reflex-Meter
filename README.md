# Arduino Reflex Meter

An Arduino-based system designed to measure a driver's reaction time and overall alertness level using simulated driving conditions.  
This project uses sensors, a TFT display, potentiometers, and buttons to evaluate response times and provide real-time feedback.  
Based on the project documentation and user GuideLine provided. :contentReference[oaicite:3]{index=3}

---

## Project Overview

The system measures a driver's **reaction time to a sound alert**, simulating real driving conditions using:
- Vehicle speed (potentiometer)
- Steering angle (potentiometer)
- Distance to obstacles (ultrasonic sensor)

The device logs reaction times and displays the alertness level on the TFT screen.  
This prototype was designed as part of a Systems Engineering project. :contentReference[oaicite:4]{index=4}

---

## Hardware Requirements

According to the GuideLine :contentReference[oaicite:5]{index=5}:

- **Arduino Uno**
- **HC-SR04 Ultrasonic Sensor**
- **ILI9341 TFT Display**
- **Buzzer**
- **2× Potentiometers**
- **3× Buttons** (red, green, blue)
- Basic wiring, jumpers, and breadboard

---

## Software Requirements

- **Arduino IDE**
- Libraries:
  - `Adafruit_ILI9341`
  - `Adafruit_GFX`

Upload the provided source code to the Arduino after installing the required libraries.

---

## How It Works

### 1. **Startup**
When powered on, the screen displays:  
*“Program off. Press the red button to start.”* :contentReference[oaicite:6]{index=6}

### 2. **Program Activation**
- Press **red button** → program ON.
- The system monitors:
  - Speed
  - Steering angle
  - Distance to obstacles  
  (as described in page 5 of the report) :contentReference[oaicite:7]{index=7}

The alert sound is only triggered if **safety conditions** are met.

### 3. **Training Mode**
- Press **yellow button** to start a reaction-training session.
- A random sound alert is emitted.
- Press **green button** immediately upon hearing the alert.
- Reaction times are recorded.

### 4. **View Reaction History**
- Press **blue button** to view stored reaction times on screen.

### 5. **Shutdown**
- Press **red button** again to stop the program and return to the initial screen.

---

## Features

- Simulated driving conditions (speed, steering, distance)
- Randomized audio alerts
- Reaction-time measurement
- Alertness evaluation
- On-screen history log
- Simple, intuitive interface
- Training mode for attention improvement

---

## Assembly

Follow the wiring diagram provided in the GuideLine.  
Ensure all sensors and buttons are connected to the pins defined in the source code.  
Use USB power or a stable external supply.

---

## Setup Instructions

1. Connect Arduino to PC.  
2. Open the project code in Arduino IDE.  
3. Install required libraries.  
4. Select correct board and COM port.  
5. Upload.

---

## Project Files

This repository includes:
- **GuideLine.txt** — hardware and usage instructions  
- **Source code** — Arduino program  
- **Wokwi testing files** (if applicable)

---

## 👥 Authors

Daniel Faria  
Francisco Porto

