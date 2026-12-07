// SYSTEM 1: Direct control from ONE Arduino UNO
// Buttons (to GND, INPUT_PULLUP): M=6, L=7, R=8, S=9
// LEDs via resistors: A=13, B=12 (front wheel), C=11, D=10 (back wheel)
//
// Truth table (from the whiteboard)
//        A B C D
//   S    0 0 0 0   stop
//   L    0 1 0 1   left
//   R    1 0 1 0   right
//   M    1 1 1 1   move forward

const int btnM = 6;
const int btnL = 7;
const int btnR = 8;
const int btnS = 9;

const int A = 13;
const int B = 12;
const int C = 11;
const int D = 10;

void setLEDs(int a, int b, int c, int d) {
  digitalWrite(A, a);
  digitalWrite(B, b);
  digitalWrite(C, c);
  digitalWrite(D, d);
}

void setup() {
  pinMode(btnM, INPUT_PULLUP);
  pinMode(btnL, INPUT_PULLUP);
  pinMode(btnR, INPUT_PULLUP);
  pinMode(btnS, INPUT_PULLUP);

  pinMode(A, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(C, OUTPUT);
  pinMode(D, OUTPUT);

  setLEDs(LOW, LOW, LOW, LOW);
}

void loop() {
  int mState = digitalRead(btnM);
  int lState = digitalRead(btnL);
  int rState = digitalRead(btnR);
  int sState = digitalRead(btnS);

  if (mState == LOW) {            // Move
    setLEDs(HIGH, HIGH, HIGH, HIGH);
  } else if (lState == LOW) {     // Left
    setLEDs(LOW, HIGH, LOW, HIGH);
  } else if (rState == LOW) {     // Right
    setLEDs(HIGH, LOW, HIGH, LOW);
  } else if (sState == LOW) {     // Stop
    setLEDs(LOW, LOW, LOW, LOW);
  }
  // no button pressed -> keep the last state
}
