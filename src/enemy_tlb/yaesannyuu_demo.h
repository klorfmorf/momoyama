#ifndef ENEMY_TLB_YAESANNYUU_DEMO_H
#define ENEMY_TLB_YAESANNYUU_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct YaesannyuuDemoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *cam;
    /* 0x08 */ AnimeCamera *key;
    /* 0x0C */ unsigned char walk_done;
    /* 0x0D */ unsigned char unk_0d[3];
    /* 0x10 */ Task *walk;
    /* 0x14 */ Task *yae;
} YaesannyuuDemoWork;  // size = 0x18

#define YAESANNYUU_DEMO_WORK(task) ((YaesannyuuDemoWork *)&(task)->work.E.buf[0])

void yaesannyuu_demo_nop(void);
void yaesannyuu_demo_init(Task *task, ObjSolid *obj);
void yaesannyuu_demo_start(Task *task, ObjSolid *obj);
void yaesannyuu_demo_main(Task *task, ObjSolid *obj);
void yaesannyuu_demo_end(Task *task, ObjSolid *obj);
void yaesannyuu_demo_yae_init(Task *task, ObjSolid *obj);
void yaesannyuu_demo_yae_idle(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_YAESANNYUU_DEMO_H
