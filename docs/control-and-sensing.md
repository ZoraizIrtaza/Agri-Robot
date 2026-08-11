# Navigation Control and Crop Sensing

## Five-Sensor Line Detection

The navigation system reads five digital IR sensors:

```text
S1  S2  S3  S4  S5
Left      Center      Right
```

The firmware maps selected sensor states to a discrete tracking error:

| Sensor Pattern (`S1 S2 S3 S4 S5`) | Error |
|---|---:|
| `1 1 1 1 1` | 0 |
| `1 1 0 1 1` | 0 |
| `1 0 1 1 1` | +5 |
| `0 1 1 1 1` | +10 |
| `1 1 1 0 1` | -5 |
| `1 1 1 1 0` | -10 |
| `1 1 0 0 1` | -5 |
| `1 0 0 1 1` | +5 |
| `0 0 0 1 1` | +10 |
| `1 1 0 0 0` | -10 |
| `0 0 0 0 0` | Stop |

Positive and negative errors produce steering corrections in opposite directions.

## Feedback Controller

The controller maintains three terms:

```text
P = error
I = I + error
D = error - lastError
```

and computes:

```text
motorCorrection = P×Kp + I×Ki + D×Kd
```

The firmware tuning is:

```text
Kp = 13
Ki = 0
Kd = 50
```

The controller is implemented in PID form. With `Ki = 0` in this tuning, the integral contribution is inactive.

The motor commands are then generated as:

```text
rightSpeed = baseSpeed + motorCorrection
leftSpeed  = baseSpeed - motorCorrection
```

with:

```text
baseSpeed = 90
command limit = ±130
```

The sign of each motor command determines the direction output sent to the L298N.

## Timed Navigation Stop

The navigation controller tracks elapsed runtime and executes a stop after approximately 20 seconds. The platform remains stopped for approximately 10 seconds before the navigation timer restarts.

This creates a recurring stationary interval for crop inspection.

## Environmental Monitoring

The monitoring controller uses a DHT11 sensor to read:

- temperature;
- relative humidity.

Values are shown on the 16×2 I2C LCD during normal monitoring.

## Soil-Moisture Inspection

The monitoring controller also reads the soil sensor through analog input `A0`.

During the inspection sequence:

1. the LCD is cleared;
2. the servo moves the probe from its raised position toward the soil;
3. the analog soil value is sampled;
4. the result is displayed as the system's relative soil-water indicator;
5. the reading remains visible for the measurement interval;
6. the servo returns the probe to the raised position.

The servo movement is generated directly by pulse timing in the firmware.

## Monitoring Timing

The crop-monitoring controller begins the soil-inspection sequence after approximately 22 seconds of normal monitoring. After the probe is retracted, the sensing timer restarts.
