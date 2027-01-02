#ifndef ENEMY_TLB_DOGU_DEMO_H
#define ENEMY_TLB_DOGU_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct DoguDemoSubWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *player;
    /* 0x0C */ Task *dogu;
    /* 0x10 */ Task *cam;
    /* 0x14 */ AnimeCamera *key;
} DoguDemoSubWork;  // size = 0x18

typedef struct DoguDemoDoguWork {
    /* 0x00 */ int unk_00;
    /* 0x04 */ int unk_04;
    /* 0x08 */ int anim_wait;
    /* 0x0C */ float shake;
    /* 0x10 */ float vel_x;
    /* 0x14 */ float vel_y;
    /* 0x18 */ float vel_z;
    /* 0x1C */ float growth;
} DoguDemoDoguWork;  // size = 0x20

#define DOGU_DEMO_DOGU_WORK(task) ((DoguDemoDoguWork *)&(task)->work.E.buf[0])

typedef struct GringWork {
    /* 0x00 */ Task *dogu;
    /* 0x04 */ ObjSolid *dogu_model;
    /* 0x08 */ float alpha;
    /* 0x0C */ float alpha_step;
    /* 0x10 */ unsigned char alpha8;
    /* 0x11 */ unsigned char r;
    /* 0x12 */ unsigned char g;
    /* 0x13 */ unsigned char b;
    /* 0x14 */ float growth;
} GringWork;  // size = 0x18

#define GRING_WORK(task) ((GringWork *)&(task)->work.E.buf[0])

typedef struct DoguDemoWork {
    /* 0x00 */ DoguDemoSubWork *work;
} DoguDemoWork;  // size = 0x4

#define DOGU_DEMO_WORK(task) ((DoguDemoWork *)&(task)->work.E.buf[0])

void dogu_demo_init(Task *task, ObjSolid *obj);
void dogu_demo_main(Task *task, ObjSolid *obj);
void dogu_demo_pl_main(Task *task, ObjSolid *obj);
Task *dogu_demo_pl_create(Task *parent);
void dogu_demo_pl_delete(Task *task);
void dogu_demo_pl_walk(Task *task, int path);
int dogu_demo_pl_is_walking(Task *task);
void dogu_demo_nop(void);
void dogu_demo_pl_set_pos(Task *player, float x, float y, float z);
void dogu_demo_nop_2(void);
void dogu_demo_dogu_main(Task *task, ObjSolid *obj);
Task *dogu_demo_dogu_create(Task *parent);
void dogu_demo_nop_3(void);
void dogu_demo_nop_4(void);
void dogu_demo_dogu_start_tex_anim(Task *task);
void dogu_demo_dogu_set_pos(Task *task, float x, float y, float z);
void dogu_demo_dogu_set_vel(Task *task, float x, float y, float z);
void dogu_demo_dogu_set_growth(Task *task, float growth);
void gring_main(Task *task, ObjSolid *obj);
Task *gring_create(Task *task, int r, int g, int b, int frames, float scale);
void gring_set_pos(Task *task, float x, float y, float z);
void gring_set_rot(Task *task, int rot_x, int rot_y, int rot_z);
void gring_scale_by(Task *task, float factor);

#endif  // ENEMY_TLB_DOGU_DEMO_H
