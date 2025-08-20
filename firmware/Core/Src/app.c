#include <stdint.h>
#include <string.h>

#include "app.h"
#include "app_hw.h"
#include "min.h"
#include "queue.h"

struct queue uart_rx_q;

static struct min_context ctx;

struct app_state_s {
    uint32_t seq_num;     /* sequence number for replies to host */
    uint32_t addr;        /* flash write address, in words not bytes */
    uint8_t bus_acquired; /* flag: flash memory isolated from console */
};

static struct app_state_s state;

void ack(void) {
    struct ack_s ack = {.seq = state.seq_num, .error = APP_ERR_NONE};
    min_send_frame(&ctx, MIN_ID_ACK, (uint8_t *)&ack, sizeof(struct ack_s));
    state.seq_num++;
}

void nack(uint32_t error) {
    struct ack_s nack = {.seq = state.seq_num, .error = error};
    min_send_frame(&ctx, MIN_ID_NACK, (uint8_t *)&nack, sizeof(struct ack_s));
    state.seq_num++;
}

void state_init(void) {
    state.seq_num = 0;
    state.bus_acquired = 0;
    state.addr = 0;
}

uint16_t min_tx_space(uint8_t port) { return 128; }
void min_tx_byte(uint8_t port, uint8_t byte) { hw_send_byte(byte); }
void min_tx_start(uint8_t port) {}
void min_tx_finished(uint8_t port) {}
void min_application_handler(uint8_t min_id, uint8_t const *min_payload,
                             uint8_t len_payload, uint8_t port) {

    uint32_t n;
    uint8_t buf[256]; /* store data read from flash */

    switch (min_id) {
    case MIN_ID_INIT:
        state_init();
        ack();
        break;
    case MIN_ID_ACQUIRE:
        bus_acquire();
        state.bus_acquired = 1;
        ack();
        break;
    case MIN_ID_ERASE:
        cmd_chip_erase();
        ack();
        break;
    case MIN_ID_SEEK:
        if (len_payload != 4) {
            nack(APP_ERR_PARAMS); /* require seek address */
            break;
        }
        memcpy(&n, min_payload, 4);
        if (n % 2) {
            nack(APP_ERR_PARAMS); /* addresses must be 16-bit word aligned */
        } else {
            state.addr = n;
            ack();
        }
        break;
    case MIN_ID_WRITE:
        if (len_payload % 2) {
            nack(APP_ERR_PARAMS); /* write size must be n * 16-bit words */
            break;
        }
        cmd_write(state.addr, (uint16_t *)min_payload, len_payload / 2);
        cmd_read(state.addr, (uint16_t *)buf, len_payload / 2);
        state.addr += (len_payload / 2);
        if (memcmp(min_payload, buf, len_payload)) {
            nack(APP_ERR_READBACK);
        } else {
            ack();
        }
        break;
    case MIN_ID_READ:
        nack(APP_ERR_UNIMPLEMENTED); /* TODO: implement */
        break;
    case MIN_ID_RELEASE:
        bus_release();
        ack();
        break;
    }
}

void app_main(void) {
    hw_init();
    state_init();
    min_init_context(&ctx, MIN_PORT_UART);

    struct uart_frame_s f;
    uint8_t qbuf[sizeof(struct uart_frame_s)][MIN_RX_Q_COUNT];
    queue_init(&uart_rx_q, (char *)qbuf, sizeof(struct uart_frame_s),
               MIN_RX_Q_COUNT);

    hw_start();

    while (1) {
        hw_refresh();
        while (!queue_empty(&uart_rx_q)) {
            queue_pop(&uart_rx_q, (char *)&f);
            min_poll(&ctx, f.buf, f.len);
        }
    }
}
