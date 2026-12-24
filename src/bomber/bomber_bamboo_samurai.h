#ifndef BOMBER_BOMBER_BAMBOO_SAMURAI_H
#define BOMBER_BOMBER_BAMBOO_SAMURAI_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberBambooSamuraiWork {
    /* 0x00 */ int speed_z;
    /* 0x04 */ int speed_x;
    /* 0x08 */ unsigned char unk_08[0x4];
    /* 0x0C */ int accel_x;
    /* 0x10 */ int drift;
    /* 0x14 */ unsigned char unk_14[0x2];
    /* 0x16 */ short timer;
} BomberBambooSamuraiWork;  // size = 0x18

#define BOMBER_BAMBOO_SAMURAI_WORK(task) ((BomberBambooSamuraiWork *)BOMBER_WORK(task)->kind)

void bomber_bamboo_samurai_init(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_main(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_wait(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_fly_in(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_swerve(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_shoot(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_aim(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_fire(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_fire_end(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_leave(Task *task, ObjSolid *obj);
void bomber_bamboo_samurai_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_BAMBOO_SAMURAI_H
