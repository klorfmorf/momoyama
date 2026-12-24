#ifndef ENEMY_ENE_SPAWN_H
#define ENEMY_ENE_SPAWN_H

#include "common.h"
#include "task.h"

#define mxb(a, b, c, d) \
    ((((a) & 0xFF) << 24) | (((b) & 0xFF) << 16) | (((c) & 0xFF) << 8) | ((d) & 0xFF))
#define mxw(a, b) (((a) << 16) | ((b) & 0xFFFF))

#define stage_exit(ry, range, trigger, yaw_step) \
    (((ry) << 16) | ((((range) >> 4) & 0xF) << 12) | (((trigger) & 0xF) << 8) | ((yaw_step) & 0xFF))

typedef enum ActorType {
    ACTOR_HANATABA_OTUKITAI = 0xFF,
    ACTOR_DANSER = 0x104,
    ACTOR_D_KTE_C = 0x10A,
    ACTOR_MANJI_BLOCK = 0x196,
    ACTOR_DRUM = 0x1A1,
    ACTOR_BENKEI = 0x1C0,
    ACTOR_IRON_BOX = 0x245,
    ACTOR_LADDER = 0x322,
    ACTOR_LADDER_MID = 0x33B,
    ACTOR_LADDER_LONG = 0x33C
} ActorType;

typedef struct EneSpawn {
    /* 0x00 */ short x, y, z;
    /* 0x06 */ unsigned short rx, ry, rz;
    /* 0x0C */ struct EneDef *def;
    /* 0x10 */ unsigned char spawned;
} EneSpawn;  // size = 0x14

typedef struct EneDef {
    /* 0x00 */ unsigned short type;
    /* 0x04 */ unsigned int arg[3];
} EneDef;  // size = 0x10

void ene_spawn_near_pl(Task *task);
void ene_spawn_around_cell(Task *task, int cell_x, int cell_y, int cell_z);

extern TaskFunc g_ene_spawn_funcs[];
extern unsigned short g_ene_spawn_files[];
extern unsigned char g_ene_spawn_categories[];

#endif  // ENEMY_ENE_SPAWN_H
