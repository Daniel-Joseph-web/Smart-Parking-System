// Smart parking barrier - Arduino Uno
// Two HC-SR04 sensors (entrance and parking bay), a servo gate,
// 16x2 I2C LCD, three status LEDs and a buzzer.

#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <string.h>

// Pins
const int ENTRY_TRIG  = 2;
const int ENTRY_ECHO  = 3;
const int PARK_TRIG   = 4;
const int PARK_ECHO   = 5;
const int SERVO_PIN   = 6;
const int RED_LED     = 7;
const int GREEN_LED   = 8;
const int YELLOW_LED  = 9;
const int BUZZER      = 10;

// Distances in cm
const int ENTRY_RANGE    = 50;  // car waiting at the barrier
const int PARK_OCCUPIED  = 35;  // bay below this = taken
const int PARK_VACANT    = 45;  // bay above this = free

const int GATE_CLOSED = 0;
const int GATE_OPEN   = 90;

const unsigned long SENSOR_INTERVAL = 100;
const unsigned long GATE_HOLD       = 1500;  // keep gate up after the entrance clears
const unsigned long LOG_INTERVAL    = 1000;

Servo gateServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

enum GateState { IDLE, OPEN, FULL };
GateState gateState = IDLE;

float entryDistance = -1;
float parkDistance = -1;
bool bayOccupied = false;

unsigned long lastReadTime = 0;
unsigned long lastLogTime = 0;
unsigned long lastSeenTime = 0;

// Returns -1 if no echo comes back before the timeout
float readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long pulse = pulseIn(echoPin, HIGH, 25000UL);
  if (pulse == 0) return -1;

  return pulse * 0.0343 / 2.0;
}

void readSensors() {
  entryDistance = readDistance(ENTRY_TRIG, ENTRY_ECHO);
  delay(60);  // let the first echo settle before pinging the other sensor
  parkDistance = readDistance(PARK_TRIG, PARK_ECHO);

  // Hysteresis so a car right at the limit doesn't flicker free/full
  if (parkDistance > 0) {
    if (parkDistance < PARK_OCCUPIED) bayOccupied = true;
    else if (parkDistance > PARK_VACANT) bayOccupied = false;
  }
}

bool carAtEntrance() {
  return entryDistance > 0 && entryDistance < ENTRY_RANGE;
}

void updateLEDs() {
  digitalWrite(RED_LED,    bayOccupied ? HIGH : LOW);
  digitalWrite(YELLOW_LED, (!bayOccupied && gateState == OPEN) ? HIGH : LOW);
  digitalWrite(GREEN_LED,  (!bayOccupied && gateState != OPEN) ? HIGH : LOW);
}

void lcdLine(int row, const char *text) {
  lcd.setCursor(0, row);
  lcd.print(text);
  // Pad the rest of the line so shorter text clears old characters
  for (int i = strlen(text); i < 16; i++) lcd.print(' ');
}

void updateLCD() {
  lcdLine(0, bayOccupied ? "Parking: FULL" : "Parking: FREE");

  switch (gateState) {
    case IDLE: lcdLine(1, "Gate: CLOSED");    break;
    case OPEN: lcdLine(1, "Gate: OPEN");      break;
    case FULL: lcdLine(1, "ACCESS DENIED");   break;
  }
}

void openGate() {
  gateServo.write(GATE_OPEN);
  gateState = OPEN;
  lastSeenTime = millis();
  tone(BUZZER, 1000, 150);
  Serial.println("Gate opened");
}

void closeGate() {
  gateServo.write(GATE_CLOSED);
  gateState = IDLE;
  Serial.println("Gate closed");
}

void updateGate() {
  bool carWaiting = carAtEntrance();

  switch (gateState) {
    case IDLE:
      if (carWaiting) {
        if (!bayOccupied) {
          Serial.println("Vehicle detected");
          openGate();
        } else {
          gateState = FULL;
          tone(BUZZER, 500, 500);
          Serial.println("Parking full - access denied");
        }
      }
      break;

    case OPEN:
      // Hold the gate while a car is still in the entrance zone,
      // then close 1.5 s after it moves out of range
      if (carWaiting) {
        lastSeenTime = millis();
      } else if (millis() - lastSeenTime >= GATE_HOLD) {
        closeGate();
      }
      break;

    case FULL:
      if (!carWaiting) {
        gateState = IDLE;
        Serial.println("System ready");
      }
      break;
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(ENTRY_TRIG, OUTPUT);
  pinMode(ENTRY_ECHO, INPUT);
  pinMode(PARK_TRIG, OUTPUT);
  pinMode(PARK_ECHO, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(GATE_CLOSED);

  lcd.init();
  lcd.backlight();
  lcdLine(0, "SMART PARKING");
  lcdLine(1, "INITIALIZING...");
  delay(1500);
  lcd.clear();

  Serial.println("Smart parking system ready");
}

void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= SENSOR_INTERVAL) {
    lastReadTime = now;

    readSensors();
    updateGate();
    updateLEDs();
    updateLCD();
  }

  // Debug readings once a second instead of flooding the serial monitor
  if (now - lastLogTime >= LOG_INTERVAL) {
    lastLogTime = now;
    Serial.print("Entry: ");
    Serial.print(entryDistance);
    Serial.print(" cm | Park: ");
    Serial.print(parkDistance);
    Serial.print(" cm | Occupied: ");
    Serial.println(bayOccupied ? "yes" : "no");
  }
}
