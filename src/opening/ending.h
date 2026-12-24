#ifndef OPENING_ENDING_H
#define OPENING_ENDING_H

#include "common.h"
#include "task.h"

typedef struct EndingSeqWork {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ short timer;
    /* 0x04 */ short next_smoke;
    /* 0x08 */ float x;
    /* 0x0C */ float y;
    /* 0x10 */ float z;
    /* 0x14 */ Task *light;
    /* 0x18 */ Task *camera;
    /* 0x1C */ Task *fade;
    /* 0x20 */ Task *backdrop;
    /* 0x24 */ Task *ground;
    /* 0x28 */ Task *player;
    /* 0x2C */ Task *ebisumaru;
    /* 0x30 */ Task *sasuke;
    /* 0x34 */ Task *yae;
    /* 0x38 */ Task *objs[6];
} EndingSeqWork;  // size = 0x50

#define ENDING_SEQ_WORK(task) ((EndingSeqWork *)(task)->work.words)

void ending_load_chr(void);
void ending_load_impact(void);
void ending_clear_impact(void);
void ending_load_space(void);
void ending_clear_space(void);
void ending_load_mountains(void);
void ending_clear_mountains(void);
void ending_load_town(void);
void ending_clear_town(void);
void ending_main(Task *ending, ObjSolid *obj);
void ending_delete(Task *task);
Task *ending_create(Task *task);

#endif  // OPENING_ENDING_H
