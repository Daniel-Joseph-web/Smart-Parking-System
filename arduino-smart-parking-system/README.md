# Arduino Smart Parking System

A single-bay parking barrier built on an Arduino Uno. Two HC-SR04 ultrasonic sensors watch the entrance and the parking bay; a servo-operated barrier opens when a car arrives and the bay is free. A 16x2 I2C LCD, three LEDs and a buzzer show the current status.

## Simulation

Run the circuit in Mokxi: [Smart parking system (fork)](https://mokxi.com/p/GgaUvlrNuhoQzcrO?utm_source=share&utm_medium=link&ref=joseph-daniel)

See [simulation/README.md](simulation/README.md) for how to run it. The circuit diagram in [docs/circuit-diagram.png](docs/circuit-diagram.png) is a screenshot of that simulation.

## Project layout

```
arduino-smart-parking-system/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── smart_parking.ino
├── hardware/
│   ├── components.md
│   └── pin-configuration.md
├── docs/
│   ├── system-architecture.md
│   ├── working-principle.md
│   ├── circuit-diagram.png
│   └── flowchart.png
├── media/
│   ├── parking-system-front.jpg
│   ├── parking-system-side.jpg
│   └── demonstration.mp4
└── simulation/
    └── README.md
```

`media/README.md` explains which photos and video to add there from the physical build.

## What it does

- Entrance sensor sees a car within 50 cm and the bay sensor says the bay is free: the servo swings the barrier to 90 degrees and a short beep sounds.
- The barrier stays up while the car is in the entrance zone, then closes 1.5 s after the entrance clears.
- If the bay is occupied, the barrier stays down, `ACCESS DENIED` appears on the LCD and a longer tone plays until the car leaves the entrance.
- The LCD shows `Parking: FREE` / `Parking: FULL` on line 1 and the gate state on line 2. Red means full, yellow means gate open, green means free and closed.

## Getting started

1. Open `src/smart_parking.ino` in the Arduino IDE.
2. Install **LiquidCrystal_I2C** via Sketch > Include Library > Manage Libraries. `Servo` and `Wire` are bundled with the IDE.
3. Wire the circuit using [hardware/pin-configuration.md](hardware/pin-configuration.md) and [docs/circuit-diagram.png](docs/circuit-diagram.png).
4. Select Arduino Uno and the correct port, then upload.
5. Open the Serial Monitor at 9600 baud for distance readings and state messages.

If your LCD I2C backpack is not at `0x27`, change the address in the `lcd` declaration near the top of the sketch. Thresholds, servo angles and timings are constants in the same place.

## Documentation

- [Components and BOM](hardware/components.md)
- [Pin configuration](hardware/pin-configuration.md)
- [System architecture](docs/system-architecture.md)
- [Working principle](docs/working-principle.md)
- [Simulation notes](simulation/README.md)

## License

MIT — see [LICENSE](LICENSE).
