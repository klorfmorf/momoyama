/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_course_data.h"
#include "bomber/bomber.h"
#include "data/gfx/bomber_hill/bomber_hill.h"
#include "data/gfx/bomber_water/bomber_water.h"
#include "data/gfx/haikei_hangar/haikei_hangar.h"

// clang-format off

// <<<<< data >>>>>
static unsigned int tiles_0[] = {
    (unsigned int)g_bomber_hill_dl_230, (unsigned int)g_bomber_hill_dl_710,
    (unsigned int)g_bomber_hill_dl_B50, (unsigned int)g_bomber_hill_dl_F00,
    (unsigned int)g_bomber_hill_dl_12B0, (unsigned int)g_bomber_hill_dl_1660,
    (unsigned int)g_bomber_hill_dl_1A10,
};

static unsigned int tiles_1[] = { (unsigned int)g_bomber_water_dl };

static unsigned int tiles_2[] = {
    (unsigned int)g_haikei_hangar_dl_280, (unsigned int)g_haikei_hangar_dl_810,
    (unsigned int)g_haikei_hangar_dl_FB0, (unsigned int)g_haikei_hangar_dl_1680,
    (unsigned int)g_haikei_hangar_dl_1B10, (unsigned int)g_haikei_hangar_dl_2050,
};

unsigned int *g_bomber_course_data_tiles[4] = {
    tiles_0, tiles_1, tiles_2, tiles_0,
};

static signed char kinds_0[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, -1,
};

static signed char kinds_1[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1,
};

static signed char kinds_2[] = {
    0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 1, 2, 0, 2, 0, 0, 0, 2, 0, 2, 0, 0, 2, 0, 0, 0, 0, 0, 2,
    0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 1, 0, 2, 0, 0, 0, 0, 0, 1, 2, 0, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 0, 2, 0, 2, 0, 0, 0, 0, 0, 1, 0, 2, 0, 4, 4, 4, 4, -1,
};

signed char *g_bomber_course_data_kinds[4] = {
    kinds_0, kinds_1, kinds_2, kinds_0,
};

unsigned char g_bomber_course_data_lengths[4] = { 107, 107, 107, 107 };

static BomberGroundPoint flat[] = {
    { 500.0f, 0.0f, 0.0f },
};

static BomberGroundPoint slope_1[] = {
    { 500.0f, 343.0f, 343.0f },
};

static BomberGroundPoint slope_2[] = {
    { 150.0f, 0.0f, 0.0f },
    { 350.0f, -1.0f, -1.0f },
    { 500.0f, 0.0f, 0.0f },
};

static BomberGroundPoint slope_3[] = {
    { 500.0f, 0.0f, 191.0f },
};

static BomberGroundPoint slope_4[] = {
    { 500.0f, 191.0f, 343.0f },
};

static BomberGroundPoint slope_5[] = {
    { 500.0f, 343.0f, 191.0f },
};

static BomberGroundPoint slope_6[] = {
    { 500.0f, 191.0f, 0.0f },
};

static BomberGroundPoint *ground_0[] = {
    flat, slope_2, slope_3, slope_4, slope_1,
    slope_5, slope_6,
};

static BomberGroundPoint *ground_1[] = { flat, flat, flat };

static BomberGroundPoint *ground_2[] = {
    flat, slope_2, flat, slope_2, flat,
    flat,
};

BomberGroundPoint **g_bomber_course_data_ground[4] = {
    ground_0, ground_1, ground_2, ground_0,
};
// clang-format on
