# Argus Guard – Blynk Configuration

## 1. Overview

Argus Guard uses Blynk IoT Cloud to transmit sensor readings, worker identification, and safety status from the Arduino UNO R4 WiFi to the command center dashboard.

The firmware uses Blynk virtual pins to organize telemetry and system information.

## 2. Virtual Pin Mapping

| Virtual Pin | Parameter | Data |
|---|---|---|
| V0 | Temperature | Temperature in °C |
| V1 | Humidity | Relative humidity in % |
| V2 | Gas Sensor | MQ-2 analog reading (0–1023) |
| V3 | PIR Motion | Digital motion state (0/1) |
| V4 | Acceleration | Sum of absolute MPU6050 axial readings |
| V5 | Safety State | SAFE, WARNING, or EMERGENCY |
| V6 | Worker ID | Authorized worker identifier |
| V7 | Active Hazard | Current hazard description |

## 3. Telemetry Scheduling

The firmware uses `BlynkTimer` to schedule telemetry updates at a configured interval of 2 seconds.

Sensor readings are published after worker authentication.

The browser-based dashboard independently retrieves information from Blynk Cloud at 5-second intervals.

## 4. Event Logging

When a warning countdown expires without acknowledgement, the firmware:

1. Changes the system state to EMERGENCY.
2. Updates the safety state and active hazard virtual pins.
3. Submits an emergency event using `Blynk.logEvent()`.
4. Includes the worker identifier and hazard information in the event message.

The configured Blynk event identifier is:

`emergency_alert`

This event must be configured in the Blynk template before event logging can work.

## 5. Credential Security

The Blynk authentication token and Wi-Fi credentials must remain private.

- Store active credentials in `Firmware/secrets.h`.
- Keep `secrets.h` excluded through `.gitignore`.
- Use `Firmware/secrets.example.h` as the public configuration template.
- Never commit active authentication tokens or Wi-Fi passwords.

## 6. Operational Notes

- Virtual pin assignments must match the Blynk template datastream configuration.
- The dashboard must use the corresponding virtual pins.
- Cloud connectivity is required for remote telemetry and event reporting.
- The configured sensor values and thresholds are project-level parameters, not certified industrial safety measurements.
