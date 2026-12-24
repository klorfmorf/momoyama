#ifndef SYS_RIDE_WALL_H
#define SYS_RIDE_WALL_H

#include "common.h"
#include "sys/vram.h"

ColHit ride_wall_check(float x, float y, float top, float z, float radius);
void ride_wall_cast(ColHit *ray, float x, float y, float z, float dir_x, float dir_y, float dir_z,
                    float length);

#endif  // SYS_RIDE_WALL_H
