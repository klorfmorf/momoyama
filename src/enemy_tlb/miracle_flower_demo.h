#ifndef ENEMY_TLB_MIRACLE_FLOWER_DEMO_H
#define ENEMY_TLB_MIRACLE_FLOWER_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct MiracleFlowerDemoSubWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *player;
    /* 0x0C */ Task *flower;
    /* 0x10 */ Task *colon;
    /* 0x14 */ Task *danshin;
    /* 0x18 */ Task *cam;
    /* 0x1C */ Task *light;
    /* 0x20 */ AnimeCamera *key;
    /* 0x24 */ float at_x;
    /* 0x28 */ float at_y;
    /* 0x2C */ float at_z;
} MiracleFlowerDemoSubWork;  // size = 0x30

typedef struct MiracleFlowerDemoDanshinWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int fade_frames;
    /* 0x08 */ int frame;
    /* 0x0C */ int flicker_at;
    /* 0x10 */ int fade_left;
    /* 0x14 */ float alpha;
    /* 0x18 */ float fade_step;
    /* 0x1C */ Gfx *gfx;
} MiracleFlowerDemoDanshinWork;  // size = 0x20

#define MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task) \
    ((MiracleFlowerDemoDanshinWork *)&(task)->work.E.buf[0])

typedef struct MiracleFlowerDemoWork {
    /* 0x00 */ MiracleFlowerDemoSubWork *work;
} MiracleFlowerDemoWork;  // size = 0x4

#define MIRACLE_FLOWER_DEMO_WORK(task) ((MiracleFlowerDemoWork *)&(task)->work.E.buf[0])

void miracle_flower_demo_init(Task *task, ObjSolid *obj);
void miracle_flower_demo_main(Task *task, ObjSolid *obj);
void miracle_flower_demo_pl_main(Task *task, ObjSolid *obj);
Task *miracle_flower_demo_pl_create(Task *parent);
void miracle_flower_demo_pl_delete(Task *task);
void miracle_flower_demo_pl_walk(Task *task, int path);
int miracle_flower_demo_pl_is_walking(Task *task);
void miracle_flower_demo_pl_set_turn_frames(Task *task, int frames);
void miracle_flower_demo_nop(void);
void miracle_flower_demo_pl_turn_to(Task *task, unsigned short angle);
void mf_main(Task *task, ObjSolid *obj);
Task *mf_new(Task *parent);
void mf_throw(Task *task);
void mf_vanish(Task *task);
void miracle_flower_demo_colon_main(Task *task, ObjSolid *obj);
Task *miracle_flower_demo_colon_create(Task *parent);
void miracle_flower_demo_nop_2(void);
void miracle_flower_demo_colon_set_pos(Task *task, float x, float y, float z);
void miracle_flower_demo_colon_move_to(Task *task, float x, float y, float z, float speed);
int miracle_flower_demo_colon_is_moving(Task *task);
void miracle_flower_demo_nop_3(void);
void miracle_flower_demo_nop_4(void);
void miracle_flower_demo_colon_set_spin(Task *task, int spin);
void miracle_flower_demo_colon_set_turn_frames(Task *task, int frames);
void miracle_flower_demo_colon_turn_to(Task *task, unsigned short angle);
int miracle_flower_demo_colon_is_turning(Task *task);
void miracle_flower_demo_danshin_main(Task *task, ObjSolid *obj);
Task *miracle_flower_demo_danshin_create(Task *parent);
void miracle_flower_demo_danshin_delete(Task *task);
void miracle_flower_demo_danshin_set_fade_frames(Task *task, int frames);
void miracle_flower_demo_danshin_fade_out(Task *task, int alpha);

#endif  // ENEMY_TLB_MIRACLE_FLOWER_DEMO_H
