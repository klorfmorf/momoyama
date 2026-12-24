#ifndef BOMBER_BOMBER_WARSHIP_H
#define BOMBER_BOMBER_WARSHIP_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberWarshipWork {
    /* 0x00 */ unsigned char circle_state;
    /* 0x01 */ unsigned char charge_state;
    /* 0x02 */ short timer;
    /* 0x04 */ int speed_x;
    /* 0x08 */ int bob_speed;
    /* 0x0C */ int bob_accel;
    /* 0x10 */ int speed_z;
    /* 0x14 */ int accel_z;
    /* 0x18 */ short radius;
    /* 0x1A */ short radius_step;
    /* 0x1C */ unsigned short circle_angle;
    /* 0x1E */ unsigned short circle_step;
    /* 0x20 */ unsigned short roll;
    /* 0x22 */ short roll_step;
    /* 0x24 */ Task *sparks;
    /* 0x28 */ Task *smoke;
    /* 0x2C */ short blast_timers[2][2];
} BomberWarshipWork;  // size = 0x34

#define BOMBER_WARSHIP_WORK(task) ((BomberWarshipWork *)BOMBER_WORK(task)->kind)

void bomber_warship_init(Task *task, ObjSolid *obj);
void bomber_warship_main(Task *task, ObjSolid *obj);
void bomber_warship_bob_hold(Task *task, ObjSolid *obj);
void bomber_warship_bob_swing(Task *task, ObjSolid *obj);
void bomber_warship_spin(Task *task, ObjSolid *obj);
void bomber_warship_circle_init(Task *task, ObjSolid *obj);
void bomber_warship_widen(Task *task, ObjSolid *obj);
void bomber_warship_narrow(Task *task, ObjSolid *obj);
void bomber_warship_charge(Task *task, ObjSolid *obj);
void bomber_warship_rush(Task *task, ObjSolid *obj);
void bomber_warship_brake(Task *task, ObjSolid *obj);
void bomber_warship_idle(Task *task, ObjSolid *obj);
void bomber_warship_defeat(Task *task, ObjSolid *obj);
void bomber_warship_circle_main(Task *task, ObjSolid *obj);
void bomber_warship_move(Task *task, ObjSolid *obj);
void bomber_warship_blasts(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_WARSHIP_H
