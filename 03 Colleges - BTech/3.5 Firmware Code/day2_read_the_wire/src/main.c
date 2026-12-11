/*
 * NeoPathShala "Under the Hood" - DAY 2: READ THE WIRE
 * ----------------------------------------------------
 * 1. I2C: read the WHO_AM_I register (0x75) of the MPU-6050 at address 0x68 and decode the
 *         frame BY HAND from the logic analyser trace. Expected 0x68. A different answer
 *         (0x70 = MPU-6500, others = clones) means the seller's "MPU-6050" is something else!
 * 2. SPI: read the JEDEC ID of the W25Qxx flash (command 0x9F). Expected EF 40 16 (W25Q32)
 *         or EF 40 17 (W25Q64).
 * 3. Bonus: wake the MPU-6050 and read real acceleration (tilt the board, watch Z change).
 *
 * WIRING (Black Pill)
 *   USB-UART adapter RX <- PA2 (USART2 TX), GND - GND                  (115200 8N1)
 *   MPU-6050 (GY-521): VCC->3V3, GND->GND, SCL->PB6, SDA->PB7, AD0 open/GND (I2C1, 100 kHz)
 *   W25Qxx: VCC->3V3, GND, CLK->PA5, DO(MISO)->PA6, DI(MOSI)->PA7, CS->PA4 (SPI1, 1 MHz)
 *   TRIGGER pin PB12 pulses HIGH just before each transaction (trigger your analyser on it)
 * LOGIC ANALYSER: CH0 SCL PB6, CH1 SDA PB7, CH2 SCK PA5, CH3 MOSI PA7, CH4 MISO PA6,
 *                 CH5 CS PA4, CH6 TRIGGER PB12, GND->GND. Sample at 4 MS/s or more.
 */
#include "stm32f4xx_hal.h"
#include <stdio.h>

UART_HandleTypeDef huart2;
I2C_HandleTypeDef  hi2c1;
SPI_HandleTypeDef  hspi1;

/* ================= TODO(student): fill these from the datasheets ================= */
#define MPU_ADDR_7BIT   0x68    /* 0x68 if AD0 is LOW, 0x69 if AD0 is HIGH (register map, WHO_AM_I) */
#define MPU_REG_WHOAMI  0x75    /* MPU-6000/6050 Register Map, register 117 "WHO_AM_I"      */
#define FLASH_CMD_JEDEC 0x9F    /* W25Q datasheet, "JEDEC ID (9Fh)"                     */
/* ================================================================================== */

void SysTick_Handler(void) { HAL_IncTick(); }          /* HAL needs its 1 ms tick */

/* printf() -> UART2 */
int _write(int fd, char *ptr, int len) {
    (void)fd;
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, (uint16_t)len, 100);
    return len;
}

/* ---------- pin-level setup ("MSP" = MCU Support Package callbacks HAL calls for us) ---------- */
void HAL_UART_MspInit(UART_HandleTypeDef *h) {
    (void)h;
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_2 | GPIO_PIN_3; g.Mode = GPIO_MODE_AF_PP; g.Pull = GPIO_PULLUP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;  g.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &g);
}

void HAL_I2C_MspInit(I2C_HandleTypeDef *h) {
    (void)h;
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_6 | GPIO_PIN_7; g.Mode = GPIO_MODE_AF_OD;     /* I2C is OPEN-DRAIN: why? */
    g.Pull = GPIO_PULLUP;            g.Speed = GPIO_SPEED_FREQ_HIGH; g.Alternate = GPIO_AF4_I2C1;
    HAL_GPIO_Init(GPIOB, &g);
    __HAL_RCC_I2C1_CLK_ENABLE();
}

void HAL_SPI_MspInit(SPI_HandleTypeDef *h) {
    (void)h;
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_SPI1_CLK_ENABLE();
    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7; g.Mode = GPIO_MODE_AF_PP;
    g.Pull = GPIO_NOPULL; g.Speed = GPIO_SPEED_FREQ_HIGH; g.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOA, &g);
}

static void gpio_init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);              /* CS idle HIGH */
    GPIO_InitTypeDef g = {0};
    g.Mode = GPIO_MODE_OUTPUT_PP; g.Pull = GPIO_NOPULL; g.Speed = GPIO_SPEED_FREQ_HIGH;
    g.Pin = GPIO_PIN_4;  HAL_GPIO_Init(GPIOA, &g);                   /* SPI CS      */
    g.Pin = GPIO_PIN_12; HAL_GPIO_Init(GPIOB, &g);                   /* TRIGGER     */
}

static void periph_init(void) {
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;          huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1; huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;     huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart2);

    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 100000;          hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c1.Init.OwnAddress1 = 0;              hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE; hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE; hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    HAL_I2C_Init(&hi2c1);

    hspi1.Instance = SPI1;
    hspi1.Init.Mode = SPI_MODE_MASTER;             hspi1.Init.Direction = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;       hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;   /* mode 0 */
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;         hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;   /* 16 MHz / 16 = 1 MHz */
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;        hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE; hspi1.Init.CRCPolynomial = 7;
    HAL_SPI_Init(&hspi1);
}

static void trigger(void) {                 /* a 1-sample-wide marker for the analyser */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
}

static void i2c_scan(void) {
    printf("I2C scan:");
    for (uint16_t a = 1; a < 128; a++)
        if (HAL_I2C_IsDeviceReady(&hi2c1, a << 1, 1, 5) == HAL_OK) printf(" 0x%02X", a);
    printf("\r\n");
}

/* The frame you will decode by hand:
 * START | addr<<1 | W | ACK | reg | ACK | REPEATED START | addr<<1 | R | ACK | data | NACK | STOP */
static uint8_t read_chip_id(void) {
    uint8_t id = 0;
    trigger();
    HAL_StatusTypeDef st = HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR_7BIT << 1, MPU_REG_WHOAMI,
                                            I2C_MEMADD_SIZE_8BIT, &id, 1, 100);
    if (st != HAL_OK) printf("I2C error %d (check wiring / address 0x68 vs 0x69)\r\n", st);
    return id;
}

static void read_jedec(uint8_t out[3]) {
    uint8_t tx[4] = {FLASH_CMD_JEDEC, 0, 0, 0}, rx[4] = {0};
    trigger();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);           /* CS low: "I am talking to you" */
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, 4, 100);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
    out[0] = rx[1]; out[1] = rx[2]; out[2] = rx[3];                   /* rx[0] is junk: why? */
}

/* ---------- Bonus: real acceleration from the MPU-6050 (register map section 4.17 / 4.28) ---------- */
static int16_t accel_z_mg(void) {
    uint8_t wake = 0x00, raw[6];
    HAL_I2C_Mem_Write(&hi2c1, MPU_ADDR_7BIT << 1, 0x6B, 1, &wake, 1, 100);   /* PWR_MGMT_1 = 0: wake up */
    HAL_I2C_Mem_Read(&hi2c1, MPU_ADDR_7BIT << 1, 0x3B, 1, raw, 6, 100);      /* ACCEL_XOUT_H .. ZOUT_L  */
    int16_t z = (int16_t)(raw[4] << 8 | raw[5]);                             /* big-endian: high byte first */
    return (int16_t)((int32_t)z * 1000 / 16384);                             /* +-2 g range: 16384 LSB/g */
}

int main(void) {
    HAL_Init();                               /* SysTick 1 ms, flash prefetch, NVIC grouping */
    gpio_init();
    periph_init();
    printf("\r\n=== Day 2: Read the wire (SystemCoreClock %lu Hz) ===\r\n", SystemCoreClock);

    i2c_scan();
    uint8_t id = read_chip_id();
    printf("WHO_AM_I = 0x%02X  (%s)\r\n", id,
           id == 0x68 ? "MPU-6050" : id == 0x70 ? "MPU-6500 - not a 6050!" : "unknown - decode the trace!");

    uint8_t j[3];
    read_jedec(j);
    printf("JEDEC ID = %02X %02X %02X  (EF = Winbond)\r\n", j[0], j[1], j[2]);

    while (1) {
        /* Repeat every 500 ms so you can capture at leisure. TODO(student): capture both, decode I2C on paper. */
        read_chip_id();
        HAL_Delay(5);
        read_jedec(j);
        if (id != 0) printf("Accel Z = %d mg (flat = about 1000)\r\n", accel_z_mg());
        HAL_Delay(500);
    }
}
