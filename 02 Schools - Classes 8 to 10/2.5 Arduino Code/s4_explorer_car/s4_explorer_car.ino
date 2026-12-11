/*
  NeoPathShala Inventor's Week  -  DAY 4: THE EXPLORER (obstacle-avoiding robot)
  -----------------------------------------------------------------------------
  The car's Nano runs YOUR code: it is the brain. The ultrasonic sensor is the eyes.
  The car drives, "sees" a wall, backs up, turns, and finds a new way. Nobody controls it.

  ROBOT CAR PIN MAP (same on every lab car)
    TB6612FNG PWMA -> D5  AIN1 -> D7  AIN2 -> D8   (left)
    TB6612FNG PWMB -> D6  BIN1 -> D4  BIN2 -> D10  (right)   STBY -> A2
    HC-SR04 (front): VCC->5V  GND->GND  TRIG->D12  ECHO->D11
    Buzzer: + -> D3          Start button: D2 -> GND
    EXTENSION "look-around head": servo orange -> D9 (HC-SR04 mounted on the servo)

  Battery switch OFF when the USB cable is connected.
*/
#include <Servo.h>

// ================= CHANGE ONLY THESE 3 LINES =================
const int SPEED   = 150;   // <<< CHANGE ME 1: cruising speed (0-255)
const int SAFE_CM = 20;    // <<< CHANGE ME 2: how close a wall may come before we turn
const int TURN_MS = 350;   // <<< CHANGE ME 3: how long to turn away
// =============================================================

const bool USE_HEAD = false;        // extension: true if your sensor sits on the servo
const int MAX_PWM = 204;            // 80% of 7.2 V NiMH = about 5.8 V: protects the 6 V BO motors
const bool LEFT_FLIP = false, RIGHT_FLIP = false;

const int PWMA = 5, AIN1 = 7, AIN2 = 8, PWMB = 6, BIN1 = 4, BIN2 = 10, STBY = A2;
const int TRIG = 12, ECHO = 11, BUZZER = 3, BTN = 2, SERVO_PIN = 9;
Servo head;

void motors(int left, int right) {
  if (LEFT_FLIP)  left  = -left;
  if (RIGHT_FLIP) right = -right;
  left  = constrain(left,  -MAX_PWM, MAX_PWM);
  right = constrain(right, -MAX_PWM, MAX_PWM);
  digitalWrite(AIN1, left > 0);  digitalWrite(AIN2, left < 0);  analogWrite(PWMA, abs(left));
  digitalWrite(BIN1, right > 0); digitalWrite(BIN2, right < 0); analogWrite(PWMB, abs(right));
}

int readCM() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 20000UL);   // max ~3 m
  if (t == 0) return 300;                            // no echo = open space
  return t / 58;
}

// Extension: turn the head, look, come back to the centre
int lookAt(int angle) {
  head.write(angle);
  delay(300);                    // let the servo reach and stop shaking
  int d = readCM();
  head.write(90);
  delay(200);
  return d;
}

void setup() {
  pinMode(PWMA, OUTPUT); pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT); pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT); digitalWrite(STBY, HIGH);      // wake the motor driver
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
  randomSeed(analogRead(A6));               // A6 is unconnected: gives a random start
  motors(0, 0);
  if (USE_HEAD) { head.attach(SERVO_PIN); head.write(90); }

  tone(BUZZER, 1000, 100);
  while (digitalRead(BTN) == HIGH) { }      // safety: wait for the start button
  delay(1000);
}

void loop() {
  int d = readCM();
  Serial.println(d);

  if (d > SAFE_CM) {
    motors(SPEED, SPEED);                    // road is clear: go
  } else {
    motors(0, 0);                            // wall! stop
    tone(BUZZER, 1800, 80);
    motors(-SPEED, -SPEED); delay(300);      // back up a little
    motors(0, 0);

    bool goLeft = false;
    if (USE_HEAD) {
      int left  = lookAt(160);
      int right = lookAt(20);
      goLeft = (left > right);               // choose the side with more space
    } else {
      goLeft = random(2);                    // no head: toss a coin
    }
    if (goLeft) motors(-SPEED, SPEED); else motors(SPEED, -SPEED);
    delay(TURN_MS);
  }
  delay(60);                                 // let old echoes die before the next shout
}
