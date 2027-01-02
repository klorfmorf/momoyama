#ifndef ENEMY_TLB_RYU_OCHI_DEMO_H
#define ENEMY_TLB_RYU_OCHI_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct RyuOchiDemoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *ryu;
    /* 0x08 */ Task *flute;
    /* 0x0C */ unsigned char unk_0c[4];
    /* 0x10 */ Task *cam;
    /* 0x14 */ AnimeCamera *key;
} RyuOchiDemoWork;  // size = 0x18

#define Eryu_ochi_demo_work  work.E.buf[0].p

#define Eryu_ochi_dust_alpha work.E.buf[0].b0

void ryu_ochi_demo_init(Task *task, ObjSolid *obj);
void ryu_ochi_demo_setup(Task *task, ObjSolid *obj);
void ryu_ochi_demo_main(Task *task, ObjSolid *obj);
void ryu_ochi_demo_koryuuta_init(Task *task, ObjSolid *obj);
void ryu_ochi_demo_koryuuta_idle(Task *task, ObjSolid *obj);
void ryu_ochi_demo_flute_init(Task *task, ObjSolid *obj);
void ryu_ochi_demo_flute_idle(Task *task, ObjSolid *obj);
Task *ryu_ochi_demo_explode(Task *task);
int ryu_ochi_demo_dust_create(Task *task, float scale, int unused);
void ryu_ochi_demo_dust_init(Task *task, ObjSolid *obj);
void ryu_ochi_demo_dust_fade(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_RYU_OCHI_DEMO_H
