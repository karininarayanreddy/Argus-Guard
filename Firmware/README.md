# Argus Guard – Firmware

## Overview

This directory contains the embedded firmware for Argus Guard, an IoT-enabled industrial safety monitoring system built around the Arduino UNO R4 WiFi.

The firmware handles worker authentication, sensor acquisition, hazard detection, local warning mechanisms, and communication with Blynk Cloud.

## Hardware Platform

- Arduino UNO R4 WiFi
- MFRC522 RFID reader
- MPU6050 accelerometer and gyroscope
- MQ-2 gas sensor
- DHT11 temperature and humidity sensor
- PIR motion sensor
- Piezo buzzer
- LED indicator
- Acknowledgement push button

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| DHT11 | D7 |
| MQ-2 | A0 |
| PIR sensor | D8 |
| Buzzer | D3 |
| LED | D4 |
| Acknowledgement button | D6 |
| RFID SS | D10 |
| RFID RST | D9 |
| MPU6050 | I2C (SDA/SCL) |
| RFID communication | SPI |

## Software Dependencies

The firmware uses the following libraries:

- WiFiS3
- Blynk
- MFRC522
- MPU6050
- DHT sensor library
- Wire
- SPI

## Operating States

1. Standby: Waits for an authorized RFID card.
2. Active Monitoring: Reads sensor data and evaluates configured hazard conditions.
3. Warning Countdown: Activates local warnings and allows a 10-second acknowledgement period.
4. Emergency Trigger: Escalates an unacknowledged warning and logs an event through Blynk Cloud.

## Configuration and Credentials

Private Wi-Fi credentials and Blynk authentication tokens must not be committed to the public repository.

Create a local `secrets.h` file containing the required configuration. This file is excluded through the repository's `.gitignore`.

Use a separate example configuration file for public documentation. Never publish active credentials.

## Important Notes

The configured sensor thresholds are project parameters, not certified industrial safety limits. Sensor calibration, controlled testing, and further validation are required before real-world safety use.
