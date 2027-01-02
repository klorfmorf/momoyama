/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_water.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/bomber_water/bomber_water.h"

// clang-format off

// <<<<< data >>>>>
void (*g_bomber_water_pulse_steps[])(Task *) = {
    bomber_water_brighten,
    bomber_water_darken,
};
// clang-format on

void bomber_water_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WATER_WORK(task)->game;
    ObjSolid *tile;
    float z;
    unsigned char i;

    game->water_y = 30.0f;
    z = 0.0f;
    i = 8;

    do {
        tile = (ObjSolid *)obj_alloc_back(task, 2, 1);
        if (tile != NULL) {
            tile->header.pri = 9;
            tile->AModel = ANIME_MODEL(g_bomber_water_dl);
            tile->cull = 0;
            tile->tx = 0.0f;
            tile->ty = 3.0f;
            tile->tz = z;
            tile->rx = 0;
            tile->ry = 0;
            tile->rz = 0;
            tile->sx = 0.3f;
            tile->sy = 0.1f;
            tile->sz = 0.1f;
            tile->SegWave[0].file_id = FILE_BOMBER_WATER;
            tile->SegWave[1].file_id = 0;
            tile->SegWave[3].file_id = 0;
            tile->SegWave[4].file_id = 0;
            tile->SegWave[5].file_id = 0;
            wave_uty_set_solid_segments(tile);
        }

        z += 50.0;
    } while (--i);

    BOMBER_WATER_WORK(task)->tile = 7;
    BOMBER_WATER_WORK(task)->state = 0;
    BOMBER_WATER_WORK(task)->s0 = 0;
    BOMBER_WATER_WORK(task)->t0 = 0;
    BOMBER_WATER_WORK(task)->s1 = 0x1A0;
    BOMBER_WATER_WORK(task)->t1 = 0x3A0;
    BOMBER_WATER_WORK(task)->speed = 0;
    BOMBER_WATER_WORK(task)->accel = 8;
    BOMBER_WATER_WORK(task)->prim = 0x300;
    BOMBER_WATER_WORK(task)->env_alpha = 0xA0;
    BOMBER_WATER_WORK(task)->dl = amem_alloc(g_sys->memory_blocks, 16 * sizeof(Gfx));

    bomber_water_set_scroll(task);
    tsk_chg(bomber_water_main);
}

void bomber_water_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WATER_WORK(task)->game;
    unsigned char reached;
    Obj *last;
    int pos;

    g_bomber_water_pulse_steps[BOMBER_WATER_WORK(task)->state](task);

    if (game->flags & BOMBER_GAME_COURSE_MOVES) {
        reached = game->tile;
        if (BOMBER_WATER_WORK(task)->tile < reached) {
            BOMBER_WATER_WORK(task)->tile++;
            task->obj_tail = &obj->header;
            last = obj->header.next;
            task->obj_head = last;

            while (last->next != NULL) {
                last = last->next;
            }

            last->next = &obj->header;
            obj->header.next = NULL;
            obj->tz = reached * 50.0;
        }
    }

    pos = BOMBER_WATER_WORK(task)->s0 + 8;
    BOMBER_WATER_WORK(task)->s0 = pos & 0x7FF;
    pos = BOMBER_WATER_WORK(task)->t0 + 8;
    BOMBER_WATER_WORK(task)->t0 = pos & 0x3FF;
    pos = BOMBER_WATER_WORK(task)->s1 - 8;
    BOMBER_WATER_WORK(task)->s1 = pos & 0x7FF;
    pos = BOMBER_WATER_WORK(task)->t1 + 8;
    BOMBER_WATER_WORK(task)->t1 = pos & 0x3FF;
    bomber_water_set_scroll(task);
}

void bomber_water_brighten(Task *task)
{
    unsigned short prim = BOMBER_WATER_WORK(task)->prim;

    prim += BOMBER_WATER_WORK(task)->speed;
    BOMBER_WATER_WORK(task)->prim = prim;

    if ((unsigned int)(prim - 0x420) <= 0xBE0 - 0x420) {
        BOMBER_WATER_WORK(task)->state = 1;
    } else {
        BOMBER_WATER_WORK(task)->speed += BOMBER_WATER_WORK(task)->accel;
    }
}

void bomber_water_darken(Task *task)
{
    unsigned short prim = BOMBER_WATER_WORK(task)->prim;
    signed char accel;

    prim += BOMBER_WATER_WORK(task)->speed;
    BOMBER_WATER_WORK(task)->prim = prim;

    if ((unsigned int)(prim - 0x420) > 0xBE0 - 0x420) {
        BOMBER_WATER_WORK(task)->state = 0;
        accel = -BOMBER_WATER_WORK(task)->accel;
        BOMBER_WATER_WORK(task)->accel = accel;
        BOMBER_WATER_WORK(task)->speed += accel;
    }
}

void bomber_water_set_scroll(Task *task)
{
    unsigned int s0;
    unsigned int t0;
    unsigned int s1;
    unsigned int t1;
    unsigned short prim;
    Gfx *dl;
    Obj *obj;

    s0 = BOMBER_WATER_WORK(task)->s0;
    t0 = BOMBER_WATER_WORK(task)->t0;
    s1 = BOMBER_WATER_WORK(task)->s1;
    t1 = BOMBER_WATER_WORK(task)->t1;
    prim = BOMBER_WATER_WORK(task)->prim;
    dl = BOMBER_WATER_WORK(task)->dl;
    s0 = (unsigned int)(s0 << 2) >> 5;
    t0 = (unsigned int)(t0 << 2) >> 5;
    s1 = (unsigned int)(s1 << 2) >> 5;
    t1 = (unsigned int)(t1 << 2) >> 5;
    prim = (unsigned char)(prim >> 4);

    gSPDisplayList(dl++, g_bomber_dl_water);
    gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, prim);
    gDPSetEnvColor(dl++, 0, 0, 0, BOMBER_WATER_WORK(task)->env_alpha);
    gSPTexture(dl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureLOD(dl++, G_TL_TILE);

    BOMBER_WATER_LOAD_TILES(dl, g_bomber_water_tex_1, s0, t0, s1, t1);
    gSPEndDisplayList(dl);
    obj = task->obj_head;

    do {
        ((ObjSolid *)obj)->init_glist = (Gfx *)((unsigned int)BOMBER_WATER_WORK(task)->dl
                                                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        obj = obj->next;
    } while (obj->next != NULL);
}
