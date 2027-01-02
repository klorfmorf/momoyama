#ifndef ENEMY_TLB_MIRACLE_STAR_DEMO_H
#define ENEMY_TLB_MIRACLE_STAR_DEMO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct MiracleStarDemoSubWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
    /* 0x08 */ Task *player;
    /* 0x0C */ Task *star;
    /* 0x10 */ Task *shalon;
    /* 0x14 */ Task *ranko;
    /* 0x18 */ Task *wait;
    /* 0x1C */ Task *cam;
    /* 0x20 */ unsigned char unk_20[4];
    /* 0x24 */ AnimeCamera *key;
    /* 0x28 */ float player_x;
    /* 0x2C */ float player_y;
    /* 0x30 */ float player_z;
} MiracleStarDemoSubWork;  // size = 0x34

typedef struct MiracleStarDemoWaitWork {
    /* 0x00 */ int step;
    /* 0x04 */ int timer;
} MiracleStarDemoWaitWork;  // size = 0x8

#define MIRACLE_STAR_DEMO_WAIT_WORK(task) ((MiracleStarDemoWaitWork *)(task)->work.words)

typedef struct MiracleStarDemoRankoWork {
    /* 0x00 */ unsigned char unk_00[4];
    /* 0x04 */ int fade_frames;
    /* 0x08 */ int frame;
    /* 0x0C */ int fade_left;
    /* 0x10 */ float alpha;
    /* 0x14 */ float fade_step;
} MiracleStarDemoRankoWork;  // size = 0x18

#define MIRACLE_STAR_DEMO_RANKO_WORK(task) ((MiracleStarDemoRankoWork *)&(task)->work.E.buf[0])

typedef struct MiracleStarDemoWork {
    /* 0x00 */ MiracleStarDemoSubWork *work;
} MiracleStarDemoWork;  // size = 0x4

#define MIRACLE_STAR_DEMO_WORK(task) ((MiracleStarDemoWork *)&(task)->work.E.buf[0])

void demo113_init(Task *task, ObjSolid *obj);
void demo113_main(Task *task, ObjSolid *obj);
void miracle_star_demo_pl_main(Task *task, ObjSolid *obj);
Task *miracle_star_demo_pl_create(Task *parent);
void miracle_star_demo_nop(void);
void miracle_star_demo_pl_walk(Task *task, int path);
int miracle_star_demo_pl_is_walking(Task *task);
void miracle_star_demo_pl_set_turn_frames(Task *task, int frames);
void miracle_star_demo_pl_set_pos(Task *task, float x, float y, float z);
void miracle_star_demo_pl_turn_to(Task *task, unsigned short angle);
int miracle_star_demo_pl_is_turning(Task *task);
void mstar_main(Task *task, ObjSolid *obj);
Task *mstar_new(Task *parent);
void mstar_throw(Task *task);
void mstar_vanish(Task *task);
void miracle_star_demo_shalon_main(Task *task, ObjSolid *obj);
Task *miracle_star_demo_shalon_create(Task *parent);
void miracle_star_demo_nop_2(void);
void miracle_star_demo_shalon_set_pos(Task *task, float x, float y, float z);
void miracle_star_demo_shalon_move_to(Task *task, float x, float y, float z, float speed);
int miracle_star_demo_shalon_is_moving(Task *task);
void miracle_star_demo_nop_3(void);
void miracle_star_demo_nop_4(void);
void miracle_star_demo_shalon_set_spin(Task *task, int spin);
void miracle_star_demo_shalon_set_turn_frames(Task *task, int frames);
void miracle_star_demo_shalon_turn_to(Task *task, unsigned short angle);
void miracle_star_demo_nop_5(void);
void miracle_star_demo_ranko_main(Task *task, ObjSolid *obj);
Task *miracle_star_demo_ranko_create(Task *parent);
void miracle_star_demo_nop_6(void);
void miracle_star_demo_ranko_set_anim(Task *task, int anim, float scale, int loop);
void miracle_star_demo_ranko_set_fade_frames(Task *task, int frames);
void miracle_star_demo_ranko_fade_out(Task *task, int alpha);
void miracle_star_demo_wait_main(Task *task, ObjSolid *obj);
Task *miracle_star_demo_wait_create(Task *task);

#endif  // ENEMY_TLB_MIRACLE_STAR_DEMO_H
