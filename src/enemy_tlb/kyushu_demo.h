#ifndef ENEMY_TLB_KYUSHU_DEMO_H
#define ENEMY_TLB_KYUSHU_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct KyushuDemoWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *camera;
    /* 0x0C */ Task *omitchan;
    /* 0x10 */ Task *kyushu;
    /* 0x14 */ Task *bridge;
} KyushuDemoWork;  // size = 0x18

#define KYUSHU_DEMO_WORK(task) ((KyushuDemoWork *)&(task)->work.E.buf[0])

typedef struct KyushuDemoOmitchanWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ KyushuDemoWork *owner;
} KyushuDemoOmitchanWork;  // size = 0xC

#define KYUSHU_DEMO_OMITCHAN_WORK(task) ((KyushuDemoOmitchanWork *)&(task)->work.E.buf[0])

typedef struct KyushuDemoPartWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ int shakes;
} KyushuDemoPartWork;  // size = 0xC

#define KYUSHU_DEMO_PART_WORK(task) ((KyushuDemoPartWork *)&(task)->work.E.buf[0])

typedef struct KyushuDemoCamWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ unsigned char unk_08[8];
    /* 0x10 */ ObjSolid *target;
    /* 0x14 */ KyushuDemoWork *owner;
    /* 0x18 */ AnimeCamera *key;
    /* 0x1C */ Task *cam;
} KyushuDemoCamWork;  // size = 0x20

#define KYUSHU_DEMO_CAM_WORK(task) ((KyushuDemoCamWork *)&(task)->work.E.buf[0])

typedef struct KyushuDemoPlWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ unsigned char walk_done;
    /* 0x09 */ unsigned char unk_09[3];
    /* 0x0C */ Task *walk;
} KyushuDemoPlWork;  // size = 0x10

#define KYUSHU_DEMO_PL_WORK(task) ((KyushuDemoPlWork *)&(task)->work.E.buf[0])

typedef struct KyushuDemoStepWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
} KyushuDemoStepWork;  // size = 0x8

#define KYUSHU_DEMO_STEP_WORK(task)   ((KyushuDemoStepWork *)&(task)->work.E.buf[0])

#define KYUSHU_DEMO_RIPPLE_WORK(task) ((KyushuDemoStepWork *)&(task)->work.E.buf[4])

void kyushu_demo_init(Task *task, ObjSolid *obj);
void kyushu_demo_main(Task *task, ObjSolid *obj);
void kyushu_demo_pl_main(Task *task, ObjSolid *obj);
void kyushu_demo_omitchan_appear(Task *task, ObjSolid *obj);
void kyushu_demo_omitchan_walk(Task *task, ObjSolid *obj);
void kyushu_demo_cam_main(Task *task, ObjSolid *obj);
void kyushu_demo_bridge(Task *task, ObjSolid *obj);
void kyushu_demo_kyushu(Task *task, ObjSolid *obj);
void kyushu_demo_shake(Task *task, int dir, int dist);
void kyushu_demo_ripple_init(Task *task, ObjSolid *obj);
void kyushu_demo_ripple_raise(Task *task, ObjSolid *obj);
void kyushu_demo_ripple_update(Task *task);
void kyushu_demo_filter(Task *task, ObjSolid *obj);
void kyushu_demo_roadblock_idle(Task *task, ObjSolid *obj);
Task *kyushu_demo_roadblock_create(Task *task);

#endif  // ENEMY_TLB_KYUSHU_DEMO_H
