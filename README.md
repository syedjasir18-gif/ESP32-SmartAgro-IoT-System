# SmartAgro – IoT Smart Agriculture System

## Project Overview

SmartAgro is an ESP32-based smart agriculture
monitoring and automated irrigation system.

It monitors soil moisture, temperature and humidity
and automatically activates irrigation when soil
moisture falls below a predefined threshold.

## Hardware Components

- ESP32 DevKit
- DHT22 Temperature and Humidity Sensor
- Soil Moisture Sensor
- LCD 16x2 I2C
- Buzzer
- LED (Water Pump Indicator)

## Features

- Real-time soil moisture monitoring
- Temperature monitoring
- Humidity monitoring
- Automatic irrigation control
- Low soil moisture alerts
- LCD monitoring

## Working Principle

The ESP32 reads sensor values continuously.

When soil moisture falls below 40%,
the irrigation indicator turns ON.

When soil moisture reaches 40% or above,
the irrigation indicator turns OFF.

## Simulation

Wokwi Simulation Link:
(https://wokwi.com/projects/483725753881179137)
## Programming

Arduino C++

## Platform

ESP32 and Wokwi Simulator

## Developer

JASIR S A,
Electronics and Communication Engineering

## Project Simulation

The following image shows the SmartAgro
system running in Wokwi simulation.

<img width="1904" height="873" alt="smartagro-preview png" src="https://github.com/user-attachments/assets/197d6a10-7f68-4ae1-b50f-5790d4976ef8" />
