# Smart Parking System

An Arduino Uno project for a single parking bay with an automatic barrier. Two ultrasonic sensors check the entrance and the bay; a servo lifts the barrier when a car arrives and the bay is free. Status is shown on a 16x2 I2C LCD, three LEDs and a buzzer.

## Simulation

Try the circuit in Mokxi: [Smart parking system (fork)](https://mokxi.com/p/GgaUvlrNuhoQzcrO?utm_source=share&utm_medium=link&ref=joseph-daniel)

Note: the shared simulation wires one ultrasonic sensor to pins 2 and 3 (the entrance). The sketch also reads a second sensor on pins 4 and 5 for the parking bay; with no second sensor connected, those readings time out and the bay stays `FREE`, so the entrance gate still works.

## Parts

- Arduino Uno R3
- 2 x HC-SR04 ultrasonic sensors (entrance and parking bay)
- 1 x hobby servo (barrier)
- 1 x 16x2 character LCD with I2C backpack (address `0x27`)
- 3 x LED + 3 x 220 ohm resistor (red, yellow, green)
- 1 x buzzer
- Half breadboard and jumper wires

## Wiring

| Component | Pin | Arduino pin |
| --- | --- | --- |
| Entrance sensor | TRIG / ECHO | 2 / 3 |
| Parking bay sensor | TRIG / ECHO | 4 / 5 |
| Servo | PWM signal | 6 |
| Red LED (bay full) | anode via resistor | 7 |
| Green LED (bay free) | anode via resistor | 8 |
| Yellow LED (gate open) | anode via resistor | 9 |
| Buzzer | signal | 10 |
| LCD I2C | SDA / SCL | A4 / A5 |

All grounds are common, and the sensors/servo/LCD are powered from the Uno (5 V, or 3.3 V for the HC-SR04P variant used in the simulation).

## How it works

The sketch reads both sensors every 100 ms. `pulseIn()` measures the echo time and converts it to centimetres; a timeout returns `-1` and is ignored.

- **Entrance sensor:** anything closer than 50 cm counts as a car waiting at the barrier.
- **Parking sensor:** below 35 cm means the bay is occupied, above 45 cm means it is free. The gap between those two values is hysteresis — it stops the status from flipping back and forth when an object sits near the threshold.
- **Bay free + car at entrance:** the servo turns to 90 degrees, the buzzer gives a short beep, and the gate stays open as long as the entrance sensor sees the car. Once the entrance is clear, the gate waits 1.5 s and closes back to 0 degrees.
- **Bay occupied + car at entrance:** the gate stays closed, the LCD shows `ACCESS DENIED` and the buzzer sounds a longer tone until the car leaves the entrance.

| Gate state (bay free) | Red | Yellow | Green | LCD line 2 |
| --- | --- | --- | --- | --- |
| Gate closed | off | off | on | `Gate: CLOSED` |
| Gate open | off | on | off | `Gate: OPEN` |
| Access denied | on | off | off | `ACCESS DENIED` |

The red LED also turns on whenever the bay is occupied, regardless of the gate state. Line 1 of the LCD shows `Parking: FREE` or `Parking: FULL`.

## Running it locally

1. Open `smart_parking.ino` in the Arduino IDE.
2. Install **LiquidCrystal_I2C** from Sketch > Include Library > Manage Libraries (`Servo` and `Wire` come with the IDE).
3. Select Arduino Uno and the right COM port, then upload.
4. Open the Serial Monitor at 9600 baud to see the distances and bay status once a second.

If your LCD backpack uses a different I2C address, change `0x27` in the `lcd` declaration. The distance limits, servo angles and gate hold time are all constants near the top of the sketch, so they are easy to tune for your layout.
