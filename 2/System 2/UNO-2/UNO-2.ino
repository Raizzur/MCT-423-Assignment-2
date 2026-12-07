// SYSTEM 2 - UNO 2 (RECEIVER): receives a command, drives the LEDs
// LEDs (pin -> 220 ohm -> LED anode, cathode -> GND): A=13, B=12, C=11, D=10

const int ledA = 13;
const int ledB = 12;
const int ledC = 11;
const int ledD = 10;

void setLEDs(int a, int b, int c, int d) {
  digitalWrite(ledA, a);
  digitalWrite(ledB, b);
  digitalWrite(ledC, c);
  digitalWrite(ledD, d);
}

void setup() {
  Serial.begin(9600);
  pinMode(ledA, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(ledC, OUTPUT);
  pinMode(ledD, OUTPUT);
  setLEDs(LOW, LOW, LOW, LOW);
}

void loop() {
  while (Serial.available() > 0) {
    switch ((char)Serial.read()) {
      case 'M': setLEDs(HIGH, HIGH, HIGH, HIGH); break;  // Move
      case 'L': setLEDs(LOW,  HIGH, LOW,  HIGH); break;  // Left
      case 'R': setLEDs(HIGH, LOW,  HIGH, LOW ); break;  // Right
      case 'S': setLEDs(LOW,  LOW,  LOW,  LOW ); break;  // Stop
    }
  }
}