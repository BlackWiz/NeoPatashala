/*
 * NeoPathShala "Under the Hood" - DAY 4: TASKS AT WAR (FreeRTOS)
 * --------------------------------------------------------------
 * Change DEMO, flash, and WATCH the logic analyser:
 *   DEMO 1  STARVATION       : a high-priority task that never sleeps. Everyone else dies.
 *   DEMO 2  TIME SLICING     : two equal-priority busy tasks share the CPU in 1 ms slices.
 *   DEMO 3  PRIORITY INVERSION (Mars Pathfinder, 1997): LOW holds a lock, MEDIUM hogs the CPU,
 *                              HIGH waits for MEDIUM. Then set USE_MUTEX 1 and watch it heal.
 *
 * HOW TO READ THE ANALYSER: a task's pin WIGGLES (fast toggling) only while that task is really
 * executing. When it is preempted the wiggling freezes. PB15 is HIGH while HIGH waits for the lock.
 *   CH0 PB12 = LOW task      CH1 PB13 = MEDIUM task    CH2 PB14 = HIGH task
 *   CH3 PB15 = HIGH waiting  CH4 PB0  = idle (loop())  GND -> GND.   2-4 MS/s, capture 1 s.
 * UART (PA2 -> adapter RX, 115200): HIGH prints how long it waited for the lock.
 */
#include <Arduino.h>
#include <STM32FreeRTOS.h>

// ============== CHANGE THESE ==============
#define DEMO       3      // 1, 2 or 3
#define USE_MUTEX  0      // DEMO 3: 0 = binary semaphore (no inheritance), 1 = mutex (priority inheritance)
#define FIX_DEMO1  0      // DEMO 1: 1 = the high task sleeps sometimes (the fix)
// ==========================================

HardwareSerial uart(PA3, PA2);
static const uint32_t PIN_L = 1U << 12, PIN_M = 1U << 13, PIN_H = 1U << 14, PIN_WAIT = 1U << 15;
static uint32_t loopsPerMs = 1000;
SemaphoreHandle_t lock;

static inline void pinHigh(uint32_t m) { GPIOB->BSRR = m; }          // atomic: no read-modify-write
static inline void pinLow(uint32_t m)  { GPIOB->BSRR = m << 16; }

// Burn REAL CPU time (not wall time): if we are preempted, the loop simply pauses.
static void burnCpu(uint32_t ms, uint32_t pin) {
  bool s = false;
  for (uint32_t i = 0; i < ms * loopsPerMs; i++) {
    if (s) pinHigh(pin); else pinLow(pin);
    s = !s;
  }
  pinLow(pin);
}

static void calibrate(void) {                  // before the scheduler starts
  uint32_t t0 = micros();
  loopsPerMs = 100000;
  burnCpu(1, PIN_L);                           // 100000 iterations
  uint32_t us = micros() - t0;
  loopsPerMs = (uint32_t)(100000ULL * 1000ULL / us);
}

#if DEMO == 1
static void taskHigh(void *) {
  for (;;) {
    burnCpu(5, PIN_H);
#if FIX_DEMO1
    vTaskDelay(pdMS_TO_TICKS(20));             // the fix: give the CPU back
#endif
  }
}
static void taskLow(void *) {
  for (;;) { burnCpu(2, PIN_L); uart.println("LOW is alive"); vTaskDelay(pdMS_TO_TICKS(200)); }
}
#endif

#if DEMO == 2
static void taskA(void *) { for (;;) burnCpu(1000, PIN_L); }   // same priority, never sleeps
static void taskB(void *) { for (;;) burnCpu(1000, PIN_M); }
#endif

#if DEMO == 3
// Timeline every 100 ms:  t=0 LOW takes the lock (needs 20 ms CPU)
//                         t=5 HIGH wants the lock      t=10 MEDIUM wakes and burns 50 ms
static void taskLow(void *) {
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    xSemaphoreTake(lock, portMAX_DELAY);
    burnCpu(20, PIN_L);
    xSemaphoreGive(lock);
    vTaskDelayUntil(&last, pdMS_TO_TICKS(100));
  }
}
static void taskMedium(void *) {
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(10));
    burnCpu(50, PIN_M);                        // nothing to do with the lock at all!
    vTaskDelayUntil(&last, pdMS_TO_TICKS(100));
  }
}
static void taskHigh(void *) {
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(5));
    pinHigh(PIN_WAIT);
    TickType_t t0 = xTaskGetTickCount();
    xSemaphoreTake(lock, portMAX_DELAY);
    TickType_t waited = xTaskGetTickCount() - t0;
    pinLow(PIN_WAIT);
    burnCpu(2, PIN_H);
    xSemaphoreGive(lock);
    uart.print(USE_MUTEX ? "[mutex]  " : "[binary] ");
    uart.print("HIGH waited ");
    uart.print((unsigned long)waited);
    uart.println(" ms for the lock");
    vTaskDelayUntil(&last, pdMS_TO_TICKS(100));
  }
}
#endif

void setup() {
  uart.begin(115200);
  pinMode(PB12, OUTPUT); pinMode(PB13, OUTPUT); pinMode(PB14, OUTPUT);
  pinMode(PB15, OUTPUT); pinMode(PB0, OUTPUT);
  calibrate();
  uart.print("\r\nDay 4 demo "); uart.print(DEMO);
  uart.print("  loopsPerMs="); uart.println(loopsPerMs);

#if DEMO == 1
  xTaskCreate(taskLow,  "LOW",  256, NULL, 1, NULL);
  xTaskCreate(taskHigh, "HIGH", 256, NULL, 3, NULL);
#elif DEMO == 2
  xTaskCreate(taskA, "A", 256, NULL, 2, NULL);
  xTaskCreate(taskB, "B", 256, NULL, 2, NULL);
#elif DEMO == 3
#if USE_MUTEX
  lock = xSemaphoreCreateMutex();              // has priority inheritance
#else
  lock = xSemaphoreCreateBinary();             // no inheritance
  xSemaphoreGive(lock);                        // binary semaphores start EMPTY
#endif
  xTaskCreate(taskLow,    "LOW",  256, NULL, 1, NULL);
  xTaskCreate(taskMedium, "MED",  256, NULL, 2, NULL);
  xTaskCreate(taskHigh,   "HIGH", 384, NULL, 3, NULL);
#endif
  vTaskStartScheduler();                       // never returns
}

// In STM32FreeRTOS, loop() runs inside the IDLE task (idle hook) - verify in the dry run.
void loop() {
  static bool s = false;
  if (s) pinHigh(1U << 0); else pinLow(1U << 0);   // PB0 wiggles only when the CPU is idle
  s = !s;
}

/*
 * EXPECTED (confirm in dry run):
 *  DEMO 1, FIX_DEMO1 0: only PB14 wiggles. "LOW is alive" printed at most once. PB0 flat.
 *  DEMO 1, FIX_DEMO1 1: PB14 bursts of 5 ms every ~25 ms, LOW and idle appear in the gaps.
 *  DEMO 2: PB12 and PB13 alternate in ~1 ms blocks (tick = 1 ms). Idle (PB0) never runs.
 *  DEMO 3, USE_MUTEX 0: "HIGH waited ~65 ms"  (t=5 HIGH blocks; LOW runs to t=10; MEDIUM 10->60;
 *                        LOW finishes its last 10 ms 60->70; HIGH gets the lock at 70: 70-5 = 65)
 *  DEMO 3, USE_MUTEX 1: "HIGH waited ~15 ms"  (LOW inherits HIGH's priority, MEDIUM cannot cut in)
 */
