#ifndef BOMBER_BOMBER_BALL_H
#define BOMBER_BOMBER_BALL_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberBallWork {
    /* 0x00 */ float vel_x;
    /* 0x04 */ float vel_y;
    /* 0x08 */ float vel_z;
    /* 0x0C */ float size;
} BomberBallWork;  // size = 0x10

#define BOMBER_BALL_WORK(task) ((BomberBallWork *)BOMBER_WORK(task)->kind)

void bomber_ball_init(Task *task, ObjSolid *obj);
void bomber_ball_main(Task *task, ObjSolid *obj);
void bomber_ball_burst(Task *task, ObjSolid *obj);
int bomber_ball_create(Task *task, unsigned char kind, float size, float x, float y, float z,
                       float dx, float dy, float dz);

#endif  // BOMBER_BOMBER_BALL_H
