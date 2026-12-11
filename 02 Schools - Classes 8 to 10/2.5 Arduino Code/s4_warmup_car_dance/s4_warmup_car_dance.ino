/*
  Day 4 WARM-UP: CAR DANCE + SPEED TEST  (lab robot car, its own Nano)
  ---------------------------------------------------------------------
  Part A: drive a SQUARE. Tune TURN_MS until each turn is 90 degrees.
  Part B: drive straight for 2 seconds. Measure the distance with the tape.
          speed = distance / time   (Motion chapter!)

  ROBOT CAR PIN MAP (same on every lab car - see the label on the car)
    TB6612FNG  PWMA -> D5   AIN1 -> D7   AIN2 -> D8     (left motor)
               PWMB -> D6   BIN1 -> D4   BIN2 -> D10    (right motor)
               STBY -> A2   (HIGH = driver awake)
    Start button: D2 -> GND      Buzzer: + -> D3
  Battery switch OFF while the USB cable is connected. Wheels in the air while testing!
*/

// ================= CHANGE ONLY THESE 3 LINES =================
const int SPEED   = 160;    // <<< CHANGE ME 1: 0 (stop) to 255 (the code limits it to 204 = 80%)
const int TURN_MS = 400;    // <<< CHANGE ME 2: how long to spin for a 90 degree turn
const int SIDE_MS = 1000;   // <<< CHANGE ME 3: how long each side of the square is
// =============================================================

const int MAX_PWM = 204;    // 80% of 7.2 V = about 5.8 V: protects the 6 V BO motors
const bool LEFT_FLIP = false, RIGHT_FLIP = false;   // instructors only

const int PWMA = 5, AIN1 = 7, AIN2 = 8, PWMB = 6, BIN1 = 4, BIN2 = 10, STBY = A2;
const int BTN = 2, BUZZER = 3;

// left and right: -255 (full back) ... 0 (stop) ... 255 (full forward)
void motors(int left, int right) {
  if (LEFT_FLIP)  left  = -left;
  if (RIGHT_FLIP) right = -right;
  left  = constrain(left,  -MAX_PWM, MAX_PWM);
  right = constrain(right, -MAX_PWM, MAX_PWM);
  digitalWrite(AIN1, left > 0);  digitalWrite(AIN2, left < 0);  analogWrite(PWMA, abs(left));
  digitalWrite(BIN1, right > 0); digitalWrite(BIN2, right < 0); analogWrite(PWMB, abs(right));
}

void waitForButton() {
  tone(BUZZER, 1000, 100);
  while (digitalRead(BTN) == HIGH) { }      // wait until pressed
  delay(1000);                              // 1 second to take your hand away
}

void setup() {
  pinMode(PWMA, OUTPUT); pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT); pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT); digitalWrite(STBY, HIGH);
  pinMode(BTN, INPUT_PULLUP);
  motors(0, 0);
}

void loop() {
  // ---- Part A: the square dance ----
  waitForButton();
  for (int side = 0; side < 4; side++) {
    motors(SPEED, SPEED);   delay(SIDE_MS);     // straight
    motors(SPEED, -SPEED);  delay(TURN_MS);     // spin right on the spot
  }
  motors(0, 0);

  // ---- Part B: speed test, 2 seconds straight ----
  waitForButton();
  motors(SPEED, SPEED); delay(2000);
  motors(0, 0);
  tone(BUZZER, 1500, 300);                       // now measure the distance!
}
