#ifndef DOUCHU_PL_COL_H
#define DOUCHU_PL_COL_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/vram.h"

typedef enum GroundKind {
    WALL_EXIT_DOOR = 0x10,
    WALL_EXIT = 0x11,
    WALL_SHOP_TABLE = 0x30,
    GROUND_GRIPS = 0x81,
    GROUND_SLIPPERY = 0x8E,
    GROUND_BURNS = 0x92,
    GROUND_BURNS_2 = 0x93,
    GROUND_ROUGH = 0x94,
    GROUND_NO_SLIDE_NO_EDGE = 0x95,
    GROUND_SMOOTH = 0x99,
    GROUND_NO_SLIDE = 0x9A,
    GROUND_NORMAL = 0x9F
} GroundKind;

int pl_col_check(Task *task, Vec3f *pos, Vec3f *move);
int pl_col_step(Task *task, Vec3f *pos, Vec3f *move);
void pl_col_move_level_dir(Task *task, ObjSolid *obj, Vec3f *move, Vec3f *moved, Vec3f *dir);
float pl_col_probe_walls(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points,
                         Vec3f *moved);
void pl_col_probe_floor(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points,
                        Vec3f *down);
void pl_col_probe_ceiling(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *move, Vec3f *offset,
                          Vec3f *dir);
void PL_BURA(Task *task, ObjSolid *obj, Vec3f *pos, Vec3f *dir, Vec3f *points, Vec3f *down);
int pl_col_is_obj_at_point(float mode, float x, float y, float z);
ColHit pl_col_ray_vs_obj(float mode, float x, float y, float z, float dir_x, float dir_y,
                         float dir_z);

extern int g_pl_col_ledge_check_on;

#endif  // DOUCHU_PL_COL_H
