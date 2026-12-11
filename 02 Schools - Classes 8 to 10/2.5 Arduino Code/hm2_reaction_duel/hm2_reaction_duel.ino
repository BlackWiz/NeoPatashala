/*
  HOME MISSION 2 (optional): REACTION DUEL  -  challenge your family!
  --------------------------------------------------------------------
  Two players, two buttons. Wait for the GREEN light and the beep... then press FAST.
  Press too early = FOUL, the other player wins.  The screen shows your time in ms.
  (A human usually needs 200-300 ms. That is the time your eye->brain->finger signal takes!)

  WIRING (Inventor Kit standard pins)
    Button A (player 1): D2 -> button -> GND
    Button B (player 2): A3 -> button -> GND
    Buzzer: + -> D3     RGB LED: R->220->D5, G->220->D6, common -> GND
    OLED: SDA->A4, SCL->A5, VCC->5V, GND->GND
*/
#include <U8x8lib.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);

const char* P1 = "AMMA";      // <<< CHANGE ME 1: player 1 name (max 6 letters)
const char* P2 = "NANNA";     // <<< CHANGE ME 2: player 2 name

const int BTN_A = 2, BTN_B = A3, BUZZER = 3, RGB_R = 5, RGB_G = 6;
int score1 = 0, score2 = 0;

void show(const char* line1, const char* line2) {
  oled.clear();
  oled.draw2x2String(0, 0, line1);
  oled.draw2x2String(0, 3, line2);
  oled.setCursor(0, 7);
  oled.print(P1); oled.print(" "); oled.print(score1); oled.print(" : ");
  oled.print(score2); oled.print(" "); oled.print(P2);
}

void setup() {
  pinMode(BTN_A, INPUT_PULLUP); pinMode(BTN_B, INPUT_PULLUP);
  pinMode(RGB_R, OUTPUT); pinMode(RGB_G, OUTPUT);
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  randomSeed(analogRead(A7));        // A7 not connected: random number seed
}

void loop() {
  show("GET", "READY");
  digitalWrite(RGB_R, HIGH); digitalWrite(RGB_G, LOW);
  delay(1500);

  unsigned long waitUntil = millis() + random(2000, 6000);   // secret random wait
  while (millis() < waitUntil) {
    bool a = digitalRead(BTN_A) == LOW, b = digitalRead(BTN_B) == LOW;
    if (a || b) {                                             // pressed too early!
      tone(BUZZER, 150, 500);
      if (a) { score2++; show("FOUL!", P2); } else { score1++; show("FOUL!", P1); }
      delay(3000);
      return;
    }
  }

  digitalWrite(RGB_R, LOW); digitalWrite(RGB_G, HIGH);       // GO!
  tone(BUZZER, 2000, 150);
  unsigned long start = millis();
  while (digitalRead(BTN_A) == HIGH && digitalRead(BTN_B) == HIGH) { }
  unsigned long ms = millis() - start;
  bool p1wins = digitalRead(BTN_A) == LOW;
  if (p1wins) score1++; else score2++;

  char timeText[9];
  sprintf(timeText, "%lums", ms);
  show(p1wins ? P1 : P2, timeText);
  digitalWrite(RGB_G, LOW);
  delay(3000);
}
