#ifndef BOSS3D_MOMO_OBJS_H
#define BOSS3D_MOMO_OBJS_H

#include "common.h"
#include "math_types.h"
#include "task.h"

typedef struct MomoObjsSmallPeachStart {
    /* 0x00 */ Vec3f velocity;
    /* 0x0C */ float timer;
} MomoObjsSmallPeachStart;  // size = 0x10

typedef struct MomoObjsGlowStyle {
    /* 0x00 */ float size;
    /* 0x04 */ float growth;
    /* 0x08 */ unsigned char prim[3];
    /* 0x0B */ unsigned char env[3];
    /* 0x0E */ unsigned char alpha;
    /* 0x0F */ unsigned char unk_0f[0x1];
} MomoObjsGlowStyle;  // size = 0x10

#define BSdefeat_cam_eye_y      work.BS.buf02.fl
#define BSglow_head             work.BS.buf00.obj
#define BSglow_owner            work.BS.buf01.task
#define BSglow_kind             work.BS.buf02.i
#define BSglow_alpha            work.BS.buf03.i
#define BSglow_x                work.BS.buf04.fl
#define BSglow_y                work.BS.buf05.fl
#define BSglow_z                work.BS.buf06.fl
#define BSglow_size             work.BS.buf07.fl
#define BSglow_base             work.BS.buf08.fl
#define BScharged_fire_max      work.BS.buf07.fl
#define BScharged_fire_grow     work.BS.buf08.fl
#define BSspark_owner           work.BS.buf00.task
#define BSspark_head            work.BS.buf01.task
#define BSsmall_peach_number    work.BS.slot_0.i
#define BSsmall_peach_wait      work.BS.slot_1.i
#define BSsmall_peach_radius    work.BS.buf00.fl
#define BSsmall_peach_angle     work.BS.buf01.u
#define BSsmall_peach_x         work.BS.buf00.fl
#define BSsmall_peach_y         work.BS.buf01.fl
#define BSsmall_peach_z         work.BS.buf02.fl
#define BSeye_glow_alpha        work.BS.buf00.i
#define BSafterimage_delay      work.BS.buf00.i
#define BSshield_spin           work.BS.buf00.u
#define BShalo_alpha            work.BS.buf00.i
#define BShalo_throb            work.BS.buf02.u
#define BShalo_angle            work.BS.buf01.u
#define BSmeteor_hp             work.BS.buf16.i
#define BSbalberra_defeat_white work.BS.buf00.u
#define BSimpact_leave_sd       work.BS.buf00.i

Task *momo_objs_engine_glow_create(Task *task, float x, float y, float z, unsigned char kind);
void momo_objs_engine_glow_main(Task *task, ObjSolid *obj);
int momo_objs_charged_fire_create(Task *task, float x, float y, float z, unsigned char kind);
void momo_objs_charged_fire_charge(Task *task, ObjSolid *obj);
void momo_objs_charged_fire_fly(Task *task, ObjSolid *obj);
void momo_objs_charged_fire_burst(Task *task, ObjSolid *obj);
int momo_objs_spark_gather_create(Task *task, float scale, float x, float y, float z);
int momo_objs_spark_create(Task *task, float scale);
void momo_objs_spark_main(Task *task, ObjSolid *obj);
Task *momo_objs_small_peach_create(Task *task, float x, float y, float z, unsigned char index);
void momo_objs_small_peach_fly(Task *task, ObjSolid *obj);
void momo_objs_small_peach_wander(Task *task, ObjSolid *obj);
void momo_objs_small_peach_shoot(Task *task, ObjSolid *obj);
void momo_objs_small_peach_wait(Task *task, ObjSolid *obj);
void momo_objs_small_peach_gather(Task *task, ObjSolid *obj);
void momo_objs_small_peach_orbit_start(Task *task, ObjSolid *obj);
void momo_objs_small_peach_orbit(Task *task, ObjSolid *obj);
void momo_objs_small_peach_hit(Task *task);
void momo_objs_small_peach_scatter(Task *task);
int momo_objs_eye_glow_create(Task *task, float x, float y, float z, int unused);
void momo_objs_eye_glow_main(Task *task, ObjSolid *obj);
void momo_objs_trail_rec(Task *task, ObjSolid *obj);
int momo_objs_afterimage_create(Task *task, unsigned char delay, unsigned char alpha);
void momo_objs_afterimage_main(Task *task, ObjSolid *obj);
int momo_objs_shield_create(void);
void momo_objs_shield_main(Task *task, ObjSolid *obj);
void momo_objs_shield_break(Task *task, ObjSolid *obj);
int momo_objs_body_create(Task *task);
void momo_objs_body_idle(Task *task, ObjSolid *obj);
int momo_objs_halo_create(Task *task);
void momo_objs_halo_main(Task *task, ObjSolid *obj);
int momo_objs_aura_create(Task *task, unsigned short angle);
void momo_objs_aura_main(Task *task, ObjSolid *obj);
int momo_objs_meteor_create(Task *task, float radius, float scale);
void momo_objs_meteor_fly(Task *task, ObjSolid *obj);
void momo_objs_meteor_float(Task *task, ObjSolid *obj);
void momo_objs_meteor_burst(Task *task, ObjSolid *obj);
void momo_objs_meteor_spin(Task *task);
void momo_objs_meteor_hit(Task *task);
void momo_objs_rock_create(Task *parent, float scale, float x, float y, float z, float vel_x,
                           float vel_y, float vel_z);
void momo_objs_rock_main(Task *task, ObjSolid *obj);
void ZUKA_DEMO_set(void);
void momo_objs_balberra_intro_init(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_main(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_dolly(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_wait(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_flash(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_end(Task *task, ObjSolid *obj);
void momo_objs_balberra_intro_skip(Task *task, ObjSolid *obj);
void momo_objs_balberra_defeat_demo_start(void);
void momo_objs_balberra_defeat_pan(Task *task, ObjSolid *obj);
void momo_objs_balberra_defeat_main(Task *task, ObjSolid *obj);
void momo_objs_balberra_victory_demo_start(void);
void momo_objs_balberra_victory_cam_main(Task *task, ObjSolid *obj);
void momo_objs_balberra_victory_cam_wait(Task *task, ObjSolid *obj);
void momo_objs_balberra_victory_cam_end(Task *task, ObjSolid *obj);
void momo_objs_nop(Task *task, ObjSolid *obj);
void momo_objs_intro_start(void);
void momo_objs_intro_start_after_balberra(void);
void momo_objs_intro_main(Task *task, ObjSolid *obj);
void momo_objs_intro_wait(Task *task, ObjSolid *obj);
void momo_objs_intro_end(Task *task, ObjSolid *obj);
void momo_objs_intro_skip(Task *task, ObjSolid *obj);
void momo_objs_defeat_demo_start(void);
void momo_objs_defeat_cam_init(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_start(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_turn(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_talk(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_crash(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_flash(Task *task, ObjSolid *obj);
void momo_objs_defeat_cam_end(Task *task, ObjSolid *obj);
void momo_objs_nop_2(Task *task, ObjSolid *obj);
void momo_objs_victory_demo_start(void);
void momo_objs_victory_cam_main(Task *task, ObjSolid *obj);
void momo_objs_victory_cam_wait(Task *task, ObjSolid *obj);
void momo_objs_victory_cam_end(Task *task, ObjSolid *obj);
void momo_objs_nop_3(Task *task, ObjSolid *obj);
void momo_objs_impact_init(Task *task, ObjSolid *obj);
void momo_objs_impact_rise(Task *task, ObjSolid *obj);
void momo_objs_impact_turn(Task *task, ObjSolid *obj);
void momo_objs_impact_leave(Task *task, ObjSolid *obj);
void momo_objs_reset(void);

#endif  // BOSS3D_MOMO_OBJS_H
