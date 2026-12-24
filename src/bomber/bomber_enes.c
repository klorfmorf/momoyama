/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_enes.h"
#include "bomber/bomber.h"
#include "bomber/bomber_ene_data.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
static BomberSpawn *spawns[4] = { g_bomber_ene_data_spawns_1, g_bomber_ene_data_spawns_2,
                                               g_bomber_ene_data_spawns_3, g_bomber_ene_data_spawns_1 };
// clang-format on

void bomber_enes_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_SPAWNER_WORK(task)->game;
    float start = game->distance / 1000.0f;
    unsigned char room = g_sys->stage_nai_no;
    BomberSpawn *spawn = spawns[room];

    start -= 3500.0f;

    while (spawn->kind >= 0 && spawn->z < start) {
        spawn++;
    }

    BOMBER_SPAWNER_WORK(task)->spawn = spawn;
    BOMBER_SPAWNER_WORK(task)->file_id = g_bomber_util_files[room][4];
    tsk_chg_run(bomber_enes_main);
}

void bomber_enes_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_SPAWNER_WORK(task)->game;
    BomberSpawn *spawn = BOMBER_SPAWNER_WORK(task)->spawn;
    unsigned short file_id = BOMBER_SPAWNER_WORK(task)->file_id;
    unsigned char count = game->ene_count;
    unsigned char i = count;
    Task **list = game->enes;
    float distance;
    Task *actor;
    float y;
    float z;

    while (i != 0) {
        i--;
        actor = list[i];
        BOMBER_WORK(actor)->last.x = BOMBER_WORK(actor)->x;
    }

    distance = game->distance / 1000.0f;
    while (spawn->kind >= 0 && spawn->z <= distance) {
        actor = tsk_create_model_last(g_bomber_ene_data_kinds[spawn->kind], 0, NULL, 0.0f, 0.0f,
                                      0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, file_id, 0);
        if (actor != NULL) {
            game->enes[count] = actor;
            count++;
            BOMBER_WORK(actor)->sub_step = spawn->variant;
            BOMBER_WORK(actor)->x = spawn->x;
            z = spawn->z;
            y = spawn->y;
            y += bomber_util_get_ground_y(z, 0.0f);

            BOMBER_WORK(actor)->z = z;
            BOMBER_WORK(actor)->flags = 0;
            BOMBER_WORK(actor)->state = 0;
            BOMBER_WORK(actor)->y = y;
            BOMBER_WORK(actor)->step = 0;
            BOMBER_WORK(actor)->game = game;

            bomber_util_place_models(actor);
            BOMBER_WORK(actor)->hit.flags = 0;
            BOMBER_WORK(actor)->hit.id = game->next_hit_id;
            game->next_hit_id++;

            BOMBER_WORK(actor)->hit.size[0] = 0.0f;
            BOMBER_WORK(actor)->hit.size[1] = 0.0f;
            BOMBER_WORK(actor)->hit.size[2] = 0.0f;
            BOMBER_WORK(actor)->hit.offset[0] = 0.0f;
            BOMBER_WORK(actor)->hit.offset[1] = 0.0f;
            BOMBER_WORK(actor)->hit.offset[2] = 0.0f;
            BOMBER_WORK(actor)->hit.dir[0] = 0.0f;
            BOMBER_WORK(actor)->hit.dir[1] = 0.0f;
            BOMBER_WORK(actor)->hit.dir[2] = 0.0f;
        }

        spawn++;
    }

    BOMBER_SPAWNER_WORK(task)->spawn = spawn;
    game->ene_count = count;
}

void bomber_enes_remove(Task *task)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task **list;
    unsigned char count;
    unsigned char i;

    BOMBER_WORK(task)->hit.id = 0xFFFF;
    list = game->enes;
    count = game->ene_count;
    for (i = 0; list[i] != task; i++) {
    }
    count--;
    game->ene_count = count;

    while (i < count) {
        list[i] = list[i + 1];
        i++;
    }

    tsk_kill_with_children(task);
}
