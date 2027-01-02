/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_lights.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
BomberAmbient g_bomber_lights_ambient_1 = { { 0x60, 0x60, 0x60, 1 } };

BomberAmbient g_bomber_lights_ambient_2 = { { 0x60, 0x60, 0x60, 1 } };

BomberAmbient g_bomber_lights_ambient_3 = { { 0x40, 0x40, 0x40, 1 } };

BomberAmbient *g_bomber_lights_ambients[4] = {
    &g_bomber_lights_ambient_1,
    &g_bomber_lights_ambient_2,
    &g_bomber_lights_ambient_3,
    &g_bomber_lights_ambient_1,
};

BomberLight g_bomber_lights_1[1] = {
    { { -15, 125, -15 }, { 0xFF, 0x90, 0x40 } },
};

BomberLight g_bomber_lights_2[1] = {
    { { -15, 125, -15 }, { 0xFF, 0xFF, 0xFF } },
};

BomberLight g_bomber_lights_3[2] = {
    { { -15, 125, -15 }, { 0xFF, 0xFF, 0xFF } },
    { { -54, -16, -112 }, { 0x80, 0x80, 0xA0 } },
};

BomberLight *g_bomber_lights[4] = {
    g_bomber_lights_1,
    g_bomber_lights_2,
    g_bomber_lights_3,
    g_bomber_lights_1,
};

unsigned char g_bomber_lights_light_counts[4] = { 1, 1, 2, 1 };

Gfx *g_bomber_lights_fog_dls[4] = {
    g_bomber_dl_fog_1,
    g_bomber_dl_fog_2,
    g_bomber_dl_fog_3,
    g_bomber_dl_fog_1,
};

short g_bomber_lights_pulse_periods[4] = { 4, 8, 12, 16 };
// clang-format on

void bomber_lights_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    ObjSolid *node;
    BomberAmbient *ambient;
    BomberLight *light;
    unsigned char room;
    unsigned char count;

    game->light_bits = 0;
    room = g_sys->stage_nai_no;
    ambient = g_bomber_lights_ambients[room];

    node = (ObjSolid *)obj_alloc_back(task, 2, 1);
    if (node != NULL) {
        game->ambient = *ambient;
        node->AModel = (unsigned int)&game->ambient + ANIME_KIND_AMBIENT;
        node->init_glist = g_bomber_lights_fog_dls[room];
        node->header.pri = 0;
    }

    count = g_bomber_lights_light_counts[room];
    light = g_bomber_lights[room];
    BOMBER_LIGHTS_WORK(task)->ambient = ambient;
    BOMBER_LIGHTS_WORK(task)->light_count = count;
    BOMBER_LIGHTS_WORK(task)->lights = light;

    while (count != 0) {
        bomber_util_add_light(task, light);
        light++;
        count--;
    }

    if (g_sys->stage_nai_no == BOMBER_ROOM_HANGAR) {
        BOMBER_LIGHTS_WORK(task)->phase = 0;
        BOMBER_LIGHTS_WORK(task)->timer = 4;
        tsk_chg(bomber_lights_main);
    } else {
        tsk_chg(bomber_lights_idle);
    }
}

void bomber_lights_idle(Task *task, ObjSolid *obj) {}

void bomber_lights_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    BomberAmbient *ambient;
    unsigned char value;
    BomberLight *light;

    short level;
    short period;
    unsigned char count;

    BOMBER_LIGHTS_WORK(task)->timer--;

    if (BOMBER_LIGHTS_WORK(task)->timer < 0) {
        BOMBER_LIGHTS_WORK(task)->phase = (BOMBER_LIGHTS_WORK(task)->phase + 1) & 3;
        BOMBER_LIGHTS_WORK(task)->timer =
            g_bomber_lights_pulse_periods[BOMBER_LIGHTS_WORK(task)->phase];
    }

    if (BOMBER_LIGHTS_WORK(task)->phase & 1) {
        period = g_bomber_lights_pulse_periods[BOMBER_LIGHTS_WORK(task)->phase];
        level = BOMBER_LIGHTS_WORK(task)->timer;

        if (BOMBER_LIGHTS_WORK(task)->phase == 1) {
            level = 8 - level;
        }

        ambient = BOMBER_LIGHTS_WORK(task)->ambient;
        value = ambient->color[1];
        game->ambient.color[1] = bomber_util_get_faded(value, level, period, 0);
        value = ambient->color[2];
        game->ambient.color[2] = bomber_util_get_faded(value, level, period, 0);
        count = BOMBER_LIGHTS_WORK(task)->light_count;
        light = BOMBER_LIGHTS_WORK(task)->lights;
        light += count;

        while (count != 0) {
            count--;
            light--;
            value = light->color[1];
            game->lights[count].color[1] = bomber_util_get_faded(value, level, period, 1);
            value = light->color[2];
            game->lights[count].color[2] = bomber_util_get_faded(value, level, period, 1);
        }
    }
}
