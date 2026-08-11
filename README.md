# FAR — Farming Assistance Robot

**Autonomous greenhouse-monitoring robot with feedback-controlled navigation and sensor-based crop inspection.**

![FAR following a predefined route](media/robot_line_following.jpg)

## Overview

FAR is a dual-Arduino mobile robotics prototype designed to automate repetitive monitoring tasks in greenhouse environments. The system combines autonomous line navigation with periodic crop-condition sensing so that the robot can move along a predefined route, pause at inspection intervals, measure environmental and soil conditions, display the readings locally, and then continue its route.

The prototype separates mobility and crop monitoring across two Arduino controllers. This keeps the real-time navigation loop independent from the slower sensing, display, and servo-actuation sequence.

## Core Capabilities

- Five-sensor IR line detection
- PID-form feedback steering with differential motor-speed correction
- L298N-based DC motor control
- Automatic timed inspection stops
- DHT11 temperature and humidity monitoring
- Soil-moisture sensing
- Servo-actuated deployment of the soil sensor
- I2C LCD display for live crop-condition readings
- Independent navigation and sensing controllers

## System Architecture

```mermaid
flowchart LR
    IR[5-Channel IR Sensor Array] --> NAV[Arduino Navigation Controller]
    NAV --> CTRL[Feedback Steering Controller]
    CTRL --> DRIVER[L298N Motor Driver]
    DRIVER --> MOTORS[Left & Right DC Motors]

    DHT[DHT11] --> MON[Arduino Crop-Monitoring Controller]
    SOIL[Soil-Moisture Sensor] --> MON
    MON --> LCD[16x2 I2C LCD]
    MON --> SERVO[Servo Mechanism]
    SERVO --> PROBE[Deployable Soil Probe]
```

The navigation controller continuously reads the five IR sensors, converts their pattern into a lateral tracking error, calculates a steering correction, and changes the left and right wheel commands accordingly.

The crop-monitoring controller independently handles temperature, humidity, soil sensing, LCD output, and the servo mechanism used to lower and retract the soil-moisture probe.

## Navigation Control

The five IR sensors are treated as a position detector for the route line. Sensor patterns are converted into discrete tracking errors ranging from `-10` to `+10`.

The controller calculates:

```text
P = current error
I = accumulated error
D = current error - previous error

correction = (Kp × P) + (Ki × I) + (Kd × D)
```

The correction is applied differentially:

```text
right speed = base speed + correction
left speed  = base speed - correction
```

The firmware limits motor commands and changes motor direction when the calculated correction requires reverse wheel motion.

The controller tuning used in the firmware is:

```text
Kp = 13
Ki = 0
Kd = 50
Base speed = 90
Motor command limit = ±130
```

## Crop-Inspection Cycle

The sensing subsystem continuously displays temperature and humidity information. At the inspection interval:

1. The servo lowers the soil-moisture probe.
2. The controller reads the soil sensor.
3. The soil-water reading is displayed on the LCD.
4. The reading remains visible during the measurement period.
5. The servo retracts the probe.
6. The monitoring cycle restarts.

The navigation firmware also implements a timed stop so the mobile platform periodically pauses during operation.

## Hardware

| Component | Function |
|---|---|
| 2 × Arduino Uno | Separate navigation and crop-monitoring controllers |
| 5-channel IR sensor array | Route-line detection |
| L298N motor driver | Bidirectional control of the drive motors |
| DC motors and mobile chassis | Robot locomotion |
| DHT11 | Temperature and humidity sensing |
| Soil-moisture sensor | Relative soil-water measurement |
| Servo motor | Deploys and retracts the soil probe |
| 16×2 I2C LCD | Local display of sensor readings |
| Power system | Supplies controllers, sensing electronics, and drive system |

## Firmware

The project is divided into two controller programs:

### Navigation Controller

[`firmware/navigation_controller/navigation_controller.ino`](firmware/navigation_controller/navigation_controller.ino)

Responsible for:

- reading the five IR sensors;
- estimating line-position error;
- calculating the feedback correction;
- controlling both motors through the L298N;
- enforcing motor-command limits;
- executing the timed navigation stop.

### Crop-Monitoring Controller

[`firmware/crop_monitoring_controller/crop_monitoring_controller.ino`](firmware/crop_monitoring_controller/crop_monitoring_controller.ino)

Responsible for:

- reading temperature and humidity;
- displaying environmental readings;
- timing the soil-inspection sequence;
- actuating the servo-driven probe;
- reading soil moisture;
- displaying the soil measurement.

## Demonstration

### Autonomous Line Following

[View line-following demonstration](media/line_following_demo.mp4)

### Crop-Monitoring Display

[View crop-monitoring demonstration](media/crop_monitoring_display.mp4)

## Repository Structure

```text
farming-assistance-robot/
├── README.md
├── .gitignore
├── firmware/
│   ├── navigation_controller/
│   │   └── navigation_controller.ino
│   └── crop_monitoring_controller/
│       └── crop_monitoring_controller.ino
├── docs/
│   ├── architecture.md
│   ├── hardware.md
│   ├── control-and-sensing.md
│   └── project-development.md
└── media/
    ├── robot_line_following.jpg
    ├── line_following_demo.mp4
    └── crop_monitoring_display.mp4
```

## Documentation

- [System architecture](docs/architecture.md)
- [Hardware and pin allocation](docs/hardware.md)
- [Navigation control and crop sensing](docs/control-and-sensing.md)
- [Project development](docs/project-development.md)

## Engineering Focus

FAR demonstrates integration across several embedded-robotics domains:

- feedback control;
- multi-sensor perception;
- differential-drive motor control;
- timed autonomous behavior;
- electromechanical actuation;
- environmental sensing;
- multi-controller system partitioning.

The design provides a practical foundation for future agricultural robotics systems that combine autonomous mobility with distributed crop monitoring.
