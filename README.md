# Smart Parking System

A single-bay parking barrier built on an Arduino Uno. Two HC-SR04 ultrasonic sensors watch the entrance and the parking bay; a servo-operated barrier opens when a car arrives and the bay is free. A 16x2 I2C LCD, three LEDs and a buzzer show the current status.

![Working hardware — parking free, gate open](media/parking-system-front.jpg)

[Demo — run the circuit in Mokxi](https://mokxi.com/p/APXWzouKcLyUz02o?utm_source=share&utm_medium=link&ref=joseph-daniel)

Bench prototype. First photo: LCD `Parking: FREE` / `Gate: OPEN`, yellow LED on. Then the bay-full case, idle (free + closed), and an overhead of the wiring. See [simulation/README.md](simulation/README.md) for how to run the sim. Circuit diagram: [docs/circuit-diagram.png](docs/circuit-diagram.png).

![Bay full, gate closed](media/parking-system-full.jpg)

![Bay free, gate closed](media/parking-system-free.jpg)

![Overhead wiring](media/parking-system-overhead.jpg)

## What it does

- Entrance sensor sees a car within 50 cm and the bay sensor says the bay is free: the servo swings the barrier to 90 degrees and a short beep sounds.
- The barrier stays up while the car is in the entrance zone, then closes 1.5 s after the entrance clears.
- If the bay is occupied, the barrier stays down, `ACCESS DENIED` appears on the LCD and a longer tone plays until the car leaves the entrance.
- The LCD shows `Parking: FREE` / `Parking: FULL` on line 1 and the gate state on line 2. Red means full, yellow means gate open, green means free and closed.

## Limitations

- One parking space only. There is no second bay, no queue and no payment logic.
- The barrier closes 1.5 s after the entrance sensor is clear. There is no extra sensor on the arm, so the gate can come down on a car that is still passing under it if the entrance reading drops early.

## Getting started

1. Open `src/smart_parking.ino` in the Arduino IDE.
2. Install **LiquidCrystal_I2C** via Sketch > Include Library > Manage Libraries. `Servo` and `Wire` are bundled with the IDE.
3. Wire the circuit using [hardware/pin-configuration.md](hardware/pin-configuration.md) and [docs/circuit-diagram.png](docs/circuit-diagram.png).
4. Select Arduino Uno and the correct port, then upload.
5. Open the Serial Monitor at 9600 baud. Once a second it prints `Entry: … cm | Park: … cm | Occupied: yes/no`. Occupancy and gate text live on the LCD, not on Serial.

If your LCD I2C backpack is not at `0x27`, change the address in the `lcd` declaration near the top of the sketch. Thresholds, servo angles and timings are constants in the same place.

## Project layout

```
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
│   ├── parking-system-full.jpg
│   ├── parking-system-free.jpg
│   └── parking-system-overhead.jpg
└── simulation/
    └── README.md
```

## Documentation

- [Components and BOM](hardware/components.md)
- [Pin configuration](hardware/pin-configuration.md)
- [System architecture](docs/system-architecture.md)
- [Working principle](docs/working-principle.md)
- [Flowchart](docs/flowchart.png)
- [Simulation notes](simulation/README.md)

## License

MIT — see [LICENSE](LICENSE).
