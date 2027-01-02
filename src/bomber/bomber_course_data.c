/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_course_data.h"
#include "bomber/bomber.h"
#include "gfx/bomber_hill/bomber_hill.h"
#include "gfx/bomber_water/bomber_water.h"
#include "gfx/haikei_hangar/haikei_hangar.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_bomber_course_data_tiles_0[] = {
    (unsigned int)g_bomber_hill_dl_230,
    (unsigned int)g_bomber_hill_dl_710,
    (unsigned int)g_bomber_hill_dl_B50,
    (unsigned int)g_bomber_hill_dl_F00,
    (unsigned int)g_bomber_hill_dl_12B0,
    (unsigned int)g_bomber_hill_dl_1660,
    (unsigned int)g_bomber_hill_dl_1A10,
};

unsigned int g_bomber_course_data_tiles_1[] = { (unsigned int)g_bomber_water_dl };

unsigned int g_bomber_course_data_tiles_2[] = {
    (unsigned int)g_haikei_hangar_dl_280,
    (unsigned int)g_haikei_hangar_dl_810,
    (unsigned int)g_haikei_hangar_dl_FB0,
    (unsigned int)g_haikei_hangar_dl_1680,
    (unsigned int)g_haikei_hangar_dl_1B10,
    (unsigned int)g_haikei_hangar_dl_2050,
};

unsigned int *g_bomber_course_data_tiles[4] = {
    g_bomber_course_data_tiles_0,
    g_bomber_course_data_tiles_1,
    g_bomber_course_data_tiles_2,
    g_bomber_course_data_tiles_0,
};

signed char g_bomber_course_data_kinds_0[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, -1,
};

signed char g_bomber_course_data_kinds_1[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1,
};

signed char g_bomber_course_data_kinds_2[] = {
    0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 2, 0, 2, 0, 0, 0, 2, 0, 2, 0, 0, 2, 0, 0, 0, 0, 0, 2,
    0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 1, 0, 2, 0, 0, 0, 0, 0, 1, 2, 0, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 0, 2, 0, 2, 0, 0, 0, 0, 0, 1, 0, 2, 0, 4, 4, 4, 4, -1,
};

signed char *g_bomber_course_data_kinds[4] = {
    g_bomber_course_data_kinds_0,
    g_bomber_course_data_kinds_1,
    g_bomber_course_data_kinds_2,
    g_bomber_course_data_kinds_0,
};

unsigned char g_bomber_course_data_lengths[4] = { 107, 107, 107, 107 };

BomberGroundPoint g_bomber_course_data_flat[] = {
    { 500.0f, 0.0f, 0.0f },
};

BomberGroundPoint g_bomber_course_data_slope_1[] = {
    { 500.0f, 343.0f, 343.0f },
};

BomberGroundPoint g_bomber_course_data_slope_2[] = {
    { 150.0f, 0.0f, 0.0f },
    { 350.0f, -1.0f, -1.0f },
    { 500.0f, 0.0f, 0.0f },
};

BomberGroundPoint g_bomber_course_data_slope_3[] = {
    { 500.0f, 0.0f, 191.0f },
};

BomberGroundPoint g_bomber_course_data_slope_4[] = {
    { 500.0f, 191.0f, 343.0f },
};

BomberGroundPoint g_bomber_course_data_slope_5[] = {
    { 500.0f, 343.0f, 191.0f },
};

BomberGroundPoint g_bomber_course_data_slope_6[] = {
    { 500.0f, 191.0f, 0.0f },
};

BomberGroundPoint *g_bomber_course_data_ground_0[] = {
    g_bomber_course_data_flat,
    g_bomber_course_data_slope_2,
    g_bomber_course_data_slope_3,
    g_bomber_course_data_slope_4,
    g_bomber_course_data_slope_1,
    g_bomber_course_data_slope_5,
    g_bomber_course_data_slope_6,
};

BomberGroundPoint *g_bomber_course_data_ground_1[] = { g_bomber_course_data_flat, g_bomber_course_data_flat, g_bomber_course_data_flat };

BomberGroundPoint *g_bomber_course_data_ground_2[] = {
    g_bomber_course_data_flat,
    g_bomber_course_data_slope_2,
    g_bomber_course_data_flat,
    g_bomber_course_data_slope_2,
    g_bomber_course_data_flat,
    g_bomber_course_data_flat,
};

BomberGroundPoint **g_bomber_course_data_ground[4] = {
    g_bomber_course_data_ground_0,
    g_bomber_course_data_ground_1,
    g_bomber_course_data_ground_2,
    g_bomber_course_data_ground_0,
};
// clang-format on
