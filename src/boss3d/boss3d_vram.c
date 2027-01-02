/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_vram.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/momo/momo.h"
#include "gfx/stage_road/stage_road.h"
#include "gfx/stage_sea/stage_sea.h"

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
    unsigned int wave = wave_uty_get_addr(WAVE_STAGE_ROAD);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_road_planes_610 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_road_tree_C78 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_road1(void)
{
    unsigned int wave = wave_uty_get_addr(WAVE_STAGE_ROAD);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_road_planes_610 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_road_tree_C78 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_sea(void)
{
    unsigned int wave = wave_uty_get_addr(WAVE_STAGE_SEA);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_stage_sea_planes_31C0 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_stage_sea_tree_3D64 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[1].planes = NULL;
    g_boss3d_vram_stages[1].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}

void boss3d_vram_set_etoile(void)
{
    unsigned int wave = wave_uty_get_addr(WAVE_MOMO);

    g_boss3d_vram_stages[0].planes =
        (ColPlane *)((unsigned int)g_momo_planes_19B70 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[0].obj =
        (ColNode *)((unsigned int)g_momo_tree_1A804 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[1].planes =
        (ColPlane *)((unsigned int)g_momo_planes_1B0A0 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[1].obj =
        (ColNode *)((unsigned int)g_momo_tree_1BE38 - WAVE_SEGMENT_INDEX_ADDR(0) + wave);
    g_boss3d_vram_stages[2].planes = NULL;
    g_boss3d_vram_stages[2].obj = NULL;

    g_vram_planes = g_boss3d_vram_stages[0].planes;
    g_vram_nodes = g_boss3d_vram_stages[0].obj;
}
