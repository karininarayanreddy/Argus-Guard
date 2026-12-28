# Argus Guard – System Architecture

## 1. Introduction

Argus Guard is an IoT-enabled industrial safety helmet system designed to monitor worker identity, environmental conditions, and potential physical impacts.

The architecture integrates embedded sensing, local alert mechanisms, wireless communication, cloud telemetry, and a browser-based command center.

## 2. High-Level Architecture

The system consists of five functional layers:

1. **Worker Authentication:** RFID-based identification.
2. **Sensor Acquisition:** Environmental and motion data collection.
3. **Embedded Processing:** Hazard evaluation and state management.
4. **IoT Communication:** Wireless telemetry through Blynk Cloud.
5. **Command Center:** Browser-based monitoring and emergency information.

## 3. Hardware Architecture

The Arduino UNO R4 WiFi acts as the central controller.

| Component | Interface | Purpose |
|---|---|---|
| MFRC522 RFID | SPI | Worker authentication |
| MPU6050 | I2C | Acceleration and motion sensing |
| MQ-2 | Analog A0 | Gas and smoke level sensing |
| DHT11 | Digital 7 | Temperature and humidity |
| PIR sensor | Digital 8 | Motion detection |
| Piezo buzzer | Digital 3 | Audible alerts |
| LED | Digital 4 | Visual alerts |
| Push button | Digital 6 | Warning acknowledgement |
 
The system is designed around a 5V supply.

## 4. Firmware Architecture

The embedded firmware is developed in Arduino-compatible C++.

Its main responsibilities are:

- Initializing the sensors and communication interfaces.
- Waiting for an authorized RFID card.
- Reading motion and environmental sensor values.
- Evaluating configured hazard thresholds.
- Managing the four-state safety logic.
- Activating local warning indicators.
- Sending telemetry and emergency events to Blynk Cloud.

Environmental telemetry is scheduled through BlynkTimer, while impact detection is checked in the main execution loop.

## 5. Hazard Detection Logic

The firmware evaluates three principal hazard conditions.

| Hazard | Detection method | Configured threshold |
|---|---|---|
| High temperature | DHT11 temperature reading | Above 35°C |
| Gas level | MQ-2 analog reading | Above 350 |
| Sudden impact | Absolute sum of MPU6050 axial readings | Above 40,000 |

The impact calculation is:

`Impact = |ax| + |ay| + |az|`

These thresholds are implementation parameters and require calibration and validation before any real-world safety use.

## 6. Safety State Machine

The system follows four operating states:

### State 0 – Standby

The system waits for an authorized RFID card. Sensor telemetry is not published before worker authentication.

### State 1 – Active Monitoring

After authentication, the system monitors the worker and surrounding conditions. Environmental readings are periodically collected, and impact detection runs in the main loop.

### State 2 – Warning Countdown

When a configured hazard is detected:
- The system enters warning mode.
- The LED and buzzer pulse.
- A 10-second acknowledgement countdown begins.
- The worker can press the acknowledgement button to cancel the warning.

### State 3 – Emergency Trigger

If the countdown expires without acknowledgement:
- The system enters emergency mode.
- The LED and buzzer switch to a faster alert pattern.
- An emergency event is logged through Blynk.
- The cloud safety state is updated to EMERGENCY.

## 7. IoT Communication Architecture

Blynk Cloud is used for telemetry and event reporting over Wi-Fi.

| Virtual Pin | Data |
|---|---|
| V0 | Temperature |
| V1 | Relative humidity |
| V2 | Gas sensor reading |
| V3 | PIR motion state |
| V4 | Acceleration reading |
| V5 | Safety state |
| V6 | Authorized worker ID |
| V7 | Active hazard identifier |

The firmware uses Blynk virtual writes to publish sensor and system information. Critical incidents are reported using the Blynk event logging mechanism.

## 8. Command Center Dashboard

The browser-based dashboard is implemented using HTML, CSS, and vanilla JavaScript.

It retrieves information from the Blynk Cloud REST API at five-second intervals.

The interface displays:
- Environmental sensor readings
- Motion and impact information
- Worker identification
- System connectivity indicators
- Current safety state
- Active hazard information
- Emergency response contacts and site-map information

The dashboard changes to an emergency display when it receives an emergency state.

## 9. End-to-End Data Flow

`Worker → RFID Authentication → Sensor Acquisition → Embedded Processing → Hazard Evaluation → Blynk Cloud → Command Center Dashboard`

If a warning is not acknowledged, the firmware escalates the system state and logs an emergency event.

## 10. Design Limitations

- Sensor thresholds are configured values and have not been established as certified safety limits.
- Gas readings require sensor calibration and cannot be treated as precise gas concentration measurements without it.
- Acceleration-based impact detection requires further validation to distinguish falls from ordinary movement and impacts.
- Wi-Fi and cloud availability affect remote telemetry and alert delivery.
- Dashboard contact information and proximity details must be independently verified before operational use.

Argus Guard is a project-level safety-monitoring implementation, not a certified industrial safety device.
