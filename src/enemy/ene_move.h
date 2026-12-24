#ifndef ENEMY_ENE_MOVE_H
#define ENEMY_ENE_MOVE_H

#include "common.h"
#include "math_types.h"
#include "task.h"

#define ENE_SWARM_SEED(task) ((unsigned int)(task) & ANGLE_MASK)
#define ENE_SWARM_FAST(seed) ((float)(1.0 + (seed) * 0.2 / 0x200))
#define ENE_SWARM_SLOW(seed) ((float)(1.0 - ((seed) - 0x200) * 0.2 / 0x200))
#define ENE_RANGE_COUNT      4

#define ATAN_ANGLE(radians)  ((radians) * 512 / M_PI)

typedef enum EneCol {
    ENE_COL_GROUND = 0x001,
    ENE_COL_EDGE_FRONT = 0x002,
    ENE_COL_EDGE_LEFT = 0x004,
    ENE_COL_EDGE_RIGHT = 0x008,
    ENE_COL_EDGE_BACK = 0x010,
    ENE_COL_WALL_FRONT = 0x020,
    ENE_COL_WALL_LEFT = 0x040,
    ENE_COL_WALL_RIGHT = 0x080,
    ENE_COL_WALL_BACK = 0x100,
    ENE_COL_CEILING = 0x200,
    ENE_COL_MOVE_DIR = 0x400,
    ENE_COL_EDGES = ENE_COL_EDGE_FRONT | ENE_COL_EDGE_LEFT | ENE_COL_EDGE_RIGHT | ENE_COL_EDGE_BACK,
    ENE_COL_WALLS = ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT | ENE_COL_WALL_BACK
} EneCol;

typedef struct EneProbe {
    /* 0x00 */ unsigned short side;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
} EneProbe;  // size = 0x10

typedef struct EneRange {
    /* 0x00 */ TaskFunc step;
    /* 0x04 */ unsigned short distance;
} EneRange;  // size = 0x08

#define Emove_angle                work.E.buf[0].fl
#define Ebob_angle                 work.E.buf[4].hu0
#define Ewobble_angle              work.E.buf[7].b2

#define Eexplosions_given_spread_x work.E.buf[1].b0
#define Eexplosions_given_spread_y work.E.buf[1].b1
#define Eexplosions_given_spread_z work.E.buf[1].b2
#define Eexplosions_given_interval work.E.buf[1].b3
#define Eexplosions_offset_x       work.E.buf[2].sb1
#define Eexplosions_offset_y       work.E.buf[2].sb2
#define Eexplosions_offset_z       work.E.buf[2].sb3
#define Eexplosions_spread_x       work.E.buf[5].b0
#define Eexplosions_spread_y       work.E.buf[5].b1
#define Eexplosions_spread_z       work.E.buf[5].b2
#define Eexplosions_interval       work.E.buf[5].b3
#define Eexplosions_countdown      work.E.buf[6].b0

unsigned short ene_move_atan2(float x, float z);
void ene_move_set_timer(Task *task, int timer);
void ene_move_stop(Task *task);
void ene_move_range_init(Task *task, EneRange *ranges, unsigned char home_anim);
int ene_move_range_check(Task *task, int mode, int force);
void ene_move_at_angle(Task *task, unsigned short angle, float speed);
void ene_move_face_vel(Task *task);
void ene_move_face_pl(Task *task);
void ene_move_face_point(Task *task, float x, float z);
void ene_move_reset(Task *task);
void ene_move_clear_work(Task *task);
int ene_move_check_fall_out(Task *task);
int ene_move_is_pl_within(Task *task, float distance);
int ene_move_is_pl_within_xz(Task *task, float distance);
void ene_move_apply_vel(Task *task);
void ene_move_bounce_in_box(Task *task, float size_x, float size_y, float size_z, float x, float y,
                            float z);
void ene_move_turn_by(Task *task, unsigned short dx, unsigned short dy, unsigned short dz);
int ene_move_to_point(Task *task, float x, float y, float z, float speed);
int ene_move_to_point_xz(Task *task, float x, float z, float speed);
void ene_move_hover(Task *task, float amplitude, float speed);
void ene_move_sway(Task *task, float amplitude, float step);
void ene_move_bob(Task *task, float amplitude, float step);
void ene_move_circle(Task *task, float amplitude, float step, int forward);
int ene_move_chase_point(Task *task, float x, float y, float z, float speed);
int ene_move_chase_pl_xz(Task *task, float speed);
int ene_move_chase_pl(Task *task, float speed);
void ene_move_apply_gravity(Task *task);
void ene_move_stage_collide(Task *task);
int ene_move_bounce(Task *task, float vel_y);
void ene_move_ground_set(Task *task);
unsigned short ene_move_probe_stage(Task *task);
void ene_move_wobble(Task *task, float scale, float depth_x, float depth_y, float depth_z,
                     float speed);
void ene_move_set_ambient(unsigned char r, unsigned char g, unsigned char b);
void ene_move_explosions_create(Task *task, signed char offset_x, signed char offset_y,
                                signed char offset_z, unsigned char spread_x,
                                unsigned char spread_y, unsigned char spread_z,
                                unsigned char interval, int timer, unsigned char mode);
int ene_move_turn_to_angle(Task *task, unsigned short angle, int step);
int ene_move_bounce_off_walls(Task *task, float ahead, float height, float lift, int mode);
Gfx *ene_move_obj_decal_dl(ObjSolid *obj, int alpha, int r, int g, int b);
Gfx *ene_move_decal_dl(Task *task, int alpha, int r, int g, int b);
Gfx *ene_move_dither_dl(Task *task, int alpha, int r, int g, int b);
Task *ene_move_bullet_create(Task *task, TaskFunc func, unsigned char category, float x, float y,
                             float z, unsigned short angle);
Gfx *ene_move_fade_dl(Task *task, int alpha, int r, int g, int b);
Gfx *ene_move_tint_dl(Task *task, int alpha, int r, int g, int b);
Gfx *ene_move_tint_prim_dl(Task *task, int alpha, int r, int g, int b);
Gfx *ene_move_fade_lit_dl(Task *task, int alpha, int r, int g, int b);
Gfx *ene_move_two_color_dl(Task *task, int r, int g, int b, int prim_r, int prim_g, int prim_b,
                           int alpha);
void ene_move_explosions_main(Task *task, ObjSolid *obj);
void ene_move_return_turn(Task *task, ObjSolid *obj);
void ene_move_return_walk(Task *task, ObjSolid *obj);
int ene_move_swarm_to_pl_xz(Task *task, float speed);
int ene_move_swarm_to_pl(Task *task, float speed);
void ene_move_glide_init(Task *task, float x, float y, float z, int frames);
int ene_move_glide_check(Task *task, float x, float y, float z, int frames);
int ene_move_is_off_screen(Task *task);
void ene_move_turn_3d(Task *task, unsigned short step, float x, float y, float z, int snap);
void ene_move_turn_3d_to_pl(Task *task, unsigned short step, int snap);
void ene_move_set_vel(Task *task, float speed, unsigned short pitch, unsigned short yaw);
void ene_move_forward(Task *task, float speed);
void ene_move_steer_to_pl(Task *task, float speed, unsigned short turn);
void ene_move_steer_to_point(Task *task, float speed, unsigned short turn, float x, float z);
int ene_move_home_in(Task *task, float speed, unsigned short turn, float x, float y, float z);
int ene_move_home_in_on_pl(Task *task, float speed, unsigned short turn);
int ene_move_fly_to(Task *task, float speed, float x, float y, float z);
int ene_move_fly_to_pl(Task *task, float speed);

extern Gfx g_ene_move_decal_dl[];
extern Gfx g_ene_move_xlu_dl[];
extern Gfx g_ene_move_fog_dl[];
extern Gfx g_ene_move_env_dl[];

#endif  // ENEMY_ENE_MOVE_H
