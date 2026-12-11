/*
  NeoPathShala Inventor's Week  -  DAY 5: GODAVARI EXPRESS MISSION
  ---------------------------------------------------------------
  Your robot follows the black road on the Godavari City mat, STOPS at every
  checkpoint (thick black bar across the road), beeps the checkpoint number,
  and waits politely if a "buffalo" (any obstacle) stands on the road.

  ROBOT CAR PIN MAP (same on every lab car)
    TB6612FNG PWMA -> D5  AIN1 -> D7  AIN2 -> D8   (left)
    TB6612FNG PWMB -> D6  BIN1 -> D4  BIN2 -> D10  (right)   STBY -> A2
    Line sensor LEFT  OUT -> A0     Line sensor RIGHT OUT -> A1   (VCC->5V, GND->GND)
    HC-SR04 front: TRIG->D12 ECHO->D11     Buzzer + -> D3     Start button D2 -> GND

  The two line sensors sit on BOTH SIDES of the black road (road between them).
     both see white -> go straight
     left sees black  -> road is turning left  -> turn left
     right sees black -> road is turning right -> turn right
     both see black   -> CHECKPOINT bar!
*/

// ================= CHANGE ONLY THESE 3 LINES =================
const int SPEED      = 120;   // <<< CHANGE ME 1: straight speed. Faster = risky!
const int TURN_SPEED = 130;   // <<< CHANGE ME 2: speed of the outer wheel in a turn
const int BLACK      = HIGH;  // <<< CHANGE ME 3: what the sensor says on black (change to LOW if opposite)
// =============================================================

const int FINAL_CHECKPOINT = 4;   // the mission has 4 checkpoints; the 4th is the finish
const int BUFFALO_CM = 15;        // stop if something is closer than this
const int MAX_PWM = 204;            // 80% of 7.2 V NiMH = about 5.8 V: protects the 6 V BO motors
const bool LEFT_FLIP = false, RIGHT_FLIP = false;

const int PWMA = 5, AIN1 = 7, AIN2 = 8, PWMB = 6, BIN1 = 4, BIN2 = 10, STBY = A2;
const int LINE_L = A0, LINE_R = A1, TRIG = 12, ECHO = 11, BUZZER = 3, BTN = 2;

int checkpoint = 0;
int frontCM = 300;
unsigned long lastPing = 0;

void motors(int left, int right) {
  if (LEFT_FLIP)  left  = -left;
  if (RIGHT_FLIP) right = -right;
  left  = constrain(left,  -MAX_PWM, MAX_PWM);
  right = constrain(right, -MAX_PWM, MAX_PWM);
  digitalWrite(AIN1, left > 0);  digitalWrite(AIN2, left < 0);  analogWrite(PWMA, abs(left));
  digitalWrite(BIN1, right > 0); digitalWrite(BIN2, right < 0); analogWrite(PWMB, abs(right));
}

// Short ping (max 6 ms wait) so the car does not become "blind" to the line while listening
int readCM() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 6000UL);    // only care about things < 1 m
  if (t == 0) return 300;
  return t / 58;
}

void beeps(int n) {
  for (int i = 0; i < n; i++) { tone(BUZZER, 1500, 120); delay(250); }
}

void waitForStart() {
  motors(0, 0);
  tone(BUZZER, 1000, 100);
  while (digitalRead(BTN) == HIGH) { }
  delay(1000);
}

void setup() {
  pinMode(PWMA, OUTPUT); pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT); pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT); digitalWrite(STBY, HIGH);      // wake the motor driver
  pinMode(LINE_L, INPUT); pinMode(LINE_R, INPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(BTN, INPUT_PULLUP);
  waitForStart();
}

void loop() {
  // 1) Eyes: check for a buffalo every 60 ms (not every loop - the line needs fast attention)
  if (millis() - lastPing > 60) {
    frontCM = readCM();
    lastPing = millis();
  }
  if (frontCM < BUFFALO_CM) {
    motors(0, 0);
    tone(BUZZER, 600, 200);                   // polite "horn"
    delay(300);
    lastPing = 0;                             // look again at once
    return;
  }

  // 2) Feet: follow the road
  bool L = digitalRead(LINE_L) == BLACK;
  bool R = digitalRead(LINE_R) == BLACK;

  if (!L && !R) {
    motors(SPEED, SPEED);                     // straight
  } else if (L && !R) {
    motors(-TURN_SPEED / 2, TURN_SPEED);      // turn left
  } else if (!L && R) {
    motors(TURN_SPEED, -TURN_SPEED / 2);      // turn right
  } else {
    // both black: checkpoint!
    motors(0, 0);
    checkpoint++;
    beeps(checkpoint);                        // beep the checkpoint number
    if (checkpoint >= FINAL_CHECKPOINT) {
      int tune[5] = {523, 659, 784, 659, 1047};   // victory!
      for (int i = 0; i < 5; i++) { tone(BUZZER, tune[i], 150); delay(180); }
      checkpoint = 0;
      waitForStart();                         // ready for the next run
      return;
    }
    delay(700);                               // a short "delivery stop"
    motors(SPEED, SPEED); delay(250);         // drive off the bar so we do not count it twice
  }
}
