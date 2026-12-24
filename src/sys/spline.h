#ifndef SYS_SPLINE_H
#define SYS_SPLINE_H

#include "common.h"
#include "math_types.h"

typedef enum SplineType { SPLINE_LINEAR = 0, SPLINE_CARDINAL = 1 } SplineType;

typedef struct SplinePath {
    /* 0x00 */ unsigned char type;
    /* 0x02 */ short count;
    /* 0x04 */ float tension;
    /* 0x08 */ Vec3f *points;
} SplinePath;  // size = 0xC

void spline_eval_cardinal(Vec3f *out, Vec3f *points, float tension, float t);
void spline_get_pos(Vec3f *out, SplinePath *path, float t);

#endif  // SYS_SPLINE_H
