#ifndef SYS_XVRAM_H
#define SYS_XVRAM_H

#include "common.h"
#include "math_types.h"
#include "sys/vram.h"

#define XVRAM_STEP(step, move, dir, t, minimum)     \
    move = ABS(step = (dir) * (t));                 \
    if (move < 0.001 && (dir) != 0.0) {             \
        step = (step >= 0.0) ? 0.001f : -(minimum); \
    }

ColHit xvram_cast_stage(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                        float length);
ColHit xvram_cast_stage_vertical(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                 float length);
ColHit xvram_cast_stage_horizontal(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                   float length);
ColHit xvram_cast_stage_ray(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                            float length);
ColHit xvram_cast(float x, float y, float z, float dir_x, float dir_y, float dir_z, float length);
void xvram_cast_model(float x, float y, float z, float dir_x, float dir_y, float dir_z, float scale,
                      void *planes, ColHead *obj, ColHit *ray, float length);
void xvram_cast_model_ray(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                          float scale, ColPlane *mesh_planes, ColHead *mesh_nodes, ColHit *ray,
                          float length);
void xvram_cast_model_horizontal(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                 float scale, ColPlane *mesh_planes, ColHead *mesh_nodes,
                                 ColHit *ray, float length);
void xvram_cast_model_vertical(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                               float scale, ColPlane *mesh_planes, ColHead *mesh_nodes, ColHit *ray,
                               float length);

#endif  // SYS_XVRAM_H
