/*
 * NeoPathShala "Under the Hood" - DAY 3: CRASH IT, THEN CATCH IT  (HardFault hunt)
 * --------------------------------------------------------------------------------
 * A tiny "temperature logger" with FOUR planted bugs. Send a key on the UART:
 *   '1'  Bug A - average of zero samples            (guided)
 *   '2'  Bug B - callback that was never registered (guided)
 *   '3'  Bug C - logging to a "wrong" address        (guided; then press 'p' and try again)
 *   '4'  Bug D - THE MYSTERY. No hints. Find it with the fault report + debugger.
 *   'p'  make bus faults PRECISE (disable the write buffer) - compare Bug C before/after
 *
 * When the CPU crashes, our HardFault_Handler prints a FAULT REPORT on the UART:
 *   stacked PC, LR, R0-R3, xPSR, CFSR, HFSR, BFAR, MMFAR  -> you decode them with the CFSR card.
 * With the debugger attached it also stops on a breakpoint so you can inspect everything.
 *
 * Useful command (PlatformIO terminal):
 *   ~/.platformio/packages/toolchain-gccarmnoneeabi/bin/arm-none-eabi-addr2line -e .pio/build/blackpill_fault/firmware.elf -f 0x0800xxxx
 *
 * WIRING: USB-UART adapter RX <- PA2, TX -> PA3, GND. ST-Link on SWD.
 */
#include "stm32f4xx_hal.h"
#include <stdio.h>

UART_HandleTypeDef huart2;
void SysTick_Handler(void) { HAL_IncTick(); }
int _write(int fd, char *p, int len) { (void)fd; HAL_UART_Transmit(&huart2, (uint8_t *)p, (uint16_t)len, 100); return len; }

void HAL_UART_MspInit(UART_HandleTypeDef *h) {
    (void)h;
    __HAL_RCC_GPIOA_CLK_ENABLE(); __HAL_RCC_USART2_CLK_ENABLE();
    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_2 | GPIO_PIN_3; g.Mode = GPIO_MODE_AF_PP; g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;  g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &g);
}

static void uart_init(void) {
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;          huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1; huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;     huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);
}

/* =========================== the "application" =========================== */

static int32_t read_temp_x100(void) { return 3150; }   /* fake sensor: 31.50 C (Rajahmundry morning) */

/* ---- Bug A ---- */
static int32_t samples[16];
static volatile int32_t sample_count = 0;               /* nobody logged anything yet... */
static int32_t average(void) {
    int32_t sum = 0;
    for (int i = 0; i < sample_count; i++) sum += samples[i];
    return sum / sample_count;
}

/* ---- Bug B ---- */
typedef void (*alarm_cb_t)(int32_t temp);
static alarm_cb_t volatile on_high_temp;                /* "someone will register this later" */
/* (volatile only stops the optimiser from "helpfully" removing the bug) */
static void check_temp(void) {
    int32_t t = read_temp_x100();
    if (t > 3000) on_high_temp(t);
}

/* ---- Bug C ---- */
#define LOG_AREA_OFFSET 0x30000u                        /* "plenty of RAM, right?" */
static void save_log(int32_t value) {
    volatile int32_t *log_area = (volatile int32_t *)(SRAM1_BASE + LOG_AREA_OFFSET);
    log_area[0] = value;
}

/* ---- Bug D: the mystery ---- */
#define N_SAMPLES 8
typedef struct {
    int16_t samples[N_SAMPLES];
    void (* volatile on_full)(void);   /* volatile: keeps the optimiser honest */
} logbuf_t;

static void report_full(void) { printf("buffer full, reporting...\r\n"); }
static logbuf_t lb = { {0}, report_full };
static volatile int n_samples = N_SAMPLES;              /* read at run time */

static void fill_buffer(void) {
    int16_t *p = lb.samples;
    for (int i = 0; i <= n_samples; i++) {
        p[i] = (int16_t)read_temp_x100();
    }
    lb.on_full();
}

/* =========================== fault reporting =========================== */

static void fault_putc(char c) {                        /* raw register UART: works even if HAL is broken */
    while (!(USART2->SR & USART_SR_TXE)) { }
    USART2->DR = (uint8_t)c;
}
static void fault_puts(const char *s) { while (*s) fault_putc(*s++); }
static void fault_hex(const char *name, uint32_t v) {
    static const char hx[] = "0123456789ABCDEF";
    fault_puts(name); fault_puts(" = 0x");
    for (int i = 28; i >= 0; i -= 4) fault_putc(hx[(v >> i) & 0xF]);
    fault_puts("\r\n");
}

/* Called from the assembly stub below with a pointer to the stacked registers. */
void hard_fault_report(uint32_t *frame) {
    fault_puts("\r\n*** HARD FAULT ***\r\n");
    fault_hex("R0  ", frame[0]); fault_hex("R1  ", frame[1]);
    fault_hex("R2  ", frame[2]); fault_hex("R3  ", frame[3]);
    fault_hex("R12 ", frame[4]);
    fault_hex("LR  ", frame[5]);          /* who CALLED the crashing code   */
    fault_hex("PC  ", frame[6]);          /* WHERE it crashed               */
    fault_hex("xPSR", frame[7]);
    fault_hex("CFSR", SCB->CFSR);         /* WHY: see the CFSR decode card  */
    fault_hex("HFSR", SCB->HFSR);
    fault_hex("MMFAR", SCB->MMFAR);
    fault_hex("BFAR", SCB->BFAR);
    if (CoreDebug->DHCSR & CoreDebug_DHCSR_C_DEBUGEN_Msk) {
        __BKPT(0);                        /* debugger attached: stop here and look around */
    }
    while (1) { }
}

/* Which stack was in use (MSP or PSP)? Bit 2 of LR (EXC_RETURN) tells us. */
__attribute__((naked)) void HardFault_Handler(void) {
    __asm volatile(
        "tst lr, #4      \n"
        "ite eq          \n"
        "mrseq r0, msp   \n"
        "mrsne r0, psp   \n"
        "b hard_fault_report \n");
}

/* =========================== main =========================== */

int main(void) {
    HAL_Init();
    uart_init();
    SCB->CCR |= SCB_CCR_DIV_0_TRP_Msk;   /* make divide-by-zero a fault instead of silently giving 0 */

    printf("\r\n=== Day 3: HardFault hunt ===\r\nKeys: 1 2 3 4 p\r\n");

    while (1) {
        uint8_t k;
        if (HAL_UART_Receive(&huart2, &k, 1, 10) != HAL_OK) continue;
        switch (k) {
        case '1': printf("Average = %ld\r\n", average()); break;
        case '2': check_temp(); printf("temp checked\r\n"); break;
        case '3': save_log(1234); printf("log saved\r\n"); break;
        case '4': fill_buffer(); printf("buffer filled\r\n"); break;
        case 'p':
            SCnSCB->ACTLR |= SCnSCB_ACTLR_DISDEFWBUF_Msk;
            printf("Write buffer disabled: bus faults are now PRECISE\r\n");
            break;
        default: break;
        }
    }
}

/*
 * INSTRUCTOR KEY (do not show before the debrief)
 *  Bug A: CFSR bit 25 DIVBYZERO (0x02000000). PC -> the SDIV in average(). Fix: guard count == 0.
 *  Bug B: CFSR bit 17 INVSTATE (0x00020000). PC = 0x00000000 (useless!) -> LR points into check_temp().
 *         Lesson: when PC is garbage, LR is your friend. Fix: NULL check / register a default handler.
 *  Bug C: before 'p': CFSR bit 10 IMPRECISERR (0x00000400), BFAR not valid, PC is somewhere AFTER the store.
 *         after  'p': CFSR bits 9+15 PRECISERR+BFARVALID (0x00008200), BFAR = 0x20030000, PC = the STR.
 *         STM32F411 SRAM is 128 KB: 0x20000000-0x2001FFFF. 0x20030000 is nowhere.
 *  Bug D: CFSR INVSTATE (0x00020000). Stacked PC = 0x08000C4E ... 0x0C4E = 3150 = the temperature!
 *         Loop uses i <= n_samples, writes samples[8] -> overwrites the low half of on_full.
 *         Even value -> Thumb bit cleared -> INVSTATE. (If 3150 were odd, it would jump INTO
 *         random code and might NOT crash at all - the scarier failure. Discuss.)
 *  Exact values can differ slightly with compiler versions: confirm in the dry run.
 */
