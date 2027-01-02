#ifndef DOUCHU_CAM_MODE_H
#define DOUCHU_CAM_MODE_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

void cam_mode_key_move(Task *task, AnimeCamera *key);
void cam_mode_update_view(AnimeCamera *key);
unsigned short cam_mode_key_shift_view(Task *task, AnimeCamera *key, Vec3f *move, Vec3f *offset,
                                       unsigned short unused);
int cam_mode_key_shift(Task *task, AnimeCamera *key, Vec3f *move, Vec3f *offset,
                       unsigned short unused);
signed char cam_mode_clip_to_cone(AnimeCamera *key, Vec3f *move);
unsigned short cam_mode_key_clamp_far(Task *task, AnimeCamera *key);
unsigned short cam_mode_key_clamp_near(Task *task, AnimeCamera *key);
unsigned short cam_mode_key_seek_dist(Task *task, AnimeCamera *key);
unsigned short cam_mode_key_clamp_min(Task *task, AnimeCamera *key);
void cam_mode_update_follow(Task *task, ObjSolid *obj);
void cam_mode_update_siro(Task *task, ObjSolid *obj);
void cam_mode_update_heikou(Task *task, ObjSolid *obj);
void cam_mode_update_tou(Task *task, ObjSolid *obj);
void cam_mode_update_g_tou(Task *task, ObjSolid *obj);
void cam_mode_update_kotei(Task *task, ObjSolid *obj);
void cam_mode_update_rail(Task *task, ObjSolid *obj);
void cam_mode_update_swim(Task *task, ObjSolid *obj);
void cam_mode_update_joy_cam(Task *task, ObjSolid *obj);
int cam_mode_joy_cam_settle(Task *task, AnimeCamera *key);
void cam_mode_move_to_point(Task *task, AnimeCamera *key, Vec3f *move);
void cam_mode_limit_pitch(Task *task, AnimeCamera *key);
unsigned char cam_mode_key_tou_angle(Task *task, AnimeCamera *key);
unsigned short cam_mode_get_point_angle(Task *task, AnimeCamera *key);
void cam_mode_turn_side_speed(Task *task, AnimeCamera *key, unsigned short dir, unsigned short step,
                              unsigned short limit);
unsigned short cam_mode_key_turn(Task *task, AnimeCamera *key);
void cam_mode_key_turn_blend(Task *task, AnimeCamera *key, unsigned short step,
                             unsigned short limit);
unsigned char cam_mode_key_turn_yaw(Task *task, AnimeCamera *key, unsigned short range,
                                    unsigned short step, unsigned short limit);
unsigned short cam_mode_get_next_pitch(Task *task, AnimeCamera *key, unsigned short step,
                                       unsigned short limit);
void cam_mode_key_pitch_follow(Task *task, AnimeCamera *key);
#ifdef JAPAN_0
void cam_mode_key_pitch(Task *task, AnimeCamera *key, unsigned short step, unsigned short limit);
#else
unsigned char cam_mode_key_pitch(Task *task, AnimeCamera *key, unsigned short step,
                                 unsigned short limit);
#endif
void cam_mode_key_take_copy(Task *task, AnimeCamera *key, AnimeCamera *from);
signed char cam_mode_check_wall(Task *task, AnimeCamera *key);

extern Vec3f g_cam_mode_view_dir;
extern Vec3f g_cam_mode_eye_offset;
extern float g_cam_mode_eye_dist;
extern float g_cam_mode_eye_ground_dist;
extern unsigned short g_cam_mode_eye_pitch;
extern unsigned short g_cam_mode_eye_yaw;
extern unsigned short g_cam_mode_point_yaw;
extern float g_cam_mode_point_dist;
extern unsigned short g_cam_mode_key_yaw;
extern unsigned short g_cam_mode_key_point_yaw;
extern float g_cam_mode_pl_move;
extern unsigned short g_cam_mode_no_wall_probe;

#endif  // DOUCHU_CAM_MODE_H
