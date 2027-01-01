#ifndef TFADE_WORK_H
#define TFADE_WORK_H

#include "common.h"

typedef struct TfadeWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ float duration;
    /* 0x08 */ float alpha;
    /* 0x0C */ float target;
    /* 0x10 */ float step;
    /* 0x14 */ unsigned char r;
    /* 0x15 */ unsigned char g;
    /* 0x16 */ unsigned char b;
    /* 0x18 */ Gfx *dl;
} TfadeWork;  // size = 0x1C

#define TFADE_WORK(task) ((TfadeWork *)(task)->work.words)

#endif  // TFADE_WORK_H
