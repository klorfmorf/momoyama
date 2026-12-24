/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_vram.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"
#include "data/gfx/momo/momo.h"
#include "data/gfx/stage_road/stage_road.h"
#include "data/gfx/stage_sea/stage_sea.h"

// clang-format off

// <<<<< bss >>>>>
ColStage g_boss3d_vram_stages[3];
// clang-format on

void boss3d_vram_clear(void)
{
    g_vram_planes = NULL;
    g_vram_nodes = NULL;
    g_boss3d_vram_stages[0].planes = NULL;
    g_boss3d_vram_stages[0].obj = NULL;
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;
    g_boss3d_vram_stages[2].planes = NULL;
    g_boss3d_vram_stages[2].obj = NULL;
}

void boss3d_vram_set_road0(void)
{
    unsigned int file = wave_uty_get_addr(FILE_STAGE_ROAD);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_road_planes_610 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_road_tree_C78 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_road1(void)
{
    unsigned int file = wave_uty_get_addr(FILE_STAGE_ROAD);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_road_planes_610 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_road_tree_C78 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_sea(void)
{
    unsigned int file = wave_uty_get_addr(FILE_STAGE_SEA);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_sea_planes_31C0 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_sea_tree_3D64 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_etoile(void)
{
    unsigned int file = wave_uty_get_addr(FILE_MOMO);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_momo_planes_19B70 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_momo_tree_1A804 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[1].planes =
        (ColPlane *)((unsigned int)g_momo_planes_1B0A0 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[1].obj =
        (ColNode *)((unsigned int)g_momo_tree_1BE38 - FILE_SEGMENT_INDEX_ADDR(0) + file);
    g_boss3d_vram_stages[2].planes = NULL;
    g_boss3d_vram_stages[2].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}
