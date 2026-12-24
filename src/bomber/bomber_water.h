#ifndef BOMBER_BOMBER_WATER_H
#define BOMBER_BOMBER_WATER_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

#define BOMBER_WATER_LOAD_TILES(dl, tex, s0, t0, s1, t1)                                 \
    gDPSetTextureImage(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, tex);                       \
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_WRAP, 5,  \
               G_TX_NOLOD, G_TX_WRAP, 6, G_TX_NOLOD);                                    \
    gDPLoadSync(dl++);                                                                   \
    gDPLoadBlock(dl++, G_TX_LOADTILE, 0, 0, 2047, 128);                                  \
    gDPPipeSync(dl++);                                                                   \
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 0, 0, 0, G_TX_WRAP, 5, G_TX_NOLOD, \
               G_TX_WRAP, 6, G_TX_NOLOD);                                                \
    gDPSetTileSize(dl++, 0, s0, t0, 63 << 2, 31 << 2);                                   \
    gDPSetTile(dl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 0, 1, 0, G_TX_WRAP, 5, G_TX_NOLOD, \
               G_TX_WRAP, 6, G_TX_NOLOD);                                                \
    gDPSetTileSize(dl++, 1, s1, t1, 63 << 2, 31 << 2)

typedef struct BomberWaterWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char tile;
    /* 0x02 */ unsigned char env_alpha;
    /* 0x03 */ signed char accel;
    /* 0x04 */ unsigned short speed;
    /* 0x06 */ unsigned short prim;
    /* 0x08 */ unsigned short s0;
    /* 0x0A */ unsigned short t0;
    /* 0x0C */ unsigned short s1;
    /* 0x0E */ unsigned short t1;
    /* 0x10 */ Gfx *dl;
    /* 0x14 */ unsigned char unk_14[0x7C];
    /* 0x90 */ BomberGame *game;
} BomberWaterWork;  // size = 0x94

#define BOMBER_WATER_WORK(task) ((BomberWaterWork *)(task)->work.words)

void bomber_water_init(Task *task, ObjSolid *obj);
void bomber_water_main(Task *task, ObjSolid *obj);
void bomber_water_brighten(Task *task);
void bomber_water_darken(Task *task);
void bomber_water_set_scroll(Task *task);

#endif  // BOMBER_BOMBER_WATER_H
