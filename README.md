# Smart Environment Monitoring and Safety System

**A Four-Arduino Environmental Monitoring and Safety System Using I2C Communication**

![Arduino](https://img.shields.io/badge/Platform-Arduino_Uno-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Communication](https://img.shields.io/badge/Communication-I2C-blue)
![Project](https://img.shields.io/badge/Project-Embedded_Systems-orange)

## Table of Contents

- [Features](#features)
- [Contributors](#contributors)
- [Project Overview](#project-overview)
- [System Architecture](#system-architecture)
- [Hardware and Technologies](#hardware-and-technologies)
- [Installation and Setup](#installation-and-setup)
- [How to Use](#how-to-use)
- [Project Outcomes](#project-outcomes)
- [Challenges and Reflections](#challenges-and-reflections)
- [Acknowledgments](#acknowledgments)
- [License](#license)

---

## Features

- **Multi-Arduino Architecture:** Four Arduino Uno boards work together to collect and process environmental information.
- **I2C Communication:** A central Arduino communicates with three peripheral Arduino boards to retrieve sensor readings.
- **Temperature and Humidity Monitoring:** Tracks environmental temperature and humidity levels.
- **Air Quality Monitoring:** Uses a carbon monoxide sensor to monitor potentially unsafe air conditions.
- **Light Intensity Detection:** Uses photoresistors to measure surrounding light levels.
- **Ultrasonic Proximity Detection:** Measures the distance of nearby objects and activates an audible alarm when an object approaches within 5 cm.
- **Visual Warning Indicators:** LEDs communicate different environmental warning conditions.
- **LCD Interface:** Displays collected sensor readings in real time.
- **Interactive Controls:** Pushbuttons allow users to cycle through different sensor readings, while a potentiometer adjusts LCD contrast.

## Contributors

This project was developed collaboratively by four UIC Computer Science students.

| Team Member | Contribution |
|---|---|
| Turbayar Zorig | [Add individual responsibilities] |
| Justin Agushi | [Add individual responsibilities] |
| Troy Moltumyr | [Add individual responsibilities] |
| Andrew Russ | [Add individual responsibilities] |

*Individual contributions should be updated to accurately reflect each member's work.*

## Project Overview

The Smart Environment Monitoring and Safety System is an embedded systems project designed to monitor environmental conditions and provide immediate feedback when potentially unsafe situations are detected.

The system uses four Arduino Uno boards connected through I2C communication. Each board is responsible for a different part of the monitoring process, allowing multiple sensors to operate simultaneously without relying on a single microcontroller to handle every task.

A central Arduino collects information from the other three boards and presents the readings on an LCD screen. Depending on the detected conditions, the system can also activate LEDs or an audible buzzer to notify users of potential hazards.

### How It Works

1. **Collect:** Individual Arduino boards gather information from their connected environmental sensors.
2. **Communicate:** The peripheral boards transmit their sensor readings to the central Arduino using I2C.
3. **Process:** The system evaluates sensor readings against predefined thresholds.
4. **Alert:** LEDs and a buzzer provide visual and audible warnings when certain conditions are detected.
5. **Display:** Users can interact with the LCD to view different environmental measurements.

The goal was to combine multiple independent sensor systems into one coordinated monitoring solution.

## System Architecture

The project uses a master-and-slave architecture, with Arduino 1 serving as the central controller and Arduinos 2, 3, and 4 acting as peripheral devices.

### Arduino 1 – Central Controller

- Receives sensor information from the other Arduino boards.
- Manages communication through the I2C bus.
- Displays environmental readings on a 16x2 LCD.
- Uses pushbuttons to cycle between different information displays.
- Includes a potentiometer to adjust LCD contrast.

### Arduino 2 – Ultrasonic Proximity Detection

- Uses an ultrasonic sensor to measure the distance of nearby objects.
- Sends distance readings to the central controller.
- Activates a buzzer when an object is detected within 5 cm.
- Provides an additional proximity warning system.

### Arduino 3 – Environmental Monitoring

- Collects temperature and humidity readings.
- Uses photoresistors to monitor light intensity.
- Sends collected sensor information to the central controller.
- Uses LEDs to indicate environmental conditions.

### Arduino 4 – Air Quality Monitoring

- Uses a carbon monoxide sensor to monitor air quality.
- Sends carbon monoxide readings to the central controller.
- Activates visual warning indicators when configured safety thresholds are exceeded.

### Communication Between Boards

The four Arduino boards share an I2C communication bus using:

- A4 – SDA (Serial Data)
- A5 – SCL (Serial Clock)
- 5V – Power
- GND – Ground

Arduino 1 acts as the master controller, while the remaining boards operate as I2C peripherals.

## Hardware and Technologies

**Hardware**
- 4x Arduino Uno R3
- Ultrasonic distance sensor
- Temperature and humidity sensor
- Carbon monoxide sensor
- Photoresistors
- 16x2 LCD display
- Pushbuttons
- Potentiometer
- LEDs
- Passive buzzer
- Breadboards and jumper wires
- Appropriate resistors

**Software and Technologies**
- C++ (Arduino)
- Arduino IDE
- I2C communication protocol
- Analog and digital sensor interfacing
- Embedded systems programming


### System Wiring and Architecture

![System Wiring Diagram](docs/wiring_diagram.png)

*Figure 1: Hardware connections and I2C communication between the four Arduino boards.*

### Individual Components

Add photographs showing the individual Arduino boards and their connected sensors.

| Component | Description |
|---|---|
| Arduino 1 | Central controller and LCD interface |
| Arduino 2 | Ultrasonic sensor and buzzer |
| Arduino 3 | Temperature, humidity, and light monitoring |
| Arduino 4 | Carbon monoxide monitoring |

## Installation and Setup

### Requirements

Before assembling the project, make sure you have:

- Four Arduino Uno boards.
- The sensors and output devices listed in the Hardware section.
- Arduino IDE installed.
- USB cables for programming and powering the boards.
- Jumper wires and breadboards.

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR-USERNAME/smart-environment-monitoring-system.git
```

Navigate into the project directory:

```bash
cd smart-environment-monitoring-system
```

### 2. Open the Arduino Source Files

Open the Arduino IDE and load each `.ino` file from its corresponding directory under `src/`.

### 3. Configure the Arduino Boards

Connect each Arduino individually to your computer and upload its corresponding program.

| Arduino | Source Directory | Responsibility |
|---|---|---|
| Arduino 1 | `src/arduino1_controller/` | Central controller |
| Arduino 2 | `src/arduino2_ultrasonic/` | Proximity detection |
| Arduino 3 | `src/arduino3_environment/` | Environmental monitoring |
| Arduino 4 | `src/arduino4_air_quality/` | Air quality monitoring |

Make sure the correct board and serial port are selected in the Arduino IDE.

### 4. Connect the I2C Communication Bus

Connect the boards using the shared I2C lines:

```text
Arduino 1       Arduino 2       Arduino 3       Arduino 4

A4 (SDA)  ------ A4 (SDA) ------ A4 (SDA) ------ A4 (SDA)
A5 (SCL)  ------ A5 (SCL) ------ A5 (SCL) ------ A5 (SCL)
GND       ------ GND       ------ GND       ------ GND
```

Connect the appropriate power lines and ensure all boards share a common ground.

Refer to the wiring diagrams in the `docs/` directory for the complete hardware configuration.

### 5. Power On the System

Power the peripheral Arduino boards first, followed by the central controller. Verify that the LCD displays the incoming sensor readings.

**Important:** The boards should be powered individually or through an appropriate shared power arrangement. Do not assume that one Arduino's USB connection can safely power all four boards.

## How to Use

Once the system is assembled and powered:

1. Observe the LCD screen on Arduino 1 to view incoming sensor readings.
2. Press the pushbutton to cycle between temperature, humidity, carbon monoxide, light intensity, and distance readings.
3. Bring an object within 5 cm of the ultrasonic sensor to activate the buzzer.
4. Observe the LEDs as environmental readings cross their configured warning thresholds.
5. Remove the object or return environmental conditions to the configured safe ranges to clear the corresponding alerts.

**Safety Notice:** This project is an educational prototype and is not a certified carbon monoxide detector or replacement for commercial safety equipment. Always use certified alarms for actual safety monitoring.

## Project Outcomes

The completed project demonstrates how multiple microcontrollers can coordinate to collect environmental data and provide meaningful feedback.

By distributing responsibilities across four Arduino boards, we created a modular system capable of monitoring several environmental conditions simultaneously.

The project also demonstrates practical applications of:

- Embedded C++ programming.
- I2C master-peripheral communication.
- Hardware and sensor integration.
- Real-time data collection.
- Threshold-based alert systems.
- LCD interfaces and user interaction.
- Collaborative hardware and software development.

## Challenges and Reflections

One of the main challenges of this project was coordinating communication between multiple Arduino boards. Instead of having one Arduino perform every task, we needed to ensure that each board could independently collect information and communicate its readings to the central controller. We selected I2C because it allows multiple devices to communicate through a shared data and clock bus. This reduced the number of communication connections required and made the overall architecture easier to expand.

Another challenge was integrating different types of sensors and output devices into one coordinated system. Each sensor produces information differently, requiring the system to interpret readings and determine when warnings should be activated. Dividing the project into separate Arduino responsibilities also made development and debugging more manageable. Individual components could be tested independently before being integrated into the complete system.

Overall, this project provided hands-on experience with hardware communication, embedded programming, and designing a system composed of multiple interconnected devices.

