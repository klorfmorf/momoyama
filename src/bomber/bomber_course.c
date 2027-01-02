/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_course.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_hill.h"
#include "bomber/bomber_util.h"
#include "bomber/bomber_water.h"
#include "sys/anime.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_course_side_inits[4] = {
    bomber_hill_init,
    bomber_water_init,
    NULL,
    bomber_hill_init,
};
// clang-format on

void bomber_course_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_COURSE_WORK(task)->game;
    unsigned char tile;
    float z;
    unsigned char count;
    unsigned int *models;
    unsigned char start;
    unsigned short wave;
    signed char *kinds;
    int kind;
    TaskFunc ground;
    Gwords *dl;
    Gfx *list;
    ObjSolid *node;

    z = game->scroll_z;
    start = tile = z / 50.0;
    z = start * 50.0;

    game->distance += 3500000;
    game->scroll_z += 350.0;
    game->tile = tile + 7;

    obj->cull = 0;
    obj->header.pri = 7;
    models = game->tile_models;
    wave = obj->SegWave[0].wave_no;
    kinds = game->tile_kinds;
    count = 7;

    do {
        z += 50.0;
        tile++;
        kind = kinds[tile];
        bomber_util_add_tile(task, models[kind], z, wave);
    } while (--count != 0);

    game->tile_models = models;
    ground = g_bomber_course_side_inits[g_sys->stage_nai_no];
    if (ground != NULL) {
        BOMBER_WORK(tsk_create_last(ground, 0))->game = game;
    }

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
        dl = BOMBER_COURSE_WORK(task)->dl;
        list = (Gfx *)((unsigned int)dl | ANIME_GLIST_COPY);
        node = obj;

        do {
            node->init_glist = list;
            node = (ObjSolid *)node->header.next;
        } while (node != NULL);

        gSPDisplayList(dl++, g_bomber_dl_course);
        gDPSetPrimColor(dl++, 0, 0, 13, 100, 184, 0);
        gSPEndDisplayList(dl);
    }

    game->speed = 24000;
    tsk_chg_run(bomber_course_main);
}

void bomber_course_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_COURSE_WORK(task)->game;
    int distance;
    int tile;
    unsigned int *models;
    Obj *node;
    signed char kind;
    float position;
    signed char *kinds;

    if (game->flags & BOMBER_GAME_COURSE_MOVES) {
        if (game->flags & BOMBER_GAME_FIXED_SPEED) {
            game->speed = 24000;
        }

        distance = game->distance + game->speed;
        game->distance = distance;
        position = distance / 1000.0f * 0.1;
        game->scroll_z = position;

        tile = (unsigned char)(position / 50.0);
        if (game->tile < tile) {
            game->tile++;
            models = game->tile_models;

            if (game->flags & BOMBER_GAME_BEFORE_GOAL) {
                kinds = game->tile_kinds;
                kind = kinds[tile];
                if (kind < 0) {
                    game->flags &= ~BOMBER_GAME_BEFORE_GOAL;
                    game->goal_z = tile * 500;
                    kind = 0;

                    if (g_sys->stage_nai_no == BOMBER_ROOM_HANGAR) {
                        BOMBER_COURSE_END_WORK(task)->countdown = 7;
                        kind = 4;
                        tsk_chg(bomber_course_end_tiles);
                    }
                }

                models += kind;
            }

            obj->AModel = *models + ANIME_KIND_MODEL;
            task->obj_tail = &obj->header;
            node = obj->header.next;
            task->obj_head = node;

            while (node->next != NULL) {
                node = node->next;
            }

            node->next = &obj->header;
            obj->header.next = NULL;
            obj->tz = tile * 50.0;
        }
    }
}

void bomber_course_end_tiles(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_COURSE_WORK(task)->game;
    int distance;
    int tile;
    unsigned int *models;
    Obj *node;
    signed char kind;
    float position;
    int count;

    if (game->flags & BOMBER_GAME_COURSE_MOVES) {
        if (game->flags & BOMBER_GAME_FIXED_SPEED) {
            game->speed = 24000;
        }

        distance = game->distance + game->speed;
        game->distance = distance;
        position = distance / 1000.0f * 0.1;
        game->scroll_z = position;

        tile = (unsigned char)(position / 50.0);
        if (game->tile < tile) {
            game->tile++;
            kind = 4;
            count = BOMBER_COURSE_END_WORK(task)->countdown - 1;
            BOMBER_COURSE_END_WORK(task)->countdown = count;

            if (count == 0) {
                kind = 5;
                tsk_chg(bomber_course_after_end);
            }

            models = game->tile_models + kind;
            obj->AModel = *models + ANIME_KIND_MODEL;
            task->obj_tail = &obj->header;
            node = obj->header.next;
            task->obj_head = node;

            while (node->next != NULL) {
                node = node->next;
            }

            node->next = &obj->header;
            obj->header.next = NULL;
            obj->tz = tile * 50.0;
        }
    }
}

void bomber_course_after_end(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_COURSE_WORK(task)->game;
    int distance;

    if (game->flags & BOMBER_GAME_COURSE_MOVES) {
        if (game->flags & BOMBER_GAME_FIXED_SPEED) {
            game->speed = 24000;
        }

        distance = game->distance + game->speed;
        game->distance = distance;
        game->scroll_z = distance / 1000.0f * 0.1;
    }
}
