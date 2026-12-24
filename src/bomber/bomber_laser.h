#ifndef BOMBER_BOMBER_LASER_H
#define BOMBER_BOMBER_LASER_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberLaserWork {
    /* 0x00 */ unsigned char prim_alpha;
    /* 0x01 */ unsigned char prim_step;
    /* 0x02 */ unsigned char env_alpha;
    /* 0x03 */ unsigned char env_step;
    /* 0x04 */ float shrink;
    /* 0x08 */ Gwords dl[5];
} BomberLaserWork;  // size = 0x30

#define BOMBER_LASER_WORK(task) ((BomberLaserWork *)BOMBER_WORK(task)->kind)

void bomber_laser_init(Task *task, ObjSolid *obj);
void bomber_laser_main(Task *task, ObjSolid *obj);
void bomber_laser_hit(Task *task, ObjSolid *obj);
unsigned char bomber_laser_burst(Task *task, ObjSolid *obj);
unsigned char bomber_laser_fade(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_LASER_H
