/*
  NeoPathShala Inventor's Week  -  DAY 2: BAT SENSE
  -------------------------------------------------
  Bats "see" in the dark with sound we cannot hear (ultrasound).
  Our HC-SR04 does the same: it shouts a 40 kHz "click", waits for the echo,
  and the waiting time tells the distance.

  ONE gadget, THREE modes. Press button A to change mode:
    Mode 1  ECHO METER  : shows echo time and distance (measure the speed of sound!)
    Mode 2  AIR PIANO   : move your hand above the sensor to play Sa Re Ga Ma ...
    Mode 3  ROOM GUARD  : invisible tripwire. If anything crosses it -> ALARM!

  WIRING (Inventor Kit standard pins)
    HC-SR04 : VCC->5V, GND->GND, TRIG->D12, ECHO->D11
    Buzzer  : + -> D3, - -> GND
    Button A: D2 -> button -> GND
    RGB LED : R->220 ohm->D5, B->220 ohm->D10, longest leg (common) -> GND
    OLED    : VCC->5V, GND->GND, SDA->A4, SCL->A5

  Library: U8g2 (we use its small "U8x8" text part).
*/
#include <U8x8lib.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);

// ================= CHANGE ONLY THESE 3 LINES =================
const int GUARD_CHANGE = 10;          // <<< CHANGE ME 1: how many cm of change = intruder
const int NEAR_CM = 5, FAR_CM = 45;   // <<< CHANGE ME 2: the "air piano" playing zone
const int KNOWN_CM = 30;              // <<< CHANGE ME 3: exact distance of your book (for speed of sound)
// =============================================================

// Indian sargam notes (Hz). Try other numbers to make your own scale!
const int   NOTES[8] = {262, 294, 330, 349, 392, 440, 494, 523};
const char* NAMES[8] = {"Sa ", "Re ", "Ga ", "Ma ", "Pa ", "Dha", "Ni ", "Sa'"};

const int TRIG = 12, ECHO = 11, BUZZER = 3, BTN_A = 2, RGB_R = 5, RGB_B = 10;

int mode = 1;
unsigned long echoUs = 0;    // last echo time in microseconds
int baseline = 0;            // guard mode: the "normal" distance
int intruders = 0;

// Shout, listen, return distance in cm. Returns 400 if no echo (nothing in front).
int readCM() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);   // 10 us "shout"
  digitalWrite(TRIG, LOW);
  echoUs = pulseIn(ECHO, HIGH, 25000UL);             // wait max 25 ms for the echo
  if (echoUs == 0) return 400;
  return echoUs / 58;          // sound goes and comes back: about 58 us per cm
}

bool buttonPressed() {
  if (digitalRead(BTN_A) == LOW) {
    noTone(BUZZER);
    while (digitalRead(BTN_A) == LOW) { }            // wait for release
    delay(30);
    return true;
  }
  return false;
}

void showMode() {
  oled.clear();
  if (mode == 1) oled.drawString(0, 0, "1 ECHO METER");
  if (mode == 2) oled.drawString(0, 0, "2 AIR PIANO");
  if (mode == 3) oled.drawString(0, 0, "3 ROOM GUARD");
  tone(BUZZER, 1500, 80);
}

// ---------- MODE 1: ECHO METER ----------
void echoMeter() {
  int cm = readCM();
  oled.setCursor(0, 2); oled.print("Echo us: "); oled.print(echoUs); oled.print("    ");
  oled.setCursor(0, 3); oled.print("Dist cm: "); oled.print(cm);     oled.print("    ");
  // speed = distance travelled / time = (2 x KNOWN_CM cm) / echo time
  if (echoUs > 0) {
    long speed = (2L * KNOWN_CM * 10000L) / (long)echoUs;  // in metres per second
    oled.setCursor(0, 5); oled.print("If book="); oled.print(KNOWN_CM); oled.print("cm");
    oled.setCursor(0, 6); oled.print("Sound: "); oled.print(speed); oled.print(" m/s  ");
  }
  Serial.print(echoUs); Serial.print(F(" us  ")); Serial.print(cm); Serial.println(F(" cm"));
  delay(200);
}

// ---------- MODE 2: AIR PIANO ----------
void airPiano() {
  int cm = readCM();
  if (cm >= NEAR_CM && cm < FAR_CM) {
    int n = (long)(cm - NEAR_CM) * 8 / (FAR_CM - NEAR_CM);   // which of the 8 notes?
    tone(BUZZER, NOTES[n]);
    oled.draw2x2String(4, 3, NAMES[n]);
    analogWrite(RGB_R, n * 30);                              // colour changes with note
  } else {
    noTone(BUZZER);
    oled.draw2x2String(4, 3, "   ");
    analogWrite(RGB_R, 0);
  }
  delay(60);   // the sensor needs ~60 ms between shouts so old echoes die out
}

// ---------- MODE 3: ROOM GUARD ----------
void armGuard() {
  oled.drawString(0, 2, "Step away...");
  for (int s = 5; s > 0; s--) {                 // 5 second countdown
    oled.setCursor(13, 2); oled.print(s);
    tone(BUZZER, 1000, 100);
    delay(1000);
  }
  long sum = 0;
  for (int i = 0; i < 5; i++) { sum += readCM(); delay(60); }
  baseline = sum / 5;
  oled.clearLine(2);
  oled.setCursor(0, 2); oled.print("ARMED at "); oled.print(baseline); oled.print("cm");
}

void alarm() {
  intruders++;
  oled.draw2x2String(0, 4, "INTRUDER");
  oled.setCursor(0, 7); oled.print("Count: "); oled.print(intruders);
  Serial.print(F("INTRUDER! count=")); Serial.println(intruders);
  for (int k = 0; k < 3; k++) {                 // 3 second police siren
    for (int f = 600; f < 1200; f += 20) {
      tone(BUZZER, f);
      digitalWrite(RGB_R, (f / 100) % 2);       // red and blue take turns
      digitalWrite(RGB_B, !((f / 100) % 2));
      delay(16);
    }
  }
  noTone(BUZZER);
  digitalWrite(RGB_R, LOW); digitalWrite(RGB_B, LOW);
  oled.clearLine(4); oled.clearLine(5);
}

void roomGuard() {
  static int strikes = 0;
  int cm = readCM();
  if (abs(cm - baseline) > GUARD_CHANGE) strikes++;    // something changed!
  else strikes = 0;
  if (strikes >= 2) {                                  // 2 readings in a row = real, not noise
    alarm();
    strikes = 0;
  }
  delay(60);
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(BTN_A, INPUT_PULLUP);
  pinMode(RGB_R, OUTPUT); pinMode(RGB_B, OUTPUT);
  Serial.begin(9600);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  showMode();
}

void loop() {
  if (buttonPressed()) {
    mode++;
    if (mode > 3) mode = 1;
    analogWrite(RGB_R, 0);
    showMode();
    if (mode == 3) armGuard();
  }
  if (mode == 1) echoMeter();
  if (mode == 2) airPiano();
  if (mode == 3) roomGuard();
}
