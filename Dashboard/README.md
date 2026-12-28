# Argus Guard – Command Center Dashboard

## Overview

The Argus Guard Command Center is a browser-based monitoring interface designed to display telemetry and safety information received through Blynk IoT Cloud.

The dashboard provides a centralized view of environmental readings, motion and impact information, worker identification, and the current safety state.

## Dashboard Features

- Live temperature and humidity display
- MQ-2 gas sensor readings
- PIR motion status
- MPU6050 acceleration readings
- RFID-based worker identification display
- Active hazard and system status indicators
- Emergency-mode visual alert
- Emergency response information panel

## Technology Stack

- HTML5
- CSS3
- JavaScript
- Blynk Cloud REST API
- HTML5 Canvas for the site-map visualization

## Data Communication

The dashboard retrieves data from Blynk Cloud using the configured virtual pins:

| Virtual Pin | Data |
|---|---|
| V0 | Temperature |
| V1 | Humidity |
| V2 | Gas sensor reading |
| V3 | PIR motion state |
| V4 | Acceleration magnitude |
| V5 | Safety state |
| V6 | Worker ID |
| V7 | Active hazard |

The dashboard is configured to refresh its readings every five seconds.

## Configuration and Security

The dashboard requires a valid Blynk device authentication token to retrieve telemetry.

Authentication credentials must not be committed to a public repository.

The public dashboard source should use a configuration placeholder rather than an active token. A private local configuration must be used when connecting to a real Blynk device.

Site coordinates, worker details, and emergency contact information should also be reviewed before public deployment.

## Project Status

The dashboard source is being prepared for public documentation. Live cloud connectivity requires valid private Blynk configuration and an appropriately configured device.
