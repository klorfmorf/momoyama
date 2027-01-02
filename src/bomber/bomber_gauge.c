/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_gauge.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "sys/anime.h"
#include "sys/tsk.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/bomber_gauge/bomber_gauge.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_bomber_gauge_oil_back_dl[] = {
    gsDPPipeSync(),
    gsDPSetEnvColor(0, 0, 0, 0x80),
    gsDPFillRectangle(32, 41, 103, 48),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 320, 240),
    gsSPEndDisplayList(),
};
// clang-format on

void bomber_gauge_init(Task *task, ObjSolid *obj)
{
    BomberGame *game;
    Obj *node;

    obj->init_glist = g_bomber_dl_gauge;
    obj->AModel = ANIME_MODEL(g_bomber_gauge_oil_back_dl);
    obj->cull = 0;

    game = BOMBER_GAUGE_WORK(task)->game;
    game->oil = 299 * 16;
    game->ryo = 20;

    init_sp_screen();
    BOMBER_GAUGE_WORK(task)->sheets[0] =
        yamamoto_alloc_tex(0x40, 0x20, 0x10, 0, g_bomber_gauge_tex_1, WAVE_BOMBER_GAUGE);
    BOMBER_GAUGE_WORK(task)->sheets[1] =
        yamamoto_alloc_tex(0x20, 0x20, 0x10, 0, g_bomber_gauge_tex_2, WAVE_BOMBER_GAUGE);
    BOMBER_GAUGE_WORK(task)->sprites = yamamoto_create_sp_screen(task, 10, 10);
    node = &obj->header;

    do {
        node->s_pri = 0;
        node = node->next;
    } while (node != NULL);

    tsk_chg_run(bomber_gauge_main);
}

void bomber_gauge_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_GAUGE_WORK(task)->game;
    int sprites;
    int sheets[2];
    unsigned short value;
    int x;
    int divisor;
    int digit;
    int sheet;
    int cell;

    obj->tx = game->camera.eye.x;
    obj->ty = game->camera.eye.y;
    obj->tz = game->camera.eye.z;
    sprites = BOMBER_GAUGE_WORK(task)->sprites;
    sheets[0] = BOMBER_GAUGE_WORK(task)->sheets[0];
    sheets[1] = BOMBER_GAUGE_WORK(task)->sheets[1];
    yamamoto_clear_sp_screen(sprites);

    value = game->oil;
    if (value) {
        value--;
        game->oil = value;

        value = (unsigned short)(value + 15) >> 4;
        if (value > 700) {
            value = 700;
        }
    }

    if (value) {
        write_sprite(sprites, 32, 42, value * 70 / 700 + 1, 5, sheets[1], 63, 27);
    }

    write_sprite(sprites, 24, 28, 16, 8, sheets[1], 8, 24);
    value = game->ryo;
    if (value > 9999) {
        value = 9999;
    }

    x = 40;
    divisor = 1000;

    do {
        digit = value / divisor;
        sheet = sheets[digit >= 8];
        cell = digit & 7;
        write_sprite(sprites, x, 24, 16, 16, sheet, (cell & 3) * 16, (cell >= 4) * 16);
        x += 16;
        value = value % divisor;
        divisor /= 10;
    } while (divisor != 0);

    write_sprite(sprites, 24, 41, 6, 7, sheets[1], 17, 17);
    write_sprite(sprites, 106, 41, 6, 7, sheets[1], 9, 17);
    write_sprite(sprites, 31, 40, 72, 10, sheets[1], 24, 16);
    write_sprite(sprites, 103, 40, 2, 10, sheets[1], 6, 16);
    yamamoto_finish_sp_screen(sprites);
}

void bomber_gauge_add_ryo(Task *task, unsigned short amount)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned short value = game->ryo + amount;

    if (value >= 10000) {
        value = 9999;
    }

    game->ryo = value;
}

void bomber_gauge_add_oil(Task *task, unsigned short amount)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    unsigned short value;

    amount *= 16;
    value = game->oil + amount;
    if (value > 9999 * 16) {
        value = 9999 * 16;
    }

    game->oil = value;
}
