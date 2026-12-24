#ifndef BOMBER_BOMBER_SPRAY_H
#define BOMBER_BOMBER_SPRAY_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberSpraySolidWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ unsigned char prim_r;
    /* 0x0D */ unsigned char prim_g;
    /* 0x0E */ unsigned char prim_b;
    /* 0x0F */ unsigned char prim_a;
    /* 0x10 */ unsigned char env_r;
    /* 0x11 */ unsigned char env_g;
    /* 0x12 */ unsigned char env_b;
    /* 0x13 */ unsigned char env_a;
    /* 0x14 */ float grow;
} BomberSpraySolidWork;  // size = 0x18

#define BOMBER_SPRAY_SOLID_WORK(obj) ((BomberSpraySolidWork *)(obj)->work)

void bomber_spray_init(Task *task, ObjSolid *obj);
void bomber_spray_main(Task *task, ObjSolid *obj);
void bomber_spray_cull(Task *task, ObjSolid *obj);
void bomber_spray_put(Task *task, ObjSolid *obj);
void bomber_spray_fade(Task *effect, ObjSolid *obj);
Task *bomber_spray_create(Task *task, unsigned char mode, float size, float grow,
                          unsigned char prim_r, unsigned char prim_g, unsigned char prim_b,
                          unsigned char prim_a, unsigned char env_r, unsigned char env_g,
                          unsigned char env_b, unsigned char env_a, float x, float y, float z,
                          float offset_x, float offset_y, float offset_z);
Task *bomber_spray_attach(Task *task, Task *effect, unsigned char mode);
Task *bomber_spray_add(Task *effect, float size, float grow, unsigned char prim_r,
                       unsigned char prim_g, unsigned char prim_b, unsigned char prim_a,
                       unsigned char env_r, unsigned char env_g, unsigned char env_b,
                       unsigned char env_a, float x, float y, float z, float offset_x,
                       float offset_y, float offset_z);
Task *bomber_spray_hold(Task *task, Task *effect, unsigned char mode);
void bomber_spray_release(Task *task);

#endif  // BOMBER_BOMBER_SPRAY_H
