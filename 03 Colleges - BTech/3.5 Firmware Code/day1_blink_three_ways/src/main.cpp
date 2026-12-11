/*
 * NeoPathShala "Under the Hood" - DAY 1: BLINK THREE WAYS
 * -------------------------------------------------------
 * Toggle the SAME pin (PB12) N times using:
 *   Way 1: Arduino API        digitalWrite(PB12, HIGH)
 *   Way 2: STM32 HAL          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET)
 *   Way 3: Raw register       GPIOB->BSRR = (1U << 12)
 *   (Bonus Way 4: STM32duino digitalWriteFast(PB_12, HIGH))
 * and measure each two ways:
 *   (a) CPU cycle counter (DWT->CYCCNT) printed on UART, and
 *   (b) logic analyser: PB13 (MARK) is HIGH for the whole burst -> measure its width.
 *
 * Logic analyser: CH0 -> PB12 (TEST), CH1 -> PB13 (MARK), GND -> GND. PulseView, 24 MS/s.
 * Keys on the serial monitor: 1/2/3/4 = repeat that way every 200 ms (for the analyser),
 *                             m = run all measurements again.
 *
 * STUDENT TASKS are marked  TODO(student).
 */
#include <Arduino.h>

HardwareSerial uart(PA3, PA2);          // RX, TX -> USB-UART adapter

#define TEST_PIN PB12
#define MARK_PIN PB13
static const uint32_t N = 10000;        // toggles per burst

static void cycleCounterInit(void) {
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;   // enable the trace/debug block
  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;              // start counting CPU cycles
}

// ---- Way 1: Arduino API ----
static void burstArduino(void) {
  for (uint32_t i = 0; i < N; i++) {
    digitalWrite(TEST_PIN, HIGH);
    digitalWrite(TEST_PIN, LOW);
  }
}

// ---- Way 2: HAL ----
static void burstHal(void) {
  for (uint32_t i = 0; i < N; i++) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
  }
}

// ---- Way 3: registers ----
static void burstRegister(void) {
  for (uint32_t i = 0; i < N; i++) {
    GPIOB->BSRR = (1U << 12);          // TODO(student): find BSRR in RM0383 section 8.4.7. Why bit 12?
    GPIOB->BSRR = (1U << (12 + 16));   // TODO(student): why +16 to make the pin LOW?
  }
}

// ---- Way 4 (bonus): STM32duino fast path ----
static void burstFast(void) {
  for (uint32_t i = 0; i < N; i++) {
    digitalWriteFast(PB_12, HIGH);
    digitalWriteFast(PB_12, LOW);
  }
}

typedef void (*burst_fn)(void);
static const burst_fn WAYS[4] = {burstArduino, burstHal, burstRegister, burstFast};
static const char *NAMES[4] = {"1 Arduino digitalWrite", "2 HAL_GPIO_WritePin   ",
                               "3 Register BSRR       ", "4 digitalWriteFast    "};

static uint32_t measure(int way) {
  __disable_irq();                     // no SysTick interrupts in the middle: fair race
  digitalWriteFast(PB_13, HIGH);       // MARK high = burst started
  uint32_t t0 = DWT->CYCCNT;
  WAYS[way]();
  uint32_t cycles = DWT->CYCCNT - t0;
  digitalWriteFast(PB_13, LOW);        // MARK low = burst finished
  __enable_irq();
  return cycles;
}

static void measureAll(void) {
  uart.printf("\r\nSystemCoreClock = %lu Hz, N = %lu toggles\r\n",
              (unsigned long)SystemCoreClock, (unsigned long)N);
  uart.println("Way                      cycles/write   ns/write   toggle freq (kHz)");
  // Integer maths only: newlib-nano printf has no %f by default (a real-firmware lesson in itself).
  for (int w = 0; w < 4; w++) {
    uint32_t c = measure(w);
    uint64_t clk = SystemCoreClock;
    unsigned long perWrite10 = (unsigned long)((uint64_t)c * 10ULL / (2ULL * N));            // x10
    unsigned long ns10 = (unsigned long)((uint64_t)c * 10000000000ULL / (2ULL * N * clk));   // x10
    unsigned long khz = (unsigned long)((uint64_t)N * clk / ((uint64_t)c * 1000ULL));
    uart.printf("%s   %6lu.%lu       %6lu.%lu    %9lu\r\n", NAMES[w],
                perWrite10 / 10, perWrite10 % 10, ns10 / 10, ns10 % 10, khz);
    delay(50);
  }
  // TODO(student): fill your table on the worksheet. Which is fastest? By how many times?
}

void setup() {
  uart.begin(115200);
  pinMode(TEST_PIN, OUTPUT);
  pinMode(MARK_PIN, OUTPUT);
  pinMode(PC13, OUTPUT);               // on-board blue LED (active LOW)
  cycleCounterInit();
  delay(500);
  measureAll();
}

int repeatWay = -1;

void loop() {
  if (uart.available()) {
    char k = uart.read();
    if (k >= '1' && k <= '4') { repeatWay = k - '1'; uart.printf("Repeating way %c\r\n", k); }
    if (k == 'm') measureAll();
  }
  if (repeatWay >= 0) measure(repeatWay);   // a burst every ~200 ms for the analyser
  digitalWrite(PC13, !digitalRead(PC13));    // heartbeat blink (the "boring" blink)
  delay(200);
}
