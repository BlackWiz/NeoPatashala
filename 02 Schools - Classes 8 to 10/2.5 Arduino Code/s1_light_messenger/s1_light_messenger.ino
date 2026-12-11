/*
  NeoPathShala Inventor's Week  -  DAY 1: SECRET LIGHT MESSENGER  (mini "Li-Fi")
  ---------------------------------------------------------------------------
  Send a text message through the air using only light.
  No wire, no Wi-Fi, no Bluetooth between the two boards.

  HOW IT WORKS (simple words)
    Every letter is stored inside the computer as 8 "bits" (0 or 1).
    SENDING  : LED ON = 1, LED OFF = 0. We flash the 8 bits one by one.
    RECEIVING: the LDR (light sensor) sees bright = 1, dark = 0, and rebuilds the letter.
    When nobody is talking, the LED stays ON. A short OFF ("start bit") means
    "attention, a letter is coming!"

  WIRING (Inventor Kit standard pins)
    Signal LED : long leg -> 220 ohm -> D7,   short leg -> GND
    LDR        : one leg -> 5V, other leg -> A0
    10k resistor: A0 -> GND          (LDR + 10k = "light meter")
    Buzzer     : + -> D3,  - -> GND   (you can HEAR the bits)
    Button A   : one leg -> D2, other leg -> GND
    OLED (only for the extension): VCC->5V, GND->GND, SDA->A4, SCL->A5

  SETUP TIP: put the LDR inside a black paper tube. Point YOUR LED into your
  PARTNER PAIR's tube and their LED into yours. Keep your own LED away from
  your own LDR.

  Serial Monitor: 9600 baud, "Newline" selected. Type a message + Enter to send.
  Type ? to see your light reading (to set LIGHT_LIMIT).
*/

#define USE_OLED 0      // extension: change to 1 if you connected the OLED screen

#if USE_OLED
#include <U8x8lib.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
int col = 0, row = 0;
#endif

// ================= CHANGE ONLY THESE 3 LINES =================
const char MY_MESSAGE[] = "HELLO FROM PAIR 1";   // <<< CHANGE ME 1: button sends this
const int  BIT_TIME     = 100;                   // <<< CHANGE ME 2: ms per bit. Smaller = faster
const int  LIGHT_LIMIT  = 500;                   // <<< CHANGE ME 3: halfway between ON and OFF readings
// =============================================================

const bool SOUND = true;          // false = silent sending

const int LED_PIN = 7, BUZZER_PIN = 3, BUTTON_PIN = 2, LDR_PIN = A0;

unsigned long brightSince = 0;    // when did the light last become steady ON? (0 = it is dark)

bool isLight() {
  return analogRead(LDR_PIN) > LIGHT_LIMIT;
}

// ---------- SENDING ----------
void sendBit(bool one) {
  digitalWrite(LED_PIN, one ? HIGH : LOW);
  if (SOUND && one) tone(BUZZER_PIN, 2000); else noTone(BUZZER_PIN);
  delay(BIT_TIME);
}

void sendChar(char c) {
  sendBit(0);                                  // start bit: light OFF
  for (int i = 0; i < 8; i++) {
    sendBit((c >> i) & 1);                     // 8 data bits, smallest bit first
  }
  digitalWrite(LED_PIN, HIGH);                 // stop: light back ON (resting)
  noTone(BUZZER_PIN);
  delay(BIT_TIME * 2);
}

void sendText(const char *text) {
  for (int i = 0; text[i] != '\0'; i++) sendChar(text[i]);
  sendChar('\n');                              // "end of line"
}

// ---------- SHOWING ----------
void showChar(char c) {
  Serial.write(c);
#if USE_OLED
  if (c == '\n' || col >= 16) { col = 0; row++; }
  if (row >= 8) { oled.clear(); row = 0; }
  if (c != '\n') { oled.setCursor(col, row); oled.print(c); col++; }
#endif
}

// ---------- RECEIVING ----------
void receiveChar() {
  delay(BIT_TIME + BIT_TIME / 2);              // jump to the MIDDLE of the first data bit
  byte c = 0;
  for (int i = 0; i < 8; i++) {
    if (isLight()) c |= (1 << i);              // bright = 1
    delay(BIT_TIME);
  }
  if (!isLight()) return;                      // stop bit must be bright, else it was noise
  if (c == '\n' || (c >= 32 && c <= 126)) showChar((char)c);   // only normal letters
}

void showLightLevel() {
  Serial.println();
  for (int i = 0; i < 6; i++) {
    Serial.print(F("Light reading: "));
    Serial.println(analogRead(LDR_PIN));
    delay(300);
  }
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, HIGH);                 // resting state = light ON
  Serial.begin(9600);
#if USE_OLED
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oled.drawString(0, 0, "LIGHT MESSENGER");
  row = 1;
#endif
  Serial.println(F("Secret Light Messenger ready!"));
  Serial.println(F("Type a message + Enter to send it. Press button A to send MY_MESSAGE."));
  Serial.println(F("Type ? to see the light reading."));
}

void loop() {
  // 1) Something typed on the laptop? Send it by light.
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '?') showLightLevel();
    else if (c != '\r') sendChar(c);
    brightSince = 0;
    return;
  }

  // 2) Button pressed? Send the saved message.
  if (digitalRead(BUTTON_PIN) == LOW) {
    sendText(MY_MESSAGE);
    while (digitalRead(BUTTON_PIN) == LOW) { }   // wait for release
    brightSince = 0;
    return;
  }

  // 3) Listen. A letter starts when steady light suddenly goes dark.
  if (isLight()) {
    if (brightSince == 0) brightSince = millis();
  } else {
    if (brightSince != 0 && millis() - brightSince > BIT_TIME / 2) {
      receiveChar();
    }
    brightSince = 0;
  }
}
