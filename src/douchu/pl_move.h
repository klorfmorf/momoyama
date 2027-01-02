#ifndef DOUCHU_PL_MOVE_H
#define DOUCHU_PL_MOVE_H

#include "common.h"
#include "math_types.h"
#include "task.h"

int pl_move_update(Task *task, float max_speed, float speed);
int pl_move_apply(Task *task);
unsigned short pl_move_walk(Task *task, float max_speed, float speed);
int pl_move_read_stick(Task *task, float speed);
int pl_move_by_view(Task *task, float *move, float dir_x, float dir_y, float speed);
int pl_move_stick_heading(Task *task, float *move, Vec3f *up, Vec3f *view, Vec3f *front,
                          float dir_x, float dir_y, float speed);
unsigned short pl_move_swim_steer(Task *task, float *vel);
unsigned short pl_move_find_floor(Task *task, Vec3f *out, Vec3f *move);
unsigned char pl_move_place_shadow(Task *task);
int pl_move_get_dir_to_point(Task *task, float x, float y, float z);
unsigned short pl_move_get_angle_to_point(Task *task, float x, float y, float z, float *sin_out,
                                          float *cos_out);
void pl_move_steer_to_point(Task *task, float x, float y, float z, float magnitude);
float pl_move_walk_to_point(Task *task, float x, float y, float z, float speed);

extern unsigned short g_pl_move_ground_kind;
extern unsigned short g_pl_move_water_kind;
extern unsigned char g_pl_move_water_hit;
extern float g_pl_move_plane_normal_x;
extern float g_pl_move_plane_normal_y;
extern float g_pl_move_plane_normal_z;
extern float g_pl_move_plane_point_x;
extern float g_pl_move_plane_point_y;
extern float g_pl_move_plane_point_z;
extern unsigned short g_pl_move_ledge_kind;
extern float g_pl_move_water_normal_x;
extern float g_pl_move_water_normal_y;
extern float g_pl_move_water_normal_z;
extern float g_pl_move_water_height;
extern Vec3f g_pl_move_ground_normal;
extern Task *g_pl_move_water_task;
extern unsigned short g_pl_move_wall_obj_kind;
extern unsigned short g_pl_move_wall_kind;
extern ObjSolid *g_pl_move_wall_model;
extern Task *g_pl_move_wall_task;
extern float g_pl_move_wall_normal_x;
extern float g_pl_move_wall_normal_y;
extern float g_pl_move_wall_normal_z;
extern ObjSolid *g_pl_move_ground_model;
extern Task *g_pl_move_ground_task;
extern Vec3f g_pl_move_ground_point;
extern ObjSolid *g_pl_move_ledge_model;
extern unsigned char g_pl_move_steer_mode;
extern Vec3f g_pl_move_head_move;

#endif  // DOUCHU_PL_MOVE_H
