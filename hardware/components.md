# Components

Bill of materials for one parking bay with an automatic barrier.

| # | Component | Qty | Purpose | Notes |
| --- | --- | --- | --- | --- |
| 1 | Arduino Uno R3 | 1 | Controller | Reads sensors, drives servo, LEDs, buzzer and LCD |
| 2 | HC-SR04 ultrasonic sensor | 2 | Distance measurement | One at the entrance, one at the parking bay |
| 3 | Hobby servo (SG90 or similar) | 1 | Barrier arm | 0 degrees = closed, 90 degrees = open |
| 4 | 16x2 character LCD with I2C backpack | 1 | Status display | Default I2C address `0x27`, 16 columns x 2 rows |
| 5 | Red LED | 1 | Bay full indicator | Via 220 ohm resistor |
| 6 | Yellow LED | 1 | Gate open indicator | Via 220 ohm resistor |
| 7 | Green LED | 1 | Bay free / gate closed indicator | Via 220 ohm resistor |
| 8 | 220 ohm resistor | 3 | LED current limiting | One in series with each LED |
| 9 | Piezo buzzer | 1 | Audible feedback | Short beep on open, longer tone on access denied |
| 10 | Half breadboard | 1 | Prototyping | Common ground and 5 V rail for LEDs, sensors and buzzer |
| 11 | Jumper wires | as needed | Connections | Male-to-male and male-to-female as required |
| 12 | Barrier arm / linkage | 1 | Mechanical gate | Attached to the servo horn |

## Power notes

- The Arduino Uno is a 5 V board. For the bench build, the Uno 5 V pin feeds the LCD, both sensors, LEDs and buzzer. Wire each HC-SR04 VCC to 5 V and ECHO straight to the Uno. A servo that is lifting the arm can brown out USB power; if the board resets when the gate moves, power the servo from a separate 5 V supply and join the grounds.
- Mokxi's ultrasonic part is labelled HC-SR04P (3.3–5 V). Same four pins and the same sketch. On real hardware a common 5 V HC-SR04 is the part to buy.

See [pin-configuration.md](pin-configuration.md) for the exact wiring and [circuit-diagram.png](../docs/circuit-diagram.png) for the connection diagram.
