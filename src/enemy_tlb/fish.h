#ifndef ENEMY_TLB_FISH_H
#define ENEMY_TLB_FISH_H

#include "common.h"
#include "task.h"

typedef enum FishKind { FISH_RED = 0, FISH_YELLOW = 1, FISH_BLUE = 2 } FishKind;

typedef struct FishWork {
    /* 0x00 */ unsigned char *state;
    /* 0x04 */ int sw;
    /* 0x08 */ int kind;
    /* 0x0C */ int mode;
    /* 0x10 */ float base_y;
    /* 0x14 */ unsigned short turn;
    /* 0x18 */ float speed;
} FishWork;  // size = 0x1C

#define FISH_WORK(task) ((FishWork *)&(task)->work.E.buf[0])

void fish_gen(Task *task, ObjSolid *obj);
void fish_main(Task *task, ObjSolid *obj);
void fish_caught(Task *task, ObjSolid *obj);
void fish_end(Task *task, ObjSolid *obj);
int fish_is_wall_ahead(Task *task, int margin);
int fish_find_escape(Task *task);

#endif  // ENEMY_TLB_FISH_H
