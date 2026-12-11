/*
  HOME MISSION 3 (optional): TALKING WEATHER STATION
  ---------------------------------------------------
  Shows temperature and humidity on the OLED, and "talks" in beeps:
     press button A -> it beeps the temperature (long beep = 10, short beep = 1)
     e.g. 34 C = 3 long + 4 short.
  Bonus science: it also tells the SPEED OF SOUND in your room today
  (sound is faster when air is hotter - remember Day 2!)  v = 331 + 0.6 x T

  WIRING (Inventor Kit standard pins)
    DHT11 module: + -> 5V, - -> GND, OUT/S -> D8
    Button A: D2 -> GND     Buzzer: + -> D3
    OLED: SDA->A4, SCL->A5, VCC->5V, GND->GND
  Libraries: U8g2, DHT sensor library (Adafruit) + Adafruit Unified Sensor
*/
#include <U8x8lib.h>
#include <DHT.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);
DHT dht(8, DHT11);

const int HOT_ALERT = 38;        // <<< CHANGE ME 1: warn (3 quick beeps) above this temperature

const int BTN_A = 2, BUZZER = 3;

void sayNumber(int n) {
  for (int i = 0; i < n / 10; i++) { tone(BUZZER, 600, 500);  delay(700); }  // tens: long
  delay(400);
  for (int i = 0; i < n % 10; i++) { tone(BUZZER, 1200, 120); delay(300); }  // ones: short
}

void setup() {
  pinMode(BTN_A, INPUT_PULLUP);
  dht.begin();
  oled.begin();
  oled.setFont(u8x8_font_chroma48medium8_r);
  oled.drawString(0, 0, "WEATHER STATION");
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {                       // sensor did not answer
    oled.drawString(0, 2, "Check DHT11 wire");
    delay(2000);
    return;
  }
  oled.clearLine(2);
  oled.setCursor(0, 2); oled.print("Temp : "); oled.print(t, 0); oled.print(" C ");
  oled.setCursor(0, 4); oled.print("Humid: "); oled.print(h, 0); oled.print(" % ");
  oled.setCursor(0, 6); oled.print("Sound: "); oled.print(331.3 + 0.606 * t, 0); oled.print(" m/s");

  if (digitalRead(BTN_A) == LOW) sayNumber((int)(t + 0.5));
  if (t > HOT_ALERT) { for (int i = 0; i < 3; i++) { tone(BUZZER, 2500, 80); delay(150); } }

  delay(2000);                                      // DHT11 needs ~1-2 s between readings
}
