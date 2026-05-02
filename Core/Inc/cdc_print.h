#ifndef CDC_PRINT_H
#define CDC_PRINT_H

#include <stdarg.h>
#include <stdint.h>
void cdc_printf(const char *fmt, ...);
void cdc_write(const uint8_t *buf, uint16_t len);

#endif