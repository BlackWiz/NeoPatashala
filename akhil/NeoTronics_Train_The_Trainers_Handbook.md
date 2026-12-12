# NeoTronics Train-the-Trainers Workbench Handbook
**Target Audience:** Software Engineers (Hari & Co-Founder + future Year-2 Tutors) returning to hands-on electronics, robotics, embedded C/RTOS, and local AI/TinyML.  
**Accompanying Slide Deck:** [NeoTronics_Train_The_Trainers_Manual.pptx](NeoTronics_Train_The_Trainers_Manual.pptx) · [PDF](NeoTronics_Train_The_Trainers_Manual.pdf)

> **Golden Rule Before Teaching:** Never put an experiment in front of a student or B.Tech HoD unless you have personally wired it, verified its rails with a multimeter, induced at least one fault to learn its failure signature, and passed **5 consecutive zero-reset runs** in `<60%` of the class slot time.

---

## Workstation Requirements (Before Starting)
- **Embedded Bench Workstation (Hari / All Tutors):** Windows or Linux PC, `8 GB+ RAM`, Arduino IDE 2.x, `CH340` USB-Serial driver, `U8g2`, `Adafruit DHT`, `Servo` libraries, VS Code + PlatformIO IDE, `ST-Link V2` driver, Sigrok `PulseView` (`4 MS/s`), and PuTTY (`9600` & `115200` baud).
- **Local AI Host (Co-Founder / M4 Track D):** Dedicated CUDA GPU host — **Minimum Requirement: `6 GB+ CUDA VRAM GPU`, `16 GB RAM`** (supports `YOLO11n + Qwen2.5-3B Q4_K_M` at `<250 ms` and `Qwen2.5-VL-3B / Gemma-3-4B` at `~500–800 ms`). Upgrade to **`12–16 GB CUDA VRAM`** if running `7B–8B` models. Cloud QLoRA training uses free Google Colab/Kaggle `T4 (16 GB)`.

---

## PART 1: Software Engineer's Electronics Refresher

### 1.1 Hardware Concepts Translated to Software Terms
| Hardware Term | Software Analogy | Real Meaning on Your Bench | Danger / Catch |
|---|---|---|---|
| **Voltage (`V`)** | API Version / Water Pressure | Potential push: Nano uses `5V`, ESP32/STM32 use `3.3V`. | Sending `5V` into a `3.3V` input permanently burns the pin! |
| **Current (`I`, Amps)** | Throughput (`req/sec`) | Volume of electron flow. MCU pins max out at `20–40 mA`; motors pull `0.8–2 A`. | Direct motor on MCU pin pops pin immediately -> use `TB6612FNG` or MOSFET. |
| **Resistance (`Ω`)** | Rate Limiter | Chokes current (`220Ω` for LEDs) or scales voltage (`1kΩ + 2kΩ` divider). | Never guess faded color stripes -> measure on DMM `20kΩ`! |
| **Ground (`GND`)** | `0x00` Common Memory Base | Shared zero-volt reference between MCU, battery, and sensors. | Missing battery-to-MCU GND makes motors twitch & sensors print noise. |
| **Pull-Up (`INPUT_PULLUP`)** | Non-Null Default Value | Weak internal `~30kΩ` resistor holds button pin `HIGH` until pressed (`LOW`). | Prevents floating random toggles when button isn't pressed. |
| **Capacitor (`470–1000µF`)** | Burst Traffic Cache | Local charge bucket across `5V` & `GND` smoothing servo startup dips. | Striped grey leg (`-`) MUST go to `GND`; long leg (`+`) to `+5V`. |
| **Flyback Diode (`1N4007`)** | `try/catch` Spike Trap | Reverse diode across spinning fan/coil absorbs `50V+` kickback when switched OFF. | Silver cathode ring MUST point to `+5V`. Backward = dead short! |
| **PWM (`analogWrite`)** | Duty-Cycle Feature Flag | Fast square wave (`0–255`) controlling average motor power or servo pulse (`50 Hz`). | Nano PWM pins: `D3, D5, D6, D9, D10, D11`. |

### 1.2 The 3 Equations You Actually Need
1. **Ohm's Law (`V = I × R`):** For a `5V` Arduino pin driving a `2.0V` Red LED through `220Ω`: `I = (5.0 - 2.0) / 220 = 13.6 mA` (safe!).
2. **Voltage Divider (`V_out = V_in × R2 / (R1 + R2)`):** `HC-SR04 ECHO` (`5V`) through `R1 = 1kΩ` and `R2 = 2kΩ` to `GND`: `V_out = 5.0 × 2000 / 3000 = 3.33V` (safe for ESP32/STM32!).
3. **Power Law (`P = V × I`):** `8× SG90` servos stalling at `0.7A` each pull `3–5A` peak at `5V` (`15–25W`). USB gives only `0.5A` -> mandatory `5V 5A UBEC`!

### 1.3 Multimeter 3-Check Ritual (Every Single Circuit!)
1. **Continuity (`Beep` icon, Power OFF):** Touch Black probe to `GND`, Red probe to `5V` (or `3V3`). **Must stay SILENT (`OL`).** If it beeps, you have a dead short — fix before plugging USB!
2. **DC Voltage (`20V` range, Power ON):** Verify `4.7V–5.1V` on Nano `5V`, `3.25V–3.35V` on ESP32/STM32 `3V3`, and `4.8V–5.4V` on servo rail (NEVER `>6V`!).
3. **Resistance (`20kΩ` range, Part Unplugged):** Confirm `~220Ω`, `~1.0kΩ`, `~2.0kΩ`, `~10.0kΩ` before pushing resistors into breadboards.

---

## PART 2: Core Reusable Circuit Schematics (ASCII Blueprints)

### Schematic A: LED Current Limiter & LDR Light Divider (Days 1, hm1)
```text
LED Limiter:   Nano D7 ----[ 220 Ω ]----|>| (LED: + Long Leg / - Flat Rim)---- GND
LDR Divider:   +5V ----[ LDR ]----+---- Nano A0
                                  |
                               [ 10 kΩ ]
                                  |
                                 GND
```

### Schematic B: Mandatory 5V -> 3.3V Level Shifter (ESP32 Day 5 & LLM Car)
```text
HC-SR04 ECHO (5V Pulse) ----[ 1 kΩ ]----+---- ESP32 GPIO19 (Max 3.3V!)
                                        |
                                     [ 2 kΩ ]
                                        |
                                       GND
```

### Schematic C: TB6612FNG Dual-Rail Motor Driver (Days 4–5, Roomba, Climber, LLM Car)
```text
6xAA NiMH (7.2V) ---[ Toggle Switch (OFF before USB!) ]---> TB6612 VM
Nano 5V (or ESP32 3.3V) ----------------------------------> TB6612 VCC
TB6612 AO1/AO2 ---> Left BO/25GA370 Motor   |   BO1/BO2 ---> Right Motor
STAR GROUND:  Battery (-) <====> TB6612 GND <====> MCU GND  (MANDATORY!)
```

### Schematic D: Safe Servo UBEC Rail + Cap (Day 3, hm4, hm5, Drawing Hand, Spider)
```text
4xAA NiMH / 2S Pack ---> [ 5V 3A UBEC (Hand) or 5V 5A UBEC (Spider) ] ---+---> Servo Red (+5V)
                                                                          |
                                                          [+ 470µF–1000µF Cap -]
                                                                          |
Nano/ESP32 GND <==========================================================+---> Servo Brown (GND)
Nano/PCA9685 PWM Pin ----------------------------------------------------------> Servo Orange (Signal)
```
> **CRITICAL:** Never use `6×AA NiMH` (`7.2V–8.4V`) or host PC USB to power servos!

### Schematic E: MOSFET + 1N4007 Flyback Inductive Blower (Desi Roomba)
```text
+5V UBEC ---+---[ 5V 5015 Blower (+) ... (-) ]---+---> Drain (IRLZ44N / 2N2222)
            |                                    |
            +---[|< 1N4007 (Silver Stripe UP) ]--+
Nano Pin ---[ 220Ω ]---+---> Gate      Source ---> GND
                       |
                    [ 10 kΩ ]
                       |
                      GND
```

---

## PART 3: All 32 Experiments — Detailed Specs, Wiring & How-To

### Module A: School Kit Check & Days 1–5 (`8` Sketches — `NeoPatashala\02 Schools\2.5 Arduino Code`)
1. **`s0_kit_check.ino` (Kit Pre-Batch Verifier)**
   - **Spec:** Nano ATmega328P (`CH340`, `5V` USB, `~40 mA`).
   - **Wiring:** `D2`=Button->GND, `D3`=Buzzer, `D5/6/10`=RGB (`220Ω`), `A4/A5`=OLED (`0x3C`).
   - **How-To:** Flash before every camp batch -> confirm OLED text, RGB color cycle, buzzer beep & `D2` button press. Bag 2 passing boards as Rescue Boards.
2. **`s1_warmup_morse_sos.ino` (Morse Warm-Up)**
   - **Spec:** `D7` Signal LED (`220Ω`), `D3` Buzzer. Flash & hear SOS timings (`200 ms` dot / `600 ms` dash).
3. **`s1_light_messenger.ino` (Mini Li-Fi Light Messenger)**
   - **Spec:** `5V` USB, `9600` baud (`Newline` enabled), `USE_OLED=0` (or `1` for extension).
   - **Wiring:** Schematic A (`D7->220Ω->LED`, `5V->LDR->A0->10kΩ->GND`, `D3` buzzer, `D2` button).
   - **How-To:** Wrap `6 cm` black paper tube over LDR -> type `?` in Serial Monitor -> read ambient (`~300`) vs aimed-LED (`~800`) -> set `LIGHT_LIMIT` midway (`~550`) -> send text across `20–30 cm`.
   - **Fault -> Fix:** Room tube-lights saturate LDR -> lengthen black paper hood. Garbage text -> set Serial Monitor ending to `Newline`.
4. **`s2_bat_sense.ino` (3-Mode Sonar: Echo Meter, Air Piano, Room Guard)**
   - **Spec:** `HC-SR04` (`2–400 cm`), `U8x8lib` OLED (`A4/A5`), Indian Sargam notes (`262–523 Hz`).
   - **Wiring:** `TRIG=D12`, `ECHO=D11`, `VCC=5V`, `D3=Buzzer`, `D2=Mode Btn`, `R=D5`, `B=D10`.
   - **How-To:** Mode 1 checks `KNOWN_CM=30` against textbook (`~343 m/s`). Press `D2` -> Mode 2 `5–45 cm` hand piano -> Mode 3 `GUARD_CHANGE=10 cm` tripwire alarm.
   - **Fault -> Fix:** Constant `0 cm` -> swapped `D11/D12` or cloth target (use rigid book).
5. **`s3_magnetic_vault.ino` (Hall Sensor Lock + DIY Electromagnet)**
   - **Spec:** `SS49E` Linear Hall (`A1`), `SG90` Servo (`D9`), `470µF` cap, `4×AA/UBEC` or clean USB + `1×AA` electromagnet.
   - **Wiring:** `SS49E` (flat printed text facing you): Left=`5V`, Mid=`GND`, Right=`A1`. DIY coil: `40–60` turns Cu wire on iron nail, tips sanded bright, powered ONLY by own `1×AA` cell!
   - **How-To:** Keep ALL magnets away on boot (zeros `~512` baseline) -> inspect live wave in Serial Plotter (`9600`) -> test `SECRET[]={+1,-1,+1}` with `MAGNET_LIMIT=40` (`10` for coil).
   - **Fault -> Fix:** Board resets when servo snaps -> missing `470µF` cap or USB brownout.
6. **`s4_warmup_car_dance.ino` (Motor Polarity Drill)**
   - **Spec:** Schematic C (`TB6612` `PWMA=D5, AIN1=D7, AIN2=D8, PWMB=D6, BIN1=D4, BIN2=D10, STBY=A2`).
   - **How-To:** Battery switch OFF -> plug USB -> upload -> place chassis upside-down on tape roll -> switch ON -> verify both wheels spin same direction; note `LEFT_FLIP`/`RIGHT_FLIP`.
7. **`s4_explorer_car.ino` (Autonomous Obstacle Rover)**
   - **Spec:** Dual rail (`6×AA` VM, `MAX_PWM=204`), `HC-SR04` (`D11/D12`), optional head servo (`D9`).
   - **How-To:** Tune `SPEED=150`, `SAFE_CM=20`, `TURN_MS=350` inside 3-wall cardboard box until rover escapes cleanly `5×`.
8. **`s5_godavari_mission.ino` (Line Follower + 4 Checkpoints + Buffalo Stop)**
   - **Spec:** Left IR=`A0`, Right IR=`A1` straddling `3 cm` matte black tape, `HC-SR04 < 15 cm` stop.
   - **How-To:** Adjust trimpots on IR boards so LED turns ON on white, OFF on matte black. Set `BLACK=HIGH` (or `LOW` if module inverted). Verify rover stops & beeps count at all `4` cross-bars and pauses politely for hand obstacles.

### Module B: School Home Missions (`5` Sketches — `hm1` to `hm5`)
9. **`hm1_night_lamp.ino`:** `A0` LDR + `A2` Potentiometer (`5V/GND/A2`) + RGB `D5/6/10` (`220Ω`). Cover LDR `<300` -> twists rainbow wheel; flip `COMMON_ANODE=true` only if colors invert.
10. **`hm2_reaction_duel.ino`:** `Btn A=D2`, `Btn B=A3`, `D3` buzzer, `D5/6` RGB, `A4/A5` OLED (`U8x8lib`). Edit `P1`/`P2` strings (`<=6` chars); verifies fast ms duel + early foul rule.
11. **`hm3_weather_station.ino`:** `DHT11 OUT->D8` (+ Adafruit DHT libs) + OLED + `D2` + `D3`. Shows temp/humidity + speed of sound (`v = 331 + 0.6T`); `D2` beeps tens (long) + ones (short).
12. **`hm4_mini_radar.ino`:** `SG90` (`D9`, `4×AA/UBEC` + `470µF`) + `HC-SR04` taped on horn (`D11/12`) + full `U8g2lib` (`~1 KB` of `2 KB` Nano RAM!). Sweeps `16` angles `15°–165°` & pings `<15 cm`.
13. **`hm5_smart_dustbin.ino`:** Active-LOW IR obstacle (`D4`) + `SG90` (`D9`, UBEC/4×AA) + `D3`. Set IR blue trimpot to `~15 cm`; hand wave opens lid `0°->100°` for `4s`.

### Module C: School M1–M4 Zero-Code AI Bridges (`4` Builds)
14. **M1 Gesture Light (`Nano + Host Webcam`):** Teachable Machine Pose/Audio -> WebSerial/Python (`9600` baud; close Serial Monitor!) sends `'1'`/`'0'` to toggle RGB/buzzer (`DPDP`: frame hands only).
15. **M2 Safe 2-Servo Art Bot (`4×AA / UBEC + 1000µF`):** `2× SG90` linkage draws continuous stars/spirals + Explorer PID dodge (`5×` zero resets).
16. **M3 Edge Impulse Offline Clap (`ESP32-S3 + INMP441`):** Capture `30×` claps/words -> Edge Impulse INT8 Arduino ZIP -> `<300 ms` offline reaction + local ESP32 Wi-Fi dashboard.
17. **M4 YOLO Object Sorter (`Host Webcam + SG90 Gate`):** `YOLO11n` classifies bottle vs paper cup -> sends `'B'`/`'P'` over serial to tilt SG90 bin gate.

### Module D: 5 Flagship Showstoppers (`5` Hero Builds)
18. **Showstopper #1A Magnetic Wall-Climber (Schools, LiPo-Free):** Mass `<=260g`, `2× N20 (150–200 RPM)`, silicone tires, `4× N52 (20×10×3 mm)` on adjustable brass hex standoffs (`1.5–2.0 mm` gap from `2×3 ft` steel sheet), `4×AA NiMH`, `TB6612`. Verify `5×` vertical climb + `90°` turn.
19. **Showstopper #1B EDF Suction Climber (B.Tech Only):** Mass `<320g`, `50mm` EDF (`4300–5000KV`), `40A ESC`, `3S 1300mAh LiPo`, EVA skirt (`3–5 mm` leak gap), wire mesh finger guard + overhead nylon tether! Test only over foam landing mat away from schools.
20. **Showstopper #2 Local LLM Self-Driving Car (B.Tech Crown Jewel):**
    - *Hardware:* `2× 25GA370` Hall encoders, `TB6612`, `MPU-6050`, `HC-SR04` (`1kΩ/2kΩ` divider -> `<20 cm` hardware stop), `ESP32-S3-CAM` (`5V 2A BEC`), `50 Hz` odometry `(x, y, θ)` + `600 ms` Wi-Fi deadman stop.
    - *AI Host Req:* **`6 GB+ CUDA VRAM GPU`, `16 GB RAM`** (`Fast Path <250 ms`: `YOLO11n + Qwen2.5-3B Q4_K_M`; `Direct VLM ~500–800 ms`: `Qwen2.5-VL-3B`; `12–16 GB VRAM` for `7B–8B`). Fine-tune `500–2,000` drive logs on free Colab `T4` via `Unsloth QLoRA` -> export `GGUF (+ mmproj)` -> run 100% offline with projector Reasoning HUD.
21. **Showstopper #3 3-Servo Name-Drawing Hand:** `2× MG90S` shoulder/elbow (`L1=L2=9 cm` arms) + `1× SG90` Z pen-lift on **`4×AA / 5V 3A UBEC + 1000µF`**. Host Python UI takes typed name -> 2-link IK law-of-cosines -> streams `(x, y, z)` at `115200` baud to cleanly draw `'NEO'` (`5×`).
22. **Showstopper #4 Desi Roomba Cleaning Bot:** `2× BO` motors + `TB6612` + bumper `D2` + `HC-SR04` + Schematic E (`5V 5015` blower via MOSFET + reverse `1N4007` diode + mesh dust cup). Sweeps `>80%` confetti in `1m × 1m` box for `2 mins`.
23. **Showstopper #5 Hand-Wave Spider Bot:** Quad acrylic/PLA body + `8× SG90/MG90S` + **`5V 5A UBEC + 1000µF`**. Center all `8` servos to `90°` *before* attaching horns! Host `MediaPipe Hands` webcam sends `'W'` (1 finger walk), `'D'` (2 fingers wave), `'S'` (5 stop), `'C'` (fist crouch) with 5-frame debounce (`<200 ms`).

### Module E: B.Tech Days 1–5 (`6` PlatformIO Projects — `NeoPatashala\03 Colleges\3.5 Firmware Code`)
*Wiring Reference:* Connect `ST-Link V2` (`SWDIO, SWCLK, 3V3, GND` — do NOT double-power via USB-C at same time) & `USB-TTL` (`PA2 TX -> RX`, `PA3 RX <- TX`, `GND`, `115200 8N1`). Connect Logic Analyser `GND` cleanly!
24. **`day1_blink_three_ways` (Arduino vs HAL vs Register Speed Bench):** Measure toggle frequency on logic analyser (`~kHz` digitalWrite vs `~MHz` register).
25. **`day1_bare_metal_blink` (RM0383 Register Drill):** Build with `-D INSTRUCTOR_SOLUTION` to verify `RCC->AHB1ENR` (`§6.3.9`), `GPIOC/B->MODER` (`§8.4.1`), and `GPIOx->BSRR` (`§8.4.7`), then practice solving the `TODO(student)` blanks.
26. **`day2_read_the_wire` (I2C1 + SPI1 Logic Decode):** Wire `PB6/PB7` -> `MPU-6050` (`0x68`), `PA4–PA7` -> `W25Q32/64`, trigger `CH6=PB12` @ `4 MS/s`. Verify UART logs `WHO_AM_I = 0x68` (catch `0x70` clones!) and `JEDEC = EF 40 16` (or `17`). Decode 9th-clock ACK bit visually in PulseView.
27. **`day3_hardfault_hunt` (4 Crash Bugs + GDB):** Send `'1'..'4'` & `'p'` over `115200` UART. Read printed stacked `PC` (e.g., `0x08000C4E`) -> decode exact C line via:
    `arm-none-eabi-addr2line -e .pio/build/blackpill_fault/firmware.elf -f 0x0800xxxx`
28. **`day4_rtos_wars` (FreeRTOS Starvation & Priority Inversion):** Probe `CH0=PB12 (LOW), CH1=PB13 (MED), CH2=PB14 (HIGH), CH3=PB15 (WAIT), CH4=PB0 (IDLE)` at `2–4 MS/s`. Run `DEMO=3, USE_MUTEX=0` to prove `HIGH` stalls while `MED` runs -> switch `USE_MUTEX=1` and watch Mutex inheritance cure it!
29. **`day5_telemetry_rover` (ESP32 Car Swap + Failsafe):** UNPLUG Nano from breadboard! Swap ESP32 (`PWMA=25, AIN1=26, AIN2=27, PWMB=14, BIN1=33, BIN2=32, STBY=13`, `TB6612 VCC <- 3V3`, `MPU=21/22`, `TRIG=18`, `ECHO -> [1kΩ/2kΩ] -> GPIO19`). Power ESP32 via USB bank, motors via `6×AA VM`. Join `NPS-Rover-1` (`192.168.4.1`) -> verify `600 ms` failsafe stop & `<15 cm` forward interlock (`5×`).

### Module F: B.Tech M3–M4 TinyML & R23 Capstones (`4` Builds)
30. **M3 Edge Impulse CMSIS-NN Node:** Profile Stop-mode µA via `INA219` (`1Ω–10Ω` mod) or µA meter -> deploy INT8 IMU anomaly / wake-word net on `STM32F411 FPU` -> framed CRC UART -> `ESP32-S3` MQTT/OTA.
31. **M4 Track A (Cascaded Encoder PID):** `25GA370` `x4` hardware timer encoders + `QTR-8A` + anti-windup PID (`±15 cm` over `2m` + `90°`).
32. **M4 Track B (KiCad 2-Layer Black Pill Carrier):** DRC=0 schematic + Gerbers + current-limited PSU bench bring-up (no `3.3V` short!).
33. **M4 Track C/D (Pi 4/5 Vision & JNTUK R23 Package):** `Pi 4/5` built-in Ethernet + `Buildroot` + `systemd` + OpenCV/YOLO OR Local LLM Car / Pond DO-pH node -> packaged with R23 8-week report & mock viva.

---

## PART 4: 4-Week Trainer Self-Study Plan & 6-Part Certification Exam

| Week | Target Focus (12–15 hrs/wk) | Mandatory Bench Milestones |
|---|---|---|
| **Week 1** | Electronics Refresher + Tools + School `s0–s3` | Pass 3-check DMM on all 5 schematics; complete `s0–s3` & `1×AA` electromagnet |
| **Week 2** | Motors, `TB6612` + `s4–s5` + `hm1–hm5` | Tune `MAX_PWM=204` + IR pots; build & verify `hm1–hm5`; label `2` Rescue Boards |
| **Week 3** | 5 Showstoppers + Local AI (`6 GB+ GPU` Host) | `5×` runs each: Mag Climber, Car `A->B`, 3-Servo Hand, Desi Roomba, Spider Bot |
| **Week 4** | STM32 Bare-Metal, PulseView, HardFault, RTOS & TinyML | Decode `0x68`/`EF 40` in PulseView, run `addr2line`, pass all 6 Certification Tests |

### Practical Certification Checklist (Must Score 6 / 6 Before Teaching!)
- `[ ]` **Test 1 — Blind-Wire 3 Core Circuits (20 min):** LED `220Ω`, LDR `10kΩ`, `1k/2k` ECHO divider -> DMM Continuity silent + `~3.33V` verified.
- `[ ]` **Test 2 — Planted Fault Triage (15 min):** Locate missing GND, reversed LED/`1N4007`, and Old Bootloader/baud mismatch using DMM only.
- `[ ]` **Test 3 — Stage Showstopper Gauntlet:** Run all `5` Showstoppers `5×` consecutively with zero resets & safety guards checked.
- `[ ]` **Test 4 — 15-Min School Micro-Class:** Hook partner in `<3 mins`, use `3 CHANGE ME` knobs, swap Rescue Board at Min 10.
- `[ ]` **Test 5 — 15-Min B.Tech Probe Demo:** Explain RM0383 registers, trace I2C `0x68` on PulseView, decode HardFault `0x0800xxxx` with `addr2line`, prove FreeRTOS Mutex fix.
- `[ ]` **Test 6 — 100% Safety & DPDP Audit:** Perfect answers on `6×AA` servo rule, `1k/2k` divider, EDF B.Tech-only fence, AP `<16` school MoUs & DPDP hands-only framing.
