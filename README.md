# Smart Dam Water Level Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Overview

The Smart Dam Water Level Monitoring System is an IoT-based project designed to monitor water levels in dams and reservoirs.

This project uses NodeMCU ESP8266 and an HC-SR04 ultrasonic sensor to measure the distance between the sensor and the water surface. The controller calculates the water level in centimeters and percentage and sends the information to the KiwisIoT platform through Wi-Fi.

Three LEDs indicate different water level conditions, while a buzzer provides an alert when the water level reaches a critical threshold.

## Features

- Real-time water level monitoring.
- Ultrasonic distance measurement.
- Water level calculation in centimeters.
- Water level percentage calculation.
- Normal, medium, high, and critical level detection.
- Three LED-based status indicators.
- Buzzer alert for critical water levels.
- Wireless monitoring through Wi-Fi.
- Live data visualization using KiwisIoT.

## Hardware Requirements

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| Green LED | 1 |
| Yellow LED | 1 |
| Red LED | 1 |
| Buzzer | 1 |
| Breadboard | 1 |
| Jumper Wires | 15 |
| USB Power Supply | 1 |
| 1kΩ Resistor | 1 |
| 2kΩ Resistor | 1 |
| 220Ω Resistors | 3 |

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- ESP8266WiFi Library
- KiwisIoT Arduino Library
- KiwisIoT Dashboard

## Circuit Connections

### HC-SR04 Ultrasonic Sensor

| HC-SR04 Pin | NodeMCU ESP8266 |
|---|---|
| VCC | VIN (5V) |
| GND | GND |
| TRIG | D1 |
| ECHO | D2 through voltage divider |

### ECHO Voltage Divider

- ECHO → 1kΩ resistor → junction.
- Junction → NodeMCU D2.
- Junction → 2kΩ resistor → GND.

### LED Connections

| LED | NodeMCU Pin |
|---|---|
| Green LED | D5 |
| Yellow LED | D6 |
| Red LED | D7 |
| LED negative terminals | GND |

Connect a 220Ω resistor in series with each LED.

### Buzzer

| Buzzer Pin | NodeMCU Pin |
|---|---|
| Positive (+) | D0 |
| Negative (-) | GND |

Use a compatible active buzzer or transistor driver if required.

**Important:** The HC-SR04 ECHO pin can output 5V. Use a voltage divider or suitable logic-level shifter to protect the ESP8266 GPIO.

## Working Principle

1. The HC-SR04 ultrasonic sensor measures the distance to the water surface.
2. The NodeMCU ESP8266 reads the sensor output.
3. The controller calculates the water height using the configured dam depth.
4. The water level percentage is calculated.
5. The LEDs indicate the current water level condition.
6. The buzzer activates when the water reaches the critical threshold.
7. The measured values are transmitted to the KiwisIoT dashboard through Wi-Fi.

## Water Level Calculation

Water Height:

`Water Height = Dam Depth - Measured Distance`

Water Level Percentage:

`Water Percentage = (Water Height / Dam Depth) × 100`

The dam depth must be calibrated according to the actual distance from the sensor mounting position to the bottom of the test container.

## Water Level Indication

| Water Level | Status | Output |
|---|---|---|
| Below 50% | Normal | Green LED |
| 50%–79% | Medium | Yellow LED |
| 80%–94% | High | Red LED |
| 95%–100% | Critical | Red LED + Buzzer |

## KiwisIoT Dashboard

The system sends the following data to KiwisIoT:

| Channel | Parameter |
|---|---|
| 0 | Water Level in cm |
| 1 | Water Level Percentage |
| 2 | Sensor Distance in cm |

The dashboard provides remote monitoring of the water level and its current condition.

## Installation and Setup

1. Install Arduino IDE.
2. Install the ESP8266 board package.
3. Install the KiwisIoT Arduino library.
4. Connect the components according to the circuit diagram.
5. Open the Arduino source code.
6. Enter your Wi-Fi SSID and password.
7. Enter your KiwisIoT Dashboard Topic ID.
8. Set the correct dam depth.
9. Select NodeMCU 1.0 (ESP-12E Module).
10. Select the correct COM port.
11. Upload the program.
12. Open Serial Monitor at 115200 baud.
13. Monitor the readings on your KiwisIoT dashboard.

## Configuration

Update the following settings in the Arduino program:

- Wi-Fi SSID
- Wi-Fi Password
- KiwisIoT Dashboard Topic ID
- Dam depth in centimeters
- Water level alert thresholds

Never upload real Wi-Fi credentials or private dashboard information to a public repository. Use placeholders in the published source code.

## Expected Output

The system displays:

- Sensor distance in centimeters.
- Calculated water height.
- Water level percentage.
- Current water level status.
- Critical water level alert.

## Applications

- Dam and reservoir monitoring demonstrations.
- Water storage monitoring.
- Irrigation systems.
- Smart water management.
- Educational IoT projects.
- Flood monitoring prototypes.

## Future Enhancements

- Rainfall monitoring integration.
- SMS and mobile notifications.
- Multiple dam monitoring.
- Historical water level analysis.
- Automated water gate monitoring.
- Predictive water level analysis.

## Conclusion

The Smart Dam Water Level Monitoring System demonstrates how IoT technology can be used to monitor water levels remotely. Using NodeMCU ESP8266, an ultrasonic sensor, LEDs, a buzzer, and KiwisIoT, the project provides real-time water level information and local alerts.

**Safety Disclaimer:** This is an educational prototype. The standard HC-SR04 is not waterproof and is not suitable as the sole monitoring device for a real dam or flood-warning installation. Use industrial-grade waterproof sensors and independent safety systems for real-world deployments.

Learn More:https://www.hackster.io/prakatheesh2105/iotbased-dam-water-level-monitor-use-esp8266-and-kiwisiot-3e1e38

- KiwisIoT Platform: https://kiwisiot.in/
- KiwisIoT Projects: https://github.com/Kiwistron/KiwisIoT-Projects

