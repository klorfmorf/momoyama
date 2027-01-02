#ifndef ENEMY_TLB_SHUGYO4_H
#define ENEMY_TLB_SHUGYO4_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

typedef struct Shugyo4SubWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ signed char cam_level;
    /* 0x02 */ signed char warnings;
    /* 0x03 */ unsigned char unk_03[1];
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned short held;
    /* 0x08 */ unsigned int buttons;
    /* 0x0C */ Task *cam;
    /* 0x10 */ Task *hud;
    /* 0x14 */ Task *holder;
    /* 0x18 */ Task *player;
    /* 0x1C */ Task *fade;
} Shugyo4SubWork;  // size = 0x20

typedef struct Shugyo4TinfoWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *dl;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ ObjSolid *marker;
    /* 0x28 */ int time;
    /* 0x2C */ int sprite;
    /* 0x30 */ int frame_sprite;
    /* 0x34 */ int progress;
} Shugyo4TinfoWork;  // size = 0x38

#define SHUGYO4_TINFO_WORK(task) ((Shugyo4TinfoWork *)(task)->work.words)

typedef struct Shugyo4YaeninWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char held;
    /* 0x02 */ short timer;
    /* 0x04 */ unsigned int buttons;
    /* 0x08 */ float vel_y;
    /* 0x0C */ float push;
} Shugyo4YaeninWork;  // size = 0x10

#define SHUGYO4_YAENIN_WORK(task) ((Shugyo4YaeninWork *)&(task)->work.E.buf[0])

typedef struct Shugyo4SoyakataWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ signed char rolling;
    /* 0x02 */ unsigned char unk_02[2];
    /* 0x04 */ short timer;
} Shugyo4SoyakataWork;  // size = 0x8

#define SHUGYO4_SOYAKATA_WORK(task) ((Shugyo4SoyakataWork *)&(task)->work.E.buf[0])

typedef struct Shugyo4MizupashaWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short timer;
} Shugyo4MizupashaWork;  // size = 0x4

#define SHUGYO4_MIZUPASHA_WORK(task) ((Shugyo4MizupashaWork *)&(task)->work.E.buf[0])

typedef struct Shugyo4TalkWork {
    /* 0x00 */ Shugyo4SubWork *work;
} Shugyo4TalkWork;  // size = 0x4

#define SHUGYO4_TALK_WORK(task) ((Shugyo4TalkWork *)&(task)->work.E.buf[0])

Task *shugyo4_start_task(Task *parent, TaskFunc func, unsigned char category);
void shugyo4_load_waves(void);
void shugyo4_tinfo_load_sprites(void);
void shugyo4_tinfo_free_sprites(void);
void shugyo4_nop(void);
void shugyo4_tinfo_task(Task *task, ObjSolid *obj);
void shugyo4_tinfo_delete(Task *task);
void shugyo4_tinfo_set_time(Task *task, int seconds);
void shugyo4_tinfo_set_progress(Task *task, int progress);
int shugyo4_tinfo_get_time(Task *task);
Task *shugyo4_tinfo_create(Task *parent, int x, int y, int draw_list);
void shugyo4_tfade_main(Task *task, ObjSolid *obj);
Task *shugyo4_tfade_delete(Task *task);
void shugyo4_nop_2(void);
void shugyo4_tfade_set_alpha(Task *task, float alpha);
void shugyo4_nop_3(void);
void shugyo4_tfade_start(Task *task, float target);
Task *shugyo4_tfade_create(Task *parent);
void mizupasha(Task *task, ObjSolid *obj);
void soyakata(Task *task, ObjSolid *obj);
void shugyo4_nop_4(void);
void shugyo4_soyakata_set_pos(Task *task, float x, float y, float z);
void yaenin_task(Task *task, ObjSolid *obj);
void shugyo4_yaenin_set_pos(Task *task, float x, float y, float z);
void shugyo4_yaenin_get_pos(Task *task, float *x, float *y, float *z);
void shugyo4_yaenin_jump(Task *task);
void shugyo4_yaenin_stop(Task *task);
void Egyonin_task(Task *task, ObjSolid *obj);
void shugyo4_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SHUGYO4_H
