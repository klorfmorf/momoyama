#ifndef ENEMY_TLB_ITAKO_DEMO_H
#define ENEMY_TLB_ITAKO_DEMO_H

#include "common.h"
#include "task.h"

#define ITAKO_DEMO_BLINK_OFF -1

typedef struct ItakoDemoBlinkWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int frame;
    /* 0x08 */ int period;
    /* 0x0C */ Task *light;
    /* 0x10 */ unsigned char color[3];
    /* 0x13 */ unsigned char flash_color[3];
    /* 0x16 */ unsigned char unk_16[2];
} ItakoDemoBlinkWork;  // size = 0x18

#define ITAKO_DEMO_BLINK_WORK(task) ((ItakoDemoBlinkWork *)(task)->work.words)

typedef struct ItakoDemoMmimicWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int fade_frames;
    /* 0x08 */ int frame;
    /* 0x0C */ int fade_left;
    /* 0x10 */ float alpha;
    /* 0x14 */ float fade_step;
} ItakoDemoMmimicWork;  // size = 0x18

#define ITAKO_DEMO_MMIMIC_WORK(task) ((ItakoDemoMmimicWork *)&(task)->work.E.buf[0])

typedef struct ItakoDemoWork {
    /* 0x00 */ short step;
    /* 0x02 */ short timer;
    /* 0x04 */ unsigned char unk_04[4];
    /* 0x08 */ Task *light;
    /* 0x0C */ Task *mmimic_light;
    /* 0x10 */ Task *blink;
    /* 0x14 */ Task *fade;
    /* 0x18 */ Task *mmimic;
} ItakoDemoWork;  // size = 0x1C

#define ITAKO_DEMO_WORK(task) ((ItakoDemoWork *)&(task)->work.E.buf[0])

void itako_demo_main(Task *task, ObjSolid *obj);
void itako_demo_mmimic_main(Task *task, ObjSolid *obj);
Task *itako_demo_mmimic_create(Task *demo);
Task *itako_demo_mmimic_delete(Task *task);
void itako_demo_mmimic_set_pos(Task *task, float x, float y, float z);
void itako_demo_mmimic_set_anim(Task *task, int anim, float scale);
void itako_demo_mmimic_set_fade_frames(Task *task, int frames);
void itako_demo_mmimic_fade_out(Task *task);
void itako_demo_blink_main(Task *task, ObjSolid *obj);
Task *itako_demo_blink_create(Task *parent, Task *light);
Task *itako_demo_blink_delete(Task *task);
void itako_demo_blink_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b);
void itako_demo_blink_set_flash_color(Task *task, unsigned char r, unsigned char g,
                                      unsigned char b);
void itako_demo_blink_set_period(Task *task, int period);

#endif  // ENEMY_TLB_ITAKO_DEMO_H
