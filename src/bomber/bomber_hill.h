#ifndef BOMBER_BOMBER_HILL_H
#define BOMBER_BOMBER_HILL_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberHillWork {
    /* 0x00 */ int distance;
    /* 0x04 */ unsigned char tile;
    /* 0x05 */ unsigned char unk_05[0x8B];
    /* 0x90 */ BomberGame *game;
} BomberHillWork;  // size = 0x94

#define BOMBER_HILL_WORK(task) ((BomberHillWork *)(task)->work.words)

void bomber_hill_init(Task *task, ObjSolid *obj);
void bomber_hill_main(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_HILL_H
