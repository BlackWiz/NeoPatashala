/*
  NeoPathShala Inventor's Week  -  DAY 3: MAGNETIC SECRET VAULT
  ------------------------------------------------------------
  A box that opens ONLY with an invisible key: a magnet (the right pole!).
  Then the twist: open it with an ELECTROmagnet you wind yourself from copper wire.

  The Hall sensor (SS49E) feels magnetism and gives a number:
     about 512 = no magnet,  bigger = one pole,  smaller = the other pole.
  We subtract the "no magnet" value, so: 0 = nothing, + = one pole, - = other pole.

  WIRING (Inventor Kit standard pins)
    Hall SS49E (flat printed face towards you, legs down): left=5V, middle=GND, right=OUT -> A1
    Servo SG90 : brown->GND, red->5V, orange->D9
    470 uF capacitor across the servo's 5V and GND (long leg / + to 5V)
    Buzzer     : + -> D3, - -> GND
    Button A   : D2 -> button -> GND        (press to LOCK again)
    RGB LED    : R->220 ohm->D5 (locked), G->220 ohm->D6 (open), longest leg->GND
    OLED       : VCC->5V, GND->GND, SDA->A4, SCL->A5
  Power: USB (laptop, phone charger or power bank).
  Electromagnet: powered ONLY by its own single AA cell, never by the Nano.

  Serial Plotter (Tools > Serial Plotter, 9600) draws the magnetism as a live graph!
  Keep all magnets AWAY while the board starts (it measures "zero" at start).
*/
#include <Servo.h>
#include <U8x8lib.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
Servo lock;

// ================= CHANGE ONLY THESE 3 LINES =================
const int MAGNET_LIMIT = 40;                // <<< CHANGE ME 1: how strong the key must be (electromagnet: try 10)
const int LOCK_ANGLE = 0, OPEN_ANGLE = 90;  // <<< CHANGE ME 2: servo angles for your box
const int SECRET[] = {+1};                  // <<< CHANGE ME 3: pole code. +1 or -1. Try {+1, -1, +1}
// =============================================================

const int SECRET_LEN = sizeof(SECRET) / sizeof(SECRET[0]);
const int HALL = A1, SERVO_PIN = 9, BUZZER = 3, BTN_A = 2, RGB_R = 5, RGB_G = 6;

int zero = 512;                 // "no magnet" reading, measured at start
int step = 0;                   // how many correct poles so far
bool magnetNear = false;
unsigned long lastPoleTime = 0;
bool isOpen = false;

void closeVault() {
  lock.write(LOCK_ANGLE);
  isOpen = false;
  digitalWrite(RGB_R, HIGH); digitalWrite(RGB_G, LOW);
  oled.draw2x2String(0, 0, "LOCKED  ");
  tone(BUZZER, 400, 150);
}

void openVault() {
  lock.write(OPEN_ANGLE);
  isOpen = true;
  digitalWrite(RGB_R, LOW); digitalWrite(RGB_G, HIGH);
  oled.draw2x2String(0, 0, "OPEN!   ");
  int tune[4] = {523, 659, 784, 1047};      // happy "ta-da"
  for (int i = 0; i < 4; i++) { tone(BUZZER, tune[i], 120); delay(150); }
}

void checkPole(int pole) {
  if (pole == SECRET[step]) {
    step++;
    tone(BUZZER, 1200, 60);                 // "correct so far" tick
    if (step == SECRET_LEN) { openVault(); step = 0; }
  } else {
    tone(BUZZER, 150, 400);                 // wrong pole: low buzz
    oled.drawString(0, 3, "WRONG KEY!      ");
    step = 0;
    delay(400);
    oled.clearLine(3);
  }
}

// Draw a meter: bars go RIGHT for + pole, LEFT for - pole
void drawMeter(int field) {
  char bar[17] = "        |       ";
  int n = constrain(abs(field) / 4, 0, 7);
  for (int i = 1; i <= n; i++) {
    if (field > 0) bar[8 + i] = '#'; else bar[8 - i] = '#';
  }
  oled.drawString(0, 5, bar);
  oled.setCursor(0, 7); oled.print("Field: "); oled.print(field); oled.print("     ");
}

void setup() {
  pinMode(BTN_A, INPUT_PULLUP);
  pinMode(RGB_R, OUTPUT); pinMode(RGB_G, OUTPUT);
  Serial.begin(9600);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);

  long sum = 0;                              // measure "zero" with no magnet nearby
  for (int i = 0; i < 32; i++) { sum += analogRead(HALL); delay(5); }
  zero = sum / 32;

  lock.attach(SERVO_PIN);
  closeVault();
}

void loop() {
  int field = analogRead(HALL) - zero;

  // A magnet just arrived? Which pole?
  if (!magnetNear && abs(field) > MAGNET_LIMIT) {
    magnetNear = true;
    lastPoleTime = millis();
    if (!isOpen) checkPole(field > 0 ? +1 : -1);
  }
  // Magnet taken away? (half the limit, so it does not flicker)
  if (magnetNear && abs(field) < MAGNET_LIMIT / 2) magnetNear = false;

  // Too slow between poles of a code? start again
  if (step > 0 && millis() - lastPoleTime > 5000) step = 0;

  // Button A = lock again
  if (digitalRead(BTN_A) == LOW && isOpen) closeVault();

  drawMeter(field);
  Serial.println(field);                     // for the Serial Plotter graph
  delay(40);
}
