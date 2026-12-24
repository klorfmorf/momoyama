#ifndef BOSS3D_BOSS3D_UTIL_H
#define BOSS3D_BOSS3D_UTIL_H

#include "common.h"
#include "task.h"
#include "boss3d/boss3d.h"
#include "sys/vram.h"

#define BSlogo_floor  work.BS.buf00.fl
#define BSlogo_max_vy work.BS.buf01.fl

unsigned int boss3d_util_get_busy_flags(void);
void boss3d_util_clear_busy(void);
void boss3d_util_anim_set(ObjSolid *obj, Boss3dModelAnim *anim);
float boss3d_util_anim_play(ObjSolid *obj, float speed);
float boss3d_util_anim_loop(ObjSolid *obj, float speed);
void boss3d_util_anim_set_time(ObjSolid *obj, float frame);
int boss3d_util_anim_has_passed(ObjSolid *obj, float speed, float frame);
void boss3d_util_task_anim_set(Task *task, Boss3dModelAnim *anim);
float boss3d_util_task_anim_play(Task *task, float speed);
int boss3d_util_task_anim_has_passed(Task *task, float speed, float frame);
float boss3d_util_task_anim_loop(Task *task, float speed);
void boss3d_util_task_anim_set_time(Task *task, float frame);
void boss3d_util_seg_anim_reset(ObjSolid *obj, unsigned int *images, unsigned char i);
int boss3d_util_seg_anim_play(ObjSolid *obj, unsigned int *images, unsigned char i,
                              unsigned char delay);
int boss3d_util_seg_anim_loop(ObjSolid *obj, unsigned int *images, unsigned char i,
                              unsigned char delay);
void boss3d_util_seg_anim_show(ObjSolid *obj, unsigned int *images, unsigned char i,
                               unsigned char frame);
void boss3d_util_task_seg_anim_reset(Task *task, unsigned int *images, unsigned char i);
int boss3d_util_task_seg_anim_play(Task *task, unsigned int *images, unsigned char i,
                                   unsigned char delay);
int boss3d_util_task_seg_anim_loop(Task *task, unsigned int *images, unsigned char i,
                                   unsigned char delay);
void boss3d_util_task_seg_anim_show(Task *task, unsigned int *images, unsigned char i,
                                    unsigned char frame);
Task *boss3d_util_get_hit(Task *task);
Task *boss3d_util_get_hit_2(Task *task);
int boss3d_util_get_hit_part(Task *task);
int boss3d_util_get_hit_part_2(Task *task);
void boss3d_util_clear_hit(Task *task);
void boss3d_util_clear_hit_2(Task *task);
int boss3d_util_get_boss_dmg(Task *task);
int boss3d_util_get_impact_dmg(Task *task);
unsigned char boss3d_util_get_hit_kind(Task *task);
unsigned char boss3d_util_get_hit_kind_2(Task *task);
void boss3d_util_clear_hit_by(Task *task);
void boss3d_util_clear_hit_by_2(Task *task);
int boss3d_util_sub_oil(int amount);
int boss3d_util_add_oil(int amount);
int boss3d_util_get_oil(void);
int boss3d_util_sub_boss_hp(int amount);
int boss3d_util_get_boss_hp(void);
int boss3d_util_is_oil_empty(void);
int boss3d_util_get_oil_2(void);
int boss3d_util_is_boss_hp_empty(void);
int boss3d_util_get_boss_hp_2(void);
int boss3d_util_add_money(int amount);
void boss3d_util_add_bonus(void);
void boss3d_util_save_oil_money(void);
int boss3d_util_turn_to_center(Task *task, float height, unsigned short speed);
int boss3d_util_turn_to(float x, float y, float z, Task *task, unsigned short speed);
int boss3d_util_turn_rx(Task *task, unsigned short target, unsigned short speed);
int boss3d_util_turn_ry(Task *task, unsigned short target, unsigned short speed);
int boss3d_util_turn_rz(Task *task, unsigned short target, unsigned short speed);
int boss3d_util_turn_angle(ObjSolid *obj, unsigned short *angle, unsigned short target,
                           unsigned short speed);
int boss3d_util_check_ground(Task *ground, Task *task, float height);
int boss3d_util_put_on_ground(Task *ground, Task *task, float height);
int boss3d_util_put_on_ground_ray(ColHit *ray, Task *ground, Task *task, float height);
int boss3d_util_check_ground_at(Task *ground, Task *task, float x, float y, float z);
int boss3d_util_check_floors(Task *task, float height);
int boss3d_util_put_on_floors(Task *task, float height);
int boss3d_util_put_on_floors_ray(ColHit *ray, Task *task, float height);
int boss3d_util_check_floors_at(Task *task, float x, float y, float z);
int boss3d_util_steer_to(float x, float y, float z, Task *task, unsigned short turn);
int boss3d_util_steer_xz_to(float x, float z, Task *task, unsigned short turn);
int boss3d_util_is_off_screen(ObjSolid *obj, float *screen_x, float *screen_y);
int boss3d_util_shake_value(float *value, float amount);
void boss3d_util_shake_model(ObjSolid *obj, float side, float up, float forward);
int boss3d_util_cam_eye_to(float speed, float x, float y, float z);
int boss3d_util_cam_at_to(float speed, float x, float y, float z);
int boss3d_util_letterbox_to(float speed, unsigned int top, unsigned int bottom);
void boss3d_util_cam_follow(ObjSolid *obj, float distance, float height, unsigned short turn);
void boss3d_util_debug_cam(void);
void boss3d_util_debug_model(ObjSolid *obj, unsigned char controller);
Task *boss3d_util_knock_back(Task *task);
int boss3d_util_knock_back_main(Task *task);
void boss3d_util_tilt_yaw(Task *task, unsigned short yaw, unsigned short angle, unsigned short aim);
unsigned short boss3d_util_tilt_xz(Task *task, float x, float z, unsigned short angle,
                                   unsigned short aim);
void boss3d_util_tilt(Task *task, float x, float z, unsigned short angle, float aim_x, float aim_y,
                      float aim_z);
unsigned short boss3d_util_get_lean_angle(Task *task, unsigned short angle, float vel_x,
                                          float vel_z);
void boss3d_util_attach(Task *task, Task *base, float x, float y, float z);
void boss3d_util_attach_offset(Task *task, Task *base, float x, float y, float z);
void boss3d_util_move_x(Task *task);
void boss3d_util_move_y(Task *task);
void boss3d_util_move_z(Task *task);
void boss3d_util_move_head_x(Task *task);
void boss3d_util_move_head_y(Task *task);
void boss3d_util_move_head_z(Task *task);
void boss3d_util_move_xz(Task *task);
void boss3d_util_move_head_xz(Task *task);
void boss3d_util_move(Task *task);
void boss3d_util_move_head(Task *task);
void boss3d_util_model_move_y(ObjSolid *obj, float dy);
void boss3d_util_model_move_xz(ObjSolid *obj, float dx, float dz);
void boss3d_util_model_move(ObjSolid *obj, float dx, float dy, float dz);
int boss3d_util_move_x_to(Task *task, float target);
int boss3d_util_move_y_to(Task *task, float target);
int boss3d_util_move_z_to(Task *task, float target);
void boss3d_util_fall(Task *task, float dy);
void boss3d_util_fall_2(Task *task, float dy);
unsigned char boss3d_util_wander_x(Task *task, float low, float high, float step, float max);
unsigned char boss3d_util_wander_y(Task *task, float low, float high, float step, float max);
unsigned char boss3d_util_wander_z(Task *task, float low, float high, float step, float max);
unsigned char boss3d_util_swing_x(Task *task, float target, float step, float max);
unsigned char boss3d_util_swing_y(Task *task, float target, float step, float max);
unsigned char boss3d_util_stop_x(Task *task, float step);
unsigned char boss3d_util_stop_y(Task *task, float step);
unsigned char boss3d_util_stop_z(Task *task, float step);
unsigned char boss3d_util_stop(Task *task, float step);
unsigned char boss3d_util_stop_xz(Task *task, float step);
unsigned char boss3d_util_slow_down(float *value, float step);
int boss3d_util_light_color_to(unsigned char index, unsigned char step);
int boss3d_util_light_dir_to(unsigned char index, signed char step);
int boss3d_util_ambient_color_to(unsigned char index, unsigned char step);
void boss3d_util_clamp(float *value, float min, float max);
void boss3d_util_clamp_abs(float *value, float limit);
int boss3d_util_logo_create(Task *task, float scale, unsigned char pri, float x, float y, float z,
                            float floor, float speed);
void boss3d_util_logo_main(Task *task, ObjSolid *obj);
void boss3d_util_logo_idle(Task *task, ObjSolid *obj);
void boss3d_util_ryo_create(unsigned char kind, float x, float y, float z);
void boss3d_util_ryo_main(Task *task, ObjSolid *obj);

#endif  // BOSS3D_BOSS3D_UTIL_H
