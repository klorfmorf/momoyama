#ifndef SYS_DECODE_H
#define SYS_DECODE_H

#include "common.h"

unsigned char *decode_ram(unsigned char *src, unsigned char *dst);
unsigned char *decode(unsigned int rom, unsigned char *dst, int size);
unsigned char *decode_next_byte(unsigned char *p);
void decode_fill_buf(void);

#endif  // SYS_DECODE_H
