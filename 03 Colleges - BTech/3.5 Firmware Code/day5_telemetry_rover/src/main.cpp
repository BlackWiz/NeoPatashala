/*
 * NeoPathShala "Under the Hood" - DAY 5: TELEMETRY ROVER
 * ------------------------------------------------------
 * ESP32 rides the school robot car. It makes its OWN Wi-Fi network (no college Wi-Fi needed),
 * serves a live dashboard to your phone (distance, tilt, bumps), and lets you drive it.
 * Real-firmware features you must keep and explain in your README:
 *   - FAILSAFE: no drive command for 600 ms -> motors stop (lost phone = no runaway robot)
 *   - SAFETY INTERLOCK: firmware refuses to drive forward if an obstacle is < 15 cm
 *   - Sensor read in its own time slot, web server never blocks the safety checks
 *
 * WIRING (ESP32 DevKit V1, 3.3 V logic)
 *   School robot car (TB6612FNG): UNPLUG the car's Nano from its mini breadboard, then put
 *   ESP32 jumpers into the rows where these Nano pins were:
 *          PWMA (Nano D5) <- GPIO25   AIN1 (D7) <- GPIO26   AIN2 (D8)  <- GPIO27
 *          PWMB (Nano D6) <- GPIO14   BIN1 (D4) <- GPIO33   BIN2 (D10) <- GPIO32   STBY (A2) <- GPIO13
 *          TB6612 VCC (Nano 5V row) <- ESP32 3V3 (TB6612 logic works from 2.7 V)   GND common
 *   ESP32 power: a USB power bank taped on the car. Car 6xAA NiMH (~7.2 V) still feeds VM only.
 *   MPU6050: VCC->3V3, GND, SDA->GPIO21, SCL->GPIO22
 *   HC-SR04: VCC->5V, GND, TRIG->GPIO18, ECHO->[1k]->GPIO19, GPIO19->[2k]->GND  (5V -> 3.3V divider!)
 *   Phone: join Wi-Fi "NPS-Rover-<PAIR>" (password below), open http://192.168.4.1
 *
 * TODO(student) items: pair number/channel, add one more sensor value to the JSON + dashboard,
 *                      tune BUMP_G, write the README.
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>

// ============== TODO(student): CHANGE THESE ==============
#define PAIR_NO     1                     // your pair number 1-8
#define WIFI_CH     (((PAIR_NO - 1) % 3) * 5 + 1)   // spreads pairs over channels 1, 6, 11
const char *WIFI_PASS = "nps12345";       // min 8 characters
const float BUMP_G = 1.8f;                // acceleration (in g) that counts as a "bump"
// =========================================================

const int PWMA = 25, AIN1 = 26, AIN2 = 27, PWMB = 14, BIN1 = 33, BIN2 = 32, STBY = 13;
const int MAX_PWM = 204;                  // 80% of 7.2 V: protects the 6 V BO motors
const int TRIG = 18, ECHO = 19;
const uint8_t MPU = 0x68;
const int SPEED = 170, STOP_CM = 15;     // SPEED must stay <= MAX_PWM
const uint32_t FAILSAFE_MS = 600;

WebServer server(80);

volatile int cmd = 0;                     // 0 stop, 'F','B','L','R'
uint32_t lastCmdMs = 0;
int distCm = 300;
float ax, ay, az, tiltDeg;
uint32_t bumps = 0;

// ---------------- motors ----------------
void motors(int l, int r) {
  l = constrain(l, -MAX_PWM, MAX_PWM); r = constrain(r, -MAX_PWM, MAX_PWM);
  digitalWrite(AIN1, l > 0); digitalWrite(AIN2, l < 0); analogWrite(PWMA, abs(l));
  digitalWrite(BIN1, r > 0); digitalWrite(BIN2, r < 0); analogWrite(PWMB, abs(r));
}

void applyCommand() {
  bool stale = millis() - lastCmdMs > FAILSAFE_MS;
  int c = stale ? 0 : cmd;
  if (c == 'F' && distCm < STOP_CM) c = 0;          // interlock: firmware overrules the driver
  switch (c) {
    case 'F': motors(SPEED, SPEED); break;
    case 'B': motors(-SPEED, -SPEED); break;
    case 'L': motors(-SPEED, SPEED); break;
    case 'R': motors(SPEED, -SPEED); break;
    default:  motors(0, 0);
  }
}

// ---------------- sensors ----------------
void mpuInit() {
  Wire.begin(21, 22);
  Wire.beginTransmission(MPU); Wire.write(0x6B); Wire.write(0); Wire.endTransmission();  // wake up
}

void mpuRead() {
  Wire.beginTransmission(MPU); Wire.write(0x3B); Wire.endTransmission(false);
  if (Wire.requestFrom(MPU, (uint8_t)6) != 6) return;
  int16_t rx = (Wire.read() << 8) | Wire.read();
  int16_t ry = (Wire.read() << 8) | Wire.read();
  int16_t rz = (Wire.read() << 8) | Wire.read();
  ax = rx / 16384.0f; ay = ry / 16384.0f; az = rz / 16384.0f;   // +-2 g range
  tiltDeg = atan2f(ay, az) * 57.2958f;
  static bool inBump = false;
  float g = sqrtf(ax * ax + ay * ay + az * az);
  if (g > BUMP_G && !inBump) { bumps++; inBump = true; }
  if (g < 1.3f) inBump = false;
}

int readCm() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10); digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 12000UL);   // ~2 m max, bounded blocking
  return t ? (int)(t / 58) : 300;
}

// ---------------- web ----------------
const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html><html><head>
<meta name=viewport content="width=device-width,initial-scale=1">
<title>NPS Rover</title><style>
body{font-family:sans-serif;background:#111;color:#eee;text-align:center;margin:0;padding:10px}
.v{font-size:2em;font-weight:bold}.box{display:inline-block;margin:6px;padding:8px 14px;background:#222;border-radius:8px}
button{width:80px;height:60px;font-size:1.4em;margin:4px;border-radius:10px;border:0;background:#2a6;color:#fff}
canvas{background:#222;border-radius:8px;width:95%;max-width:400px}
</style></head><body>
<h3>NeoPathShala Telemetry Rover</h3>
<div class=box>Distance<div class=v id=cm>-</div>cm</div>
<div class=box>Tilt<div class=v id=tilt>-</div>deg</div>
<div class=box>Bumps<div class=v id=bumps>-</div></div>
<canvas id=c width=400 height=100></canvas><br>
<div><button data-d=F>&#9650;</button></div>
<div><button data-d=L>&#9664;</button><button data-d=B>&#9660;</button><button data-d=R>&#9654;</button></div>
<script>
let hist=[],held=null;
const ctx=document.getElementById('c').getContext('2d');
function draw(){ctx.clearRect(0,0,400,100);ctx.strokeStyle='#4c8';ctx.beginPath();
 hist.forEach((v,i)=>{let y=100-Math.min(v,200)/2;i?ctx.lineTo(i*4,y):ctx.moveTo(0,y)});ctx.stroke();}
async function poll(){try{const r=await fetch('/data');const j=await r.json();
 cm.textContent=j.cm;tilt.textContent=j.tilt;bumps.textContent=j.bumps;
 hist.push(j.cm);if(hist.length>100)hist.shift();draw();}catch(e){}}
setInterval(poll,250);
setInterval(()=>{if(held)fetch('/drive?d='+held)},200);   // keep-alive while a button is held
document.querySelectorAll('button').forEach(b=>{
 b.onpointerdown=()=>{held=b.dataset.d;fetch('/drive?d='+held)};
 b.onpointerup=b.onpointerleave=()=>{held=null;fetch('/drive?d=S')};});
</script></body></html>)HTML";

void handleRoot() { server.send_P(200, "text/html", PAGE); }

void handleData() {
  char buf[160];
  snprintf(buf, sizeof buf,
           "{\"cm\":%d,\"tilt\":%.0f,\"bumps\":%lu,\"ax\":%.2f,\"ay\":%.2f,\"az\":%.2f,\"up\":%lu}",
           distCm, tiltDeg, (unsigned long)bumps, ax, ay, az, (unsigned long)millis());
  // TODO(student): add one more field (e.g. Wi-Fi RSSI of the phone, battery voltage, loop time)
  server.send(200, "application/json", buf);
}

void handleDrive() {
  String d = server.arg("d");
  cmd = (d.length() == 1 && strchr("FBLR", d[0])) ? d[0] : 0;
  lastCmdMs = millis();
  server.send(200, "text/plain", "ok");
}

void setup() {
  Serial.begin(115200);
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT); pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT); digitalWrite(STBY, HIGH);      // wake the driver
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  motors(0, 0);
  mpuInit();

  char ssid[24];
  snprintf(ssid, sizeof ssid, "NPS-Rover-%d", PAIR_NO);
  WiFi.softAP(ssid, WIFI_PASS, WIFI_CH);
  Serial.printf("Wi-Fi %s on channel %d, open http://%s\n", ssid, WIFI_CH,
                WiFi.softAPIP().toString().c_str());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/drive", handleDrive);
  server.begin();
}

void loop() {
  static uint32_t lastSense = 0;
  server.handleClient();                    // fast: returns at once if nobody is asking
  if (millis() - lastSense >= 50) {         // 20 Hz sensor + safety slot
    lastSense = millis();
    distCm = readCm();
    mpuRead();
  }
  applyCommand();                           // failsafe + interlock run every loop
}
