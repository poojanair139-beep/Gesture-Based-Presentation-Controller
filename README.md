# Gesture-Based Presentation Controller

## Abstract

The Gesture-Based Presentation Controller is a wireless system designed to control presentation slides using hand gestures. The system uses an MPU6500 accelerometer and gyroscope to detect hand movements and an ESP32 to process and transmit the corresponding commands through Wi-Fi.

A Python program running on the computer receives the commands from the ESP32 and uses PyAutoGUI to perform presentation actions such as moving to the next or previous slide, pressing Enter, and zooming in or out. This provides a convenient and touch-free method for controlling presentations.

---

## Objectives

- To develop a wireless presentation control system using hand gestures.
- To use the MPU6500 accelerometer and gyroscope for detecting hand movements.
- To use ESP32 for processing and transmitting gesture commands.
- To control presentation functions through a Python-based computer application.
- To provide a convenient and touch-free alternative to conventional presentation remotes.

---

## System Overview

The system consists of four major stages:

**Hand Gesture → MPU6500 → ESP32 → Wi-Fi → PC Application → Presentation Control**

The MPU6500 senses the movement of the user's hand. The ESP32 processes the sensor information and sends the corresponding command wirelessly to a computer. A Python receiver program then interprets the command and performs the required presentation action using PyAutoGUI.

---

## Block Diagram

The overall system architecture is shown below.

![Block Diagram](blockdiagram.jpeg)

---

## Circuit Diagram

The hardware circuit consists of an ESP32, MPU6500 sensor, two 3.7 V Li-ion batteries, a 7805 voltage regulator, a momentary push button, a green LED, and a 390 Ω resistor.

![Circuit Diagram](circuitdiagram.jpeg)

---

## Hardware Components

### ESP32

ESP32 is used as the main microcontroller of the system. It receives data from the MPU6500, processes the detected movement, and communicates with the computer through Wi-Fi.

### MPU6500

The MPU6500 is an inertial measurement unit containing an accelerometer and gyroscope. It is used to detect the movement and orientation of the hand.

### Li-ion Batteries

Two 3.7 V Li-ion batteries connected in series provide a nominal 7.4 V supply for the system.

### 7805 Voltage Regulator

A 7805 voltage regulator is used to provide a regulated 5 V supply to the circuit.

### Momentary Push Button

The push button is used as part of the power connection of the system.

### Green LED

The LED provides a visual indication when the circuit is powered.

### 390 Ω Resistor

The resistor is connected in series with the LED to limit the current.

---

## Software Components

- Arduino IDE
- Arduino/C++
- Python
- PyAutoGUI
- Python Socket Programming
- Wi-Fi Communication

---

## Working Principle

### Step 1 — Hand Gesture

The user performs a predefined hand movement.

### Step 2 — Motion Sensing

The MPU6500 detects the movement using its accelerometer and gyroscope.

### Step 3 — ESP32 Processing

The ESP32 processes the sensor information and identifies the corresponding command.

### Step 4 — Wireless Communication

The ESP32 communicates with the computer using Wi-Fi.

### Step 5 — Python Receiver

The Python program establishes a socket connection and receives the command from the ESP32.

### Step 6 — Presentation Control

PyAutoGUI converts the received command into a keyboard action, allowing the user to control the presentation.

---

## Gesture Controls

| Command | Presentation Action |
|---|---|
| `NEXT` | Move to the next slide |
| `PREV` | Move to the previous slide |
| `ENTER` | Press Enter |
| `ZOOM_IN` | Zoom in |
| `ZOOM_OUT` | Zoom out |

---

## Python Implementation

The Python receiver uses socket programming to establish communication with the ESP32.

The receiver listens on **port 5000** and waits for a connection from the ESP32.

After receiving a command, the Python program uses **PyAutoGUI** to perform the corresponding keyboard action.

For example:

- `NEXT` → Right Arrow
- `PREV` → Left Arrow
- `ENTER` → Enter
- `ZOOM_IN` → Ctrl + +
- `ZOOM_OUT` → Ctrl + -

---

## Project Files

| File | Description |
|---|---|
| `gesturecontroller.ino` | ESP32 program for gesture detection and communication |
| `receiver.py` | Python program for receiving commands and controlling the presentation |
| `blockdiagram.jpeg` | System block diagram |
| `circuitdiagram.jpeg` | Hardware circuit diagram |
| `project1.jpeg` | Project prototype image |
| `project2.jpeg` | Project prototype image |

---

## Project Prototype

### Prototype Image 1

![Project Prototype 1](project1.jpeg)

### Prototype Image 2

![Project Prototype 2](project2.jpeg)

---

## Applications

- Classroom presentations
- College seminars
- Online presentations
- Business presentations
- Touch-free presentation control
- Interactive demonstrations
- Educational environments

---

## Advantages

- Wireless operation
- Touch-free presentation control
- Compact and portable design
- Multiple presentation control functions
- Low-cost hardware implementation
- Easy interaction with computer-based presentations
- Eliminates the need for a conventional presentation remote

---

## Future Scope

- Addition of more hand gestures
- Improved gesture recognition accuracy
- Integration with additional presentation platforms
- Smaller and more ergonomic hardware design
- Improved battery management
- Addition of multimedia control functions
- Control of other computer applications using gestures

---

## Technologies Used

**Microcontroller:** ESP32

**Motion Sensor:** MPU6500

**Communication:** Wi-Fi

**Programming:** Arduino/C++ and Python

**Python Library:** PyAutoGUI

**Interface:** Socket Communication

---

## Project Status

Prototype developed and tested as a wireless gesture-based presentation controller.

---

## Authors

Developed as an academic project in Electronics and Communication Engineering.
