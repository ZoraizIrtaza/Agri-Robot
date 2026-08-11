# Project Development

## Design Objective

The project was developed to reduce repetitive manual monitoring in greenhouse environments by combining autonomous movement with direct crop-condition sensing.

The design problem was divided into two main functions:

1. move reliably along a predefined route;
2. collect useful environmental and soil information at repeated inspection points.

## Development Method

### 1. Mobile Platform

A differential-drive chassis was assembled around two DC motors and an L298N motor driver. This provided independent left- and right-wheel control for steering.

### 2. Route Detection

A five-sensor IR array was integrated to detect the position of the route line. Early movement logic was developed into a feedback-based controller so steering corrections could respond to the magnitude and direction of line-position error.

### 3. Feedback Tuning

The navigation firmware was tuned experimentally on the physical robot. The final controller structure calculates proportional, integral, and derivative terms and applies the resulting correction to the two motor commands.

The implemented tuning uses:

```text
Kp = 13
Ki = 0
Kd = 50
```

### 4. Crop-Monitoring Subsystem

A second Arduino was used for the crop-monitoring workload. The sensing subsystem integrates:

- DHT11 environmental sensing;
- analog soil-moisture sensing;
- LCD output;
- servo-based probe deployment.

### 5. Timed Inspection

The mobile and sensing controllers were programmed with timed operating cycles. The navigation controller creates periodic stationary intervals, while the monitoring controller deploys the soil probe and presents the measurement.

### 6. Physical Integration

The controllers, motor driver, sensors, display, power wiring, and actuator were mounted on the mobile platform. The complete system was tested as an integrated prototype rather than as isolated sensor demonstrations.

## Engineering Outcomes

The completed prototype demonstrates:

- closed-loop steering using a multi-sensor input;
- differential-drive motion control;
- real-time embedded decision making;
- integration of navigation and crop-monitoring functions;
- physical sensor deployment using an electromechanical actuator;
- partitioning of a robotic system across multiple microcontrollers.

## Application Direction

The same system architecture can be extended toward practical agricultural robotics by adding obstacle perception, calibrated agronomic sensing, wireless telemetry, autonomous docking, and long-term crop-data collection.
