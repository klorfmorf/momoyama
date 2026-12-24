#ifndef SYS_IS_DEBUG_H
#define SYS_IS_DEBUG_H

#include "common.h"

#define IS_DEBUG_BUF      ((IsDebug *)0xB1FF0000)
#define IS_DEBUG_MAGIC    0x49533634
#define IS_DEBUG_BUF_SIZE 0xFFE0
#define KMC_DEBUG_ADDR    ((int *)0xBFF00000)

typedef struct IsDebug {
    /* 0x0000 */ unsigned int magic;
    /* 0x0004 */ unsigned int get;
    /* 0x0008 */ unsigned char unk_08[12];
    /* 0x0014 */ unsigned int put;
    /* 0x0018 */ unsigned char unk_18[8];
    /* 0x0020 */ unsigned char data[0xFFE0];
} IsDebug;  // size = 0x10000

void is_debug_init(void);
void is_debug_hook_printf(void);
void is_debug_write_jump(unsigned int *func, unsigned int jump);
void is_debug_printf(const char *fmt, ...);
void is_debug_sync_printf(const char *fmt, ...);
void is_debug_rmon_printf(const char *fmt, ...);
char *is_debug_prout(char *arg, const char *str, int count);

#endif  // SYS_IS_DEBUG_H
