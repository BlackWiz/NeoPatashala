/*
  Day 1 WARM-UP (10 min): the oldest secret light message - Morse code "SOS"
  Ships at sea flashed lamps to talk to each other. Your LED can do the same.

  Wiring:  Signal LED long leg -> 220 ohm resistor -> D7.  Short leg -> GND.
           Buzzer + -> D3, Buzzer - -> GND.
*/

const int LED = 7;
const int BUZZER = 3;

const int DOT = 200;   // <<< CHANGE ME 1: length of a dot in ms (try 100 = faster)

void dot()  { digitalWrite(LED, HIGH); tone(BUZZER, 800); delay(DOT);     digitalWrite(LED, LOW); noTone(BUZZER); delay(DOT); }
void dash() { digitalWrite(LED, HIGH); tone(BUZZER, 800); delay(DOT * 3); digitalWrite(LED, LOW); noTone(BUZZER); delay(DOT); }
void letterGap() { delay(DOT * 2); }        // a gap between letters is 3 dots long in total

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  // S = dot dot dot,  O = dash dash dash
  dot();  dot();  dot();  letterGap();       // S
  dash(); dash(); dash(); letterGap();       // O
  dot();  dot();  dot();  letterGap();       // S

  // <<< CHANGE ME 2: add your own initials here using the Morse chart on the slide.
  // Example for "H" (....):  dot(); dot(); dot(); dot(); letterGap();

  delay(2000);                               // pause before repeating
}
