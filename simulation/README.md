# Simulation

The circuit can be run in the browser on Mokxi:

[Smart parking system by Joseph Daniel](https://mokxi.com/p/APXWzouKcLyUz02o?utm_source=share&utm_medium=link&ref=joseph-daniel)

The diagram in [docs/circuit-diagram.png](../docs/circuit-diagram.png) is a screenshot of the Mokxi circuit. It shows the Arduino Uno, both HC-SR04 sensors, the servo, the 16x2 I2C LCD (`Parking: FREE` / `Gate: CLOSED`), three LEDs with resistors, the buzzer and the breadboard.

## Running it

1. Open the link above and press **Run** to interact with the circuit.
2. To use the cleaned sketch from this repo, open the project in the Mokxi editor, select the Arduino Uno board, and paste `src/smart_parking.ino` into its Firmware panel.
3. Use the Serial Monitor at 9600 baud. Once a second the sketch prints `Entry: … cm | Park: … cm | Occupied: yes/no`. `Parking: FREE` / `FULL` and the gate text are on the LCD, not on Serial.

The shared project includes both HC-SR04P sensors. Entrance sensor: TRIG 2, ECHO 3. Parking-bay sensor: TRIG 4, ECHO 5. See [hardware/pin-configuration.md](../hardware/pin-configuration.md).
