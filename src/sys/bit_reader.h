#ifndef SYS_BIT_READER_H
#define SYS_BIT_READER_H

#include "common.h"

void bit_reader_init(unsigned char *src);
int bit_reader_get_bit(void);
int bit_reader_get(unsigned int n);

#endif  // SYS_BIT_READER_H
