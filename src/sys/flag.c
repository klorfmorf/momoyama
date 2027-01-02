/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/flag.h"
#include "sys/sys.h"

// clang-format off

// <<<<< bss >>>>>
unsigned char g_flag_temp[100];
unsigned char g_flag_unused[4];
unsigned char g_flag_temp_2[100];
unsigned char g_flag_unused_2[4];

// clang-format on

void flag_set_temp(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_flag_temp[byte] |= mask;
}

void flag_clear_temp(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_flag_temp[byte] &= ~mask;
}

unsigned char flag_test_temp(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    return g_flag_temp[byte] & mask;
}

void flag_clear_all_temp(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        g_flag_temp[i] = 0;
    }
}

void flag_set_temp_2(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_flag_temp_2[byte] |= mask;
}

void flag_clear_temp_2(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_flag_temp_2[byte] &= ~mask;
}

unsigned char flag_test_temp_2(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    return g_flag_temp_2[byte] & mask;
}

void flag_clear_all_temp_2(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        g_flag_temp_2[i] = 0;
    }
}

void flag_set(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_save.flags[byte] |= mask;
}

void flag_clear(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    g_save.flags[byte] &= ~mask;
}

unsigned char flag_test(int index)
{
    unsigned char byte;
    unsigned char bit;
    unsigned char mask;

    byte = index / 8;
    bit = index % 8;
    mask = 1 << bit;
    return g_save.flags[byte] & mask;
}

void flag_clear_all(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        g_save.flags[i] = 0;
    }
}
