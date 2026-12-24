#ifndef SYS_VRAM_WALL_H
#define SYS_VRAM_WALL_H

#include "common.h"
#include "sys/vram.h"

#define WALL_PUSH_DOWN(hit, dist) \
    (hit) -= (dist);              \
    if ((hit) > 0.0f) {           \
        (hit) = 0.0f;             \
    }
#define WALL_PUSH_UP(hit, dist) \
    (hit) += (dist);            \
    if ((hit) < 0.0f) {         \
        (hit) = 0.0f;           \
    }

ColHit vram_wall_check(float x, float y, float top, float z, float radius);
void vram_wall_add_push(float *max_a, float *min_a, float *max_b, float *min_b, ColHit *ray);

#endif  // SYS_VRAM_WALL_H
