#include <math.h>
#include <stdint.h>
#include <string.h>

#include "SEGGER_RTT.h"
#include "app.h"
#include "app_hw.h"
#include "main.h"
#include "min.h"
#include "queue.h"
#include "stm32g0xx_hal.h"
#include "stm32g0xx_hal_gpio.h"

extern IWDG_HandleTypeDef hiwdg;
extern UART_HandleTypeDef huart3;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;
extern DAC_HandleTypeDef hdac1;
extern DMA_HandleTypeDef hdma_dac1_ch1;
extern DMA_HandleTypeDef hdma_dac1_ch2;

extern struct queue uart_rx_q;

void _close(void) {}
void _lseek(void) {}
void _read(void) {}
void _write(void) {}

static inline void vres_oe_assert(void) {
    /* SEGGER_RTT_printf(0, "vres_oe_assert\n"); */
    HAL_GPIO_WritePin(VRES_OE_GPIO_Port, VRES_OE_Pin, GPIO_PIN_RESET);
}

static inline void vres_oe_deassert(void) {
    /* SEGGER_RTT_printf(0, "vres_oe_deassert\n"); */
    HAL_GPIO_WritePin(VRES_OE_GPIO_Port, VRES_OE_Pin, GPIO_PIN_SET);
}

static inline void buf_oe_assert(void) {
    /* SEGGER_RTT_printf(0, "buf_oe_assert\n"); */
    HAL_GPIO_WritePin(BUF_OE_GPIO_Port, BUF_OE_Pin, GPIO_PIN_RESET);
}

static inline void buf_oe_deassert(void) {
    /* SEGGER_RTT_printf(0, "buf_oe_deassert\n"); */
    HAL_GPIO_WritePin(BUF_OE_GPIO_Port, BUF_OE_Pin, GPIO_PIN_SET);
}

static inline void ce_assert(void) {
    /* SEGGER_RTT_printf(0, "ce_assert\n"); */
    HAL_GPIO_WritePin(CE_GPIO_Port, CE_Pin, GPIO_PIN_RESET);
}

static inline void ce_deassert(void) {
    /* SEGGER_RTT_printf(0, "ce_deassert\n"); */
    HAL_GPIO_WritePin(CE_GPIO_Port, CE_Pin, GPIO_PIN_SET);
}

static inline void oe_assert(void) {
    /* SEGGER_RTT_printf(0, "oe_assert\n"); */
    HAL_GPIO_WritePin(OE_GPIO_Port, OE_Pin, GPIO_PIN_RESET);
}

static inline void oe_deassert(void) {
    /* SEGGER_RTT_printf(0, "oe_deassert\n"); */
    HAL_GPIO_WritePin(OE_GPIO_Port, OE_Pin, GPIO_PIN_SET);
}

static inline void we_assert(void) {
    /* SEGGER_RTT_printf(0, "we_assert\n"); */
    HAL_GPIO_WritePin(WE_GPIO_Port, WE_Pin, GPIO_PIN_RESET);
}

static inline void we_deassert(void) {
    /* SEGGER_RTT_printf(0, "we_deassert\n"); */
    HAL_GPIO_WritePin(WE_GPIO_Port, WE_Pin, GPIO_PIN_SET);
}

static inline void ce_oe_dir_in(void) {
    /* SEGGER_RTT_printf(0, "ce_oe_dir_in\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = CE_Pin | OE_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static inline void ce_oe_dir_out(void) {
    /* SEGGER_RTT_printf(0, "ce_oe_dir_out\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = CE_Pin | OE_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static inline void addr_dir_in(void) {
    /* SEGGER_RTT_printf(0, "addr_dir_in\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = A4_Pin | A3_Pin | A2_Pin | A1_Pin | A15_Pin | A0_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = A5_Pin | A6_Pin | A7_Pin | A17_Pin | A18_Pin |
                          A13_Pin | A14_Pin | A16_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin =
        A20_Pin | A19_Pin | A8_Pin | A9_Pin | A10_Pin | A11_Pin | A12_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static inline void addr_dir_out(void) {
    /* SEGGER_RTT_printf(0, "addr_dir_out\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = A4_Pin | A3_Pin | A2_Pin | A1_Pin | A15_Pin | A0_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = A5_Pin | A6_Pin | A7_Pin | A17_Pin | A18_Pin |
                          A13_Pin | A14_Pin | A16_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin =
        A20_Pin | A19_Pin | A8_Pin | A9_Pin | A10_Pin | A11_Pin | A12_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

static inline void data_dir_in(void) {
    /* SEGGER_RTT_printf(0, "data_dir_in\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = D6_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = D15_Pin | D7_Pin | D14_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin =
        D10_Pin | D3_Pin | D11_Pin | D4_Pin | D12_Pin | D5_Pin | D13_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = D0_Pin | D8_Pin | D1_Pin | D9_Pin | D2_Pin;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

static inline void data_dir_out(void) {
    /* SEGGER_RTT_printf(0, "data_dir_out\n"); */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = D6_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = D15_Pin | D7_Pin | D14_Pin;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin =
        D10_Pin | D3_Pin | D11_Pin | D4_Pin | D12_Pin | D5_Pin | D13_Pin;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = D0_Pin | D8_Pin | D1_Pin | D9_Pin | D2_Pin;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

// wait for rising edge on BY (ready) line
static inline void wait_ry(void) {
    while (!HAL_GPIO_ReadPin(BY_GPIO_Port, BY_Pin)) {
        // wait
    }
}

// wait for ID access time (T_ida = 150ns max -> 10 cycles @ 64MHz)
static inline void wait_tida(void) {
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
}

// wait for address access time (T_aa = 70ns max -> 5 cycles @ 64MHz)
static inline void wait_taa(void) {
    __NOP();
    __NOP();
    __NOP();
    __NOP();
    __NOP();
}

static inline void led_enable(void) {
    HAL_GPIO_WritePin(STLED_GPIO_Port, STLED_Pin, GPIO_PIN_RESET);
}
static inline void led_disable(void) {
    HAL_GPIO_WritePin(STLED_GPIO_Port, STLED_Pin, GPIO_PIN_SET);
}

/* set or clear address/data GPIO pins associated with bits N */
#define GPIOSET(PORT, BIT, N)                                                  \
    PORT##BIT##_GPIO_Port->BSRR =                                              \
        (N & (1 << BIT)) ? (uint32_t)PORT##BIT##_Pin : 0;                      \
    PORT##BIT##_GPIO_Port->BRR =                                               \
        (N & (1 << BIT)) ? 0 : (uint32_t)PORT##BIT##_Pin

static inline void addr_set(uint32_t n) {
    GPIOSET(A, 0, n);
    GPIOSET(A, 1, n);
    GPIOSET(A, 2, n);
    GPIOSET(A, 3, n);
    GPIOSET(A, 4, n);
    GPIOSET(A, 5, n);
    GPIOSET(A, 6, n);
    GPIOSET(A, 7, n);
    GPIOSET(A, 8, n);
    GPIOSET(A, 9, n);
    GPIOSET(A, 10, n);
    GPIOSET(A, 11, n);
    GPIOSET(A, 12, n);
    GPIOSET(A, 13, n);
    GPIOSET(A, 14, n);
    GPIOSET(A, 15, n);
    GPIOSET(A, 16, n);
    GPIOSET(A, 17, n);
    GPIOSET(A, 18, n);
    GPIOSET(A, 19, n);
    GPIOSET(A, 20, n);
}

static inline void data_set(uint16_t n) {
    GPIOSET(D, 0, n);
    GPIOSET(D, 1, n);
    GPIOSET(D, 2, n);
    GPIOSET(D, 3, n);
    GPIOSET(D, 4, n);
    GPIOSET(D, 5, n);
    GPIOSET(D, 6, n);
    GPIOSET(D, 7, n);
    GPIOSET(D, 8, n);
    GPIOSET(D, 9, n);
    GPIOSET(D, 10, n);
    GPIOSET(D, 11, n);
    GPIOSET(D, 12, n);
    GPIOSET(D, 13, n);
    GPIOSET(D, 14, n);
    GPIOSET(D, 15, n);
}

static inline uint16_t data_get(void) {
    uint16_t n = 0;
    n |= (uint16_t)((D0_GPIO_Port->IDR & D0_Pin) != 0) << 0;
    n |= (uint16_t)((D1_GPIO_Port->IDR & D1_Pin) != 0) << 1;
    n |= (uint16_t)((D2_GPIO_Port->IDR & D2_Pin) != 0) << 2;
    n |= (uint16_t)((D3_GPIO_Port->IDR & D3_Pin) != 0) << 3;
    n |= (uint16_t)((D4_GPIO_Port->IDR & D4_Pin) != 0) << 4;
    n |= (uint16_t)((D5_GPIO_Port->IDR & D5_Pin) != 0) << 5;
    n |= (uint16_t)((D6_GPIO_Port->IDR & D6_Pin) != 0) << 6;
    n |= (uint16_t)((D7_GPIO_Port->IDR & D7_Pin) != 0) << 7;
    n |= (uint16_t)((D8_GPIO_Port->IDR & D8_Pin) != 0) << 8;
    n |= (uint16_t)((D9_GPIO_Port->IDR & D9_Pin) != 0) << 9;
    n |= (uint16_t)((D10_GPIO_Port->IDR & D10_Pin) != 0) << 10;
    n |= (uint16_t)((D11_GPIO_Port->IDR & D11_Pin) != 0) << 11;
    n |= (uint16_t)((D12_GPIO_Port->IDR & D12_Pin) != 0) << 12;
    n |= (uint16_t)((D13_GPIO_Port->IDR & D13_Pin) != 0) << 13;
    n |= (uint16_t)((D14_GPIO_Port->IDR & D14_Pin) != 0) << 14;
    n |= (uint16_t)((D15_GPIO_Port->IDR & D15_Pin) != 0) << 15;
    return n;
}

static inline void bus_write(uint32_t addr, uint16_t data) {
    addr_set(addr);
    we_assert();
    data_set(data);
    we_deassert();
}

static inline uint16_t bus_read(uint32_t addr) {
    uint16_t n;
    addr_set(addr);
    wait_taa();
    n = data_get();
    return n;
}

// read software ID (should be 0x235f for SST39VF3201C)
static uint16_t cmd_id_entry_read_id(void) {
    led_enable();
    oe_deassert();
    ce_assert();
    data_dir_out();
    bus_write(0x555, 0xaa);
    bus_write(0x2aa, 0x55);
    bus_write(0x555, 0x90);
    wait_tida();
    data_dir_in();
    oe_assert();
    uint16_t n = bus_read(1);
    oe_deassert();
    ce_deassert();
    SEGGER_RTT_printf(0, "flash part id %04x\n", n);
    led_disable();
    return n;
}

// read flash memory geometry
static uint16_t cmd_cfa_entry_read_size(void) {
    led_enable();
    oe_deassert();
    ce_assert();
    data_dir_out();
    bus_write(0x555, 0xaa);
    bus_write(0x2aa, 0x55);
    bus_write(0x555, 0x98);
    wait_tida();
    data_dir_in();
    oe_assert();
    uint16_t n = bus_read(0x27);
    oe_deassert();
    ce_deassert();
    SEGGER_RTT_printf(0, "flash size %ld bytes\n", 1 << n);
    led_disable();
    return n;
}

static void cmd_id_cfa_sec_exit(void) {
    led_enable();
    oe_deassert();
    ce_assert();
    data_dir_out();
    bus_write(0x555, 0xaa);
    bus_write(0x2aa, 0x55);
    bus_write(0x555, 0xf0);
    wait_tida();
    ce_deassert();
    led_disable();
}

static void print_flash_info(void) {
    cmd_id_entry_read_id();
    cmd_id_cfa_sec_exit();

    cmd_cfa_entry_read_size();
    cmd_id_cfa_sec_exit();
}

void bus_acquire(void) {
    SEGGER_RTT_printf(0, "acquiring bus\n");
    vres_oe_assert();
    buf_oe_deassert();
    ce_oe_dir_out();
    addr_dir_out();
}

void bus_release(void) {
    SEGGER_RTT_printf(0, "releasing bus\n");
    ce_deassert();
    oe_deassert();
    we_deassert();
    data_dir_in();
    addr_dir_in();
    ce_oe_dir_in();
    buf_oe_assert();
    vres_oe_deassert();
}

void cmd_chip_erase(void) {
    SEGGER_RTT_printf(0, "erasing flash\n");
    led_enable();
    print_flash_info();
    oe_deassert();
    ce_assert();
    data_dir_out();
    wait_ry();
    bus_write(0x555, 0xaa);
    bus_write(0x2aa, 0x55);
    bus_write(0x555, 0x80);
    bus_write(0x555, 0xaa);
    bus_write(0x2aa, 0x55);
    bus_write(0x555, 0x10);
    ce_deassert();
    led_disable();
}

void cmd_read(uint32_t addr, uint16_t *buf, size_t n) {
    SEGGER_RTT_printf(0, "reading %3d bytes @ %08lx\n", 2 * n, addr);
    led_enable();
    data_dir_in();
    ce_assert();
    oe_assert();
    for (size_t i = 0; i < n; i++) {
        buf[i] = __builtin_bswap16(bus_read(addr + i));
    }
    oe_deassert();
    ce_deassert();
    led_disable();
}

void cmd_write(uint32_t addr, uint16_t *buf, size_t n) {
    SEGGER_RTT_printf(0, "writing %3d bytes @ %08lx\n", 2 * n, addr);
    led_enable();
    oe_deassert();
    ce_assert();
    data_dir_out();
    for (size_t i = 0; i < n; i++) {
        wait_ry();
        bus_write(0x555, 0xaa);
        bus_write(0x2aa, 0x55);
        bus_write(0x555, 0xa0);
        bus_write(addr + i, __builtin_bswap16(*buf++));
    }
    ce_deassert();
    led_disable();
}

uint8_t aRXBufferUser[UART_RX_BUF_SIZE];
uint8_t aRXBufferA[UART_RX_BUF_SIZE];
uint8_t aRXBufferB[UART_RX_BUF_SIZE];

volatile uint32_t uwNbReceivedChars;
uint8_t *pBufferReadyForUser;
uint8_t *pBufferReadyForReception;

void uart_start_rx(void) {
    pBufferReadyForReception = aRXBufferA;
    pBufferReadyForUser = aRXBufferB;
    uwNbReceivedChars = 0;

    if (HAL_OK != HAL_UARTEx_ReceiveToIdle_DMA(&huart3, aRXBufferUser,
                                               UART_RX_BUF_SIZE)) {
        Error_Handler();
    }
}

#define SINE_BUF_SZ 128

void play_jingle(void) {
    uint8_t sine_buf[SINE_BUF_SZ];

    // generate single-cycle sine wave
    float step = 2 * 3.1415 / SINE_BUF_SZ;
    for (int i = 0; i < SINE_BUF_SZ; i++) {
        sine_buf[i] = (uint8_t)(8 * sin((float)i * step) + 100);
    }

    HAL_TIM_Base_Start(&htim6);
    HAL_TIM_Base_Start(&htim7);

    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1, (uint32_t *)sine_buf, SINE_BUF_SZ,
                      DAC_ALIGN_8B_R);
    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_2, (uint32_t *)sine_buf, SINE_BUF_SZ,
                      DAC_ALIGN_8B_R);

    htim6.Instance->ARR = 1580;
    htim7.Instance->ARR = 1254;
    HAL_Delay(150);
    htim6.Instance->ARR = 1880;
    htim7.Instance->ARR = 1492;
    HAL_Delay(200);
    htim6.Instance->ARR = 0;
    htim7.Instance->ARR = 0;

    HAL_DAC_Stop_DMA(&hdac1, DAC_CHANNEL_1);
    HAL_DAC_Stop_DMA(&hdac1, DAC_CHANNEL_2);

    HAL_TIM_Base_Stop(&htim6);
    HAL_TIM_Base_Stop(&htim7);
}

void hw_init(void) {
    /* wait for power to stablize */
    for (int i = 0; i < 100; i++) {
        HAL_Delay(1);
    }

    HAL_IWDG_Refresh(&hiwdg);

    SEGGER_RTT_Init();
    SEGGER_RTT_printf(0, "md-flashcart boot\n");

    play_jingle();
}

void hw_start(void) { uart_start_rx(); }

void hw_refresh(void) {
    HAL_IWDG_Refresh(&hiwdg);
    if (HAL_UART_GetState(&huart3) == HAL_UART_STATE_ERROR) {
        uart_start_rx();
    }
}

void hw_send_byte(uint8_t byte) { HAL_UART_Transmit(&huart3, &byte, 1, 100); }

/* called from DMA complete/half-complete and UART idle line interrupts */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    static uint16_t old_pos = 0;
    uint8_t *ptemp;
    uint16_t i;

    /* check if number of received data in reception buffer has changed */
    if (Size != old_pos) {
        /* check for wraparound */
        if (Size > old_pos) {
            /* no wraparound */
            uwNbReceivedChars = Size - old_pos;
            /* copy received data in "User" buffer for evacuation */
            for (i = 0; i < uwNbReceivedChars; i++) {
                pBufferReadyForUser[i] = aRXBufferUser[old_pos + i];
            }
        } else {
            /* wraparound : end of buffer has been reached */
            /* copy data from current position till end of buffer */
            uwNbReceivedChars = UART_RX_BUF_SIZE - old_pos;
            /* copy received data in "User" buffer for evacuation */
            for (i = 0; i < uwNbReceivedChars; i++) {
                pBufferReadyForUser[i] = aRXBufferUser[old_pos + i];
            }
            /* check and continue with beginning of buffer */
            if (Size > 0) {
                for (i = 0; i < Size; i++) {
                    pBufferReadyForUser[uwNbReceivedChars + i] =
                        aRXBufferUser[i];
                }
                uwNbReceivedChars += Size;
            }
        }
        /* Process received data that has been extracted from Rx User buffer */
        struct uart_frame_s f;
        f.len = uwNbReceivedChars;
        memcpy(f.buf, pBufferReadyForUser, uwNbReceivedChars);
        if (!queue_full(&uart_rx_q)) {
            queue_push(&uart_rx_q, (char *)&f);
        } else {
            SEGGER_RTT_printf(0, "uart receive queue is full!\n");
            Error_Handler();
        }

        /* Swap buffers for next bytes to be processed */
        ptemp = pBufferReadyForUser;
        pBufferReadyForUser = pBufferReadyForReception;
        pBufferReadyForReception = ptemp;
    }
    /* Update old_pos as new reference of position in User Rx buffer that
       indicates position to which data have been processed */
    old_pos = Size;
}

/* called from EXTI interrupt */
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == BY_Pin) {
        /* flash operation complete */
    }
}
