# Wearable Health Monitoring System

## Project Overview
This project is an Arduino-based wearable health monitoring system developed using the Wokwi simulator.

## Components Used
- Arduino Uno R3
- SSD1306 OLED Display
- MPU6050 Accelerometer and Gyroscope
- DS18B20 Temperature Sensor
- Two Potentiometers
- 4.7kΩ Resistor

## Features
- Simulated heart-rate monitoring
- Simulated SpO2 monitoring
- Temperature measurement
- Movement-based step counting
- OLED display output
- Serial Monitor output

## Software and Tools
- Wokwi Simulator
- Embedded C/C++
- Arduino
- GitHub

## Circuit Connections
- Heart-rate input: A0
- SpO2 input: A1
- OLED SDA: A4
- OLED SCL: A5
- MPU6050 SDA: A4
- MPU6050 SCL: A5
- DS18B20 DATA: D2

## Working Principle
The potentiometers simulate heart-rate and SpO2 readings. The DS18B20 measures temperature, and the MPU6050 detects movement to estimate steps. The OLED displays the readings.

## Important Note
This is an educational simulation prototype. The heart-rate and SpO2 values are simulated and are not medical measurements.

## Future Improvements
- Integrate MAX30102 for real heart-rate and SpO2 sensing.
- Add HC-05 Bluetooth communication.
- Develop a mobile application.
- Design a compact wearable PCB.

## Author
ECE Engineering Student
