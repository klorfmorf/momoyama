#ifndef ENEMY_TLB_TONOSAMA_DEMO_H
#define ENEMY_TLB_TONOSAMA_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct TonosamaDemoSubWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *cam;
    /* 0x08 */ AnimeCamera *key;
    /* 0x0C */ Task *tonosama;
    /* 0x10 */ Task *yukihime;
    /* 0x14 */ unsigned char unk_14[4];
    /* 0x18 */ Task *tegata;
    /* 0x1C */ Task *walk;
    /* 0x20 */ unsigned char walk_done;
    /* 0x21 */ unsigned char unk_21[3];
} TonosamaDemoSubWork;  // size = 0x24

typedef struct TonosamaDemoWork {
    /* 0x00 */ TonosamaDemoSubWork *work;
} TonosamaDemoWork;  // size = 0x4

#define TONOSAMA_DEMO_WORK(task) ((TonosamaDemoWork *)&(task)->work.E.buf[0])

void tonosama_demo_init(Task *task, ObjSolid *obj);
void tonosama_demo_stop_sound(Task *task, ObjSolid *obj);
void tonosama_demo_wait_pl(Task *task, ObjSolid *obj);
void tonosama_demo_pl_run(Task *task, ObjSolid *obj);
void tonosama_demo_set_dracam(Task *task, ObjSolid *obj);
void tonosama_demo_main(Task *task, ObjSolid *obj);
void tonosama_demo_tonosama_init(Task *task, ObjSolid *obj);
void tonosama_demo_tonosama_idle(Task *task, ObjSolid *obj);
void tonosama_demo_tonosama_after(Task *task, ObjSolid *obj);
void tonosama_demo_tonosama_talk(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_init(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_wait_cheat(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_wait_anim(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_turn_back(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_after(Task *task, ObjSolid *obj);
void tonosama_demo_yukihime_talk(Task *task, ObjSolid *obj);
void tonosama_demo_tegata_init(Task *task, ObjSolid *obj);
void tonosama_demo_tegata_idle(Task *task, ObjSolid *obj);
void tonosama_demo_wait_pl_x(Task *task, ObjSolid *obj);
void tonosama_demo_wait_pl_landed(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_TONOSAMA_DEMO_H
