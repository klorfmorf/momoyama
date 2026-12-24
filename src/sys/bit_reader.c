/*
 * Author: unknown
 */

#include "sys/bit_reader.h"

// clang-format off

// <<<<< data >>>>>

static int unused = 0;
static int bits_left = 0;
static int unused_2 = 8;
static int byte = 0;

// <<<<< bss >>>>>

static unsigned char *read_ptr;

// clang-format on

void bit_reader_init(unsigned char *src)
{
    unused = 0;
    bits_left = 0;
    unused_2 = 8;
    byte = 0;
    read_ptr = src;
}

int bit_reader_get_bit(void)
{
    if (--bits_left >= 0) {
        return ((unsigned int)byte >> bits_left) & 1;
    }

    bits_left = 7;
    byte = *read_ptr++;

    return ((unsigned int)byte >> 7) & 1;
}

int bit_reader_get(unsigned int n)
{
    int x = 0;

    while ((int)n > bits_left) {
        n -= bits_left;
        x |= (byte & ((1 << bits_left) - 1)) << n;
        byte = *read_ptr++;
        bits_left = 8;
    }

    bits_left -= n;

    return (((unsigned int)byte >> bits_left) & ((1 << n) - 1)) | x;
}
