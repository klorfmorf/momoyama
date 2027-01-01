#ifndef DEMO_WORK_H
#define DEMO_WORK_H

#include "common.h"
#include "task.h"

typedef struct DemoPlWork {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int turn_frames;
    /* 0x08 */ float turn_step;
    /* 0x0C */ float angle;
    /* 0x10 */ int turn_left;
    /* 0x14 */ Task *walk;
    /* 0x18 */ unsigned char walk_done;
} DemoPlWork;  // size = 0x1C

#define DEMO_PL_WORK(task) ((DemoPlWork *)(task)->work.words)

typedef struct DemoCharaWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int turn_frames;
    /* 0x08 */ int spin;
    /* 0x0C */ int anim_wait;
    /* 0x10 */ int moving;
    /* 0x14 */ float target_x;
    /* 0x18 */ float target_y;
    /* 0x1C */ float target_z;
    /* 0x20 */ float speed;
    /* 0x24 */ float turn_step;
    /* 0x28 */ float angle;
    /* 0x2C */ int turn_left;
} DemoCharaWork;  // size = 0x30

typedef struct DemoObjectWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int thrown;
    /* 0x08 */ int frame;
    /* 0x0C */ int leave;
} DemoObjectWork;  // size = 0x10

#define DEMO_OBJECT_WORK(task) ((DemoObjectWork *)&(task)->work.E.buf[0])

typedef struct DemoAlarmWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *flash;
} DemoAlarmWork;  // size = 0xC

#define DEMO_ALARM_WORK(task) ((DemoAlarmWork *)(task)->work.words)

typedef struct DemoFlashWork {
    /* 0x00 */ int step;
    /* 0x04 */ int in_frames;
    /* 0x08 */ int hold_frames;
    /* 0x0C */ int out_frames;
    /* 0x10 */ int hold_left;
    /* 0x14 */ int active;
    /* 0x18 */ int max_alpha;
    /* 0x1C */ float alpha;
    /* 0x20 */ float alpha_step;
} DemoFlashWork;  // size = 0x24

#define DEMO_FLASH_WORK(task) ((DemoFlashWork *)(task)->work.words)

#define DEMO_DRACAM           g_ene_mgr.buf01.task

#define Edemo_work            work.E.buf[0].p

#endif  // DEMO_WORK_H
