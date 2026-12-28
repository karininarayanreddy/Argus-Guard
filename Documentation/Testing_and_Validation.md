# Argus Guard – Testing and Validation

## 1. Purpose

This document describes the testing approach for Argus Guard, an IoT-enabled industrial safety monitoring system.

The validation process covers sensor inputs, worker authentication, hazard detection, local warning mechanisms, cloud communication, and dashboard operation.

## 2. Implementation Status

| Subsystem | Implementation | Validation Status |
|---|---|---|
| RFID authentication | Integrated in firmware | Physical testing not documented |
| MPU6050 impact detection | Configured threshold logic | Calibration and controlled testing pending |
| MQ-2 gas monitoring | Analog threshold detection | Sensor calibration pending |
| DHT11 monitoring | Temperature and humidity acquisition | Controlled testing not documented |
| PIR motion detection | Digital input integration | Physical testing not documented |
| LED and buzzer | Warning and emergency logic | Hardware testing not documented |
| Acknowledgement button | Warning cancellation logic | Hardware testing not documented |
| Blynk telemetry | Virtual pin mapping and scheduled updates | Live cloud validation pending |
| Emergency event logging | Blynk event integration | Event delivery testing pending |
| Web dashboard | Dashboard interface and telemetry integration | Live device connection not verified |

## 3. Configured Detection Parameters

| Parameter | Configured Value |
|---|---:|
| Temperature warning threshold | Above 35°C |
| MQ-2 analog threshold | Above 350 |
| MPU6050 impact threshold | 40,000 |
| Warning countdown | 10 seconds |
| Environmental telemetry interval | 2 seconds |
| Dashboard refresh interval | 5 seconds |

These values are implementation parameters. They are not certified industrial safety limits.

## 4. Recommended Validation Tests

### 4.1 Worker Authentication

- Present an authorized RFID card.
- Verify that the firmware recognizes the configured card UID.
- Confirm that monitoring begins after successful authentication.
- Verify that unauthorized cards do not activate monitoring.

### 4.2 Environmental Sensors

- Check DHT11 temperature and humidity readings against a suitable reference.
- Verify MQ-2 analog readings under safe, controlled conditions.
- Confirm that configured threshold conditions activate the warning logic.

Do not use open flames or deliberately release combustible gases to test the system.

### 4.3 Motion and Impact Detection

- Verify MPU6050 communication and sensor readings.
- Observe acceleration values during normal movement.
- Evaluate the impact-detection logic using controlled test inputs.
- Calibrate thresholds before interpreting results as actual fall or impact detection.

### 4.4 Local Warning Mechanisms

- Verify LED and buzzer activation when a warning condition occurs.
- Confirm that the warning countdown begins.
- Press the acknowledgement button during the countdown.
- Verify that acknowledgement cancels the warning.
- Verify that an unacknowledged warning progresses to emergency state.

### 4.5 Cloud Communication

- Configure the Blynk template and required datastreams.
- Verify updates to virtual pins V0–V7.
- Confirm that telemetry is transmitted after worker authentication.
- Configure the `emergency_alert` event.
- Verify event logging when emergency escalation occurs.

### 4.6 Dashboard Validation

- Open `Dashboard/index.html` in a browser.
- Configure the appropriate private Blynk authentication token.
- Verify that displayed values correspond to the configured virtual pins.
- Check the five-second refresh behavior.
- Verify that the emergency interface responds to the emergency state.

## 5. Validation Evidence

Testing screenshots, serial-monitor outputs, controlled test observations, and dashboard results should be added here as they become available.

No physical test results or industrial field-validation results are claimed in this repository unless supported by recorded evidence.

## 6. Known Limitations

- Sensor calibration and accuracy have not been established through documented validation.
- The impact threshold requires further evaluation under controlled conditions.
- Environmental sensor readings depend on sensor characteristics and operating conditions.
- Remote monitoring depends on Wi-Fi and Blynk Cloud availability.
- Browser-side dashboard access requires careful handling of authentication credentials.
- The system has not been established as a certified industrial safety device.

## 7. Safety Disclaimer

Argus Guard is an academic engineering project and monitoring-system prototype.

It must not replace certified personal protective equipment, industrial gas detection equipment, established workplace safety procedures, or professionally validated emergency response systems.

Further calibration, controlled testing, reliability assessment, and safety evaluation are necessary before any real-world deployment.
