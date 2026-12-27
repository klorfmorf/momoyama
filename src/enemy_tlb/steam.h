#ifndef ENEMY_TLB_STEAM_H
#define ENEMY_TLB_STEAM_H

#include "common.h"
#include "task.h"

typedef struct SteamSmokePuff {
    /* 0x00 */ unsigned char alpha;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ float scale;
} SteamSmokePuff;  // size = 0x8

#define Esteam_alpha           work.E.buf[0].hu1

#define Efood_smoke_stage      work.E.buf[0].i
#define Efood_smoke_puffs      work.E.buf[3].p
#define Efood_smoke_spot_stage work.E.buf[4].hu0
#define Efood_smoke_count      work.E.buf[4].hu1

void steam_hot_spring_init(Task *task, ObjSolid *obj);
void steam_hot_spring_heal(Task *task, ObjSolid *obj);
void steam_init(Task *task, ObjSolid *obj);
void steam_rise(Task *task, ObjSolid *obj);
void steam_fsmoke_init(Task *task, ObjSolid *obj);
void steam_fsmoke_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_STEAM_H
