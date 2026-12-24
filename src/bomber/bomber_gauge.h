#ifndef BOMBER_BOMBER_GAUGE_H
#define BOMBER_BOMBER_GAUGE_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberGaugeWork {
    /* 0x00 */ int sprites;
    /* 0x04 */ int sheets[2];
    /* 0x0C */ unsigned char unk_0c[0x84];
    /* 0x90 */ BomberGame *game;
} BomberGaugeWork;  // size = 0x94

#define BOMBER_GAUGE_WORK(task) ((BomberGaugeWork *)(task)->work.words)

void bomber_gauge_init(Task *task, ObjSolid *obj);
void bomber_gauge_main(Task *task, ObjSolid *obj);
void bomber_gauge_add_ryo(Task *task, unsigned short amount);
void bomber_gauge_add_oil(Task *task, unsigned short amount);

#endif  // BOMBER_BOMBER_GAUGE_H
