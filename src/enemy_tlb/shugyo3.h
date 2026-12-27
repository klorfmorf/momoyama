#ifndef ENEMY_TLB_SHUGYO3_H
#define ENEMY_TLB_SHUGYO3_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

typedef struct Shugyo3TinfoWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *dl;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ int time;
    /* 0x28 */ int sprite;
    /* 0x2C */ int frame_sprite;
} Shugyo3TinfoWork;  // size = 0x30

#define SHUGYO3_TINFO_WORK(task) ((Shugyo3TinfoWork *)(task)->work.words)

typedef struct Shugyo3RetractWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ unsigned short angle;
    /* 0x04 */ short period;
    /* 0x06 */ short frame;
    /* 0x08 */ float offset;
    /* 0x0C */ float y;
    /* 0x10 */ float radius;
} Shugyo3RetractWork;  // size = 0x14

#define SHUGYO3_RETRACT_WORK(task) ((Shugyo3RetractWork *)&(task)->work.E.buf[0])

typedef struct Shugyo3TurnWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ unsigned short spin;
    /* 0x04 */ float y;
} Shugyo3TurnWork;  // size = 0x8

#define SHUGYO3_TURN_WORK(task) ((Shugyo3TurnWork *)&(task)->work.E.buf[0])

typedef struct Shugyo3Shugyo3Work {
    /* 0x00 */ signed char state;
    /* 0x01 */ signed char cam_level;
    /* 0x02 */ signed char warnings;
    /* 0x03 */ unsigned char unk_03[1];
    /* 0x04 */ short timer;
    /* 0x06 */ unsigned short held_frames;
    /* 0x08 */ unsigned int last_held;
    /* 0x0C */ Task *light;
    /* 0x10 */ Task *cam;
    /* 0x14 */ Task *hud;
} Shugyo3Shugyo3Work;  // size = 0x18

#define SHUGYO3_SHUGYO3_WORK(task) ((Shugyo3Shugyo3Work *)&(task)->work.E.buf[0])

Task *shugyo3_start_task(Task *parent, TaskFunc func, unsigned char category);
void shugyo3_load_files(void);
void shugyo3_tinfo_load_sprites(void);
void shugyo3_tinfo_free_sprites(void);
void shugyo3_nop(void);
void shugyo3_tinfo_task(Task *task, ObjSolid *obj);
void shugyo3_tinfo_delete(Task *task);
void shugyo3_tinfo_set_time(Task *task, int seconds);
int shugyo3_tinfo_get_time(Task *task);
Task *shugyo3_tinfo_create(Task *parent, int x, int y, int draw_list);
void shugyo3_retract_main(Task *task, ObjSolid *obj);
void shugyo3_retract_setup(Task *task, float y, unsigned short angle, float offset, float radius,
                           float period, float frame);
void shugyo3_turn_main(Task *task, ObjSolid *obj);
void shugyo3_turn_setup(Task *task, float y, unsigned short yaw, unsigned short spin);
void shugyo3_nop_2(void);
void shugyo3(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SHUGYO3_H
