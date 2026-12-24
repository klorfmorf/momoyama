#ifndef BOMBER_BOMBER_LIGHTS_H
#define BOMBER_BOMBER_LIGHTS_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberLightsWork {
    /* 0x00 */ BomberAmbient *ambient;
    /* 0x04 */ BomberLight *lights;
    /* 0x08 */ unsigned char light_count;
    /* 0x09 */ unsigned char phase;
    /* 0x0A */ short timer;
} BomberLightsWork;  // size = 0xC

#define BOMBER_LIGHTS_WORK(task) ((BomberLightsWork *)(task)->work.words)

void bomber_lights_init(Task *task, ObjSolid *obj);
void bomber_lights_idle(Task *task, ObjSolid *obj);
void bomber_lights_main(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_LIGHTS_H
