#include "cdc_print.h"
#include "usbd_cdc_if.h"
#include <stdio.h>

static char _buf[256];

void cdc_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int len = vsnprintf(_buf, sizeof(_buf), fmt, args);
    va_end(args);
    if (len <= 0) return;
    if (len >= (int)sizeof(_buf)) len = sizeof(_buf) - 1;
    cdc_write((uint8_t*)_buf, (uint16_t)len);
}

void cdc_write(const uint8_t *buf, uint16_t len) {
    uint32_t deadline = HAL_GetTick() + 10;
    while (CDC_Transmit_FS((uint8_t*)buf, len) == USBD_BUSY) {
        if (HAL_GetTick() >= deadline) return;
    }
}