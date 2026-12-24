#ifndef DOUCHU_EFFECT_CROWN_H
#define DOUCHU_EFFECT_CROWN_H

#include "common.h"
#include "task.h"

typedef struct PlEffAnim {
    /* 0x0 */ signed char state;
    /* 0x2 */ short counter;
    /* 0x4 */ float speed;
} PlEffAnim;  // size = 0x8

typedef struct PlEffTemplate {
    /* 0x00 */ TaskFunc exec;
    /* 0x04 */ unsigned char prim_r;
    /* 0x05 */ unsigned char prim_g;
    /* 0x06 */ unsigned char prim_b;
    /* 0x07 */ unsigned char env_r;
    /* 0x08 */ unsigned char env_g;
    /* 0x09 */ unsigned char env_b;
    /* 0x0A */ unsigned char env_a;
} PlEffTemplate;

#define PAwater_crown_list work.PA.buf[12]
#define PAwater_crown_anim work.PA.buf[21]

void effect_crown_init(Task *task, unsigned char kind);
void effect_crown_follow(Task *task, ObjSolid *obj);
void effect_crown_splash_init(Task *task, unsigned char kind);
void effect_crown_splash_main(Task *task, ObjSolid *obj);
void effect_crown_null_init(Task *task, unsigned char kind);
void effect_crown_null_main(Task *task, ObjSolid *obj);

#endif  // DOUCHU_EFFECT_CROWN_H
