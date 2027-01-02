/*
 * Author: Makoto Yamaguchi
 */

#include "douchu/stage_main.h"
#include "math_types.h"
#include "memory_map.h"
#include "douchu/atk_main.h"
#include "douchu/cam_main.h"
#include "douchu/gauge.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_main.h"
#include "douchu/pl_se.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_main.h"
#include "enemy/ene_stage_misc.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/demo.h"
#include "sys/fade.h"
#include "sys/game_step.h"
#include "sys/gfx_data.h"
#include "sys/joypad.h"
#include "sys/main.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/play.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/stage.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "sys/window.h"
#include "waves/enums.h"
#include "gfx/backdrop_1/backdrop_1.h"
#include "gfx/backdrop_2/backdrop_2.h"
#include "gfx/backdrop_3/backdrop_3.h"
#include "gfx/backdrop_4/backdrop_4.h"
#include "gfx/stages.h"

// clang-format off

// <<<<< data >>>>>

StageModel g_stage_main_siro_0_1_models[90] = {
    { ANIME_MODEL(g_stage_siro_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_2_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_3_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_4_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_5_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_7_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_8_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_9_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_10_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_11_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_12_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_13_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_14_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_15_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_16_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_18_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_18_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_20_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_21_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_22_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_22_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_22_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_22_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_26_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_47_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_48_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_50_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_51_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_52_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_53_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_54_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_54_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_54_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_57_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_58_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_59_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_60_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_61_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_61_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_64_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_65_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_66_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_67_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_68_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_69_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_70_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_70_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_70_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_73_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_7_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_47_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_12_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_13_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX },
    { ANIME_MODEL(g_stage_siro_54_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_69_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1 },
};

unsigned short g_stage_main_siro_0_1_waves[90][4] = {
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_22, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_73, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_0, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_47, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_10, WAVE_SIRO_0_TEX, WAVE_SIRO_0_AREA_TEX, 0 },
    { WAVE_STAGE_SIRO_52, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_61, WAVE_SIRO_1_TEX, WAVE_SIRO_1_AREA_TEX_1, 0 },
};

unsigned short g_stage_main_siro_0_1_backdrops[90] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

StageExtraModel g_stage_main_siro_0_1_extra_models[90] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

StageModel g_stage_main_douchu_models[49] = {
    { ANIME_MODEL(g_stage_douchu_0_dl), g_gfx_data_stage_fog_light_blue_dl, WAVE_STAGE_DOUCHU_0, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_douchu_1_dl), g_gfx_data_stage_fog_light_blue_dl, WAVE_STAGE_DOUCHU_1, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_douchu_2_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_2, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_douchu_3_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_3, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_douchu_4_dl), g_gfx_data_stage_fog_light_blue_dl, WAVE_STAGE_DOUCHU_4, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_douchu_5_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_5, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_douchu_6_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_6, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_douchu_7_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_7, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_8_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_8, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_4 },
    { ANIME_MODEL(g_stage_douchu_9_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_9, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_10_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_10, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_11_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_11, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_12_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_12, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_13_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_13, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_douchu_14_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_14, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6 },
    { ANIME_MODEL(g_stage_douchu_15_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_15, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6 },
    { ANIME_MODEL(g_stage_douchu_16_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_16, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_17_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_17, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_18_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_18, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_19_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_19, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_20_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_20, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_21_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_21, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6 },
    { ANIME_MODEL(g_stage_douchu_22_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_22, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6 },
    { ANIME_MODEL(g_stage_douchu_23_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_23, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7 },
    { ANIME_MODEL(g_stage_douchu_24_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_24, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_25_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_25, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7 },
    { ANIME_MODEL(g_stage_douchu_26_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_26, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_27_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_27, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_9 },
    { ANIME_MODEL(g_stage_douchu_28_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_28, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_29_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_29, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_30_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_30, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7 },
    { ANIME_MODEL(g_stage_douchu_31_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_31, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
    { ANIME_MODEL(g_stage_douchu_32_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_32, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
    { ANIME_MODEL(g_stage_douchu_33_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_33, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
    { ANIME_MODEL(g_stage_douchu_34_dl), g_gfx_data_stage_fog_blue_dl, WAVE_STAGE_DOUCHU_34, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
    { ANIME_MODEL(g_stage_douchu_35_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_35, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(g_stage_douchu_36_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_36, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(g_stage_douchu_37_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_37, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(g_stage_douchu_38_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_38, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(g_stage_douchu_39_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_39, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_40_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(NULL), NULL, 0, 0, 0 },
    { ANIME_MODEL(NULL), NULL, 0, 0, 0 },
    { ANIME_MODEL(g_stage_douchu_40_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11 },
    { ANIME_MODEL(g_stage_douchu_32_dl), g_gfx_data_stage_fog_night_dl, WAVE_STAGE_DOUCHU_32, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
    { ANIME_MODEL(g_stage_douchu_2_dl), g_gfx_data_stage_dl, WAVE_STAGE_DOUCHU_2, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_douchu_20_dl), g_gfx_data_stage_fog_orange_dl, WAVE_STAGE_DOUCHU_20, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5 },
    { ANIME_MODEL(g_stage_douchu_29_dl), g_gfx_data_stage_fog_sky_dl, WAVE_STAGE_DOUCHU_29, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8 },
    { ANIME_MODEL(g_stage_douchu_34_dl), g_gfx_data_stage_fog_blue_dl, WAVE_STAGE_DOUCHU_34, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10 },
};

unsigned short g_stage_main_douchu_waves[49][4] = {
    { WAVE_STAGE_DOUCHU_0, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_0, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_1, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_2, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_3, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_4, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_5, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2, 0 },
    { WAVE_STAGE_DOUCHU_6, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_2, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_7, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_8, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_4, 0 },
    { WAVE_STAGE_DOUCHU_9, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_10, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_11, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_12, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_13, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_3, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_14, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_15, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_16, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_17, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_18, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_19, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_20, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_21, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_22, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_6, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_23, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_24, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_25, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_26, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_27, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_9, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_28, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_29, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_30, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_7, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_31, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_32, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_33, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_34, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_35, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, 0 },
    { WAVE_STAGE_DOUCHU_36, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, 0 },
    { WAVE_STAGE_DOUCHU_37, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_38, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, 0 },
    { WAVE_STAGE_DOUCHU_39, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_40, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_11, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_32, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
    { WAVE_STAGE_DOUCHU_2, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_1, WAVE_BACKDROP_2 },
    { WAVE_STAGE_DOUCHU_20, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_5, WAVE_BACKDROP_3 },
    { WAVE_STAGE_DOUCHU_29, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_8, WAVE_BACKDROP_1 },
    { WAVE_STAGE_DOUCHU_34, WAVE_DOUCHU_TEX, WAVE_DOUCHU_AREA_TEX_10, WAVE_BACKDROP_4 },
};

unsigned short g_stage_main_douchu_backdrops[49] = {
    2, 2, 2, 2, 2, 0, 3, 3, 0, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 1, 1, 1, 1, 1, 1, 1, 1, 4,
    4, 4, 4, 0, 0, 4, 0, 1, 1, 1, 1, 1, 4, 2, 3, 1,
    4,
};

StageExtraModel g_stage_main_douchu_extra_models[49] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(g_stage_douchu_6_extra_dl), g_gfx_data_xlu_tex_dl },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(g_stage_douchu_10_extra_dl), g_gfx_data_xlu_tex_dl },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(g_stage_douchu_22_extra_dl), g_gfx_data_xlu_tex_dl },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

StageModel g_stage_main_machi_models[40] = {
    { ANIME_MODEL(g_stage_machi_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_0, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_1_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_1, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_2_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_2, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_3_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_3, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_4_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_4, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_5_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_5, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_6, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_7_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_7, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_8_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_8, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_machi_9_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_9, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_10_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_10, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_11_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_11, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_12_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_12, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_13_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_13, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_14_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_14, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_15_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_15, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_16_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_16, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_17, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_18_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_18, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_19_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_19, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_20_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_20, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_21_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_21, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_21_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_21, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_23, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_machi_24_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_24, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_machi_25_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_25, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_machi_26_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_26, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_machi_27_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_27, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_28_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_28, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_29, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_30_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_30, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_31_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_31, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_10_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_10, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_26_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_26, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_machi_13_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_13, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_29, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_12_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_12, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_14_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_14, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_machi_28_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_28, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_machi_1_dl), g_gfx_data_stage_dl, WAVE_STAGE_MACHI_1, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0 },
};

unsigned short g_stage_main_machi_waves[40][4] = {
    { WAVE_STAGE_MACHI_0, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_1, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_2 },
    { WAVE_STAGE_MACHI_2, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_3, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_4, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_5, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_6, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_7, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_8, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_9, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_10, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_11, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_12, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_13, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_14, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_15, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_16, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_17, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_18, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_19, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_20, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_21, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_21, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_23, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_24, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_25, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_26, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_27, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_28, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_29, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_30, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_31, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_10, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_26, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_2, WAVE_BACKDROP_1 },
    { WAVE_STAGE_MACHI_13, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_29, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_12, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_14, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_1, WAVE_BACKDROP_3 },
    { WAVE_STAGE_MACHI_28, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_3, WAVE_BACKDROP_4 },
    { WAVE_STAGE_MACHI_1, WAVE_MACHI_TEX, WAVE_MACHI_AREA_TEX_0, WAVE_BACKDROP_2 },
};

unsigned short g_stage_main_machi_backdrops[40] = {
    1, 2, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 1, 1, 1, 1, 4, 4, 4, 4, 4,
    3, 1, 3, 4, 3, 3, 4, 2,
};

StageExtraModel g_stage_main_machi_extra_models[40] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

StageModel g_stage_main_shop_models[84] = {
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_0_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_6_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_17_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_23_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_32_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_40_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_40, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_40_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_40, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_29_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_43_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_49_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_65_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_66_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_67_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_68_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_66_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_63_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_74_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_75_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_76_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_76_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_76_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_76_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_80_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_81_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_82_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
    { ANIME_MODEL(g_stage_shop_65_dl), g_gfx_data_stage_dl, WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX },
};

unsigned short g_stage_main_shop_waves[84][4] = {
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_0, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_6, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_17, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_23, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_32, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_40, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_40, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_29, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_43, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_49, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_63, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_74, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_80, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
    { WAVE_STAGE_SHOP_65, WAVE_SHOP_TEX, WAVE_SHOP_AREA_TEX, 0 },
};

StageExtraModel g_stage_main_shop_extra_models[84] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

StageModel g_stage_main_siro_2_models[38] = {
    { ANIME_MODEL(g_stage_siro_90_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_91_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_92_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_93_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_94_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_95_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_96_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_97_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_98_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_99_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_100_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_101_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_102_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_103_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_104_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_105_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_106_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_107_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_108_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_109_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_110_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_111_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_111, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_112_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_111, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_113_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_92_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_98_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1 },
};

unsigned short g_stage_main_siro_2_waves[38][4] = {
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_104, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_111, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_111, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_113, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_90, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_96, WAVE_SIRO_2_TEX, WAVE_SIRO_2_AREA_TEX_1, 0 },
};

unsigned short g_stage_main_siro_2_backdrops[38] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

StageExtraModel g_stage_main_siro_2_extra_models[38] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

StageModel g_stage_main_siro_3_4_models[70] = {
    { ANIME_MODEL(g_stage_siro_128_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_128_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_130_dl), g_gfx_data_stage_fog_siro_yellow_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_131_dl), g_gfx_data_stage_fog_siro_blue_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_131_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_133_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_134_dl), g_gfx_data_stage_fog_siro_blue_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_135_dl), g_gfx_data_stage_fog_siro_red_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_135_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_137_dl), g_gfx_data_stage_fog_siro_teal_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_138_dl), g_gfx_data_stage_fog_siro_white_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_139_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_140_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_141_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_142_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_142_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_144_dl), g_gfx_data_stage_fog_siro_teal_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_145_dl), g_gfx_data_stage_fog_siro_white_dl, WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_siro_145_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_siro_145_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3 },
    { ANIME_MODEL(g_stage_siro_148_dl), g_gfx_data_stage_fog_siro_blue_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_149_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_150_dl), g_gfx_data_stage_fog_siro_teal_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_151_dl), g_gfx_data_stage_fog_siro_white_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_152_dl), g_gfx_data_stage_fog_siro_red_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_153_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_153_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_151_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_156_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2 },
    { ANIME_MODEL(g_stage_siro_168_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_169_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_170_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_171_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_172_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_173_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_174_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_175_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_176_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_177_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_178_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_179_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_180_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_181_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_182_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_183_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_183, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_184_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_185_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_186_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_187_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_188_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_189_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_190_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_191_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_192_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_193_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_193, WAVE_SIRO_193_TEX, WAVE_SIRO_4_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_130_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0 },
    { ANIME_MODEL(g_stage_siro_142_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_184_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
    { ANIME_MODEL(g_stage_siro_192_dl), g_gfx_data_stage_dl, WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1 },
};

unsigned short g_stage_main_siro_3_4_waves[70][4] = {
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3, 0 },
    { WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3, 0 },
    { WAVE_STAGE_SIRO_145, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_3, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_148, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_156, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_2, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_168, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_176, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_183, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, WAVE_BACKDROP_1 },
    { WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_187, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_193, WAVE_SIRO_193_TEX, WAVE_SIRO_4_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_128, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_0, 0 },
    { WAVE_STAGE_SIRO_138, WAVE_SIRO_3_TEX, WAVE_SIRO_3_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_184, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
    { WAVE_STAGE_SIRO_190, WAVE_SIRO_4_TEX, WAVE_SIRO_4_AREA_TEX_1, 0 },
};

unsigned short g_stage_main_siro_3_4_backdrops[70] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

StageExtraModel g_stage_main_siro_3_4_extra_models[70] = {
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
    { ANIME_MODEL(NULL), NULL },
};

ColPlane *g_stage_main_siro_0_1_planes[90] = {
    g_stage_siro_0_planes,
    g_stage_siro_0_planes,
    g_stage_siro_2_planes,
    g_stage_siro_3_planes,
    g_stage_siro_4_planes,
    g_stage_siro_5_planes,
    g_stage_siro_6_planes,
    g_stage_siro_7_planes,
    g_stage_siro_8_planes,
    g_stage_siro_9_planes,
    g_stage_siro_10_planes,
    g_stage_siro_11_planes,
    g_stage_siro_12_planes,
    g_stage_siro_13_planes,
    g_stage_siro_14_planes,
    g_stage_siro_15_planes,
    g_stage_siro_16_planes,
    g_stage_siro_17_planes,
    g_stage_siro_18_planes,
    g_stage_siro_18_planes,
    g_stage_siro_20_planes,
    g_stage_siro_21_planes,
    g_stage_siro_22_planes,
    g_stage_siro_22_planes,
    g_stage_siro_22_planes,
    g_stage_siro_22_planes,
    g_stage_siro_26_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_27_planes,
    g_stage_siro_47_planes,
    g_stage_siro_48_planes,
    g_stage_siro_49_planes,
    g_stage_siro_50_planes,
    g_stage_siro_51_planes,
    g_stage_siro_52_planes,
    g_stage_siro_53_planes,
    g_stage_siro_54_planes,
    g_stage_siro_54_planes,
    g_stage_siro_54_planes,
    g_stage_siro_57_planes,
    g_stage_siro_58_planes,
    g_stage_siro_59_planes,
    g_stage_siro_60_planes,
    g_stage_siro_61_planes,
    g_stage_siro_61_planes,
    g_stage_siro_63_planes,
    g_stage_siro_64_planes,
    g_stage_siro_65_planes,
    g_stage_siro_66_planes,
    g_stage_siro_67_planes,
    g_stage_siro_68_planes,
    g_stage_siro_69_planes,
    g_stage_siro_70_planes,
    g_stage_siro_70_planes,
    g_stage_siro_70_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_73_planes,
    g_stage_siro_7_planes,
    g_stage_siro_47_planes,
    g_stage_siro_12_planes,
    g_stage_siro_13_planes,
    g_stage_siro_54_planes,
    g_stage_siro_69_planes,
};

ColNode *g_stage_main_siro_0_1_trees[90] = {
    g_stage_siro_0_tree,
    g_stage_siro_0_tree,
    g_stage_siro_2_tree,
    g_stage_siro_3_tree,
    g_stage_siro_4_tree,
    g_stage_siro_5_tree,
    g_stage_siro_6_tree,
    g_stage_siro_7_tree,
    g_stage_siro_8_tree,
    g_stage_siro_9_tree,
    g_stage_siro_10_tree,
    g_stage_siro_11_tree,
    g_stage_siro_12_tree,
    g_stage_siro_13_tree,
    g_stage_siro_14_tree,
    g_stage_siro_15_tree,
    g_stage_siro_16_tree,
    g_stage_siro_17_tree,
    g_stage_siro_18_tree,
    g_stage_siro_18_tree,
    g_stage_siro_20_tree,
    g_stage_siro_21_tree,
    g_stage_siro_22_tree,
    g_stage_siro_22_tree,
    g_stage_siro_22_tree,
    g_stage_siro_22_tree,
    g_stage_siro_26_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_27_tree,
    g_stage_siro_47_tree,
    g_stage_siro_48_tree,
    g_stage_siro_49_tree,
    g_stage_siro_50_tree,
    g_stage_siro_51_tree,
    g_stage_siro_52_tree,
    g_stage_siro_53_tree,
    g_stage_siro_54_tree,
    g_stage_siro_54_tree,
    g_stage_siro_54_tree,
    g_stage_siro_57_tree,
    g_stage_siro_58_tree,
    g_stage_siro_59_tree,
    g_stage_siro_60_tree,
    g_stage_siro_61_tree,
    g_stage_siro_61_tree,
    g_stage_siro_63_tree,
    g_stage_siro_64_tree,
    g_stage_siro_65_tree,
    g_stage_siro_66_tree,
    g_stage_siro_67_tree,
    g_stage_siro_68_tree,
    g_stage_siro_69_tree,
    g_stage_siro_70_tree,
    g_stage_siro_70_tree,
    g_stage_siro_70_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_73_tree,
    g_stage_siro_7_tree,
    g_stage_siro_47_tree,
    g_stage_siro_12_tree,
    g_stage_siro_13_tree,
    g_stage_siro_54_tree,
    g_stage_siro_69_tree,
};

ColPlane *g_stage_main_douchu_planes[49] = {
    g_stage_douchu_0_planes,
    g_stage_douchu_1_planes,
    g_stage_douchu_2_planes,
    g_stage_douchu_3_planes,
    g_stage_douchu_4_planes,
    g_stage_douchu_5_planes,
    g_stage_douchu_6_planes,
    g_stage_douchu_7_planes,
    g_stage_douchu_8_planes,
    g_stage_douchu_9_planes,
    g_stage_douchu_10_planes,
    g_stage_douchu_11_planes,
    g_stage_douchu_12_planes,
    g_stage_douchu_13_planes,
    g_stage_douchu_14_planes,
    g_stage_douchu_15_planes,
    g_stage_douchu_16_planes,
    g_stage_douchu_17_planes,
    g_stage_douchu_18_planes,
    g_stage_douchu_19_planes,
    g_stage_douchu_20_planes,
    g_stage_douchu_21_planes,
    g_stage_douchu_22_planes,
    g_stage_douchu_23_planes,
    g_stage_douchu_24_planes,
    g_stage_douchu_25_planes,
    g_stage_douchu_26_planes,
    g_stage_douchu_27_planes,
    g_stage_douchu_28_planes,
    g_stage_douchu_29_planes,
    g_stage_douchu_30_planes,
    g_stage_douchu_31_planes,
    g_stage_douchu_32_planes,
    g_stage_douchu_33_planes,
    g_stage_douchu_34_planes,
    g_stage_douchu_35_planes,
    g_stage_douchu_36_planes,
    g_stage_douchu_37_planes,
    g_stage_douchu_38_planes,
    g_stage_douchu_39_planes,
    g_stage_douchu_40_planes,
    NULL,
    NULL,
    g_stage_douchu_40_planes,
    g_stage_douchu_32_planes,
    g_stage_douchu_2_planes,
    g_stage_douchu_20_planes,
    g_stage_douchu_29_planes,
    g_stage_douchu_34_planes,
};

ColNode *g_stage_main_douchu_trees[49] = {
    g_stage_douchu_0_tree,
    g_stage_douchu_1_tree,
    g_stage_douchu_2_tree,
    g_stage_douchu_3_tree,
    g_stage_douchu_4_tree,
    g_stage_douchu_5_tree,
    g_stage_douchu_6_tree,
    g_stage_douchu_7_tree,
    g_stage_douchu_8_tree,
    g_stage_douchu_9_tree,
    g_stage_douchu_10_tree,
    g_stage_douchu_11_tree,
    g_stage_douchu_12_tree,
    g_stage_douchu_13_tree,
    g_stage_douchu_14_tree,
    g_stage_douchu_15_tree,
    g_stage_douchu_16_tree,
    g_stage_douchu_17_tree,
    g_stage_douchu_18_tree,
    g_stage_douchu_19_tree,
    g_stage_douchu_20_tree,
    g_stage_douchu_21_tree,
    g_stage_douchu_22_tree,
    g_stage_douchu_23_tree,
    g_stage_douchu_24_tree,
    g_stage_douchu_25_tree,
    g_stage_douchu_26_tree,
    g_stage_douchu_27_tree,
    g_stage_douchu_28_tree,
    g_stage_douchu_29_tree,
    g_stage_douchu_30_tree,
    g_stage_douchu_31_tree,
    g_stage_douchu_32_tree,
    g_stage_douchu_33_tree,
    g_stage_douchu_34_tree,
    g_stage_douchu_35_tree,
    g_stage_douchu_36_tree,
    g_stage_douchu_37_tree,
    g_stage_douchu_38_tree,
    g_stage_douchu_39_tree,
    g_stage_douchu_40_tree,
    NULL,
    NULL,
    g_stage_douchu_40_tree,
    g_stage_douchu_32_tree,
    g_stage_douchu_2_tree,
    g_stage_douchu_20_tree,
    g_stage_douchu_29_tree,
    g_stage_douchu_34_tree,
};

ColPlane *g_stage_main_machi_planes[40] = {
    g_stage_machi_0_planes,
    g_stage_machi_1_planes,
    g_stage_machi_2_planes,
    g_stage_machi_3_planes,
    g_stage_machi_4_planes,
    g_stage_machi_5_planes,
    g_stage_machi_6_planes,
    g_stage_machi_7_planes,
    g_stage_machi_8_planes,
    g_stage_machi_9_planes,
    g_stage_machi_10_planes,
    g_stage_machi_11_planes,
    g_stage_machi_12_planes,
    g_stage_machi_13_planes,
    g_stage_machi_14_planes,
    g_stage_machi_15_planes,
    g_stage_machi_16_planes,
    g_stage_machi_17_planes,
    g_stage_machi_18_planes,
    g_stage_machi_19_planes,
    g_stage_machi_20_planes,
    g_stage_machi_21_planes,
    g_stage_machi_21_planes,
    g_stage_machi_23_planes,
    g_stage_machi_24_planes,
    g_stage_machi_25_planes,
    g_stage_machi_26_planes,
    g_stage_machi_27_planes,
    g_stage_machi_28_planes,
    g_stage_machi_29_planes,
    g_stage_machi_30_planes,
    g_stage_machi_31_planes,
    g_stage_machi_10_planes,
    g_stage_machi_26_planes,
    g_stage_machi_13_planes,
    g_stage_machi_29_planes,
    g_stage_machi_12_planes,
    g_stage_machi_14_planes,
    g_stage_machi_28_planes,
    g_stage_machi_1_planes,
};

ColNode *g_stage_main_machi_trees[40] = {
    g_stage_machi_0_tree,
    g_stage_machi_1_tree,
    g_stage_machi_2_tree,
    g_stage_machi_3_tree,
    g_stage_machi_4_tree,
    g_stage_machi_5_tree,
    g_stage_machi_6_tree,
    g_stage_machi_7_tree,
    g_stage_machi_8_tree,
    g_stage_machi_9_tree,
    g_stage_machi_10_tree,
    g_stage_machi_11_tree,
    g_stage_machi_12_tree,
    g_stage_machi_13_tree,
    g_stage_machi_14_tree,
    g_stage_machi_15_tree,
    g_stage_machi_16_tree,
    g_stage_machi_17_tree,
    g_stage_machi_18_tree,
    g_stage_machi_19_tree,
    g_stage_machi_20_tree,
    g_stage_machi_21_tree,
    g_stage_machi_21_tree,
    g_stage_machi_23_tree,
    g_stage_machi_24_tree,
    g_stage_machi_25_tree,
    g_stage_machi_26_tree,
    g_stage_machi_27_tree,
    g_stage_machi_28_tree,
    g_stage_machi_29_tree,
    g_stage_machi_30_tree,
    g_stage_machi_31_tree,
    g_stage_machi_10_tree,
    g_stage_machi_26_tree,
    g_stage_machi_13_tree,
    g_stage_machi_29_tree,
    g_stage_machi_12_tree,
    g_stage_machi_14_tree,
    g_stage_machi_28_tree,
    g_stage_machi_1_tree,
};

ColPlane *g_stage_main_shop_planes[84] = {
    g_stage_shop_0_planes,
    g_stage_shop_0_planes,
    g_stage_shop_0_planes,
    g_stage_shop_0_planes,
    g_stage_shop_0_planes,
    g_stage_shop_0_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_6_planes,
    g_stage_shop_17_planes,
    g_stage_shop_17_planes,
    g_stage_shop_17_planes,
    g_stage_shop_17_planes,
    g_stage_shop_17_planes,
    g_stage_shop_17_planes,
    g_stage_shop_23_planes,
    g_stage_shop_23_planes,
    g_stage_shop_23_planes,
    g_stage_shop_23_planes,
    g_stage_shop_23_planes,
    g_stage_shop_23_planes,
    g_stage_shop_29_planes,
    g_stage_shop_29_planes,
    g_stage_shop_29_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_32_planes,
    g_stage_shop_29_planes,
    g_stage_shop_40_planes,
    g_stage_shop_40_planes,
    g_stage_shop_29_planes,
    g_stage_shop_43_planes,
    g_stage_shop_43_planes,
    g_stage_shop_43_planes,
    g_stage_shop_43_planes,
    g_stage_shop_43_planes,
    g_stage_shop_43_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_49_planes,
    g_stage_shop_63_planes,
    g_stage_shop_63_planes,
    g_stage_shop_65_planes,
    g_stage_shop_66_planes,
    g_stage_shop_67_planes,
    g_stage_shop_68_planes,
    g_stage_shop_66_planes,
    g_stage_shop_63_planes,
    g_stage_shop_63_planes,
    g_stage_shop_63_planes,
    g_stage_shop_63_planes,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_stage_shop_80_planes,
    g_stage_shop_81_planes,
    g_stage_shop_82_planes,
    g_stage_shop_65_planes,
};

ColNode *g_stage_main_shop_trees[84] = {
    g_stage_shop_0_tree,
    g_stage_shop_0_tree,
    g_stage_shop_0_tree,
    g_stage_shop_0_tree,
    g_stage_shop_0_tree,
    g_stage_shop_0_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_6_tree,
    g_stage_shop_17_tree,
    g_stage_shop_17_tree,
    g_stage_shop_17_tree,
    g_stage_shop_17_tree,
    g_stage_shop_17_tree,
    g_stage_shop_17_tree,
    g_stage_shop_23_tree,
    g_stage_shop_23_tree,
    g_stage_shop_23_tree,
    g_stage_shop_23_tree,
    g_stage_shop_23_tree,
    g_stage_shop_23_tree,
    g_stage_shop_29_tree,
    g_stage_shop_29_tree,
    g_stage_shop_29_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_32_tree,
    g_stage_shop_29_tree,
    g_stage_shop_40_tree,
    g_stage_shop_40_tree,
    g_stage_shop_29_tree,
    g_stage_shop_43_tree,
    g_stage_shop_43_tree,
    g_stage_shop_43_tree,
    g_stage_shop_43_tree,
    g_stage_shop_43_tree,
    g_stage_shop_43_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_49_tree,
    g_stage_shop_63_tree,
    g_stage_shop_63_tree,
    g_stage_shop_65_tree,
    g_stage_shop_66_tree,
    g_stage_shop_67_tree,
    g_stage_shop_68_tree,
    g_stage_shop_66_tree,
    g_stage_shop_63_tree,
    g_stage_shop_63_tree,
    g_stage_shop_63_tree,
    g_stage_shop_63_tree,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    g_stage_shop_80_tree,
    g_stage_shop_81_tree,
    g_stage_shop_82_tree,
    g_stage_shop_65_tree,
};

ColPlane *g_stage_main_siro_2_planes[38] = {
    g_stage_siro_90_planes,
    g_stage_siro_91_planes,
    g_stage_siro_92_planes,
    g_stage_siro_93_planes,
    g_stage_siro_94_planes,
    g_stage_siro_95_planes,
    g_stage_siro_96_planes,
    g_stage_siro_97_planes,
    g_stage_siro_98_planes,
    g_stage_siro_99_planes,
    g_stage_siro_100_planes,
    g_stage_siro_101_planes,
    g_stage_siro_102_planes,
    g_stage_siro_103_planes,
    g_stage_siro_104_planes,
    g_stage_siro_105_planes,
    g_stage_siro_106_planes,
    g_stage_siro_107_planes,
    g_stage_siro_108_planes,
    g_stage_siro_109_planes,
    g_stage_siro_110_planes,
    g_stage_siro_111_planes,
    g_stage_siro_112_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_113_planes,
    g_stage_siro_92_planes,
    g_stage_siro_98_planes,
};

ColNode *g_stage_main_siro_2_trees[38] = {
    g_stage_siro_90_tree,
    g_stage_siro_91_tree,
    g_stage_siro_92_tree,
    g_stage_siro_93_tree,
    g_stage_siro_94_tree,
    g_stage_siro_95_tree,
    g_stage_siro_96_tree,
    g_stage_siro_97_tree,
    g_stage_siro_98_tree,
    g_stage_siro_99_tree,
    g_stage_siro_100_tree,
    g_stage_siro_101_tree,
    g_stage_siro_102_tree,
    g_stage_siro_103_tree,
    g_stage_siro_104_tree,
    g_stage_siro_105_tree,
    g_stage_siro_106_tree,
    g_stage_siro_107_tree,
    g_stage_siro_108_tree,
    g_stage_siro_109_tree,
    g_stage_siro_110_tree,
    g_stage_siro_111_tree,
    g_stage_siro_112_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_113_tree,
    g_stage_siro_92_tree,
    g_stage_siro_98_tree,
};

ColPlane *g_stage_main_siro_3_4_planes[70] = {
    g_stage_siro_128_planes,
    g_stage_siro_128_planes,
    g_stage_siro_130_planes,
    g_stage_siro_131_planes,
    g_stage_siro_131_planes,
    g_stage_siro_133_planes,
    g_stage_siro_134_planes,
    g_stage_siro_135_planes,
    g_stage_siro_135_planes,
    g_stage_siro_137_planes,
    g_stage_siro_138_planes,
    g_stage_siro_139_planes,
    g_stage_siro_140_planes,
    g_stage_siro_141_planes,
    g_stage_siro_142_planes,
    g_stage_siro_142_planes,
    g_stage_siro_144_planes,
    g_stage_siro_145_planes,
    g_stage_siro_145_planes,
    g_stage_siro_145_planes,
    g_stage_siro_148_planes,
    g_stage_siro_149_planes,
    g_stage_siro_150_planes,
    g_stage_siro_151_planes,
    g_stage_siro_152_planes,
    g_stage_siro_153_planes,
    g_stage_siro_153_planes,
    g_stage_siro_151_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_156_planes,
    g_stage_siro_168_planes,
    g_stage_siro_169_planes,
    g_stage_siro_170_planes,
    g_stage_siro_171_planes,
    g_stage_siro_172_planes,
    g_stage_siro_173_planes,
    g_stage_siro_174_planes,
    g_stage_siro_175_planes,
    g_stage_siro_176_planes,
    g_stage_siro_177_planes,
    g_stage_siro_178_planes,
    g_stage_siro_179_planes,
    g_stage_siro_180_planes,
    g_stage_siro_181_planes,
    g_stage_siro_182_planes,
    g_stage_siro_183_planes,
    g_stage_siro_184_planes,
    g_stage_siro_185_planes,
    g_stage_siro_186_planes,
    g_stage_siro_187_planes,
    g_stage_siro_188_planes,
    g_stage_siro_189_planes,
    g_stage_siro_190_planes,
    g_stage_siro_191_planes,
    g_stage_siro_192_planes,
    g_stage_siro_193_planes,
    g_stage_siro_130_planes,
    g_stage_siro_142_planes,
    g_stage_siro_184_planes,
    g_stage_siro_192_planes,
};

ColNode *g_stage_main_siro_3_4_trees[70] = {
    g_stage_siro_128_tree,
    g_stage_siro_128_tree,
    g_stage_siro_130_tree,
    g_stage_siro_131_tree,
    g_stage_siro_131_tree,
    g_stage_siro_133_tree,
    g_stage_siro_134_tree,
    g_stage_siro_135_tree,
    g_stage_siro_135_tree,
    g_stage_siro_137_tree,
    g_stage_siro_138_tree,
    g_stage_siro_139_tree,
    g_stage_siro_140_tree,
    g_stage_siro_141_tree,
    g_stage_siro_142_tree,
    g_stage_siro_142_tree,
    g_stage_siro_144_tree,
    g_stage_siro_145_tree,
    g_stage_siro_145_tree,
    g_stage_siro_145_tree,
    g_stage_siro_148_tree,
    g_stage_siro_149_tree,
    g_stage_siro_150_tree,
    g_stage_siro_151_tree,
    g_stage_siro_152_tree,
    g_stage_siro_153_tree,
    g_stage_siro_153_tree,
    g_stage_siro_151_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_156_tree,
    g_stage_siro_168_tree,
    g_stage_siro_169_tree,
    g_stage_siro_170_tree,
    g_stage_siro_171_tree,
    g_stage_siro_172_tree,
    g_stage_siro_173_tree,
    g_stage_siro_174_tree,
    g_stage_siro_175_tree,
    g_stage_siro_176_tree,
    g_stage_siro_177_tree,
    g_stage_siro_178_tree,
    g_stage_siro_179_tree,
    g_stage_siro_180_tree,
    g_stage_siro_181_tree,
    g_stage_siro_182_tree,
    g_stage_siro_183_tree,
    g_stage_siro_184_tree,
    g_stage_siro_185_tree,
    g_stage_siro_186_tree,
    g_stage_siro_187_tree,
    g_stage_siro_188_tree,
    g_stage_siro_189_tree,
    g_stage_siro_190_tree,
    g_stage_siro_191_tree,
    g_stage_siro_192_tree,
    g_stage_siro_193_tree,
    g_stage_siro_130_tree,
    g_stage_siro_142_tree,
    g_stage_siro_184_tree,
    g_stage_siro_192_tree,
};

unsigned short g_stage_main_siro_0_1_bgms[90] = {
    0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1A, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B,
    0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x1B, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x4000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x40,
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
    0x41, 0x41, 0x41, 0x41, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    0x42, 0x42, 0x42, 0x42, 0x1A, 0x40, 0x1B, 0x1B, 0x40, 0x41,
};

unsigned short g_stage_main_douchu_bgms[49] = {
    0x16, 0x16, 0x16, 0x16, 0x62, 0x8000, 0x17, 0x68, 0x48, 0x68, 0x56, 0x56, 0x61, 0x61, 0x4F, 0x4F,
    0x30, 0x30, 0x30, 0x30, 0x31, 0x4F, 0x4F, 0x5E, 0x5E, 0x5E, 0x5E, 0x8019, 0x5E, 0x2A, 0x26, 0x49,
    0x51, 0x49, 0x5F, 0x806E, 0x806E, 0x3C, 0x8000, 0x61, 0x0, 0x32, 0x16, 0x0, 0x51, 0x16, 0x31, 0x2A,
    0x5F,
};

unsigned short g_stage_main_machi_bgms[40] = {
    0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x24, 0x48, 0x48, 0x0, 0x6B, 0x6B, 0x6B, 0x6B, 0x6B, 0x6B,
    0x6B, 0x6B, 0x6B, 0x6B, 0x6B, 0x6B, 0x6B, 0x1E, 0x1E, 0x1E, 0x1E, 0x67, 0x67, 0x67, 0x67, 0x67,
    0x6B, 0x1E, 0x6B, 0x67, 0x6B, 0x6B, 0x67, 0x23,
};

unsigned short g_stage_main_shop_bgms[84] = {
    0x24, 0x6B, 0x1E, 0x67, 0x23, 0x23, 0x24, 0x24, 0x6B, 0x6B, 0x1E, 0x1E, 0x67, 0x67, 0x23, 0x3F,
    0x23, 0x24, 0x6B, 0x1E, 0x67, 0x23, 0x23, 0x63, 0x63, 0x63, 0x63, 0x63, 0x63, 0x24, 0x6B, 0x23,
    0x3F, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x5D, 0x5D, 0x5D, 0x24, 0x24, 0x24, 0x6B, 0x23,
    0x23, 0x24, 0x24, 0x24, 0x24, 0x24, 0x1E, 0x1E, 0x1E, 0x1E, 0x67, 0x67, 0x67, 0x67, 0x23, 0x24,
    0x23, 0x24, 0x23, 0x23, 0x29, 0x23, 0x23, 0x23, 0x23, 0x23, 0x0, 0x0, 0x0, 0x23, 0x23, 0x23,
    0x64, 0x12, 0x64, 0x23,
};

unsigned short g_stage_main_siro_2_bgms[38] = {
    0x59, 0x59, 0x5A, 0x5A, 0x5A, 0x59, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5A, 0x5A, 0x5B,
    0x5A, 0x5A, 0x5A, 0x5A, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B, 0x5B,
    0x5B, 0x5B, 0x5B, 0x5B, 0x59, 0x5A,
};

unsigned short g_stage_main_siro_3_4_bgms[70] = {
    0x54, 0x54, 0x54, 0x54, 0x54, 0x54, 0x54, 0x54, 0x54, 0x54, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55,
    0x55, 0x54, 0x54, 0x54, 0x53, 0x53, 0x53, 0x53, 0x54, 0x53, 0x54, 0x54, 0x0, 0x0, 0x0, 0x0,
    0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B,
    0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x2B, 0x4025, 0x3B, 0x3B, 0x3B, 0x3B, 0x3B, 0x3B, 0x3B, 0x3B,
    0x3B, 0x4000, 0x53, 0x54, 0x3B, 0x3B,
};

unsigned int g_stage_main_backdrop_tex[4] = {
    (unsigned int)g_backdrop_1_tex_1,
    (unsigned int)g_backdrop_2_tex_1,
    (unsigned int)g_backdrop_3_tex_1,
    (unsigned int)g_backdrop_4_tex_1,
};

unsigned int g_stage_main_backdrop_pals[4] = {
    (unsigned int)(g_backdrop_1_tex_1 + 640 * 240), (unsigned int)(g_backdrop_2_tex_1 + 640 * 240),
    (unsigned int)(g_backdrop_3_tex_1 + 640 * 240), (unsigned int)(g_backdrop_4_tex_1 + 640 * 240),
};

StageModel *g_stage_main_models[6] = {
    g_stage_main_siro_0_1_models,
    g_stage_main_douchu_models,
    g_stage_main_machi_models,
    g_stage_main_shop_models,
    g_stage_main_siro_2_models,
    g_stage_main_siro_3_4_models,
};

StageExtraModel *g_stage_main_extra_models[6] = {
    g_stage_main_siro_0_1_extra_models,
    g_stage_main_douchu_extra_models,
    g_stage_main_machi_extra_models,
    g_stage_main_shop_extra_models,
    g_stage_main_siro_2_extra_models,
    g_stage_main_siro_3_4_extra_models,
};

unsigned short (*g_stage_main_waves[6])[4] = {
    g_stage_main_siro_0_1_waves,
    g_stage_main_douchu_waves,
    g_stage_main_machi_waves,
    g_stage_main_shop_waves,
    g_stage_main_siro_2_waves,
    g_stage_main_siro_3_4_waves,
};

ColPlane **g_stage_main_planes[6] = {
    g_stage_main_siro_0_1_planes,
    g_stage_main_douchu_planes,
    g_stage_main_machi_planes,
    g_stage_main_shop_planes,
    g_stage_main_siro_2_planes,
    g_stage_main_siro_3_4_planes,
};

ColNode **g_stage_main_trees[6] = {
    g_stage_main_siro_0_1_trees,
    g_stage_main_douchu_trees,
    g_stage_main_machi_trees,
    g_stage_main_shop_trees,
    g_stage_main_siro_2_trees,
    g_stage_main_siro_3_4_trees,
};

unsigned short *g_stage_main_bgms[6] = {
    g_stage_main_siro_0_1_bgms,
    g_stage_main_douchu_bgms,
    g_stage_main_machi_bgms,
    g_stage_main_shop_bgms,
    g_stage_main_siro_2_bgms,
    g_stage_main_siro_3_4_bgms,
};

unsigned short *g_stage_main_backdrops[6] = {
    g_stage_main_siro_0_1_backdrops,
    g_stage_main_douchu_backdrops,
    g_stage_main_machi_backdrops,
    g_stage_main_siro_0_1_backdrops,
    g_stage_main_siro_2_backdrops,
    g_stage_main_siro_3_4_backdrops,
};

AnimeCamera g_stage_main_cam = {
    { 650.0f, 15.0f, 250.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    0x21,
    80.0f,
    3000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32,
    32,
    0,
};

AnimeLight g_stage_main_unused_light = { { 0x50, 0x0, 0x50 }, { 0xFF, 0xFF, 0xFF } };

AnimeLight g_stage_main_light = { { 0x50, 0x0, 0x50 }, { 0xFF, 0xFF, 0xFF } };

// <<<<< bss >>>>>
Controller g_stage_main_start_pad;

// clang-format on

void stage_main_init_step_1(Task *task, Obj *obj)
{
    g_sys_real.disable_graphics_tasks = 1;
    g_sys_real.pause_disabled = 1;
    g_sys_real.retraces_per_game_step = 1;
    g_sys_real.stage_no = g_sys_real.next_stage_no;

    stage_main_clear_tasks();
    g_sys_real.stage_change_flags = 0;
    g_sys_real.trigger_id = 0;
    g_sys_real.task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    g_sys_real.paused = 0;
    g_sys_real.pl_input_locked = 0;
    g_sys_real.load_waves_function = NULL;
    g_sys_real.prev_bgm = 0;

    stage_main_set_stage();
    SdSet2(SD_ALL_OFF);
    stage_main_set_bgm();

    PRINTF(("BGM_DATA   %d\n", g_sys_real.bgm));
    tsk_create_net_solid(task, NULL, 70);
    tsk_chg(stage_main_init_step_2);
}

void stage_main_init_step_2(Task *task, Obj *obj)
{
    string_clear_all();
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    pl_change_init_memory();

#ifdef JAPAN_0
    anime_set_default_ambient(0, 0, 0);
#else
    anime_set_default_ambient(0x30, 0x30, 0x30);
#endif

    stage_main_create_menu_root();
    g_sys_real.script_task = tsk_create_last(scenario_task_init, 0);
    stage_main_clear_cam_areas();
    g_stage_main_start_pad = g_sys_real.controller[0];

    g_sys_real.prev_stage_group = STAGE_GROUP_SIRO;
    g_sys_real.prev_stage_no = 0;
    g_sys_real.prev_stage_nai_no = 0;
    g_sys_real.exit_trigger = 0;

    pl_init_clear_globals();
    pl_init_load_wave_list();
    stage_main_find_wave_base();
    stage_main_load_waves(0);
    ene_main_load_waves();
    g_sys_real.unk_3b054 = 0x80;
    g_sys_real.stage_lighting_task = tsk_create_model_last(
        stage_setup_light_init, (unsigned int)&g_stage_main_light + ANIME_KIND_LIGHT,
        g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);

    if (g_stage_main_waves[g_sys_real.table_stage_group][g_sys_real.table_stage_nai_no][3]) {
        g_sys_real.skybox_mgr_task = tsk_create_last(stage_main_backdrop_init, 0);
    }

    stage_main_set_vram();
    g_sys_real.stage_graphics_task = tsk_create_solid_last(stage_main_model_init, 0);
    g_sys_real.gauge_task = tsk_create_last(gauge_init, 0);
    ene_util_clear_mgr();
    g_sys_real.dummy_task = g_ene_mgr.col_root = tsk_create_last(ene_common_parent_idle, 0);
    g_pl_tasks[0] = tsk_create_last(pl_main_starter_init, 0);
    g_sys_real.pl_mgr_task = g_pl_tasks[0];
    g_sys_real.pl_exists = 1;
    PRINTF(("v_Test_3d_init: req Enemy_Main_tsk a\n"));
    g_sys_real.enemy_main_task = tsk_create_last(Enemy_main, 0);

    fade_create_black(task);
    osViBlack(1);
    g_sys_real.task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    tsk_chg(stage_main_init_step_3);
}

void stage_main_init_step_3(Task *task, Obj *obj)
{
    stage_setup_clear_pad();
    PRINTF(("DOUCHU INIT 3 \n"));

    if (g_sys_real.demo_wave != 0xFFFF && g_sys_real.demo_mode != DEMO_MODE_OFF) {
        stage_main_clear_frames();
        demo_load_keys();
    }

    if ((g_sys_real.controller[1].btn_held_down & A_BUTTON) || g_sys_real.demo_wave == 0xFFFF) {
        joypad_clear_demo_keys();
        g_joypad_demo_rec = 1;
        stage_main_clear_frames();
    }

    tsk_chg(stage_main_start_stage);
}

void stage_main_start_stage(Task *task, Obj *obj)
{
    stage_setup_clear_pad();

    if (g_sys_real.stage_group == STAGE_GROUP_SHOP) {
        g_cam_obj->hidden &= ~1;
    }

    stage_main_place_pl();
    DOUCHU_CAMERA_INIT(0);
    stage_main_play_bgm(g_sys_real.bgm, g_sys->prev_bgm);
    stage_main_clear_flags();
    g_sys_real.no_enter_walk = 0;

    if (g_sys_real.enter_voice_pending) {
        pl_se_play_voice(g_pl_1, 12);
    }

    g_sys_real.enter_voice_pending = 0;
    tsk_chg(stage_main_wait_start);
}

void stage_main_wait_start(Task *task, Obj *obj)
{
    stage_setup_clear_pad();
    tsk_call(stage_main_run);

    g_sys_real.wait_frames--;
    if (g_sys_real.wait_frames == 0) {
        g_sys_real.started_mermaid_or_faint = pl_interact_is_in_mermaid_or_faint_state(g_pl_1);
        tsk_chg(stage_main_walk_in);
    }
}

void stage_main_walk_in(Task *task, Obj *obj)
{
    if (g_sys_real.no_enter_walk == 0 && !pl_interact_is_in_mermaid_or_faint_state(g_pl_1)) {
        g_pl_1->Pcontrol->forced_move = 1;
        g_pl_1->Pcontrol->forced_angle = g_pl_1->Pangle;
        g_pl_1->Pcontrol->swim_yaw = g_pl_1->Pangle << 6;
        g_sys_real.pl_controller[0].stick_magnitude = 0.5f;
        g_pl_1->Pcontrol->forced_speed = 0.5f;
    } else {
        stage_setup_clear_pad();
    }

    tsk_call(stage_main_run);

    if (!fade_in_by(task, 0x20)) {
        g_pl_1->Pcontrol->forced_move = 0;
        g_sys_real.no_enter_walk = 0;
        g_sys_real.pause_disabled = 0;
        tsk_chg(stage_main_run);
    }
}

void stage_main_run(Task *task, Obj *obj)
{
    Task *camera;
    ObjSolid *cam_obj;
    AnimeCamera *key;

    stage_main_update_cam_area();
    g_sys->trigger_id = 0;

    if (g_sys->paused != 0) {
        return;
    }

    ene_util_nop_5();

    if (g_pl_tasks[0] != NULL) {
        solid_atari_check_hits(g_ene_mgr.attack_root, g_ene_mgr.target_root);
        solid_atari_check_hits(g_ene_mgr.attack_root, g_pl_tasks[0]);
        solid_atari_check_hits(g_ene_mgr.attack_root, g_ene_mgr.breakable_root);
        solid_atari_check_hits(g_ene_mgr.attack_root, g_ene_mgr.enemy_root);
        solid_atari_check_hits(g_ene_mgr.attack_root, g_ene_mgr.attack_root);
        solid_atari_check_hits(g_ene_mgr.touch_root, g_pl_tasks[0]);
        solid_atari_check_hits(g_ene_mgr.ride_root, g_pl_tasks[0]);
        solid_atari_check_hits(g_pl_tasks[0], g_ene_mgr.target_root);
        solid_atari_check_hits(g_pl_tasks[0], g_ene_mgr.enemy_root);
        solid_atari_check_hits(g_pl_tasks[0], g_ene_mgr.breakable_root);
        solid_atari_check_hits(g_pl_tasks[0], g_ene_mgr.attack_root);
    }

    if (g_sys_real.cam_type != CAM_MODE_KOTEI && g_pl_1_sld->ty < g_sys_real.kill_plane_y + 200) {
        camera = cam_main_get_cam(g_pl_1);
        cam_obj = (ObjSolid *)camera->obj_head;
        key = (AnimeCamera *)(cam_obj->AModel & ANIME_REF_MASK);

        g_sys_real.cam_type = CAM_MODE_KOTEI;
        g_sys_real.cam_rail_x = key->eye.x;
        g_sys_real.cam_rail_y = key->eye.y;
        g_sys_real.cam_rail_z = key->eye.z;
        PRINTF(("CAMERA DEF   %d,%d,%d \n", g_sys_real.cam_rail_x, g_sys_real.cam_rail_y,
                g_sys_real.cam_rail_z));
        PRINTF(("CAMERA AREA1 %d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d \n"));
        PRINTF(("DOUCHU_CAMERA_IN %d,%d,%d,%d,%04x\n"));
    }

    if (g_pl_1_sld->ty < g_sys_real.kill_plane_y) {
        pl_se_play_voice(g_pl_1, 0x18);
        stage_setup_hurt_pl();
    }

    if (g_sys_real.pl_dead) {
        stage_setup_lock_input();
        g_sys->prev_bgm = 0;
        g_sys->bgm = 0;
        tsk_chg(stage_main_change_start);
    }

    stage_setup_update_floor();

#ifdef JAPAN_0
    if (g_sys->stage_change_flags && !g_sys->pl_dead) {
#else
    if (g_sys_real.stage_change_flags && !g_sys_real.pl_dead) {
#endif

        stage_setup_lock_input();
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        tsk_chg(stage_main_change_start);
    }
}

void stage_main_change_start(Task *task, Obj *obj)
{
    unsigned short stage;

    g_sys_real.pause_disabled = 1;
    fade_create_clear(task);

    stage = g_sys->next_stage_no;
    if (stage < 0x23A || stage >= 0x23C) {
        stage_main_fade_out_sounds();
    }

    tsk_chg(stage_main_change_fade);
}

void stage_main_change_fade(Task *task, Obj *obj)
{
    if (!fade_out_by(task, 0x20)) {
        g_sys->task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW
                                    | TASK_STATUS_GAME_UPDATE | TASK_STATUS_GAME_DRAW;
        g_sys->wait_frames = 4;
        g_sys_real.disable_graphics_tasks = 1;

        if (g_sys->stage_change_flags & STAGE_CHANGE_WARP) {
            g_sys_real.next_pos.x = g_pl_1_sld->tx;
            g_sys_real.next_pos.y = g_pl_1_sld->ty;
            g_sys_real.next_pos.z = g_pl_1_sld->tz;
            g_sys_real.next_pos.direction = g_pl_1->Pangle;
            tsk_chg(stage_main_exit_to_start_next);
        } else {
            g_sys_real.retraces_per_game_step = 1;
            tsk_chg(stage_main_change_clear);
        }
    }
}

void stage_main_change_clear(Task *task, Obj *obj)
{
    if (g_main_gfx_busy) {
        return;
    }

    scenario_stop();
    atk_main_end_all(g_pl_1, 0);
    amem_init(g_sys->memory_blocks, g_amem_heap, 0xA000);
    tsk_kill_with_children(g_sys->stage_graphics_task);

    if (g_sys->skybox_mgr_task != NULL) {
        tsk_kill_with_children(g_sys->skybox_mgr_task);
    }

    tsk_kill_with_children(g_sys->dummy_task);
    tsk_kill_with_children(g_sys->enemy_main_task);
    tsk_kill_with_children(g_sys->script_task);
    string_clear_all();
    window_init();
    window_set_styles(g_window_styles);

    if (g_sys_real.pl_dead) {
        switch (stage_pl_died()) {
            case 0:
                PRINTF(("REST_NAI\n"));
                game_step_set(GAME_STEP_GAME_OVER);
                break;

            case 1:
            case 2:
                g_sys->next_stage_no = g_sys->stage_no;
                g_sys->next_pos.cam_yaw_step = g_sys->cont_pos.cam_yaw_step;
                g_sys->next_pos.x = g_sys->cont_pos.x;
                g_sys->next_pos.y = g_sys->cont_pos.y;
                g_sys->next_pos.z = g_sys->cont_pos.z;
                g_sys->next_pos.direction = g_sys->cont_pos.direction;
                PRINTF(("CONT POS %d,%d,%d,%04x \n", g_sys->next_pos.x, g_sys->next_pos.y,
                        g_sys->next_pos.z, g_sys->next_pos.direction));
                tsk_chg(stage_main_change_stage);
                break;
        }
    } else {
        tsk_chg(stage_main_change_stage);
    }
}

void stage_main_change_stage(Task *task, Obj *obj)
{
    fade_create_black(task);
    g_sys->prev_stage_group = g_sys->stage_group;
    g_sys->prev_stage_no = g_sys->stage_no;
    g_sys->prev_stage_nai_no = g_sys->stage_nai_no;
    stage_main_clear_cam_areas();
    g_sys->stage_no = g_sys->next_stage_no;
    stage_main_set_stage();

    if (g_sys->stage_exit_sd_count && !g_sys_real.demo_mode) {
        stage_main_load_waves(0);
        tsk_chg(stage_main_change_load);
    } else if (stage_main_load_waves(1)) {
        tsk_chg(stage_main_change_load);
    } else {
        tsk_chg(KIRIKAE4);
    }
}

void KIRIKAE4(Task *task, Obj *obj)
{
    if (wave_uty_load_step(g_sys->stage_wave_list)) {
        PRINTF(("KIRIKAE4_end\n"));
        tsk_chg(stage_main_change_load);
        PRINTF(("KIRIKAE5\n"));
    }
}

void stage_main_change_load(Task *task, Obj *obj)
{
    if (g_sys->pl_dead || ene_main_waves_changed()) {
        PRINTF(("ENEMY_WAVE_TRANS_CHK \n"));
        wave_uty_clear_from(g_sys->stage_wave_end);
        PRINTF(("ENEMY_WAVE_TRANS \n"));
        ene_main_load_waves();
    }

    g_sys->skybox_mgr_task = NULL;

    if (g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3]) {
        g_sys->skybox_mgr_task = tsk_create_last(stage_main_backdrop_init, 0);
    }

    stage_main_set_vram();
    ene_util_clear_mgr();
    g_sys->dummy_task = g_ene_mgr.col_root = tsk_create(ene_common_parent_idle, 0);
    g_sys->stage_graphics_task = tsk_create_solid(stage_main_model_init, 0);
    PRINTF(("v_Test_3d_init: req Enemy_Main_tsk a\n"));
    g_sys->enemy_main_task = tsk_create_last(Enemy_main, 0);
    g_sys->script_task = tsk_create(scenario_task_init, 0);
    g_sys->stage_lighting_task->status &= ~TASK_STATUS_SUSPEND_UPDATE;
    g_sys->stage_lighting_task->status &= ~TASK_STATUS_SUSPEND_DRAW;

    if (g_sys->stage_group == STAGE_GROUP_SHOP) {
        g_sys->stage_change_flags |= STAGE_CHANGE_HIDE_CAM;
    }

    g_pl_tasks[0]->status &= ~(TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW);
    g_cam_obj->hidden &= ~1;

    if (g_sys->stage_change_flags & STAGE_CHANGE_SUSPEND_PL) {
        g_pl_tasks[0]->status |= TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    }
    if (g_sys->stage_change_flags & STAGE_CHANGE_HIDE_CAM) {
        g_cam_obj->hidden |= 1;
    }

    if (g_sys_real.demo_wave != 0xFFFF && g_sys_real.demo_mode != DEMO_MODE_OFF) {
        stage_main_clear_frames();
        demo_load_keys();
    }

    if ((g_sys->controller[1].btn_held_down & A_BUTTON) || g_sys_real.demo_wave == 0xFFFF) {
        stage_main_clear_frames();
        joypad_clear_demo_keys();
        g_joypad_demo_rec = 1;
    }

    g_sys_real.wait_frames = 4;
    tsk_chg(stage_main_change_wait);
}

void stage_main_change_wait(Task *task, Obj *obj)
{
    g_sys->wait_frames--;
    if (g_sys->wait_frames == 0) {
        tsk_chg(stage_main_change_end);
    }
}

void stage_main_change_end(Task *task, Obj *obj)
{
    stage_main_place_pl();
    PRINTF(("POS  C  %d \n", g_sys->cont_pos.cam_yaw_step));
    PRINTF(("POS  X  %d \n", g_sys->cont_pos.x));
    PRINTF(("POS  Y  %d \n", g_sys->cont_pos.y));
    PRINTF(("POS  Z  %d \n", g_sys->cont_pos.z));
    PRINTF(("POS  RY %08x \n", g_sys->cont_pos.direction));
    PRINTF(("POS1 X %d \n", g_sys->prev_pos.x));
    PRINTF(("POS1 Y %d \n", g_sys->prev_pos.y));
    PRINTF(("POS1 Z %d \n", g_sys->prev_pos.z));

    if (g_sys_real.pl_dead && g_sys_real.enter_voice_pending) {
        pl_interact_magic_start(g_pl_1);
    }

    DOUCHU_CAMERA_INIT(0);
    stage_setup_clear_pad();
    g_sys_real.pl_input_locked = 0;
    g_sys_real.task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    stage_main_set_bgm();
    PRINTF(("BGM_DATA_K %d,%d\n", g_sys_real.bgm, g_sys_real.prev_bgm));

    if (g_sys_real.pl_dead) {
        PRINTF(("SD ALL OFF \n"));
        SdSet2(SD_ALL_OFF);
        PRINTF(("BBBBBBBBBBBB BGM ON \n"));
        stage_main_play_bgm(g_sys_real.bgm, g_sys_real.prev_bgm);
    } else if (g_sys->prev_bgm != g_sys->bgm) {
        stage_main_play_bgm(g_sys_real.bgm, g_sys_real.prev_bgm);
    }

    if (g_sys_real.pl_dead) {
        pl_se_play_voice(g_pl_1, 12);
    }

    stage_main_clear_flags();
    vpak_init(0);
    tsk_chg(stage_main_wait_start);
}

void stage_main_exit_to_start_next(Task *task, Obj *obj)
{
    g_sys_real.pause_disabled = 1;
    game_step_set(GAME_STEP_START_NEXT);
}

void stage_main_model_init(Task *task, ObjSolid *obj)
{
    stage_main_set_model(task, obj);
    tsk_chg(stage_main_model_idle);
}

void stage_main_model_idle(Task *task, Obj *obj) {}

void stage_main_backdrop_init(Task *task, Obj *obj)
{
    unsigned short backdrop;
    unsigned int texels_offset;
    unsigned int pal_offset;
    unsigned int texels;
    unsigned int palette;
    ObjGbg *image;

    backdrop = g_stage_main_backdrops[g_sys->table_stage_group][g_sys->table_stage_nai_no];
    backdrop--;
    texels_offset = g_stage_main_backdrop_tex[backdrop];
    pal_offset = g_stage_main_backdrop_pals[backdrop];

    texels = wave_uty_get_addr(
                 g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3])
           + texels_offset - WAVE_SEGMENT_INDEX_ADDR(2);
    palette = wave_uty_get_addr(
                  g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3])
            + pal_offset - WAVE_SEGMENT_INDEX_ADDR(2);

    if (obj_alloc_front(task, 5, 1) == NULL) {
        tsk_kill(task);
        return;
    }

    image = (ObjGbg *)task->obj_head;
    image->tex_data = (unsigned char *)texels;
    image->pal_data = (unsigned char *)palette;
    image->w = 319.0f;
    image->min_x = 0;
    image->min_y = 16;
    image->max_x = 319;
    image->max_y = 224;
    image->tex_width = 640;
    image->tex_height = 240;
    image->flags = 0x2000 | 0x8 | 0x1;
    image->header.pri = 0;
    image->header.s_pri = 8;
    image->u = 0.0f;
    image->v = 0.0f;
    image->h = 239.0f;
    tsk_chg(stage_main_backdrop_main);
}

void stage_main_backdrop_main(Task *task, ObjGbg *image)
{
    stage_main_backdrop_scroll(image, 640, 136);
}

void stage_main_backdrop_scroll(ObjGbg *image, unsigned short width, unsigned short height)
{
    Task *camera;
    float src[2];
    Vec3f dir;
    ObjSolid *obj;
    AnimeCamera *key;

    if (g_sys->pl_exists == 1 && g_pl_1 != NULL) {
        camera = cam_main_get_cam(g_pl_1);
        obj = (ObjSolid *)camera->obj_head;
        key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    } else {
        key = g_sys_real.skybox_fallback_view;
    }

    if (key != NULL) {
        dir.x = key->eye.x - key->at.x;
        dir.y = key->eye.y - key->at.y;
        dir.z = key->eye.z - key->at.z;
        stage_setup_get_backdrop_pos(src, &dir, width, height);
        image->u = src[0];
        image->v = src[1];
    }
}

void stage_main_find_wave_base(void)
{
    unsigned short i;

    g_sys->stage_wave_base = 0;

    for (i = WAVE_DECODE_MAX - 1; i >= 0; i--) {
        if (WaveMem[i].wave_no != 0) {
            g_sys->stage_wave_base = i + 1;
            return;
        }
    }
}

int stage_main_load_waves(unsigned char poll)
{
    unsigned short n;
    unsigned short count;
    unsigned short first;
    unsigned short ids[5];

    g_sys_real.skybox_fallback_view = NULL;
    ids[2] = 0;
    ids[3] = 0;
    ids[4] = 0;
    ids[0] = WAVE_STATUS_UNI_TEX;

    n = 0;
    first = 10;
    count = 1;

    if (g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][1] != 0) {
        ids[count++] = g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][1];
    }
    if (g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][2] != 0) {
        ids[count++] = g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][2];
    }
    if (g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][0] != 0) {
        ids[count++] = g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][0];
    }
    if (g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3] != 0) {
        ids[count++] = g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3];
    }
    if (ids[4] && WaveMem[g_sys->stage_wave_base + 4].wave_no != ids[4]) {
        first = 4;
    }
    if (ids[3] && WaveMem[g_sys->stage_wave_base + 3].wave_no != ids[3]) {
        first = 3;
    }
    if (WaveMem[g_sys->stage_wave_base + 2].wave_no != ids[2]) {
        first = 2;
    }
    if (WaveMem[g_sys->stage_wave_base + 1].wave_no != ids[1]) {
        first = 1;
    }
    if (WaveMem[g_sys->stage_wave_base + 0].wave_no != ids[0]) {
        first = 0;
    }
    if (first != 10) {
        wave_uty_clear_from(g_sys->stage_wave_base + first);
    }

    PRINTF(("TENNKAI %d %d\n", first, count));

    switch (first) {
        case 0:
            g_sys->stage_wave_list[0] = WAVE_STATUS_UNI_TEX;
            n = 1;

        case 1:
            g_sys->stage_wave_list[n] =
                g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][1];
            if (g_sys->stage_wave_list[n] != 0) {
                n++;
            }

        case 2:
            g_sys->stage_wave_list[n] =
                g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][2];
            if (g_sys->stage_wave_list[n] != 0) {
                n++;
            }

        case 3:
            g_sys->stage_wave_list[n] =
                g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][0];
            if (g_sys->stage_wave_list[n] != 0) {
                n++;
            }

        case 4:
            g_sys->stage_wave_list[n] =
                g_stage_main_waves[g_sys->table_stage_group][g_sys->table_stage_nai_no][3];
            if (g_sys->stage_wave_list[n] != 0) {
                n++;
            }

            g_sys->stage_wave_list[n] = 0;
            g_sys->stage_wave_end = g_sys->stage_wave_base + count;

            if (g_sys->stage_wave_list[0] == 0) {
                return 1;
            }

            if (!poll) {
                wave_uty_load_list(g_sys->stage_wave_list);
                return 1;
            }

            return wave_uty_load_step(g_sys->stage_wave_list);
    }

    return 1;
}

void stage_main_set_vram(void)
{
    PRINTF(("vram tenkai go !! \n"));
    g_vram_planes = NULL;
    g_vram_nodes = NULL;

    if (g_stage_main_planes[g_sys->table_stage_group][g_sys->table_stage_nai_no] != NULL) {
        PRINTF(("vram tenkai ikkatu !! \n"));
        g_vram_planes = g_stage_main_planes[g_sys->table_stage_group][g_sys->table_stage_nai_no];
        g_vram_planes =
            (ColPlane *)(wave_uty_get_addr(g_stage_main_models[g_sys->table_stage_group]
                                                              [g_sys->table_stage_nai_no]
                                                                  .stage_wave)
                         + (unsigned int)g_vram_planes - WAVE_SEGMENT_ADDR);

        PRINTF(("vram tenkai bunkatu !! \n"));
        g_vram_nodes = g_stage_main_trees[g_sys->table_stage_group][g_sys->table_stage_nai_no];
        g_vram_nodes =
            (ColNode *)(wave_uty_get_addr(
                            g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no]
                                .stage_wave)
                        + (unsigned int)g_vram_nodes - WAVE_SEGMENT_ADDR);
    }
}

void stage_main_clear_flags(void)
{
    g_sys_real.pl_dead = 0;
    g_sys_real.stage_change_flags = 0;
    g_sys_real.trigger_id = 0;
    g_sys_real.stage_exit_pl = 0;
    g_sys_real.pl_input_locked = 0;
    g_sys_real.pl_event_mode = 0;
    g_sys_real.wait_frames = 7;
    g_sys_real.retraces_per_game_step = 2;
    g_sys_real.disable_graphics_tasks = 0;
}

void stage_main_clear_tasks(void)
{
    g_sys->pl_mgr_task = 0;
    g_sys->dummy_task = 0;
    g_sys->enemy_main_task = 0;
    g_sys->skybox_mgr_task = NULL;
    g_sys->stage_lighting_task = NULL;
    g_sys->gauge_task = NULL;
    g_sys->stage_graphics_task = 0;
    g_sys->unk_cf900 = 0;
    g_sys->unk_cf904 = 0;
}

void stage_main_clear_subtasks(void)
{
    g_sys->dummy_task = 0;
    g_sys->enemy_main_task = 0;
    g_sys->skybox_mgr_task = NULL;
    g_sys->gauge_task = 0;
    g_sys->stage_graphics_task = 0;
}

void stage_main_set_stage(void)
{
    stage_set_group();
    stage_main_set_table();
    stage_setup_set_area();
}

void stage_main_set_table(void)
{
    if (g_sys->stage_group == STAGE_GROUP_SIRO && g_sys->stage_no >= 90) {
        if (g_sys->stage_no < 128) {
            g_sys->table_stage_group = STAGE_TABLE_CASTLE_2;
            g_sys->table_stage_nai_no = g_sys->stage_nai_no - 90;
        } else {
            g_sys->table_stage_group = STAGE_TABLE_CASTLE_3_4;
            g_sys->table_stage_nai_no = g_sys->stage_nai_no - 128;
        }
    } else {
        g_sys->table_stage_group = g_sys->stage_group;
        g_sys->table_stage_nai_no = g_sys->stage_nai_no;
    }
}

void stage_main_place_cam(void)
{
    AnimeCamera *key;
    Task *camera;
    ObjSolid *obj;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    camera = cam_main_get_cam(g_pl_1);
    obj = (ObjSolid *)camera->obj_head;
    key = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);

    if (g_sys_real.stage_change_cam_dist != 0) {
        z = g_sys_real.stage_change_cam_dist;
        solid_atari_rotate(0, g_sys_real.stage_change_cam_yaw_step, 0, &x, &y, &z);
    } else if (g_sys->prev_stage_group == STAGE_GROUP_SHOP) {
        y = 0.0f;
        z = 100.0f;
        x = -100.0f;
    } else {
        switch (g_sys->stage_group) {
            case STAGE_GROUP_DOUCHU:
                y = 0.0f;
                x = 100.0f;
                z = 150.0f;
                break;

            case STAGE_GROUP_MACHI:
                y = 0.0f;
                x = 100.0f;
                z = 100.0f;
                break;

            case STAGE_GROUP_SIRO:
            default:
                x = 0.0f;
                y = 0.0f;
                z = -40.0f;
                break;
        }
    }

    key->at.x = g_pl_1_sld->tx;
    key->at.y = g_pl_1_sld->ty + 20.0f;
    key->at.z = g_pl_1_sld->tz;
    key->eye.y = g_pl_1_sld->ty + 21.0f;

    solid_atari_rotate(0, g_pl_1->Pangle, 0, &x, &y, &z);
    key->eye.x = g_pl_1_sld->tx + x;
    key->eye.z = g_pl_1_sld->tz + z;
    PRINTF(("KIRIKAE PLAYER %f,%f \n", x, z));
}

void stage_main_create_menu_root(void)
{
    g_tsk_default_status[0] = TASK_STATUS_MENU_UPDATE | TASK_STATUS_MENU_DRAW;
    g_sys_real.menu_tasks[0] = tsk_create_last(play_task_nop, 0);
    stage_main_create_menu_tasks();
}

void stage_main_create_menu_tasks(void)
{
    unsigned char i = 26;

    g_tsk_default_status[0] = TASK_STATUS_MENU_UPDATE | TASK_STATUS_MENU_DRAW;
    g_sys_real.menu_tasks[1] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_sys_real.menu_tasks[2] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);

    while (i--) {
        obj_alloc_back(g_sys_real.menu_tasks[2], OBJ_KIND_SOLID, 1);
        g_sys_real.menu_tasks[2]->obj_tail->kind |= 0x80;
    }

    g_sys_real.menu_tasks[3] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_sys_real.menu_tasks[4] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_sys_real.menu_tasks[5] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_sys_real.menu_tasks[6] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_sys_real.menu_tasks[7] = tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
    g_tsk_default_status[0] = TASK_STATUS_GAME_UPDATE | TASK_STATUS_GAME_DRAW;
}

void stage_main_place_pl(void)
{
    g_sys->prev_pos.cam_yaw_step = g_sys->cont_pos.cam_yaw_step;
    g_sys->prev_pos.x = g_sys->cont_pos.x;
    g_sys->prev_pos.y = g_sys->cont_pos.y;
    g_sys->prev_pos.z = g_sys->cont_pos.z;
    g_sys->prev_pos.direction = g_sys->cont_pos.direction;
    g_sys->cont_pos.cam_yaw_step = g_sys->next_pos.cam_yaw_step;
    g_sys->cont_pos.x = g_sys->next_pos.x;
    g_sys->cont_pos.y = g_sys->next_pos.y;
    g_sys->cont_pos.z = g_sys->next_pos.z;
    g_sys->cont_pos.direction = g_sys->next_pos.direction;
    PRINTF(("PLAYER POS SET1 %d,%d,%d,%x\n", g_sys->cont_pos.x, g_sys->cont_pos.y,
            g_sys->cont_pos.z, g_sys->cont_pos.direction));
    pl_init_reset_to_entry();
}

void DOUCHU_CAMERA_INIT(unsigned char mode)
{
    stage_main_update_cam_area();
    PRINTF(("DOUCHU_CAMERA_INIT %d,%d\n", g_sys_real.stage_group, mode));

    switch (g_sys_real.stage_group) {
        case STAGE_GROUP_SIRO:
            if (g_cam_task->Centry_param == 0x10) {
                g_cam_task->Ctarget_dist = 35.0f;
            } else {
                g_cam_task->Ctarget_dist = 80.0f;
            }
            break;

        case STAGE_GROUP_DOUCHU:
            if (g_cam_task->Centry_param == 0x10) {
                g_cam_task->Ctarget_dist = 45.0f;
            } else {
                g_cam_task->Ctarget_dist = 90.0f;
            }
            break;

        case STAGE_GROUP_MACHI:
        default:
            if (g_cam_task->Centry_param == 0x10) {
                g_cam_task->Ctarget_dist = 32.0f;
            } else {
                g_cam_task->Ctarget_dist = 90.0f;
            }
            break;
    }

    cam_main_reset_to_stage(mode);

    if (g_sys->stage_change_flags & STAGE_CHANGE_SET_CAM) {
        g_cam_task->Ctarget_dist = g_sys_real.stage_change_cam_dist;
        g_cam_task->Centry_param = g_sys_real.stage_change_cam_yaw_step;
    }
}

void stage_main_set_model(Task *task, ObjSolid *obj)
{
    tsk_set_model_waves(
        task, g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].id,
        (Gfx *)((unsigned int)
                    g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no]
                        .list
                | ANIME_GLIST_RELOAD),
        0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f,
        g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].stage_wave,
        g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].tex_wave,
        g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].area_tex_wave);
    obj->header.pri = 1;
    obj->cull = 0;

    if (g_stage_main_extra_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].id != 0) {
        if (obj_alloc_back(task, 2, 1) == NULL) {
            tsk_kill(task);
            return;
        }

        obj = (ObjSolid *)task->obj_tail;
        tsk_set_model_waves(
            task, g_stage_main_extra_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].id,
            g_stage_main_extra_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].list,
            0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f,
            g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].stage_wave,
            g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].tex_wave,
            g_stage_main_models[g_sys->table_stage_group][g_sys->table_stage_nai_no].area_tex_wave);
        obj->header.pri = 1;
        obj->cull = 0;
    }

    obj->header.s_pri = 1;
}

void stage_main_clear_cam_areas(void)
{
    unsigned short i;

    g_sys_real.cam_type = CAM_MODE_SIRO;
    g_sys_real.cam_rail_x = 0;
    g_sys_real.cam_rail_y = 0;
    g_sys_real.cam_rail_z = 0;

    for (i = 0; i < 10; i++) {
        g_sys_real.cam_areas[i].type = 0;
        g_sys_real.cam_areas[i].max_x = 0;
        g_sys_real.cam_areas[i].max_y = 0;
        g_sys_real.cam_areas[i].max_z = 0;
        g_sys_real.cam_areas[i].min_x = 0;
        g_sys_real.cam_areas[i].min_y = 0;
        g_sys_real.cam_areas[i].min_z = 0;
        g_sys_real.cam_areas[i].rail_x = 0;
        g_sys_real.cam_areas[i].rail_y = 0;
        g_sys_real.cam_areas[i].rail_z = 0;
    }
}

void stage_main_run_obj_tasks(void)
{
    Task *task = g_sys->enemy_main_task;
    unsigned short level;

    task->exec[1](task, task->obj_head);
    PRINTF(("ENEMY LOOP OK1 \n"));

    level = task->level;
    for (task = task->next; task != NULL && level < task->level; task = task->next) {
        if ((unsigned int)task->exec[1] == (unsigned int)ene_main_setup_stage) {
            task->exec[1](task, task->obj_head);
        }
    }

    PRINTF(("ENEMY LOOP OK2 \n"));
    task = g_ene_mgr.touch_root;
    PRINTF(("ENEMY LOOP OK3 \n"));

    level = task->level;
    for (task = task->next; task != NULL && level < task->level; task = task->next) {
        if ((unsigned int)task->exec[1] == (unsigned int)ene_stage_misc_set_defaults
            || (unsigned int)task->exec[1] == (unsigned int)ene_stage_misc_add_cam_area) {
            task->exec[1](task, task->obj_head);
        }
    }

    PRINTF(("ENEMY LOOP OK4 \n"));
}

void stage_main_update_cam_area(void)
{
    unsigned short i;

    g_cam_task->Cmode = g_sys_real.cam_type;
    g_cam_task->Cpoint_x = g_sys_real.cam_rail_x;
    g_cam_task->Cpoint_y = g_sys_real.cam_rail_y;
    g_cam_task->Cpoint_z = g_sys_real.cam_rail_z;
    g_cam_task->Centry_param = g_sys_real.next_pos.cam_yaw_step;

    for (i = 0; i < 10 && g_sys_real.cam_areas[i].type != 0; i++) {
        PRINTF(("SET DATA LOOP \n"));

        if (g_pl_1_sld->tx < g_sys_real.cam_areas[i].max_x
            && g_sys_real.cam_areas[i].min_x < g_pl_1_sld->tx
            && g_pl_1_sld->ty < g_sys_real.cam_areas[i].max_y
            && g_sys_real.cam_areas[i].min_y < g_pl_1_sld->ty
            && g_pl_1_sld->tz < g_sys_real.cam_areas[i].max_z
            && g_sys_real.cam_areas[i].min_z < g_pl_1_sld->tz) {
            g_cam_task->Cmode = g_sys_real.cam_areas[i].type & 0x7F;
            g_cam_task->Cpoint_x = g_sys_real.cam_areas[i].rail_x;
            g_cam_task->Cpoint_y = g_sys_real.cam_areas[i].rail_y;
            g_cam_task->Cpoint_z = g_sys_real.cam_areas[i].rail_z;
            PRINTF(("SET DATA SET \n"));

            return;
        }
    }
}

void stage_main_fade_out_sounds(void)
{
    g_sys->stage_exit_sd_count = 0;

    if (g_sys->next_stage_no >= STAGE_FIRST_BOMBER + 1 || g_sys->pl_dead != 0) {
        g_sys->stage_exit_sd_count++;
        SdSet2(SD_FADE_OUT_FAST);
        return;
    }

    if (((g_sys->stage_no >= 300 || g_sys->next_stage_no >= 300)
         && stage_main_get_next_bgm() != g_sys->bgm)
        || (stage_main_get_next_bgm() & g_sys_real.bgm & 0x4000)) {
        g_sys->stage_exit_sd_count++;
        SdSet2(SD_FADE_OUT_FAST);
    }

    if (g_sys->stage_no == 0x154 || g_sys->stage_no == 0x172 || g_sys->stage_no == 0x6F) {
        g_sys->stage_exit_sd_count++;
        SdSet2(0x27D | SD_SE_FADE_OUT);
    }

    if (g_sys->stage_no == 300) {
        g_sys->stage_exit_sd_count++;
        SdSet2(0x27E | SD_SE_FADE_OUT);
    }

    if (g_sys->stage_no == 0x172) {
        g_sys->stage_exit_sd_count++;
        SdSet2(0x160 | SD_SE_FADE_OUT);
    }

    if (g_sys->stage_no == 0x152) {
        g_sys->stage_exit_sd_count++;
        SdSet2(0x161 | SD_SE_FADE_OUT);
    }

    if (g_sys->stage_no == 0x31 || g_sys->stage_no == 0x85 || g_sys->stage_no == 0xBA
        || g_sys->stage_no == 0xBD) {
        g_sys->stage_exit_sd_count++;
        SdSet2(0x2AD | SD_SE_FADE_OUT);
    }
}

void stage_main_play_bgm(unsigned short bgm, unsigned short prev_bgm)
{
    if (bgm & 0x8000) {
        PRINTF(("ECHO SET -----------------------------------------------\n"));
        sd_main_enable_echo();
    } else if (prev_bgm & 0x8000) {
        sd_main_disable_echo();
    }

    if (bgm & 0xFF) {
        SdSet2(bgm & 0xFF);
    }
}

void stage_main_set_bgm(void)
{
    g_sys->prev_bgm = g_sys->bgm;
    g_sys->bgm = stage_main_get_bgm(g_sys_real.prev_bgm);
}

unsigned short stage_main_get_bgm(unsigned short last)
{
    unsigned short bgm = g_stage_main_bgms[g_sys->table_stage_group][g_sys->table_stage_nai_no];

    if (g_sys_real.area == 0 && bgm == 0x24 && g_save.has_weapon_2[0] != 0) {
        bgm = 0x23;
    }
    if (g_sys_real.stage_no == 0x1D1 && g_sys_real.prev_stage_nai_no == 0) {
        bgm = 0x24;
    }
    if (g_sys_real.prev_stage_no == 0x1D2 && g_save.has_weapon_2[0] != 0) {
        bgm = 0x18;
    }
    if (last == 0x18 && bgm == 0x16) {
        bgm = 0x18;
    }
    if (bgm == 0x1E && g_save.seen_great_stage_plan_scene != 0) {
        bgm = 0x1F;
    }
    if (g_sys_real.stage_no == 0x167 && g_save.chr_joined[3] != 0) {
        bgm = 0x6B;
    }
    if (g_sys_real.prev_stage_no == 0x14E) {
        bgm = 0x53;
    }

    if ((g_sys_real.stage_no == 0x1A || g_sys_real.stage_no == 0x16)
        && g_save.has_miracle_item[1] != 0) {
        bgm = 0x1B;
    }

    return bgm;
}

unsigned short stage_main_get_next_bgm(void)
{
    unsigned char stage_group = g_sys->stage_group;
    unsigned char table_group = g_sys->table_stage_group;
    unsigned short stage_no = g_sys->stage_no;
    unsigned short stage_nai_no = g_sys->stage_nai_no;
    unsigned short bgm;
    unsigned short table_nai_no = g_sys->table_stage_nai_no;

    g_sys->stage_no = g_sys->next_stage_no;
    stage_set_group();
    stage_main_set_table();
    bgm = stage_main_get_bgm(g_sys_real.bgm);

    g_sys->stage_group = stage_group;
    g_sys->table_stage_group = table_group;
    g_sys->stage_no = stage_no;
    g_sys->stage_nai_no = stage_nai_no;
    g_sys->table_stage_nai_no = table_nai_no;

    return bgm;
}

void stage_main_clear_frames(void)
{
    g_sys_real.game_loops_count = 0;
    g_sys_real.mode_frame_count = 0;
    g_math_rand_state = 0;
    g_ene_mgr.rand_state = 0;
}
