/*
  NeoPathShala Inventor's Week  -  KIT CHECK  (for INSTRUCTORS, not students)
  -------------------------------------------------------------------------
  Run this on EVERY kit before Day 1. Wire all parts using the
  "Inventor Kit standard pin map" (school_workshop.md, section 3).
  Open Serial Monitor at 9600 baud and watch each line.

  What it tests:
    - Board uploads at all (CH340 driver + "ATmega328P (Old Bootloader)" if needed)
    - RGB LED (red, green, blue), signal LED, buzzer, servo sweep
    - LDR, Hall sensor, potentiometer, 2 buttons, IR sensor, ultrasonic, DHT11, OLED

  Libraries needed (install offline copies): U8g2, DHT sensor library (Adafruit),
  Adafruit Unified Sensor. Servo is built in.
*/
#include <Servo.h>
#include <U8x8lib.h>
#include <DHT.h>

// ---- Inventor Kit standard pin map ----
const int BTN_A = 2, BUZZER = 3, IR_SENSOR = 4;
const int RGB_R = 5, RGB_G = 6, RGB_B = 10;
const int SIGNAL_LED = 7, DHT_PIN = 8, SERVO_PIN = 9;
const int ECHO = 11, TRIG = 12;
const int LDR = A0, HALL = A1, POT = A2, BTN_B = A3;   // OLED: SDA=A4, SCL=A5

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
DHT dht(DHT_PIN, DHT11);
Servo servo;

long readCM() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 30000UL);   // give up after 30 ms
  if (t == 0) return -1;                             // nothing in range
  return t / 58;                                      // microseconds -> cm
}

void setup() {
  Serial.begin(9600);
  pinMode(BTN_A, INPUT_PULLUP);  pinMode(BTN_B, INPUT_PULLUP);
  pinMode(IR_SENSOR, INPUT);
  pinMode(RGB_R, OUTPUT); pinMode(RGB_G, OUTPUT); pinMode(RGB_B, OUTPUT);
  pinMode(SIGNAL_LED, OUTPUT);
  pinMode(TRIG, OUTPUT);  pinMode(ECHO, INPUT);

  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oled.drawString(0, 0, "KIT CHECK");
  Serial.println(F("KIT CHECK: if you can read this, upload + Serial work."));

  // Light test: R, G, B, signal LED (common-cathode RGB assumed)
  int leds[4] = {RGB_R, RGB_G, RGB_B, SIGNAL_LED};
  const char* names[4] = {"RED", "GREEN", "BLUE", "SIGNAL LED"};
  for (int i = 0; i < 4; i++) {
    Serial.print(F("Now lit: ")); Serial.println(names[i]);
    digitalWrite(leds[i], HIGH); delay(500); digitalWrite(leds[i], LOW);
  }
  Serial.println(F("If RGB colours were OFF when expected ON -> it is COMMON ANODE. Mark the kit."));

  tone(BUZZER, 1000, 300); delay(400);       // buzzer test
  Serial.println(F("Beep heard? (buzzer)"));

  servo.attach(SERVO_PIN);                     // servo test
  servo.write(0); delay(500); servo.write(180); delay(600); servo.write(90); delay(400);
  servo.detach();
  Serial.println(F("Servo swept 0 -> 180 -> 90? If board RESET here, servo needs the capacitor."));

  dht.begin();
}

void loop() {
  int ldr = analogRead(LDR), hall = analogRead(HALL), pot = analogRead(POT);
  long cm = readCM();
  float tC = dht.readTemperature();
  bool a = digitalRead(BTN_A) == LOW, b = digitalRead(BTN_B) == LOW;
  bool ir = digitalRead(IR_SENSOR) == LOW;          // most IR modules: LOW = object seen

  Serial.print(F("LDR="));  Serial.print(ldr);
  Serial.print(F(" HALL=")); Serial.print(hall);     // ~512 with no magnet
  Serial.print(F(" POT="));  Serial.print(pot);
  Serial.print(F(" BtnA=")); Serial.print(a);
  Serial.print(F(" BtnB=")); Serial.print(b);
  Serial.print(F(" IR="));   Serial.print(ir);
  Serial.print(F(" cm="));   Serial.print(cm);
  Serial.print(F(" tempC="));Serial.println(tC);     // "nan" = DHT11 not answering

  oled.setCursor(0, 2); oled.print("LDR "); oled.print(ldr);  oled.print("   ");
  oled.setCursor(0, 3); oled.print("HALL "); oled.print(hall); oled.print("   ");
  oled.setCursor(0, 4); oled.print("POT "); oled.print(pot);  oled.print("   ");
  oled.setCursor(0, 5); oled.print("A"); oled.print(a); oled.print(" B"); oled.print(b);
  oled.print(" IR"); oled.print(ir);
  oled.setCursor(0, 6); oled.print("CM "); oled.print(cm);    oled.print("    ");
  oled.setCursor(0, 7); oled.print("T "); oled.print(tC);     oled.print("  ");
  delay(500);
}
