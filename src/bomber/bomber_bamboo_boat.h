#ifndef BOMBER_BOMBER_BAMBOO_BOAT_H
#define BOMBER_BOMBER_BAMBOO_BOAT_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberBambooBoatWork {
    /* 0x00 */ int sway_speed;
    /* 0x04 */ int sway_accel;
    /* 0x08 */ float bob_y;
    /* 0x0C */ int bob_speed;
    /* 0x10 */ int bob_accel;
    /* 0x14 */ float home_x;
    /* 0x18 */ short sway_timer;
    /* 0x1A */ short bob_timer;
    /* 0x1C */ Task *spray;
    /* 0x20 */ float spray_x;
    /* 0x24 */ float spray_z;
} BomberBambooBoatWork;  // size = 0x28

#define BOMBER_BAMBOO_BOAT_WORK(task) ((BomberBambooBoatWork *)BOMBER_WORK(task)->kind)

void bomber_bamboo_boat_init(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_main(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_sway_hold(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_sway_swing(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_bob_hold(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_bob_swing(Task *task, ObjSolid *obj);
void bomber_bamboo_boat_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_BAMBOO_BOAT_H
