#ifndef DOUCHU_ATK_SHOT_H
#define DOUCHU_ATK_SHOT_H

#include "common.h"
#include "task.h"
#include "douchu/atk_main.h"

typedef struct LockOnTargets {
    /* 0x00 */ Task *task[3];
    /* 0x0C */ int marked[3];
} LockOnTargets;  // size = 0x18

#define Osparkle_alpha         work[5].b0
#define Omarker_target         work[3].task
#define Omarker_shots          work[4].b0
#define Omarker_released       work[4].b1

#define PAbazooka_target       work.PA.buf[0].p
#define PAbazooka_aim_rx       work.PA.buf[1].hu[0]
#define PAbazooka_aim_ry       work.PA.buf[1].hu[1]
#define PAbazooka_aim_rz       work.PA.buf[2].hu[0]
#define PAbazooka_pl_rx        work.PA.buf[2].hu[1]
#define PAbazooka_pl_ry        work.PA.buf[3].hu[0]
#define PAbazooka_pl_rz        work.PA.buf[3].hu[1]
#define PAbazooka_puff_alpha   work.PA.buf[4].b
#define PAbazooka_puff_anim(i) work.PA.buf[6].b[(i) * 8]
#define PAbazooka_alpha        work.PA.buf[15].b[0]
#define PAbazooka_list         work.PA.buf[16]

#define PAblast_alpha          work.PA.buf[5].b
#define PAblast_anim(i)        work.PA.buf[6].b[(i) * 8]

#define PAkunai_alpha          work.PA.buf[5].b
#define PAkunai_list           work.PA.buf[6]
#define PAkunai_list_2         work.PA.buf[15]

#define PAsparkle_parent       work.PA.buf[5].p
#define PAsparkle_list         work.PA.buf[6]

#define PAlock_on_color        work.PA.buf[5].b
#define PAlock_on_list         work.PA.buf[6]

#define PAmagic_color          work.PA.buf[5].b
#define PAmagic_list           work.PA.buf[7]

#define PAaura_color           work.PA.buf[5].b
#define PAaura_list            work.PA.buf[7]

void atk_shot_bazooka_fire_stand(Task *task, unsigned char kind);
void atk_shot_bazooka_fire_air(Task *task, unsigned char kind);
void atk_shot_bazooka_fire_prone(Task *task, unsigned char kind);
void atk_shot_bazooka_fire(Task *task, unsigned char kind, int pose);
int atk_shot_bazooka_is_at_limit(Task *task);
void atk_shot_bazooka_shot_start(Task *task, unsigned char kind, int pose, unsigned short rot_y,
                                 unsigned short rot_x, unsigned short index);
void atk_shot_bazooka_shot_set_model(Task *shot, Task *player, int pose);
void atk_shot_bazooka_muzzle_start(Task *blast, Task *player, int pose);
void atk_shot_bazooka_nop(void);
void atk_shot_bazooka_main(Task *task, Obj *obj);
void atk_shot_bazooka_air_main(Task *task, Obj *obj);
void atk_shot_bazooka_prone_main(Task *task, Obj *obj);
void atk_shot_bazooka_shot_step(Task *task, int homing);
void atk_shot_bazooka_shot_blast(Task *shot, Task *player);
void atk_shot_bazooka_shot_fly(Task *task, int homing);
ObjSolid *atk_shot_bazooka_get_aim_solid(Task *task, unsigned short index);
int atk_shot_bazooka_is_max_speed(Task *task, float speed);
int atk_shot_bazooka_trail_step(Task *task);
void atk_shot_bazooka_anim_start(ObjSolid *obj, PlAnim *anim);
void atk_shot_bazooka_anim_step(ObjSolid *obj, PlAnim *anim);
void atk_shot_bazooka_muzzle_main(Task *task, Obj *obj);
void atk_shot_quit_task(Task *task, Obj *obj);
void atk_shot_ice_kunai_start(Task *task, unsigned char kind);
int atk_shot_ice_kunai_is_at_limit(Task *task);
void atk_shot_ice_kunai_send_off(Task *attack, Task *player);
void atk_shot_ice_kunai_set_model(Task *attack, Task *player, int mode);
void atk_shot_ice_kunai_main(Task *task, Obj *obj);
void atk_shot_ice_kunai_step(Task *task, int count, unsigned short period);
void atk_shot_ice_kunai_set_fade_look(Task *task, ObjSolid *obj, int mode, Gfx *list,
                                      unsigned char *alpha);
void atk_shot_sparkle_set_model(Task *effect, Task *player, ObjSolid *base, int index);
void atk_shot_sparkle_main(Task *task, Obj *obj);
void atk_shot_sparkle_step(Task *task);
void atk_shot_ice_kunai_spread_start(Task *task, unsigned char kind);
int atk_shot_ice_kunai_spread_is_at_limit(Task *task);
void atk_shot_ice_kunai_spread_send_off(Task *attack, Task *player, int mode, int step);
void atk_shot_ice_kunai_spread_set_model(Task *attack, Task *player, int mode, int step);
void atk_shot_ice_kunai_spread_rotate_dir(ObjSolid *obj, float *x, float *y, float *z, int mode,
                                          int step);
void atk_shot_ice_kunai_spread_main(Task *task, Obj *obj);
void LOCK_ON(Task *task, unsigned char kind);
void atk_shot_lock_on_main(Task *task, Obj *obj);
void atk_shot_lock_on_check_end(Task *task);
int atk_shot_lock_on_is_shot_flying(Task *task);
ObjSolid *atk_shot_lock_on_find_mark(Task *task, Obj *marks);
void atk_shot_lock_on_set_marks(Task *lock_on, Task *target, Obj *marks, Task *player, int index);
void atk_shot_bazooka_spread_fire_stand(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_fire_air(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_fire_prone(Task *task, unsigned char kind);
void atk_shot_bazooka_spread_fire(Task *task, unsigned char kind, int pose);
void atk_shot_bazooka_spread_main(Task *task, Obj *obj);
void atk_shot_bazooka_spread_air_main(Task *task, Obj *obj);
void atk_shot_bazooka_spread_prone_main(Task *task, Obj *obj);
int atk_shot_bazooka_steer_at_aim(Task *attack, ObjSolid *model, ObjSolid *target, float accel,
                                  float max_speed);
void JYUTU_KIRA(Task *task, unsigned char kind);
void atk_shot_magic_sparkle_set_model(Task *attack, Task *player, int index);
void atk_shot_magic_sparkle_main(Task *task, ObjSolid *obj);
void SAIYA_AURA(Task *task, unsigned char kind);
void atk_shot_magic_aura_crown_set_model(Task *attack, Task *player);
void atk_shot_magic_aura_crown_main(Task *task, ObjSolid *obj);
void atk_shot_magic_aura_ring_set_model(Task *attack, Task *player);
void atk_shot_magic_aura_ring_main(Task *task, ObjSolid *obj);
void atk_shot_fly(Task *task, ObjSolid *obj, float max_speed);
void atk_shot_lock_on_find_targets(Task *player, Task *list, int unused, unsigned short max_angle,
                                   float range, Task **targets);
float atk_shot_lock_on_get_dist_sq(ObjSolid *model, ObjSolid *from, float range);
short atk_shot_lock_on_get_yaw_diff(Task *task, ObjSolid *obj);
int atk_shot_lock_on_find_slot(float dist, float *dists);
void atk_shot_lock_on_store_target(int index, float dist, Task *task, float *dists, Task **tasks);

extern Gfx g_atk_shot_weapon_dl[];

#endif  // DOUCHU_ATK_SHOT_H
