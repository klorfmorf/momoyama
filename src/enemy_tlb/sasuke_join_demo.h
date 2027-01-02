#ifndef ENEMY_TLB_SASUKE_JOIN_DEMO_H
#define ENEMY_TLB_SASUKE_JOIN_DEMO_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

typedef struct SasukeJoinDemoWork {
    /* 0x00 */ unsigned char step;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *sasuke;
    /* 0x08 */ Task *battery_black;
    /* 0x0C */ Task *body;
    /* 0x10 */ Task *battery_red;
    /* 0x14 */ Task *light;
    /* 0x18 */ Task *cam;
    /* 0x1C */ AnimeCamera *key;
} SasukeJoinDemoWork;  // size = 0x20

#define Epart_child    work.E.buf[3].task

#define Esparkle_alpha work.E.buf[0].b0
#define Esparkle_dir   work.E.buf[1].b0

#define Etask_work     work.E.buf[0].p
#define Etask_alpha    work.E.buf[7].hu0

#define OBJ_SOLID_SET(obj, px, py, pz, ax, ay, az, scale) \
    (obj)->tx = (px);                                     \
    (obj)->ty = (py);                                     \
    (obj)->tz = (pz);                                     \
    (obj)->rx = (ax);                                     \
    (obj)->ry = (ay);                                     \
    (obj)->rz = (az);                                     \
    (obj)->sx = (scale);                                  \
    (obj)->sy = (scale);                                  \
    (obj)->sz = (scale)

#define OBJ_SOLID_STEP(obj, dx, dy, dz, drx, dry, drz, ds) \
    (obj)->tx += (dx);                                     \
    (obj)->ty += (dy);                                     \
    (obj)->tz += (dz);                                     \
    (obj)->rx = ((obj)->rx + (drx)) & ANGLE_MASK;          \
    (obj)->ry = ((obj)->ry + (dry)) & ANGLE_MASK;          \
    (obj)->rz = ((obj)->rz + (drz)) & ANGLE_MASK;          \
    (obj)->sx += (ds);                                     \
    (obj)->sy += (ds);                                     \
    (obj)->sz += (ds)

void sasuke_join_demo_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_wait_parts(Task *task, ObjSolid *obj);
void sasuke_join_demo_check_head(Task *task, ObjSolid *obj);
void sasuke_join_demo_nop(void);
void sasuke_join_demo_wait_photo(Task *task, ObjSolid *obj);
void sasuke_join_demo_wait_sound(Task *task, ObjSolid *obj);
void sasuke_join_demo_set_dracam(Task *task, ObjSolid *obj);
void sasuke_join_demo_pan_cam(Task *task, ObjSolid *obj);
void sasuke_join_demo_set_parts(Task *task, ObjSolid *obj);
void sasuke_join_demo_wait_head_touch(Task *task, ObjSolid *obj);
void sasuke_join_demo_take_head(Task *task, ObjSolid *obj);
void sasuke_join_demo_wait_fade(Task *task, ObjSolid *obj);
void sasuke_join_demo_main(Task *task, ObjSolid *obj);
void sasuke_join_demo_end(Task *task, ObjSolid *obj);
void sasuke_join_demo_battery_black_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_part_idle(Task *task, ObjSolid *obj);
void sasuke_join_demo_body_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_nop_2(void);
void sasuke_join_demo_battery_red_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_battery_red_idle(Task *task, ObjSolid *obj);
void sasuke_join_demo_sasuke_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_sasuke_idle(Task *task, ObjSolid *obj);
void sasuke_join_demo_sparkle_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_sparkle_main(Task *task, ObjSolid *obj);
void sasuke_join_demo_kahanshin_init(Task *task, ObjSolid *obj);
void sasuke_join_demo_kahanshin_turn(Task *task, ObjSolid *obj);
void sasuke_join_demo_kahanshin_end(Task *task, ObjSolid *obj);
int sasuke_join_demo_is_pl_facing(Task *task);
int sasuke_join_demo_load_parts_step(void);
void sasuke_join_demo_clear_parts(void);
int sasuke_join_demo_load_body_step(void);
void sasuke_join_demo_idle(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SASUKE_JOIN_DEMO_H
