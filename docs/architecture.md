# System Architecture

## Overview

FAR uses two Arduino Uno controllers to separate the mobility-control workload from crop-condition monitoring.

```mermaid
flowchart TB
    subgraph Navigation
        IR[Five IR Sensors] --> A1[Arduino Uno<br/>Navigation Controller]
        A1 --> E[Line Error Estimation]
        E --> PID[PID-Form Correction]
        PID --> L298[L298N Motor Driver]
        L298 --> LM[Left DC Motor]
        L298 --> RM[Right DC Motor]
    end

    subgraph Crop Monitoring
        DHT[DHT11] --> A2[Arduino Uno<br/>Crop-Monitoring Controller]
        SOIL[Soil-Moisture Sensor] --> A2
        A2 --> LCD[16×2 I2C LCD]
        A2 --> SERVO[Servo]
        SERVO --> PROBE[Deployable Soil Probe]
    end
```

## Navigation Subsystem

The navigation controller reads five digital IR inputs arranged from the left side of the robot to the right side. Their combined state determines the robot's position relative to the route line.

The firmware assigns a discrete tracking error to each recognized sensor pattern. That error is passed to the feedback controller, which changes the two wheel commands in opposite directions to steer the robot back toward the route center.

The resulting commands are passed to the L298N motor-driver interface. The firmware controls both PWM magnitude and motor direction.

A timer in the navigation loop produces periodic stops during the inspection sequence.

## Crop-Monitoring Subsystem

The second controller handles the slower sensing and actuation tasks:

- DHT11 temperature and humidity acquisition;
- soil-moisture acquisition;
- LCD output;
- timed servo movement.

Temperature and humidity are displayed continuously during normal operation. At the inspection interval, the servo deploys the soil probe, the soil reading is displayed, and the probe is then retracted.

## System Partitioning

Separating navigation and monitoring gives each controller a clear real-time responsibility:

| Controller | Primary Responsibility |
|---|---|
| Navigation Arduino | Route tracking and motor control |
| Monitoring Arduino | Environmental sensing, soil inspection, LCD and servo |

This avoids placing LCD updates, sensor delays, and servo timing inside the line-following control loop.
