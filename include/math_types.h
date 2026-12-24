#ifndef MATH_TYPES_H
#define MATH_TYPES_H

#include "common.h"

#define ABS(x)                    ((x) < 0 ? -(x) : (x))
#define ABSF(x)                   ((x) < 0.0f ? -(x) : (x))
#define SQ(x)                     ((x) * (x))
#define ROOT2                     1.41421356237309
#define ROOT3                     1.73205080756888
#define ABS_DIFF(a, b)            (((a) < (b)) ? -((a) - (b)) : ((a) - (b)))

#define ANGLE_FULL                1024
#define ANGLE_HALF                512
#define ANGLE_QUARTER             256
#define ANGLE_MASK                0x3FF
#define ANGLE_BILLBOARD           0x8000
#define ANGLE_NO_BILLBOARD(angle) ((angle) == ANGLE_BILLBOARD ? 0 : (angle))

#define ANGLE_DIST(a, b)          (((((a) - (b)) & ANGLE_HALF) ? ((b) - (a)) : ((a) - (b))) & ANGLE_MASK)
#define ANGLE_NONE                0x400

typedef struct Vec3f {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
} Vec3f;  // size = 0xC

#define VEC3F_SET(v, vx, vy, vz) \
    (v).x = (vx);                \
    (v).y = (vy);                \
    (v).z = (vz)

float _nsqrtf(float x);
float __sinf(float x);
float __cosf(float x);

#endif  // MATH_TYPES_H
