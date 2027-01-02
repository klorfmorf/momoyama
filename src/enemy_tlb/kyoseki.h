#ifndef ENEMY_TLB_KYOSEKI_H
#define ENEMY_TLB_KYOSEKI_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct KyosekiWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *kyoseki_2;
    /* 0x08 */ Task *cam;
    /* 0x0C */ AnimeCamera *key;
} KyosekiWork;  // size = 0x10

#define KYOSEKI_WORK(task) ((KyosekiWork *)&(task)->work.E.buf[0])

void kyoseki_init(Task *task, ObjSolid *obj);
void kyoseki_wait_hit(Task *task, ObjSolid *obj);
void kyoseki_hit_pause(Task *task, ObjSolid *obj);
void kyoseki_demo_wait(Task *task, ObjSolid *obj);
void kyoseki_demo(Task *self, ObjSolid *model);
void kyoseki_demo_end(Task *task, ObjSolid *obj);
void kyoseki_2_init(Task *task, ObjSolid *obj);
void kyoseki_2_idle(Task *task, ObjSolid *obj);
Task *kyoseki_explode(Task *task);
Task *kyoseki_smoke(Task *task);

#endif  // ENEMY_TLB_KYOSEKI_H
