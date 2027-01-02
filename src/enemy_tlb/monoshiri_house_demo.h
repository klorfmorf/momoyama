#ifndef ENEMY_TLB_MONOSHIRI_HOUSE_DEMO_H
#define ENEMY_TLB_MONOSHIRI_HOUSE_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct MonoshiriHouseDemoHouseWork {
    /* 0x00 */ unsigned short step;
    /* 0x02 */ unsigned short timer;
    /* 0x04 */ unsigned char unk_04[4];
    /* 0x08 */ Gfx dl[4];
    /* 0x28 */ unsigned short alpha;
} MonoshiriHouseDemoHouseWork;  // size = 0x30

#define MONOSHIRI_HOUSE_DEMO_HOUSE_WORK(task) \
    ((MonoshiriHouseDemoHouseWork *)&(task)->work.E.step_args[0])

typedef struct MonoshiriHouseDemoWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *house;
    /* 0x0C */ Task *explosion;
    /* 0x10 */ Task *baron;
    /* 0x14 */ Task *horagai;
} MonoshiriHouseDemoWork;  // size = 0x18

#define MONOSHIRI_HOUSE_DEMO_WORK(task) ((MonoshiriHouseDemoWork *)&(task)->work.E.buf[0])

typedef struct MonoshiriHouseDemoPlWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ unsigned char walk_done;
    /* 0x09 */ unsigned char unk_09[3];
    /* 0x0C */ Task *walk;
    /* 0x10 */ Task *camera;
} MonoshiriHouseDemoPlWork;  // size = 0x14

#define MONOSHIRI_HOUSE_DEMO_PL_WORK(task) ((MonoshiriHouseDemoPlWork *)&(task)->work.E.buf[0])

typedef struct MonoshiriHouseDemoCamWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ float unk_08;
    /* 0x0C */ float eye_x;
    /* 0x10 */ AnimeCamera *key;
    /* 0x14 */ Task *cam;
} MonoshiriHouseDemoCamWork;  // size = 0x18

#define MONOSHIRI_HOUSE_DEMO_CAM_WORK(task) ((MonoshiriHouseDemoCamWork *)&(task)->work.E.buf[0])

typedef struct MbombHahenWork {
    /* 0x00 */ int step;
    /* 0x04 */ int alpha;
    /* 0x08 */ int grey;
} MbombHahenWork;  // size = 0xC

#define MBOMB_HAHEN_WORK(task) ((MbombHahenWork *)&(task)->work.E.buf[0])

typedef struct MbombShockWork {
    /* 0x00 */ int step;
    /* 0x04 */ int alpha;
    /* 0x08 */ float scale;
} MbombShockWork;  // size = 0xC

#define MBOMB_SHOCK_WORK(task) ((MbombShockWork *)&(task)->work.E.buf[0])

typedef struct MonoshiriHouseDemoExplosionWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int step;
    /* 0x08 */ int timer;
    /* 0x0C */ int level;
    /* 0x10 */ unsigned char unk_10[4];
    /* 0x14 */ Task *blast;
} MonoshiriHouseDemoExplosionWork;  // size = 0x18

#define MONOSHIRI_HOUSE_DEMO_EXPLOSION_WORK(task) \
    ((MonoshiriHouseDemoExplosionWork *)&(task)->work.E.buf[0])

typedef struct MonoshiriHouseDemoPropWork {
    /* 0x00 */ int step;
} MonoshiriHouseDemoPropWork;  // size = 0x4

#define MONOSHIRI_HOUSE_DEMO_PROP_WORK(task) ((MonoshiriHouseDemoPropWork *)&(task)->work.E.buf[0])

#define Ehahen_lift                          work.E.step_args[0].fl
#define Eshock_scale                         work.E.step_args[0].fl

void monoshiri_house_demo_init(Task *task, ObjSolid *obj);
void demo306_hit(Task *task, ObjSolid *obj);
void monoshiri_house_demo_house_init(Task *task, ObjSolid *obj);
void monoshiri_house_demo_house_wait(Task *task, ObjSolid *obj);
void monoshiri_house_demo_house_explode(Task *task, ObjSolid *obj);
void monoshiri_house_demo_house_make_dl(Task *task, int r, int g, int b, int a);
void monoshiri_house_demo_pl_main(Task *task, ObjSolid *obj);
void monoshiri_house_demo_cam_init(Task *task, ObjSolid *obj);
void monoshiri_house_demo_cam_main(Task *task, ObjSolid *obj);
void monoshiri_house_demo_horagai(Task *task, ObjSolid *obj);
void monoshiri_house_demo_baron(Task *task, ObjSolid *obj);
void monoshiri_house_demo_explosion(Task *task, ObjSolid *obj);
void mbomb_hahen(Task *task, float vel_y, float lift);
void monoshiri_house_demo_nop(void);
void mbomb_bmb2(void);
void monoshiri_house_demo_nop_2(void);
void mbomb_bmb4(void);
void monoshiri_house_demo_nop_3(void);
void mbomb_shock_main(Task *task, ObjSolid *obj);
void mbomb_hahen_main(Task *task, ObjSolid *obj);
void monoshiri_house_demo_idle(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_MONOSHIRI_HOUSE_DEMO_H
