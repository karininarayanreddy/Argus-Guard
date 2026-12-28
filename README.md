# Argus Guard
### IoT-Enabled Industrial Safety Helmet and Command Center

## Overview

Argus Guard is an IoT-enabled industrial safety system designed to improve worker monitoring and hazard response in construction and industrial environments.

The system combines RFID-based worker authentication, environmental sensing, motion and impact detection, local warning mechanisms, and cloud-connected monitoring through a centralized dashboard.

Its main objective is to detect potential safety hazards, provide an opportunity for the worker to acknowledge or cancel a warning, and escalate unacknowledged incidents through a remote alert system.

## System Architecture

The system is built around an Arduino UNO R4 WiFi, which acts as the central processing and communication unit.

**Core components:**

| Component | Function |
|---|---|
| Arduino UNO R4 WiFi | Central controller and Wi-Fi communication |
| MFRC522 RFID | Worker authentication |
| MPU6050 | Motion and impact monitoring |
| MQ-2 | Combustible gas and smoke sensing |
| DHT11 | Temperature and humidity monitoring |
| PIR sensor | Motion detection |
| Piezo buzzer | Audible warning |
| LED | Visual warning |
| Push button | Warning acknowledgement and cancellation |

## Key Features

- **RFID-based authentication:** Monitoring begins after an authorized worker card is detected.
- **Multi-sensor monitoring:** Tracks environmental conditions, motion, and potential physical impacts.
- **Impact detection:** Uses MPU6050 acceleration readings to identify sudden impact events.
- **Environmental hazard detection:** Monitors gas sensor readings and temperature against configured thresholds.
- **Two-stage alert mechanism:** Provides a local warning countdown before emergency escalation.
- **Worker acknowledgement:** Allows the worker to cancel a warning through a push button.
- **Cloud connectivity:** Sends telemetry and system status to the Blynk platform over Wi-Fi.
- **Command center dashboard:** Displays sensor information, worker identification, safety status, and emergency response information.

## Operating Logic

Argus Guard uses a four-state operating model:

1. **Standby:** Waits for an authorized RFID card.
2. **Active Monitoring:** Continuously checks for potential hazards and periodically updates environmental telemetry.
3. **Warning Countdown:** Activates the local LED and buzzer and starts a 10-second acknowledgement period.
4. **Emergency Trigger:** If the warning is not acknowledged, the system enters emergency mode and sends an alert through Blynk.

The configured detection thresholds include:
- Temperature above 35°C
- MQ-2 analog reading above 350
- MPU6050 impact threshold of 40,000 based on the absolute sum of the three axial readings

These are project-configured thresholds, not certified industrial safety limits.

## IoT Dashboard

The command center dashboard uses HTML, CSS, and JavaScript to retrieve telemetry from the Blynk Cloud REST API.

It presents:
- Temperature and humidity
- Gas sensor readings
- PIR motion status
- Acceleration readings
- Worker identification
- Current safety state and active hazard
- Emergency response information and contact options

The dashboard polls for updates every five seconds and provides a dedicated emergency display when an emergency state is received.

## Software and Technologies

- Embedded C++ / Arduino
- Arduino UNO R4 WiFi
- Arduino IDE
- Blynk IoT Cloud
- HTML, CSS, and JavaScript
- RFID, SPI, and I2C communication
- Wi-Fi-based telemetry

## Project Scope and Limitations

Argus Guard documents an integrated safety-monitoring design combining embedded sensing, worker authentication, cloud telemetry, and emergency escalation.

The configured thresholds and sensor readings are intended for the project's implementation and demonstration. They should not be treated as certified measurements or as a replacement for industrial safety equipment, verified fall-detection systems, or established emergency procedures.

The dashboard's emergency response information and contact options are part of the monitoring interface. The system does not independently guarantee emergency-service dispatch or worker rescue.

## Future Scope

- Improved impact and fall-detection algorithms
- Sensor calibration and environmental validation
- More robust worker identification and monitoring
- Expanded dashboard analytics and event history
- Field testing under controlled safety conditions

## Project Identity

**Project Name:** Argus Guard  
**Domain:** Embedded Systems, IoT, Industrial Safety  
**Controller:** Arduino UNO R4 WiFi

