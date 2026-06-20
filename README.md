# FAR — Farming Assistance Robot

FAR (Farming Assistance Robot) is an Arduino-based smart greenhouse robot. It is designed to reduce manual work in greenhouse environments by following a predefined path, monitoring crop conditions, and helping farmers make better decisions through sensor-based data.

The project was created with the goals of supporting:

* **UN Sustainable Development Goal 2: Zero Hunger**
* **UN Sustainable Development Goal 7: Affordable and Clean Energy**

## Problem Statement

Traditional greenhouse farming often requires frequent manual monitoring of plants, soil conditions, temperature, and humidity. This can be time-consuming and may lead to inefficient water use or delayed detection of unsuitable growing conditions.

FAR aims to address this problem by moving autonomously through a greenhouse, monitoring environmental conditions, and collecting data that can help farmers maintain healthier crops.

## Key Features

* Five-sensor PID line-following system
* Autonomous movement along a predefined path
* Soil-moisture monitoring
* Temperature and humidity monitoring
* Timed stops for soil inspection
* LCD display for live sensor readings
* Motor control using an L298N motor driver
* Greenhouse-focused automation concept

## How It Works

1. The robot follows a line using a five-sensor IR array.
2. A PID controller calculates the robot’s position relative to the line.
3. The Arduino adjusts the speed of the left and right motors to keep the robot on track.
4. After a fixed interval, the robot stops at designated points.
5. During the stop, the soil-moisture sensor can be lowered into the soil using a servo mechanism.
6. Temperature, humidity, and soil-moisture readings are displayed on LCD screens.
7. The robot resumes its path after the sensor-reading process is complete.

## PID Line-Following System

The line-following system uses five IR sensors to detect the position of the line beneath the robot.

The PID controller uses three values:

* **Kp (Proportional):** Responds to the current error.
* **Ki (Integral):** Accounts for accumulated error over time.
* **Kd (Derivative):** Responds to sudden changes in error.

The controller calculates a correction value and adjusts motor speeds accordingly:

```text
motorSpeed = (P × Kp) + (I × Ki) + (D × Kd)
```

This allows FAR to make smooth corrections while moving along the greenhouse path.

## Hardware Components

* Arduino Uno boards
* L298N motor driver
* DC motors and robot chassis
* Five-sensor IR line-following array
* Soil-moisture sensor
* DHT11 temperature and humidity sensor
* Humidity sensor
* W1209 temperature controller
* I2C LCD displays
* Servo motor for lowering the soil-moisture sensor
* LEDs and connecting wires
* Power supply

## Software and Libraries

* Arduino IDE
* PID-based line-following algorithm
* Sensor-integration programs
* LCD display libraries
* L298N motor-control logic

## Code Overview

The line-following code:

* Reads values from five IR sensors.
* Assigns an error value based on the robot’s position relative to the line.
* Uses PID control to calculate the required motor-speed correction.
* Drives the motors through the L298N motor driver.
* Stops the robot after a timed interval so that soil conditions can be checked.

## Installation and Setup

1. Assemble the robot chassis and connect the DC motors to the L298N motor driver.
2. Connect the five IR sensors to the Arduino digital pins.
3. Connect the soil-moisture, temperature, and humidity sensors.
4. Connect the LCD displays for live readings.
5. Upload the relevant Arduino sketches using the Arduino IDE.
6. Tune the PID constants (`Kp`, `Ki`, and `Kd`) according to the robot’s speed, track, and sensor placement.
7. Test the robot on a line-following track before using it in a greenhouse environment.

## Future Improvements

* Obstacle-avoidance system
* Mobile app and website for remote crop monitoring
* AI-based recommendations for improving crop yield
* Data logging and analytics dashboard
* Automatic charging station
* Autonomous parking system
* Solar or other sustainable energy integration
* Improved sensor accuracy and wireless communication

## Disclaimer

FAR is an educational prototype developed for robotics and agricultural-automation learning. It is intended to demonstrate how robotics, sensors, and feedback-control systems can be used to support greenhouse farming.
