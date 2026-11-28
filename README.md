# Smart Environment Monitoring and Safety System

## Table of Contents

- [Contributors](#contributors)
- [Project Overview](#project-overview)
- [System Architecture](#system-architecture)
- [Hardware and Technologies](#hardware-and-technologies)
- [Installation and Setup](#installation-and-setup)
- [How to Use](#how-to-use)
- [Challenges and Reflections](#challenges-and-reflections)

---

## Contributors

This project was developed collaboratively by four UIC Computer Science students.

| Team Member | Contribution |
|---|---|
| Turbayar Zorig | Air Quality Aruino |
| Justin Agushi | Controller Arduino |
| Troy Moltumyr | Temperature Arduino |
| Andrew Russ | Ultrasonic Arduino |

## Project Overview

The Smart Environment Monitoring and Safety System is an embedded systems project designed to monitor environmental conditions and provide immediate feedback when potentially unsafe situations are detected.

The system uses four Arduino Uno boards connected through I2C communication. Each board is responsible for a different part of the monitoring process, allowing multiple sensors to operate simultaneously without relying on a single microcontroller to handle every task.

A central Arduino collects information from the other three boards and presents the readings on an LCD screen. Depending on the detected conditions, the system can also activate LEDs or an audible buzzer to notify users of potential hazards.

### How It Works

The individual Arduino boards gather information from their connected environmental sensors. The peripheral boards transmit their sensor readings to the central Arduino using I2C. The system evaluates sensor readings against predefined thresholds. LEDs and a buzzer provide visual and audible warnings when certain conditions are detected. Users can interact with the LCD on the main Arduino to view different environmental measurements.

## System Architecture

The project uses a master-and-slave architecture, with Arduino 1 serving as the central controller and Arduinos 2, 3, and 4 acting as peripheral devices.

### Arduino 1: Central Controller

- Receives sensor information from the other Arduino boards.
- Manages communication through the I2C bus.
- Displays environmental readings on a 16x2 LCD.
- Uses pushbuttons to cycle between different information displays.

### Arduino 2: Ultrasonic Proximity Detection

- Uses an ultrasonic sensor to measure the distance of nearby objects.
- Sends distance readings to the central controller.
- Activates a buzzer when an object is detected within 5 cm.
- Provides an additional proximity warning system.

### Arduino 3: Temp and Humidity Monitoring

- Collects temperature and humidity readings.
- Uses photoresistors to monitor light intensity.
- Sends collected sensor information to the central controller.
- Uses LEDs to indicate environmental conditions.

### Arduino 4: Air Quality Monitoring

- Uses a carbon monoxide sensor to monitor air quality.
- Sends carbon monoxide readings to the central controller.
- Activates visual warning indicators when configured safety thresholds are exceeded.

### Communication Between Boards

The four Arduino boards share an I2C communication bus using:

- A4: SDA (Serial Data)
- A5: SCL (Serial Clock)
- 5V: Power
- GND – Ground

Arduino 1 acts as the master controller, while the remaining boards act as I2C peripherals.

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

**Software**
- C++
- Arduino IDE
- I2C communication protocol

### Full System Wiring

![System Wiring Diagram](docs/wiring_diagram.png)

*Figure 1: Hardware connections and I2C communication between the four Arduino boards.*

### Individual Arduino Wiring

![Controller Arduino Wiring Diagram](docs/arduino1.png)

*Figure 2: Wiring diagram for the main controller board.*

![Ultrasonic Arduino Wiring Diagram](docs/arduino2.png)

*Figure 3: Wiring diagram for the ultrasonic sensor board.*

![Temperature and Airquality Arduino Wiring Diagram](docs/arduino3-4.png)

*Figure 4: Wiring diagram for the temperature Arduino and the CO Arduino board.*

| Arduino 1 | Central controller and LCD interface |
| Arduino 2 | Ultrasonic sensor and buzzer |
| Arduino 3 | Temperature, humidity, and light monitoring |
| Arduino 4 | Carbon monoxide monitoring |

## Installation and Setup

### Requirements

Before assembling, make sure you have:

- Four Arduino Uno boards
- The sensors and output devices listed
- Arduino IDE installed and running
- USB cables for powering the boards
- Jumper wires and breadboards

1. Open the Arduino IDE and load each .ino file from its corresponding directory under src/.

2. Connect each Arduino individually to your computer and upload its corresponding program.

| Arduino 1 | src/arduino1_controller/ | Central controller |
| Arduino 2 | src/arduino2_ultrasonic/ | Proximity detection |
| Arduino 3 | src/arduino3_environment/ | Environmental monitoring |
| Arduino 4 | src/arduino4_air_quality/ | Air quality monitoring |

Make sure the correct board and serial port are selected in the Arduino IDE.

3. Connect the boards using the shared I2C lines:

```text
Arduino 1       Arduino 2       Arduino 3       Arduino 4

A4 (SDA)  ------ A4 (SDA) ------ A4 (SDA) ------ A4 (SDA)
A5 (SCL)  ------ A5 (SCL) ------ A5 (SCL) ------ A5 (SCL)
GND       ------ GND       ------ GND       ------ GND
```

Connect the appropriate power lines and ensure all boards share a common ground.

Refer to the wiring diagrams in the docs/ directory for the complete hardware configuration.

### 4. Power the peripheral Arduino boards first, followed by the central controller. Verify that the LCD displays the incoming sensor readings.

The boards should be powered individually. Do not assume that one Arduino's USB connection can safely power all four boards.

## How to Use

Once the system is assembled and powered on, you can watch the LCD screen on the main Arduino to view all the sensor readings, as well as cycle through them using the push buttons. To test the buzzer, bring and object within 5 cm of the ultrasonic sensor. You can also observe the LED's as the temperature and humidity in the environment around the sensors change.

Note, this project is an educational prototype and is not a certified carbon monoxide detector or replacement for commercial safety equipment. Please always use actual certified alarms for safety monitoring.


## Challenges and Reflections

One of the main challenges of this project was coordinating communication between multiple Arduino boards. Instead of having one Arduino perform every task, we needed to ensure that each board could independently collect information and communicate its readings to the central controller. We selected I2C because it allows multiple devices to communicate through a shared data and clock bus. This reduced the number of communication connections required and made the overall architecture easier to expand.

Another challenge was integrating different types of sensors and output devices into one coordinated system. Each sensor produces information differently, requiring the system to interpret readings and determine when warnings should be activated. Dividing the project into separate Arduino responsibilities also made development and debugging more manageable. Individual components could be tested independently before being integrated into the complete system.

Overall, this project provided hands-on experience with hardware communication, embedded programming, and designing a system composed of multiple interconnected devices.

