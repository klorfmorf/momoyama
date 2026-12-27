#ifndef PAUSE_ATLAS_PLACE_H
#define PAUSE_ATLAS_PLACE_H

#include "common.h"
#include "bomber/bomber.h"
#include "sys/yamamoto.h"

typedef struct AtlasPlace {
    /* 0x00 */ signed char entry_point;
    /* 0x01 */ signed char point;
#if defined(JAPAN_0) || defined(JAPAN_1)
    FontChar name[10];
#else
    /* 0x04 */ FontChar *name;
#endif
} AtlasPlace;  // size = 0x8, JP 0x16

FontChar *atlas_place_get_name(int place);
unsigned char atlas_place_get_entry_point(int place);
int atlas_place_get_pos(int place, int unused, float *x, float *y, float *z);
int atlas_place_get_pos_any(int place, int unused, float *x, float *y, float *z);
void atlas_place_get_stage_pos(int stage, float stage_x, float stage_y, float *x, float *y,
                               float *z);

#endif  // PAUSE_ATLAS_PLACE_H
