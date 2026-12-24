#ifndef SYS_TRIG_H
#define SYS_TRIG_H

#include "common.h"

unsigned short trig_lookup_atan(unsigned int idx);
unsigned short trig_atan2f(float y, float x);
float trig_sinf(unsigned short angle);
float trig_cosf(unsigned short angle);
float trig_sincosf(unsigned short angle, float *cos);
float trig_tanf(unsigned short angle);
float trig_sin(unsigned short angle);
float trig_cos(unsigned short angle);
float trig_sincos(unsigned short angle, float *cos);
float trig_tan(unsigned short angle);
unsigned short trig_atan2(float y, float x);
float fasin(float x);

#endif  // SYS_TRIG_H
