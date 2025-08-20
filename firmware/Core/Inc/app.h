#ifndef APP_H
#define APP_H

#include <stdint.h>

#define MIN_PORT_UART 0

#define UART_RX_BUF_SIZE 1024

#define MIN_RX_Q_SIZE (UART_RX_BUF_SIZE / 2)
#define MIN_RX_Q_COUNT 8

struct uart_frame_s {
    uint32_t len;
    uint8_t buf[MIN_RX_Q_SIZE];
};

struct ack_s {
    uint32_t seq;
    uint32_t error;
};

#define MIN_ID_ACK 0x1
#define MIN_ID_NACK 0x2
#define MIN_ID_INIT 0x3
#define MIN_ID_ACQUIRE 0x4
#define MIN_ID_ERASE 0x5
#define MIN_ID_SEEK 0x6
#define MIN_ID_WRITE 0x7
#define MIN_ID_READ 0x8
#define MIN_ID_RELEASE 0x9

#define APP_ERR_NONE 0x1
#define APP_ERR_PARAMS 0x2
#define APP_ERR_READBACK 0x3
#define APP_ERR_SEQUENCE 0xfffe
#define APP_ERR_UNIMPLEMENTED 0xffff

void app_main(void);

#endif // APP_H
