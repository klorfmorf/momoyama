/*
 * Author: unknown
 */

#include "sys/bit_reader.h"

// clang-format off

// <<<<< data >>>>>

int g_bit_reader_unused = 0;
int g_bit_reader_bits_left = 0;
int g_bit_reader_unused_2 = 8;
int g_bit_reader_byte = 0;

// <<<<< bss >>>>>

unsigned char *g_bit_reader_read_ptr;

// clang-format on

void bit_reader_init(unsigned char *src)
{
    g_bit_reader_unused = 0;
    g_bit_reader_bits_left = 0;
    g_bit_reader_unused_2 = 8;
    g_bit_reader_byte = 0;
    g_bit_reader_read_ptr = src;
}

int bit_reader_get_bit(void)
{
    if (--g_bit_reader_bits_left >= 0) {
        return ((unsigned int)g_bit_reader_byte >> g_bit_reader_bits_left) & 1;
    }

    g_bit_reader_bits_left = 7;
    g_bit_reader_byte = *g_bit_reader_read_ptr++;

    return ((unsigned int)g_bit_reader_byte >> 7) & 1;
}

int bit_reader_get(unsigned int n)
{
    int x = 0;

    while ((int)n > g_bit_reader_bits_left) {
        n -= g_bit_reader_bits_left;
        x |= (g_bit_reader_byte & ((1 << g_bit_reader_bits_left) - 1)) << n;
        g_bit_reader_byte = *g_bit_reader_read_ptr++;
        g_bit_reader_bits_left = 8;
    }

    g_bit_reader_bits_left -= n;

    return (((unsigned int)g_bit_reader_byte >> g_bit_reader_bits_left) & ((1 << n) - 1)) | x;
}
