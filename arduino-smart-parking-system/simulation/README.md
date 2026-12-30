# Simulation

The circuit can be run in the browser on Mokxi:

[Smart parking system (fork) by Joseph Daniel](https://mokxi.com/p/GgaUvlrNuhoQzcrO?utm_source=share&utm_medium=link&ref=joseph-daniel)

## Running it

1. Open the link above and press **Run** to interact with the circuit.
2. To use the cleaned sketch from this repo, open the project in the Mokxi editor, select the Arduino Uno board, and paste `src/smart_parking.ino` into its Firmware panel.
3. Use the Serial Monitor to watch the distances and `Parking: FREE` / `FULL` status once a second.

## Difference from the full hardware

The shared Mokxi circuit wires **one** HC-SR04P ultrasonic sensor to pins 2 and 3 (the entrance). Pins 4 and 5 — the parking bay sensor in `src/smart_parking.ino` — are not wired in that simulation. With nothing on pins 4 and 5, `readDistance()` times out and returns `-1`, so `bayOccupied` stays `false` and the display stays on `Parking: FREE`.

That means the entrance gate opens normally in the simulation, but the access-denied case needs the second sensor wired to pins 4 (TRIG) and 5 (ECHO) pointing at the parking space. See [hardware/pin-configuration.md](../hardware/pin-configuration.md) and [docs/circuit-diagram.png](../docs/circuit-diagram.png) for those connections.
