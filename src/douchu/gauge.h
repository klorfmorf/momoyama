#ifndef DOUCHU_GAUGE_H
#define DOUCHU_GAUGE_H

#include "common.h"
#include "task.h"
#include "sys/obj.h"

#define GAUGE_ENTRY_SCALE_95 0x80
#define GAUGE_ENTRY_SCALE_50 0x40
#define GAUGE_ENTRY_ALPHA    0x20
#define GAUGE_ENTRY_END      0xFF
#define GAUGE_DIGIT_BLANK    10
#define GAUGE_RECT_AT(rects, n) \
    ((ObjSpritePart *)((unsigned char *)(rects) + (n) * sizeof(ObjSpritePart)))

typedef struct GaugeSpriteEntry {
    /* 0x00 */ unsigned short x;
    /* 0x02 */ unsigned short y;
    /* 0x04 */ ObjSpritePart *parts;
    /* 0x08 */ unsigned short flags;
    /* 0x0A */ unsigned short sort_priority;
} GaugeSpriteEntry;  // size = 0xC

#define Spool_swaps work.words[0].i
#define Slast_pool  work.words[1].h0

void gauge_init(Task *task, ObjSolid *obj);
void gauge_update(Task *task, ObjSolid *obj);
void gauge_nop_2(Task *task, ObjSolid *obj);
void gauge_nop_3(Task *task, ObjSolid *obj);
void gauge_show(void);
void gauge_hide(void);

#endif  // DOUCHU_GAUGE_H
