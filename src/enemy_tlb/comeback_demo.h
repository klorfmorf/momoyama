#ifndef ENEMY_TLB_COMEBACK_DEMO_H
#define ENEMY_TLB_COMEBACK_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct ComebackDemoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *sparkle;
    /* 0x08 */ unsigned char unk_08;
    /* 0x09 */ unsigned char unk_09[7];
    /* 0x10 */ Task *cam;
    /* 0x14 */ AnimeCamera *key;
} ComebackDemoWork;  // size = 0x18

void comeback_demo_init(Task *task, ObjSolid *obj);
void comeback_demo_setup(Task *task, ObjSolid *obj);
void comeback_demo_kashiwagi(Task *task, ObjSolid *obj);
void comeback_demo_taisanbar(Task *task, ObjSolid *obj);
void comeback_demo_nop(void);

#endif  // ENEMY_TLB_COMEBACK_DEMO_H
