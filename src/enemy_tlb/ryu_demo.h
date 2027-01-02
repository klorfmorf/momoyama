#ifndef ENEMY_TLB_RYU_DEMO_H
#define ENEMY_TLB_RYU_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct RyuDemoSubWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char phase;
    /* 0x02 */ unsigned char unk_02[2];
    /* 0x04 */ Task *cam;
    /* 0x08 */ AnimeCamera *key;
} RyuDemoSubWork;  // size = 0xC

typedef struct RyuDemoWork {
    /* 0x00 */ RyuDemoSubWork *work;
    /* 0x04 */ unsigned char unk_04[12];
    /* 0x10 */ float rise_speed;
    /* 0x14 */ float risen;
    /* 0x18 */ float eye_y;
} RyuDemoWork;  // size = 0x1C

#define RYU_DEMO_WORK(task) ((RyuDemoWork *)&(task)->work.E.buf[0])

void ryu_demo_init(Task *task, ObjSolid *obj);
void ryu_demo_set_cam(Task *task, ObjSolid *obj);
void ryu_demo_wait_pl_landed(Task *task, ObjSolid *obj);
void ryu_demo_stop_sound(Task *task, ObjSolid *obj);
void ryu_demo_start(Task *header, ObjSolid *model);
void ryu_demo_end(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_RYU_DEMO_H
