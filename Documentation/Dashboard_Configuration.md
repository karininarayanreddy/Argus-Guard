# Argus Guard – Dashboard Configuration

## 1. Overview

The Argus Guard Command Center is a browser-based dashboard developed using HTML, CSS, and JavaScript.

It retrieves sensor telemetry from Blynk IoT Cloud and presents the information through a centralized monitoring interface.

## 2. Technology Stack

- HTML5 – Dashboard structure
- CSS3 – Layout, styling, and visual alerts
- JavaScript – Telemetry retrieval and dashboard updates
- Blynk Cloud REST API – Remote sensor data access
- HTML5 Canvas – Illustrative site-map visualization

## 3. Data Communication

The dashboard retrieves information using Blynk Cloud REST API requests.

The configured virtual-pin mapping is:

| Virtual Pin | Dashboard Parameter |
|---|---|
| V0 | Temperature |
| V1 | Humidity |
| V2 | Gas sensor reading |
| V3 | PIR motion status |
| V4 | Acceleration magnitude |
| V5 | Overall safety state |
| V6 | Worker identification |
| V7 | Active hazard |

The dashboard refreshes telemetry every five seconds.

## 4. Dashboard Sections

### Environmental Monitoring
Displays temperature, humidity, and gas sensor readings.

### Motion and Impact Monitoring
Displays PIR motion status and MPU6050 acceleration information.

### Worker Identification
Displays the worker identifier received through RFID authentication.

### Hazard Detection
Shows the active hazard and overall safety state.

### Emergency Display
Changes the dashboard appearance when an emergency state is received.

### Site Visualization
Provides an illustrative site-map interface for the monitoring concept.

## 5. Configuration

The dashboard requires a valid Blynk device authentication token to retrieve live telemetry.

The public repository version does not contain an active token.

For local demonstration, configure the token through the dashboard's provided input. Do not commit authentication credentials or publish them in screenshots.

## 6. Security Considerations

- Never embed active Blynk authentication tokens in public source code.
- Avoid exposing private site coordinates or personal contact information.
- Use an appropriate authenticated backend for production deployments rather than relying on browser-side secrets.
- Validate incoming telemetry before displaying it.

## 7. Limitations

- Dashboard updates depend on Blynk Cloud availability and network connectivity.
- The displayed values depend on the incoming sensor telemetry.
- The illustrative site map does not establish verified real-world facility locations or emergency response times.
- The dashboard is a monitoring interface, not an independently verified emergency dispatch system.

## 8. Project File

`Dashboard/index.html`

This file contains the dashboard interface and its client-side telemetry integration.
