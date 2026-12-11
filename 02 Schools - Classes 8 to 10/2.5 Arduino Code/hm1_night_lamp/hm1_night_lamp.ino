/*
  HOME MISSION 1 (optional, for fun): THE NIGHT GUARDIAN LAMP
  ------------------------------------------------------------
  A lamp that switches itself ON when the room gets dark.
  Turn the potentiometer knob to choose its colour.
  Uses the same LDR "light meter" you built on Day 1.

  WIRING (Inventor Kit standard pins)
    LDR: 5V -> LDR -> A0,  A0 -> 10k -> GND
    Potentiometer: outer legs -> 5V and GND, middle leg -> A2
    RGB LED: R->220 ohm->D5, G->220 ohm->D6, B->220 ohm->D10, longest leg -> GND
      (If your RGB LED is "common anode": longest leg -> 5V and set COMMON_ANODE = true)
*/

const int DARK_LIMIT = 300;          // <<< CHANGE ME 1: below this reading = "dark"
const bool COMMON_ANODE = false;     // <<< CHANGE ME 2 only if colours look inverted

const int LDR = A0, POT = A2, RGB_R = 5, RGB_G = 6, RGB_B = 10;

void setColour(int r, int g, int b) {
  if (COMMON_ANODE) { r = 255 - r; g = 255 - g; b = 255 - b; }
  analogWrite(RGB_R, r); analogWrite(RGB_G, g); analogWrite(RGB_B, b);
}

// Knob 0..1023 -> a colour around the rainbow (red -> green -> blue -> red)
void colourWheel(int knob) {
  int pos = map(knob, 0, 1023, 0, 767);
  if (pos < 256)      setColour(255 - pos, pos, 0);
  else if (pos < 512) setColour(0, 511 - pos, pos - 256);
  else                setColour(pos - 512, 0, 767 - pos);
}

void setup() {
  pinMode(RGB_R, OUTPUT); pinMode(RGB_G, OUTPUT); pinMode(RGB_B, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int light = analogRead(LDR);
  Serial.println(light);                // watch the number when you cover the LDR
  if (light < DARK_LIMIT) colourWheel(analogRead(POT));
  else setColour(0, 0, 0);
  delay(50);
}
