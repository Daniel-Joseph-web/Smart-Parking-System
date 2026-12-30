# System Architecture

The sketch runs as a single polling loop on the Arduino Uno. There is no RTOS or interrupt-driven sensing — every 100 ms the loop samples both sensors, updates the gate state, then refreshes the outputs.

![Circuit diagram from the Mokxi simulation](circuit-diagram.png)

## Blocks

**Sensing** — Two HC-SR04 ultrasonic modules. `readDistance(trigPin, echoPin)` sends a 10 us trigger pulse and times the echo with `pulseIn()` (25 ms timeout, roughly 4 m). A timeout returns `-1`, which the rest of the code treats as "nothing detected" rather than a distance. The entrance sensor watches for a car at the barrier; the bay sensor watches for a car in the space.

**Decision** — `updateGate()` holds one of three states: `IDLE` (gate closed, waiting for a car), `OPEN` (gate raised, waiting for the entrance to clear) and `FULL` (car turned away because the bay is occupied). `bayOccupied` is updated separately with hysteresis from the bay sensor. `updateGate()` only decides state transitions; it does not read pins directly beyond the cached `carAtEntrance()` check.

**Actuation** — `openGate()` and `closeGate()` move the servo to 90 or 0 degrees, set the state and emit a short status message on Serial. The buzzer is triggered directly from the decision function: 1000 Hz for 150 ms on opening, 500 Hz for 500 ms on denial.

**Indication** — `updateLEDs()` maps `bayOccupied` and `gateState` to the three LEDs; `updateLCD()` writes the occupancy line and the gate state line, padding each to 16 characters so shorter messages clear the old text.

![Control flowchart](flowchart.png)

## Data flow

1. `loop()` checks `millis() - lastReadTime >= SENSOR_INTERVAL`.
2. `readSensors()` pings the entrance sensor, waits 60 ms for the echo to settle, pings the bay sensor, then applies hysteresis to `bayOccupied`.
3. `updateGate()` runs the state machine using `carAtEntrance()` and `bayOccupied`, and records `lastSeenTime` whenever a car is in the entrance zone.
4. `updateLEDs()` and `updateLCD()` reflect the new state.
5. Once per second, `loop()` prints `Entry: … cm | Park: … cm | Occupied: yes/no` to Serial at 9600 baud. Parking free/full and the gate text are written to the LCD, not Serial.

## Timing

| Interval | Value | Reason |
| --- | --- | --- |
| Sensor poll | 100 ms | Fast enough to catch a car approaching the barrier without constant I2C traffic |
| Gap between pings | 60 ms | Lets the first sensor's ultrasonic echo die down before the second ping |
| Gate hold | 1500 ms | Gives the car time to pass through after it leaves the entrance sensor's range |
| Serial log | 1000 ms | Readable debug output without flooding the Serial Monitor |

`millis()` is used throughout instead of `delay()` for scheduling, so the loop keeps polling sensors while the gate is held open. The only blocking delays are the 10 us trigger pulse, the 60 ms inter-ping settle and the 1.5 s startup splash screen.
