#ifndef SYS_STRING_H
#define SYS_STRING_H

#include "common.h"

#define TEXT_LABEL_NONE        0
#define TEXT_LABEL_STRING      1
#define TEXT_LABEL_HEXADECIMAL 2

typedef struct TextLabel {
    /* 0x00 */ unsigned char type;
    /* 0x01 */ unsigned char pad_1;
    /* 0x02 */ short x;
    /* 0x04 */ short y;
    /* 0x06 */ unsigned char pad_6;
    /* 0x07 */ unsigned char pad_7;
    /* 0x08 */ char *string;
    /* 0x0C */ unsigned int number;
} TextLabel;  // size = 0x10

void string_clear_all(void);
void string_clear(short entry);
void string_set_text(short entry, char *string, short x, short y);
void string_set_hex(short entry, unsigned int number, short x, short y);
void string_draw_all(void);

#endif  // SYS_STRING_H
