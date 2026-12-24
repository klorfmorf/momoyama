#ifndef SYS_VRAM_H
#define SYS_VRAM_H

#include "common.h"
#include "math_types.h"
#include "task.h"

#define COL_HIT              0x7FFF
#define COL_ERROR            2

#define COL_NODE_INDEX(node) ((unsigned short)(node).x)
#define COL_NODE_GROUP(node) ((node).y)
#define COL_NODE_BACK(node)  ((node).y)
#define COL_NODE_FRONT(node) ((node).z)
#define COL_LIST_END         0xFFFF

typedef struct ColPlane {
    /* 0x00 */ Vec3f normal;
    /* 0x0C */ float distance;
    /* 0x10 */ unsigned char type;
} ColPlane;  // size = 0x14

typedef struct ColTree {
    /* 0x00 */ unsigned short next_tree;
    /* 0x02 */ short type;
    /* 0x04 */ short scale;
    /* 0x06 */ short box_max_x;
    /* 0x08 */ short box_max_y;
    /* 0x0A */ short box_max_z;
    /* 0x0C */ short box_min_x;
    /* 0x0E */ short box_min_y;
    /* 0x10 */ short box_min_z;
} ColTree;  // size = 0x12

typedef struct ColNode {
    /* 0x00 */ short x;
    /* 0x02 */ short y;
    /* 0x04 */ short z;
} ColNode;  // size = 0x6

typedef struct ColHead {
    /* 0x00 */ short unk_0;
    /* 0x02 */ short unk_2;
    /* 0x04 */ short range;
} ColHead;  // size = 0x6

typedef struct ColEntry {
    /* 0x00 */ ColNode *tree;
    /* 0x04 */ ColPlane *planes;
} ColEntry;  // size = 0x8

typedef struct ColHit {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ float move_x;
    /* 0x10 */ float move_y;
    /* 0x14 */ float move_z;
    /* 0x18 */ float hit_x;
    /* 0x1C */ float ans_y;
    /* 0x20 */ float hit_z;
    /* 0x24 */ Vec3f normal;
    /* 0x30 */ float plane_dist;
    /* 0x34 */ signed char plane_type;
    /* 0x36 */ unsigned short group;
    /* 0x38 */ short result;
    /* 0x3C */ float dist_sq;
    /* 0x40 */ ObjSolid *solid;
    /* 0x44 */ Task *obj;
} ColHit;  // size = 0x48

typedef struct ColStage {
    /* 0x00 */ ColPlane *planes;
    /* 0x04 */ ColNode *obj;
} ColStage;  // size = 0x8

float vram_cast_task(ColHit *hit, Task *task, unsigned char nearest, float length);
unsigned short vram_is_inside_task(float x, float y, float z, Task *task);
void vram_cast_model(float x, float y, float z, float move_x, float move_y, float move_z,
                     float scale, ColPlane *planes, ColNode *nodes, ColHit *hit);
void vram_cast_model_ray(float x, float y, float z, float move_x, float move_y, float move_z,
                         float scale, ColPlane *mesh_planes, ColNode *mesh_nodes, ColHit *ray);
void vram_cast_model_vertical(float x, float y, float z, float move_y, float scale,
                              ColPlane *mesh_planes, ColNode *mesh_nodes, ColHit *ray);
ColHit vram_cast_stage(float x, float y, float z, float move_x, float move_y, float move_z);
ColHit vram_cast_stage_ray(float x, float y, float z, float dir_x, float dir_y, float dir_z);
ColHit vram_cast_stage_vertical(float x, float y, float z, float dir_y);
unsigned short vram_is_inside(float x, float y, float z);
unsigned short vram_is_inside_model(float origin_x, float origin_y, float origin_z, float scale,
                                    void *mesh_planes, void *mesh_nodes);
unsigned short vram_is_inside_stage(float origin_x, float origin_y, float origin_z);
ColHit vram_cast(float x, float y, float z, float move_x, float move_y, float move_z);
ColHit vram_find_ground(float x, float y, float z);
ColHit vram_find_ground_within(float x, float y, float z, unsigned short length);
void vram_cast_boss_stage(ColHit *ray, Task *task);

extern ColPlane *g_vram_planes;
extern ColNode *g_vram_nodes;

#endif  // SYS_VRAM_H
