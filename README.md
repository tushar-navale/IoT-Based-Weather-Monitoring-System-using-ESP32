# IoT-Based-Weather-Monitoring-System-using-ESP32
Real-time IoT weather monitor with ESP32 and sensors (DHT11, BMP180, LDR, Rain) tracking temp, humidity, pressure, light, and rainfall.


# 🌤️ IoT-Based Weather Monitoring System using ESP32

A real-time weather monitoring system built using an **ESP32 microcontroller** and multiple sensors to measure and display environmental parameters like temperature, humidity, air pressure, light intensity, and rainfall.

---

## 📘 Overview
This project demonstrates how IoT and embedded systems can be combined to monitor real-world environmental data efficiently. Using an ESP32 board with sensors like DHT11, BMP180, LDR, and a Rain sensor, the system captures live weather data and displays it through the Arduino IDE Serial Monitor. It can easily be extended for IoT dashboards like **ThingSpeak**, **Blynk**, or **Google Sheets** for remote monitoring.

---

## 🧠 Features
- 🌡️ Measures **Temperature & Humidity** (DHT11 Sensor)  
- ⛈️ Detects **Rainfall Intensity** (Rain Sensor)  
- 💨 Monitors **Air Pressure** (BMP180 Sensor)  
- 💡 Tracks **Ambient Light Intensity** (LDR Sensor)  
- 📡 Uses **ESP32** for data collection and serial transmission  
- 💻 Written in **Embedded C using Arduino IDE**  

---

## 🧰 Components Used
| Component | Description |
|------------|-------------|
| ESP32 | Microcontroller with Wi-Fi & Bluetooth |
| DHT11 | Temperature & Humidity Sensor |
| BMP180 | Barometric Pressure Sensor |
| LDR | Light Dependent Resistor |
| Rain Sensor | Detects Rainfall Presence/Intensity |
| Jumper Wires | For sensor connections |
| Breadboard | For prototyping |

---

## 💻 How to Run
1. Open the Arduino IDE.  
2. Install the ESP32 board via **File → Preferences → Additional Board Manager URLs**:  
