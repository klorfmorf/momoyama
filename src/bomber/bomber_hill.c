/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_hill.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"
#include "data/gfx/bomber_hill/bomber_hill.h"

void bomber_hill_init(Task *task, ObjSolid *obj)
{
    ObjSolid *tile;
    float z = 75.0f;
    unsigned char i = 6;

    do {
        tile = (ObjSolid *)obj_alloc_back(task, 2, 1);
        if (tile != NULL) {
            tile->header.pri = 8;
            tile->AModel = ANIME_MODEL(g_bomber_hill_dl);
            tile->init_glist = g_bomber_dl_model;
            tile->cull = 0;
            tile->tx = 110.0f;
            tile->ty = 3.0f;
            tile->tz = z;
            tile->rx = 0;
            tile->ry = 0;
            tile->rz = 0;
            tile->sx = 0.1f;
            tile->sy = 0.1f;
            tile->sz = 0.1f;
            tile->SegWave[0].file_id = FILE_BOMBER_HILL;
            tile->SegWave[1].file_id = 0;
            tile->SegWave[3].file_id = 0;
            tile->SegWave[4].file_id = 0;
            tile->SegWave[5].file_id = 0;
            wave_uty_set_solid_segments(tile);
        }

        z += 50.0;
    } while (--i);

    BOMBER_HILL_WORK(task)->distance = 3000000;
    BOMBER_HILL_WORK(task)->tile = 6;
    tsk_chg(bomber_hill_main);
}

void bomber_hill_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_HILL_WORK(task)->game;
    int step;
    int distance;
    unsigned short reached;
    Obj *last;

    if (game->flags & BOMBER_GAME_COURSE_MOVES) {
        step = game->speed;

        if (game->flags & BOMBER_GAME_FIXED_SPEED) {
            step = 24000;
        }

        distance = BOMBER_HILL_WORK(task)->distance + step;
        BOMBER_HILL_WORK(task)->distance = distance;

        reached = (float)(distance / 1000.0f * 0.1) / 50.0;
        if (BOMBER_HILL_WORK(task)->tile < reached) {
            BOMBER_HILL_WORK(task)->tile++;
            task->obj_tail = &obj->header;
            last = obj->header.next;
            task->obj_head = last;

            while (last->next != NULL) {
                last = last->next;
            }

            last->next = &obj->header;
            obj->header.next = NULL;
            obj->tz = reached * 50.0 + 25.0;
        }
    }
}
