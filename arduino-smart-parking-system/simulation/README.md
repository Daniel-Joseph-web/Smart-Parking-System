# Simulation

The circuit can be run in the browser on Mokxi:

[Smart parking system (fork) by Joseph Daniel](https://mokxi.com/p/GgaUvlrNuhoQzcrO?utm_source=share&utm_medium=link&ref=joseph-daniel)

The diagram in [docs/circuit-diagram.png](../docs/circuit-diagram.png) is a screenshot of that simulation. It shows the Arduino Uno, both HC-SR04 sensors, the servo, the 16x2 I2C LCD (`Parking: FREE` / `Gate: CLOSED`), three LEDs with resistors, the buzzer and the breadboard.

## Running it

1. Open the link above and press **Run** to interact with the circuit.
2. To use the cleaned sketch from this repo, open the project in the Mokxi editor, select the Arduino Uno board, and paste `src/smart_parking.ino` into its Firmware panel.
3. Use the Serial Monitor to watch the distances and `Parking: FREE` / `FULL` status once a second.

If the shared Mokxi project is missing the parking-bay sensor, wire a second HC-SR04 to pins 4 (TRIG) and 5 (ECHO). Without that sensor `readDistance()` times out, `bayOccupied` stays `false` and the access-denied case never runs. See [hardware/pin-configuration.md](../hardware/pin-configuration.md).
