#ifndef BOMBER_BOMBER_HIT_H
#define BOMBER_BOMBER_HIT_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "bomber/bomber.h"

#define BOMBER_SHAPE_PLACE(actor, model, place_x, place_y, place_z, scale, rot, offset) \
    model = (ObjSolid *)(actor)->obj_head;                                              \
    place_x = model->tx * 10.0;                                                         \
    place_y = model->ty * 10.0;                                                         \
    place_z = model->tz * 10.0;                                                         \
    scale[0] = model->sx * 10.0;                                                        \
    scale[1] = model->sy * 10.0;                                                        \
    scale[2] = model->sz * 10.0;                                                        \
    rot[0] = model->rx;                                                                 \
    rot[1] = model->ry;                                                                 \
    rot[2] = model->rz;                                                                 \
    offset[0] = BOMBER_WORK(actor)->hit.offset[0];                                      \
    offset[1] = BOMBER_WORK(actor)->hit.offset[1];                                      \
    offset[2] = BOMBER_WORK(actor)->hit.offset[2];                                      \
    if (offset[0] + offset[1] + offset[2] != 0.0f) {                                    \
        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]); \
        place_x += offset[0];                                                           \
        place_y += offset[1];                                                           \
        place_z += offset[2];                                                           \
    }

#define BOMBER_SHAPE_TURN(actor, rot, offset)                                           \
    offset[0] = BOMBER_WORK(actor)->hit.dir[0];                                         \
    offset[1] = BOMBER_WORK(actor)->hit.dir[1];                                         \
    offset[2] = BOMBER_WORK(actor)->hit.dir[2];                                         \
    if (offset[0] + offset[1] + offset[2] != 0.0f) {                                    \
        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]); \
        math_normalize((Vec3f *)offset);                                                \
        math_tilt_rotation(rot, (Vec3f *)offset, 0, 0, 0);                              \
    }

void bomber_hit_main(Task *task, ObjSolid *obj);
void bomber_hit_ene(BomberGame *game, Task *target, Task **list, unsigned char count,
                    unsigned char shapes);
void bomber_hit_bigs(BomberGame *game, Task *target, Task **list, unsigned char count,
                     unsigned char shapes);
void bomber_hit_shots(BomberGame *game, Task **list, unsigned char count);
void bomber_hit_pl(BomberGame *game, Task *task);
unsigned char bomber_hit_pt_pt(Task *a, Task *b);
unsigned char bomber_hit_sweep_pt_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                     float *by, float *bz, float range);
unsigned char bomber_hit_pt_seg(Task *a, Task *b);
unsigned char bomber_hit_sweep_pt_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float range);
unsigned char bomber_hit_pt_box(Task *a, Task *b);
unsigned char bomber_hit_sweep_pt_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float *a_size, float *b_size);
unsigned char bomber_hit_seg_pt(Task *a, Task *b);
unsigned char bomber_hit_sweep_seg_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float range);
unsigned char bomber_hit_seg_seg(Task *a, Task *b);
unsigned char bomber_hit_sweep_seg_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float range);
unsigned char bomber_hit_seg_box(Task *a, Task *b);
unsigned char bomber_hit_sweep_seg_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size);
unsigned char bomber_hit_box_pt(Task *a, Task *b);
unsigned char bomber_hit_sweep_box_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float *a_size, float *b_size);
unsigned char bomber_hit_box_seg(Task *a, Task *b);
unsigned char bomber_hit_sweep_box_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size);
unsigned char bomber_hit_box_box(Task *a, Task *b);
unsigned char bomber_hit_sweep_box_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size);
void bomber_hit_set_shape(Task *task, signed char mode, float size_x, float size_y, float size_z,
                          float offset_x, float offset_y, float offset_z, float dir_x, float dir_y,
                          float dir_z);

#endif  // BOMBER_BOMBER_HIT_H
