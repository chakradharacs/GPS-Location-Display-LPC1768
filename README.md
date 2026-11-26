# 📍 GPS Location Display using LPC1768

An Embedded C project that interfaces an SKG13BL GPS module with the LPC1768 ARM Cortex-M3 microcontroller to receive real-time GPS data, extract geographical coordinates from NMEA sentences, and display latitude and longitude on an I2C LCD.

## 🚀 Project Overview

This project demonstrates GPS interfacing using UART communication on the LPC1768 microcontroller.
The GPS module receives satellite signals and transmits location information in NMEA format. The LPC1768 receives the GPS data through UART1, identifies GPRMC sentences, and extracts latitude and longitude values for display on an I2C-based LCD.
The implementation was tested using actual GPS satellite signals.

## 🔧 Hardware Components

- LPC1768 Microcontroller
- SKG13BL GPS Module
- I2C LCD Display

## 💻 Technologies & Protocols

- Embedded C
- ARM Cortex-M3
- UART Communication
- I2C Communication
- NMEA 0183 Protocol

## ⚙️ Working Principle

1. The GPS module receives signals from GPS satellites.
2. GPS location information is transmitted as NMEA sentences.
3. The LPC1768 receives serial data through UART1.
4. The microcontroller identifies GPRMC sentences.
5. Latitude and longitude values are extracted from the received data.
6. The coordinates are displayed on the LCD through I2C communication.

## 📚 Key Concepts Demonstrated

- UART peripheral configuration
- Serial data reception
- NMEA sentence processing
- GPS coordinate extraction
- I2C peripheral interfacing
- LCD control using an I2C interface

## 🎯 Learning Outcomes

- Practical experience with ARM Cortex-M3 microcontroller programming.
- Understanding UART and I2C communication protocols.
- Interfacing external GPS modules with microcontrollers.
- Processing real-time GPS data.
- Working with embedded peripherals and LCD displays.


