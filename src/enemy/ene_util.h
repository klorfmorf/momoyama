#ifndef ENEMY_ENE_UTIL_H
#define ENEMY_ENE_UTIL_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "enemy/ene_spawn.h"

typedef enum ExplosionKind {
    EXPLOSION_SMOKE = 0,
    EXPLOSION_FIRE = 1,
    EXPLOSION_GROUND = 2,
    EXPLOSION_AIR = 3,
    EXPLOSION_BIG_GROUND = 4,
    EXPLOSION_BIG_AIR = 5
} ExplosionKind;

typedef enum EneCategory {
    ENE_CATEGORY_MAIN = 0,
    ENE_CATEGORY_TOUCH = 1,
    ENE_CATEGORY_TARGET = 2,
    ENE_CATEGORY_COL = 3,
    ENE_CATEGORY_WATER = 4,
    ENE_CATEGORY_ATTACK = 5,
    ENE_CATEGORY_ENEMY = 6,
    ENE_CATEGORY_RIDE = 7,
    ENE_CATEGORY_EFFECT = 8,
    ENE_CATEGORY_ITEM = 9,
    ENE_CATEGORY_BULLET = 10,
    ENE_CATEGORY_BREAKABLE = 11,
    ENE_CATEGORY_ROCK = 12,
    ENE_CATEGORY_CHILD = 13
} EneCategory;

#define Eellipse_angle    work.E.buf[0].hu0
#define Eellipse_turn     work.E.buf[0].hu1
#define Eellipse_radius_x work.E.buf[1].b0
#define Eellipse_radius_z work.E.buf[1].b1
#define Eellipse_speed    work.E.buf[1].sb2
#define Eellipse_x        work.E.buf[2].fl
#define Eellipse_z        work.E.buf[3].fl

void ene_util_wave_error(unsigned short kind, unsigned short wave_no);
void ene_util_set_anim(Task *task, int index, float scale, int loop);
ObjSolid *ene_util_add_anim_model(Task *task, int index, float scale, int loop);
void ene_util_animate(Task *task);
void ene_util_set_solid_model(Task *task, ObjSolid *obj, int index);
void ene_util_set_model(Task *task, int index);
void ene_util_set_model_scaled(Task *task, int index);
ObjSolid *ene_util_add_model(Task *task, int index);
void ene_util_set_parts_model(Task *task, int index);
void ene_util_set_model_of(Task *task, int kind, unsigned char index);
void ene_util_update_hidden(Task *task);
void ene_util_set_defaults(Task *task);
Task *ene_util_create_child(Task *parent, TaskFunc func, unsigned char category);
Task *apper_set(Task *task, unsigned short model, unsigned char category);
void ene_util_copy_model(ObjSolid *from, ObjSolid *to);
Task *ene_util_explosion_create(Task *task, int kind);
Task *ene_util_explode(Task *task);
Task *ene_util_sparkle_create(Task *task, int lasting);
Task *ene_util_debris_create(Task *task);
Task *ene_util_ice_piece_create(Task *task);
Task *ene_util_freeze(Task *task);
Task *ene_util_copy_create(Task *task);
int ene_util_dmg(Task *task);
int ene_EB_clear(Task *task);
void ene_util_hit_recover(Task *task);
void ene_util_save_pos(Task *task);
void ene_util_stop_at_pl(Task *task);
void ene_util_spawn_init(Task *task, EneSpawn *spawn);
void ene_util_child_init(Task *parent, Task *task);
#ifdef JAPAN_0
void ene_util_set_hit_cylinder();
#else
void ene_util_set_hit_cylinder(Task *task, int width, int height, int offset_y);
#endif
void ene_util_set_col_size(Task *task, int a, int b, int c, int d);
#ifdef JAPAN_0
void ene_util_set_atk_sphere();
#else
void ene_util_set_atk_sphere(Task *task, int radius, int offset_y, int offset_z);
#endif
void ene_util_set_hit_model(Task *task, int index);
void ene_util_set_default_flags(Task *task);
void ene_util_clear_mgr(void);
void ene_util_update(Task *task);
void ene_util_after(Task *task, ObjSolid *obj);
void ene_util_update_before(Task *task);
void ene_util_before(Task *task, ObjSolid *obj);
int ene_util_set_pl(Task *task);
void ene_util_set_pl_2(Task *task);
void ene_util_nop(Task *task);
void ene_util_nop_2(Task *task);
void ene_util_nop_3(Task *task);
int ene_util_rand(int range);
void ene_util_ellipse_init(Task *task, unsigned short speed, unsigned char radius_x,
                           unsigned char radius_z, unsigned short turn, unsigned short angle);
void ene_util_ellipse_move(Task *task);
void ene_util_ellipse_move_at_speed(Task *task, float speed);
void ene_util_stop(Task *task);
int ene_util_turn_to_point(Task *task, float x, float y, float z, int speed);
int ene_util_turn_to_pl(Task *task, int speed);
void ene_util_aim_at_pl(Task *task, float speed);
void ene_util_aim_at_pl_body(Task *task, float speed);
Task *ene_util_bullet_at_pl(Task *task, unsigned char height, unsigned char radius,
                            unsigned short angle, unsigned char time, TaskFunc func, float speed);
Task *ene_util_bullet_create(Task *task, unsigned char height, unsigned char radius,
                             unsigned short angle, unsigned char time, TaskFunc func, float vel_x,
                             float vel_y, float vel_z);
void ene_util_task_nop(Task *task, ObjSolid *obj);
Task *ene_util_get_parent(Task *parent, unsigned char category);
void ene_util_scale_by(Task *task, float factor);
void ene_util_scale_add(Task *task, float amount);
void ene_util_shadow_create(Task *task, int size, int height);
void ene_util_shadow_update(Task *task);
void ene_util_shadow_hide(Task *task);
Gfx *ene_util_env_color_dl(Task *task, int alpha, int r, int g, int b);
void ene_util_nop_4(Task *task);
void ene_util_face_cam(Task *task);
int ene_util_far_kill(Task *task);
void ene_util_nop_5(void);
void ene_util_smoke_in_front(Task *task, float scale);
void ene_util_spawn_smoke(Task *task);
Task *ene_util_find_solid_at(float x, float y, float z);
void ene_util_set_tex(Task *task, unsigned int texture, int index, int segment);
void ene_util_cross(Vec3f *a, Vec3f *b, Vec3f *out);
void ene_util_mtx_rotate_vec(float m[4][4], float v[3]);
void ene_util_carry_save(Task *task);
void ene_util_carry_pl(Task *task);
void ene_util_play_sd(Task *task, unsigned short id);
void ene_util_play_hit_sd(Task *task);
int ene_util_check_cut(Task *task);
Gfx *ene_util_obj_env_color_dl(ObjSolid *obj, int alpha, int r, int g, int b);
int ene_util_check_ahead(Task *task, int ahead);

#endif  // ENEMY_ENE_UTIL_H
