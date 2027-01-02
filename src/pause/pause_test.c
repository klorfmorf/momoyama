/*
 * Author: Masahiro Yamamoto
 */

#include "pause/pause_test.h"
#include "memory_map.h"
#include "bomber/bomber.h"
#include "pause/atlas.h"
#include "pause/sketch.h"
#include "pause/status.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/yamamoto.h"

// clang-format off

// <<<<< data >>>>>
unsigned char g_pause_test_area_map_flags[32] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};
// clang-format on

void pause_test_main(Task *task, ObjSolid *obj)
{
    if (g_sys->controller[0].btn_held_down & Z_TRIG) {
        dbprint();
    }
}

void pause_test_init(Task *task, ObjSolid *obj)
{
    int i;

    amem_init(g_sys->memory_blocks, g_amem_heap, 0xA000);
    anime_set_default_ambient(100, 100, 100);
    PRINTF(("stage no:  %d \n", g_sys->stage_no));
    PRINTF(("stage nok: %d \n", g_sys->stage_nai_no));
    init_sp_screen();
    PRINTF((" Dtsk_start_diary: init_sp_screen \n"));

    switch (g_sys->stage_nai_no) {
        case 0:
            atlas_create(task, 0, 13, 2, 0x14A, 0.0f, 0.0f);
            tsk_chg(pause_test_main);
            break;

        case 1:
            for (i = 0; i < 14; i++) {
                g_save.map_point_reached[i] = 1;
            }

            atlas_create(task, 1, 13, 3, 0x12C, 0.0f, 0.0f);
            tsk_chg(pause_test_main);
            break;

        case 2:
            status_create(task);
            tsk_chg(pause_test_main);
            break;

        case 3:
            g_save.has_area_marker[0] = 1;
            sketch_create(task, 1, 1, 1, 1, 0, 0, 0, g_pause_test_area_map_flags);
            tsk_chg(pause_test_main);
            break;

        case 4:
            g_save.has_area_marker[0] = 1;
            sketch_create(task, 1, 1, 1, 1, 1, 1, 0, g_pause_test_area_map_flags);
            tsk_chg(pause_test_main);
            break;

        case 5:
            g_save.has_area_marker[0] = 1;
            sketch_create(task, 1, 1, 1, 1, 2, 0, 0, g_pause_test_area_map_flags);
            tsk_chg(pause_test_main);
            break;

        case 6:
            g_save.has_area_marker[0] = 1;
            sketch_create(task, 1, 1, 1, 1, 3, 0, 0, g_pause_test_area_map_flags);
            tsk_chg(pause_test_main);
            break;

        case 7:
            g_save.has_area_marker[0] = 1;
            sketch_create(task, 1, 1, 1, 1, 4, 0, 0, g_pause_test_area_map_flags);
            tsk_chg(pause_test_main);
            break;
    }
}
