# Pin Configuration

All pin numbers refer to the Arduino Uno. Sensor distances are in centimetres.

## Digital pins

| Arduino pin | Mode | Connected to | Function |
| --- | --- | --- | --- |
| 2 | OUTPUT | Entrance HC-SR04 TRIG | Trigger pulse |
| 3 | INPUT | Entrance HC-SR04 ECHO | Echo pulse |
| 4 | OUTPUT | Parking bay HC-SR04 TRIG | Trigger pulse |
| 5 | INPUT | Parking bay HC-SR04 ECHO | Echo pulse |
| 6 | PWM OUTPUT | Servo signal | Barrier at 0 or 90 degrees |
| 7 | OUTPUT | Red LED (via resistor) | Bay occupied |
| 8 | OUTPUT | Green LED (via resistor) | Bay free, gate closed |
| 9 | OUTPUT | Yellow LED (via resistor) | Gate open |
| 10 | OUTPUT | Buzzer signal | Access beeps |

## I2C pins

| Arduino pin | Connected to | Function |
| --- | --- | --- |
| A4 (SDA) | LCD I2C SDA | I2C data |
| A5 (SCL) | LCD I2C SCL | I2C clock |

The LCD is initialised at address `0x27` with 16 columns and 2 rows.

## Power and ground

- 5 V: LCD VCC, servo V+, sensor VCC (5 V HC-SR04), buzzer V+ if applicable
- GND: common ground for Arduino, LCD, servo, both sensors, buzzer and all LED cathodes
- LEDs: each anode connects to its pin through a 220 ohm resistor; cathodes go to GND

## Sketch constants

| Constant | Value | Meaning |
| --- | --- | --- |
| `ENTRY_RANGE` | 50 cm | Closer than this at the entrance counts as a waiting car |
| `PARK_OCCUPIED` | 35 cm | Below this, the bay is taken |
| `PARK_VACANT` | 45 cm | Above this, the bay is free |
| `GATE_CLOSED` | 0 deg | Servo position with the barrier down |
| `GATE_OPEN` | 90 deg | Servo position with the barrier up |
| `SENSOR_INTERVAL` | 100 ms | Time between sensor reads |
| `GATE_HOLD` | 1500 ms | Delay before closing after the entrance clears |
| `LOG_INTERVAL` | 1000 ms | Serial Monitor print interval |

Change these at the top of `src/smart_parking.ino` to suit your sensor mounting height and barrier geometry.
