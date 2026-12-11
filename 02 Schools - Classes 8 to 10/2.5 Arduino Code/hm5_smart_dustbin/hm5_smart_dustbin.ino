/*
  HOME MISSION 5 (optional): SMART NO-TOUCH DUSTBIN
  --------------------------------------------------
  Wave your hand near the IR sensor -> the servo lifts the dustbin lid -> closes after a few seconds.
  A real, useful gadget for your home (and a nice WRO / science-fair starting idea).

  WIRING (Inventor Kit standard pins)
    IR obstacle sensor: VCC->5V, GND->GND, OUT->D4  (turn its small blue knob to set distance)
    Servo: brown->GND, red->5V, orange->D9   (tie the servo arm to the lid with thread/ice-cream stick)
    Buzzer: + -> D3
*/
#include <Servo.h>
Servo lid;

const int OPEN_ANGLE = 100;     // <<< CHANGE ME 1: how far the lid opens
const int OPEN_MS = 4000;       // <<< CHANGE ME 2: how long it stays open (ms)

const int IR_SENSOR = 4, SERVO_PIN = 9, BUZZER = 3, CLOSED_ANGLE = 0;

void setup() {
  pinMode(IR_SENSOR, INPUT);
  lid.attach(SERVO_PIN);
  lid.write(CLOSED_ANGLE);
}

void loop() {
  if (digitalRead(IR_SENSOR) == LOW) {     // most IR modules give LOW when they see a hand
    tone(BUZZER, 1500, 60);
    lid.write(OPEN_ANGLE);
    delay(OPEN_MS);
    while (digitalRead(IR_SENSOR) == LOW) { }   // still a hand there? keep it open
    lid.write(CLOSED_ANGLE);
    delay(800);                              // ignore the lid's own movement
  }
}
