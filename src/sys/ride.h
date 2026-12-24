#ifndef SYS_RIDE_H
#define SYS_RIDE_H

#include "common.h"
#include "sys/vram.h"

void ride_cast(ColHit *ray, unsigned char nearest, float length);
unsigned short ride_is_inside(float x, float y, float z);

#endif  // SYS_RIDE_H
