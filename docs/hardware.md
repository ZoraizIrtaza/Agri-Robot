# Hardware and Pin Allocation

## Main Hardware

| Component | Role |
|---|---|
| Arduino Uno ×2 | Navigation and crop-monitoring processing |
| L298N motor driver | Left/right DC motor drive |
| DC gear motors | Differential-drive locomotion |
| Five IR sensors | Line-position sensing |
| DHT11 | Temperature and humidity |
| Soil-moisture sensor | Soil-condition measurement |
| Servo motor | Soil-probe deployment |
| 16×2 I2C LCD | Sensor-data display |
| Robot chassis | Mechanical platform |

## Navigation Controller Pin Allocation

The navigation firmware uses:

| Signal | Arduino Pin |
|---|---:|
| IR sensor 1 | D6 |
| IR sensor 2 | D8 |
| IR sensor 3 | D9 |
| IR sensor 4 | D4 |
| IR sensor 5 | D5 |
| Left motor PWM | D10 |
| Right motor PWM | D11 |
| Left motor direction 1 | A1 |
| Left motor direction 2 | A0 |
| Right motor direction 1 | A2 |
| Right motor direction 2 | A3 |
| Status LED | D13 |

The analog pins used for motor direction are configured as digital outputs.

## Crop-Monitoring Controller Pin Allocation

| Signal | Arduino Pin |
|---|---:|
| DHT11 data | D4 |
| Soil-moisture analog output | A0 |
| Servo control | D12 |
| LCD | I2C interface |

The LCD is configured at I2C address `0x27`.

## Mechanical Arrangement

The mobile platform carries the sensing electronics and display while the IR sensor array is positioned to observe the route line. A servo-driven mechanism moves the soil-moisture probe downward during an inspection cycle and retracts it afterward.

### Electronics Assembly

![Electronics assembly](../media/electronics_assembly.jpg)

### Sensor / Actuation Assembly

![Sensor assembly](../media/sensor_assembly.jpg)

## Power and Drive

The L298N provides bidirectional drive for the two DC motors. Motor speed is controlled through PWM signals on the left and right enable channels, while four direction lines determine wheel rotation.

The controller electronics, sensing subsystem, drive electronics, and servo require a common electrical reference and a power arrangement appropriate for their respective loads.
