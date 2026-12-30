# Smart Parking System

Arduino Uno single-bay parking barrier. Two HC-SR04 ultrasonic sensors watch the entrance and the bay. A servo opens the gate when a car arrives and the space is free. Status is shown on a 16x2 LCD, three LEDs and a buzzer.

![Working hardware — parking free, gate open](arduino-smart-parking-system/media/parking-system-front.jpg)

Bench prototype. The LCD reads `Parking: FREE` / `Gate: OPEN`, the yellow LED is on and the servo is at the open position.

Project files live in [arduino-smart-parking-system/](arduino-smart-parking-system/).

- Sketch: [src/smart_parking.ino](arduino-smart-parking-system/src/smart_parking.ino)
- Circuit (Mokxi screenshot): [docs/circuit-diagram.png](arduino-smart-parking-system/docs/circuit-diagram.png)
- Flowchart: [docs/flowchart.png](arduino-smart-parking-system/docs/flowchart.png)
- Run it in the browser: [Mokxi simulation](https://mokxi.com/p/APXWzouKcLyUz02o?utm_source=share&utm_medium=link&ref=joseph-daniel)
