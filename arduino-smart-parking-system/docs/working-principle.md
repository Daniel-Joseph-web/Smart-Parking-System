# Working Principle

## Distance measurement

Each HC-SR04 is triggered with a 10 us HIGH pulse on TRIG. The sensor returns a HIGH pulse on ECHO whose length is the round-trip time of the sound wave. The sketch converts that pulse to centimetres:

```
distance = pulse_width_us * 0.0343 / 2
```

`0.0343 cm/us` is the speed of sound at room temperature, divided by 2 because the pulse travels to the object and back. If `pulseIn()` times out after 25 ms it returns 0, and `readDistance()` returns `-1` so the reading is ignored.

## Deciding if the bay is occupied

A single cutoff distance would make the status flicker when a car or its bumper sits near the threshold. The sketch uses two limits instead:

- Below **35 cm** (`PARK_OCCUPIED`) → `bayOccupied = true`
- Above **45 cm** (`PARK_VACANT`) → `bayOccupied = false`
- Between 35 and 45 cm → keep the previous state

This band is hysteresis. The bay sensor should be pointed down at the parking spot so an empty bay reads well above 45 cm and a parked car reads well below 35 cm.

A car is counted at the entrance when `0 < entryDistance < 50 cm`. Negative readings (no echo) never trigger the gate.

## Gate states

| State | Condition | Action |
| --- | --- | --- |
| `IDLE` | Car at entrance, bay free | Print "Vehicle detected", call `openGate()` → `OPEN` |
| `IDLE` | Car at entrance, bay occupied | `FULL`, 500 Hz tone for 500 ms, print "Parking full - access denied" |
| `OPEN` | Car still within 50 cm | Refresh `lastSeenTime`, keep gate up |
| `OPEN` | Entrance clear for >= 1.5 s | Call `closeGate()` → `IDLE` |
| `FULL` | Entrance clear | Return to `IDLE`, print "System ready" |

`openGate()` writes 90 degrees to the servo, sets `lastSeenTime = millis()` and sounds a 1000 Hz beep for 150 ms. `closeGate()` writes 0 degrees and returns the state to `IDLE`. The gate never opens while `bayOccupied` is true.

## Outputs

| Condition | Red | Yellow | Green | LCD line 1 | LCD line 2 |
| --- | --- | --- | --- | --- | --- |
| Bay free, gate closed | off | off | on | `Parking: FREE` | `Gate: CLOSED` |
| Bay free, gate open | off | on | off | `Parking: FREE` | `Gate: OPEN` |
| Bay occupied, normal | on | off | off | `Parking: FULL` | `Gate: CLOSED` or `Gate: OPEN` |
| Car denied entry | on | off | off | `Parking: FULL` | `ACCESS DENIED` |

Red takes priority over yellow and green, so an occupied bay is always indicated even while the barrier is open or a car is being turned away.

## Tuning

- Mount the entrance sensor so a car waiting at the barrier reads under 50 cm, and passing traffic behind the line does not.
- Adjust `PARK_OCCUPIED` and `PARK_VACANT` to match the height of the bay sensor and the height of a car's bonnet.
- Adjust `GATE_HOLD` if cars are slow to clear the entrance sensor: increase it to keep the barrier up longer after the entrance reads clear.
- If the LCD shows garbled characters, change `0x27` to your backpack's I2C address (common alternatives are `0x3F` and `0x20`).
