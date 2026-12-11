/*
  HOME MISSION 4 (optional): MINI RADAR SCREEN
  ---------------------------------------------
  The servo swings the ultrasonic sensor left and right like an airport radar.
  The OLED draws the sweep line and puts a dot wherever something is found.
  Anything closer than ALERT_CM -> a "ping" beep.

  WIRING (Inventor Kit standard pins)
    Servo: brown->GND, red->5V, orange->D9    (tape the HC-SR04 on the servo horn)
    HC-SR04: VCC->5V, GND->GND, TRIG->D12, ECHO->D11
    Buzzer: + -> D3
    OLED: SDA->A4, SCL->A5, VCC->5V, GND->GND
  Library: U8g2 (here we use the full graphics part, it needs 1 KB of the Nano's 2 KB memory)
*/
#include <Servo.h>
#include <U8g2lib.h>
U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen(U8G2_R0, U8X8_PIN_NONE);
Servo sweep;

const int RANGE_CM = 50;     // <<< CHANGE ME 1: farthest distance shown on the screen
const int ALERT_CM = 15;     // <<< CHANGE ME 2: closer than this = ping!

const int TRIG = 12, ECHO = 11, BUZZER = 3, SERVO_PIN = 9;
const int STEPS = 16;               // 16 directions from 15 to 165 degrees
int dist[STEPS];                    // remembered distance for each direction

int readCM() {
  digitalWrite(TRIG, LOW);  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 20000UL);
  if (t == 0) return 999;
  return t / 58;
}

int angleOf(int i) { return 15 + i * 10; }

void draw(int nowIndex) {
  screen.clearBuffer();
  screen.drawCircle(64, 63, 62, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  screen.drawCircle(64, 63, 31, U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT);
  float a = angleOf(nowIndex) * PI / 180.0;
  screen.drawLine(64, 63, 64 + 62 * cos(a), 63 - 62 * sin(a));      // sweep line
  for (int i = 0; i < STEPS; i++) {
    if (dist[i] <= RANGE_CM) {
      float r = dist[i] * 62.0 / RANGE_CM;
      float b = angleOf(i) * PI / 180.0;
      screen.drawDisc(64 + r * cos(b), 63 - r * sin(b), 2);           // a found object
    }
  }
  screen.setFont(u8g2_font_5x7_tr);
  screen.setCursor(0, 7); screen.print(dist[nowIndex]); screen.print("cm");
  screen.sendBuffer();
}

void scanStep(int i) {
  sweep.write(angleOf(i));
  delay(80);                         // let the servo arrive
  dist[i] = readCM();
  if (dist[i] < ALERT_CM) tone(BUZZER, 2000, 40);
  draw(i);
}

void setup() {
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  for (int i = 0; i < STEPS; i++) dist[i] = 999;
  sweep.attach(SERVO_PIN);
  screen.begin();
}

void loop() {
  for (int i = 0; i < STEPS; i++)      scanStep(i);   // sweep left -> right
  for (int i = STEPS - 1; i >= 0; i--) scanStep(i);   // and back
}
