// SYSTEM 2 - UNO 1 (SENDER): reads the buttons, transmits a command over Serial
// Buttons (other leg to GND, INPUT_PULLUP): M=6, L=7, R=8, S=9
// Link: UNO1 TX(1) -> UNO2 RX(0), UNO2 TX(1) -> UNO1 RX(0), GND <-> GND

const int btnM = 6;
const int btnL = 7;
const int btnR = 8;
const int btnS = 9;

char currentCmd = 'S';                  // latched command (last button pressed)
unsigned long lastSend = 0;
const unsigned long HEARTBEAT = 200;    // ms

void setup() {
  Serial.begin(9600);
  pinMode(btnM, INPUT_PULLUP);
  pinMode(btnL, INPUT_PULLUP);
  pinMode(btnR, INPUT_PULLUP);
  pinMode(btnS, INPUT_PULLUP);
}

void loop() {
  if      (digitalRead(btnM) == LOW) currentCmd = 'M';
  else if (digitalRead(btnL) == LOW) currentCmd = 'L';
  else if (digitalRead(btnR) == LOW) currentCmd = 'R';
  else if (digitalRead(btnS) == LOW) currentCmd = 'S';

  if (millis() - lastSend >= HEARTBEAT) {
    Serial.write(currentCmd);
    lastSend = millis();
  }
}