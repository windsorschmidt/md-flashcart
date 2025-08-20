#include <errno.h>
#include <fcntl.h>
#include <libserialport.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "app.h"
#include "min.h"

#define SERIAL_BAUD 3000000
#define SERIAL_TXBUF_SZ 1024
#define SERIAL_RXBUF_SZ 1024
#define SERIAL_READ_TIMEOUT_MS 1000
#define SERIAL_WRITE_TIMEOUT_MS 1000
#define PAYLOAD_BUFFER_SZ 254
#define MIN_PORT 0

uint8_t min_tx_buf[SERIAL_TXBUF_SZ];
uint16_t min_tx_buf_pos = 0;

uint32_t seq_num;

volatile uint32_t wait_result;
volatile uint32_t rx_thread_done;

struct min_context ctx;

struct sp_port *serial_port;

uint8_t wait_reply(void) {
    while (!wait_result) {
    }
    uint8_t r = 1;
    switch (wait_result) {
    case APP_ERR_NONE:
        r = 0;
        break;
    case APP_ERR_READBACK:
        fprintf(stderr, "readback error\n");
        break;
    case APP_ERR_PARAMS:
        fprintf(stderr, "invalid parameters\n");
        break;
    case APP_ERR_SEQUENCE:
        fprintf(stderr, "sequence error\n");
        break;
    case APP_ERR_UNIMPLEMENTED:
        fprintf(stderr, "unimplemented\n");
        break;
    default:
        fprintf(stderr, "unknown error\n");
        break;
    }

    wait_result = 0;

    return r;
}

/* called from receive thread */
void min_application_handler(uint8_t min_id, uint8_t const *min_payload,
                             uint8_t len_payload, uint8_t port) {
    struct ack_s *ack;
    if ((min_id == MIN_ID_ACK) || (min_id == MIN_ID_NACK)) {
        if (len_payload == sizeof(struct ack_s)) {
            ack = (struct ack_s *)min_payload;
            if (ack->seq == seq_num) {
                wait_result = ack->error;
                seq_num++;
            } else {
                wait_result = APP_ERR_SEQUENCE;
            }
        } else {
            fprintf(stderr, "unexpected payload size\n");
        }
    } else {
        fprintf(stderr, "unknown frame type\n");
    }
}

uint16_t min_tx_space(uint8_t port) { return SERIAL_TXBUF_SZ - min_tx_buf_pos; }

void min_tx_byte(uint8_t port, uint8_t byte) {
    min_tx_buf[min_tx_buf_pos++] = byte;
}

void min_tx_start(uint8_t port) {}

void min_tx_finished(uint8_t port) {
    int n;
    n = sp_blocking_write(serial_port, min_tx_buf, min_tx_buf_pos,
                          SERIAL_WRITE_TIMEOUT_MS);
    if (n < 0) {
        fprintf(stderr, "write error\n");
        exit(EXIT_FAILURE);
    }

    sp_drain(serial_port);
    min_tx_buf_pos = 0;
}

void *target_rx(void *vargp) {
    uint8_t buf[SERIAL_RXBUF_SZ];
    int n;
    while ((n = sp_blocking_read_next(serial_port, buf, SERIAL_RXBUF_SZ,
                                      SERIAL_READ_TIMEOUT_MS))) {
        if (n >= 0) {
            min_poll(&ctx, buf, n);
        } else {
            fprintf(stderr, "read error\n");
        }
    }

    rx_thread_done = 1;

    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    if (argc != 3) {
        fprintf(stderr, "usage: %s <host_tty> <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    if (sp_get_port_by_name(argv[1], &serial_port) != SP_OK) {
        fprintf(stderr, "error getting serial port by name\n");
        exit(EXIT_FAILURE);
    }

    if (sp_open(serial_port, SP_MODE_READ_WRITE) != SP_OK) {
        fprintf(stderr, "error opening serial serial_port\n");
        exit(EXIT_FAILURE);
    }

    if (sp_set_flowcontrol(serial_port, SP_FLOWCONTROL_RTSCTS) != SP_OK) {
        fprintf(stderr, "error setting flow control\n");
        exit(EXIT_FAILURE);
    }

    if (sp_set_baudrate(serial_port, SERIAL_BAUD) != SP_OK) {
        fprintf(stderr, "error setting baud rate\n");
        exit(EXIT_FAILURE);
    }

    FILE *f = fopen(argv[2], "r");
    if (!f) {
        perror("error opening file");
        exit(EXIT_FAILURE);
    }

    fseek(f, 0, SEEK_END);
    size_t file_size = ftell(f);
    rewind(f);

    min_init_context(&ctx, MIN_PORT);

    pthread_t target_rx_thd;
    if (pthread_create(&target_rx_thd, NULL, target_rx, NULL)) {
        fprintf(stderr, "error creating receive thread\n");
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "initializing host state\n");
    min_send_frame(&ctx, MIN_ID_INIT, NULL, 0);
    if (wait_reply()) {
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "acquiring bus\n");
    min_send_frame(&ctx, MIN_ID_ACQUIRE, NULL, 0);
    if (wait_reply()) {
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "erasing flash\n");
    min_send_frame(&ctx, MIN_ID_ERASE, NULL, 0);
    if (wait_reply()) {
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "setting flash write address\n");
    uint32_t addr = 0;
    min_send_frame(&ctx, MIN_ID_SEEK, (uint8_t *)&addr, 4);
    if (wait_reply()) {
        exit(EXIT_FAILURE);
    }

    uint8_t buf[PAYLOAD_BUFFER_SZ];
    size_t n;

    while ((n = fread(buf, 1, PAYLOAD_BUFFER_SZ, f))) {
        long percent = ftell(f) * 100 / file_size * 100 / 100;
        fprintf(stderr, "writing %ld bytes (%ld%%)\n", n, percent);
        min_send_frame(&ctx, MIN_ID_WRITE, buf, n);
        if (wait_reply()) {
            exit(EXIT_FAILURE);
        }

        if (rx_thread_done) {
            fprintf(stderr, "receive thread exited\n");
            exit(EXIT_FAILURE);
        }
    }

    fprintf(stderr, "releasing bus\n");
    min_send_frame(&ctx, MIN_ID_RELEASE, NULL, 0);
    if (wait_reply()) {
        exit(EXIT_FAILURE);
    }

    fclose(f);

    sp_close(serial_port);

    return 0;
}
