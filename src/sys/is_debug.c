/*
 * Author: unknown
 */

#include "sys/is_debug.h"
#include <stdarg.h>
#include "memory_map.h"
#include "sys/main.h"

int _Printf(char *(*prout)(char *, const char *, int), char *arg, const char *fmt, va_list args);

// clang-format off

// <<<<< data >>>>>
void *g_is_debug_printf_funcs[4] = {
    rmonPrintf,
    osSyncPrintf,
    NULL,
    NULL,
};

// clang-format on

void is_debug_init(void)
{
    if (*KMC_DEBUG_ADDR != 0x4B4D4300) {
        osPiWriteIo((unsigned int)&IS_DEBUG_BUF->put, 0);
        osPiWriteIo((unsigned int)&IS_DEBUG_BUF->get, 0);
        osPiWriteIo((unsigned int)&IS_DEBUG_BUF->magic, IS_DEBUG_MAGIC);
    }
}

void is_debug_hook_printf(void)
{
    unsigned short i;

    if (*KMC_DEBUG_ADDR != 0x4B4D4300) {
        main_read_rom(0, &g_wave_uty_buf[0x000], 0x100);
        main_read_rom(0x01000000, &g_wave_uty_buf[0x100], 0x100);

        for (i = 0; i < 0x100; i++) {
            if (g_wave_uty_buf[i] != g_wave_uty_buf[i + 0x100]) {
                is_debug_write_jump((unsigned int *)osSyncPrintf,
                                    (unsigned int)is_debug_sync_printf);
                is_debug_write_jump((unsigned int *)rmonPrintf, (unsigned int)is_debug_rmon_printf);
                return;
            }
        }
    }
}

void is_debug_write_jump(unsigned int *func, unsigned int jump)
{
    func[0] = 0x3C190000 + (unsigned short)(jump >> 16);
    func[1] = 0x27390000 + (unsigned short)jump;
    func[2] = 0x03200008;
    func[3] = 0;
    osWritebackDCache(func, 16);
}

void is_debug_printf(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    _Printf(is_debug_prout, 0, fmt, args);
    va_end(args);
}

void is_debug_sync_printf(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    _Printf(is_debug_prout, 0, fmt, args);
    va_end(args);
}

void is_debug_rmon_printf(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    _Printf(is_debug_prout, 0, fmt, args);
    va_end(args);
}

char *is_debug_prout(char *arg, const char *str, int count)
{
    unsigned long data;
    int pos;
    int start;
    int end;
    unsigned int addr;
    int shift;

    osPiReadIo((unsigned int)&IS_DEBUG_BUF->magic, &data);

    if (data != IS_DEBUG_MAGIC) {
        return (char *)1;
    }

    osPiReadIo((unsigned int)&IS_DEBUG_BUF->get, &data);
    pos = data;

    osPiReadIo((unsigned int)&IS_DEBUG_BUF->put, &data);
    start = data;
    end = start + count;

    if (end >= IS_DEBUG_BUF_SIZE) {
        end -= IS_DEBUG_BUF_SIZE;

        if (pos < end || start < pos) {
            return (char *)1;
        }
    } else {
        if (start < pos && pos < end) {
            return (char *)1;
        }
    }

    while (count) {
        addr = (unsigned int)&IS_DEBUG_BUF->data + (start & 0x0FFFFFFC);
        shift = (3 - (start & 3)) * 8;

        if (*str) {
            osPiReadIo(addr, &data);
            osPiWriteIo(addr, (*str << shift) | (data & ~(0xFF << shift)));
            start++;

            if (start >= IS_DEBUG_BUF_SIZE) {
                start -= IS_DEBUG_BUF_SIZE;
            }
        }

        count--;
        str++;
    }

    osPiWriteIo((unsigned int)&IS_DEBUG_BUF->put, start);

    return (char *)1;
}
