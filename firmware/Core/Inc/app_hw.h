#ifndef APP_HW_H
#define APP_HW_H

#include <stdint.h>
#include <stdio.h>

void bus_acquire(void);
void bus_release(void);
void cmd_chip_erase(void);
void cmd_read(uint32_t addr, uint16_t *buf, size_t n);
void cmd_write(uint32_t addr, uint16_t *buf, size_t n);

void hw_init(void);
void hw_start(void);
void hw_refresh(void);
void hw_send_byte(uint8_t byte);

#endif // APP_HW_H
