#ifndef BOMBER_BOMBER_ROCK_H
#define BOMBER_BOMBER_ROCK_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "bomber/bomber.h"

#define BOMBER_RGBA(r, g, b, a) \
    (_SHIFTL(a, 0, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8))

typedef struct BomberRockWork {
    /* 0x00 */ Vec3f start;
    /* 0x0C */ unsigned char unk_0c[2];
    /* 0x0E */ unsigned char move;
    /* 0x0F */ signed char mode;
    /* 0x10 */ Task *owner;
    /* 0x14 */ unsigned char r;
    /* 0x15 */ unsigned char g;
    /* 0x16 */ unsigned char b;
    /* 0x17 */ unsigned char a;
    /* 0x18 */ unsigned char unk_18[0x4];
    /* 0x1C */ float x;
    /* 0x20 */ float y;
    /* 0x24 */ float z;
    /* 0x28 */ float offset_x;
    /* 0x2C */ float offset_y;
    /* 0x30 */ float offset_z;
    /* 0x34 */ int unk_34;
} BomberRockWork;  // size = 0x38

#define BOMBER_ROCK_WORK(task) ((BomberRockWork *)(task)->work.words)

typedef struct BomberRockSolidWork {
    /* 0x00 */ unsigned char alpha;
    /* 0x01 */ unsigned char fade_step;
    /* 0x02 */ short timer;
    /* 0x04 */ float size;
    /* 0x08 */ float vel_x;
    /* 0x0C */ float vel_y;
    /* 0x10 */ float vel_z;
    /* 0x14 */ unsigned short spin[2];
} BomberRockSolidWork;  // size = 0x18

#define BOMBER_ROCK_SOLID_WORK(obj) ((BomberRockSolidWork *)(obj)->work)

#define BOMBER_EFFECT_COLOR(effect)                                       \
    BOMBER_RGBA(BOMBER_ROCK_WORK(effect)->r, BOMBER_ROCK_WORK(effect)->g, \
                BOMBER_ROCK_WORK(effect)->b, BOMBER_ROCK_WORK(effect)->a)

void bomber_rock_init(Task *effect, ObjSolid *obj);
void bomber_rock_main(Task *effect, ObjSolid *obj);
void bomber_rock_move(Task *effect, ObjSolid *obj);
void bomber_rock_put(Task *effect, ObjSolid *obj);
void bomber_rock_draw(Task *effect, ObjSolid *obj);
Task *bomber_rock_create(Task *task, unsigned char mode, float size, unsigned char alpha,
                         short timer, unsigned char r, unsigned char g, unsigned char b,
                         unsigned char a, unsigned short yaw, unsigned short pitch, float speed,
                         float x, float y, float z, float offset_x, float offset_y, float offset_z);
Task *bomber_rock_attach(Task *task, Task *burst, unsigned char mode, unsigned char r,
                         unsigned char g, unsigned char b, unsigned char a, float x, float y,
                         float z, float offset_x, float offset_y, float offset_z);
ObjSolid *bomber_rock_add(Task *burst, float size, unsigned char alpha, short timer,
                          unsigned short yaw, unsigned short pitch, float speed);

#endif  // BOMBER_BOMBER_ROCK_H
