#ifndef OPENING_GETON_H
#define OPENING_GETON_H

#include "common.h"
#include "task.h"

typedef struct GetonSeqWork {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ short timer;
    /* 0x04 */ short count;
    /* 0x06 */ unsigned char unk_06[0x6];
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ Task *light;
    /* 0x1C */ Task *camera;
    /* 0x20 */ Task *fade;
    /* 0x24 */ Task *player;
    /* 0x28 */ Task *background;
    /* 0x2C */ Task *objs[6];
} GetonSeqWork;  // size = 0x44

#define GETON_SEQ_WORK(task) ((GetonSeqWork *)(task)->work.words)

void geton_load_waves(void);
void geton_nop(void);
void geton_main(Task *task, ObjSolid *obj);
void geton_delete(Task *task);
Task *geton_create(Task *task);

#endif  // OPENING_GETON_H
