/*
 * Author: Osamu Maruyama (likely)
 */

#include "enemy/ene_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_stage.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/game_step.h"
#include "sys/gfx_data.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"

// clang-format off

// <<<<< bss >>>>>
unsigned char g_ene_main_total_enemy_suu;
// clang-format on

int ene_main_waves_changed(void)
{
    StageDef *stage = g_ene_stage_defs[g_sys->stage_no];

    if (g_sys->load_waves_function != stage->load_waves_function) {
        return 1;
    }

    return 0;
}

void ene_main_load_waves(void)
{
    StageDef *stage = g_ene_stage_defs[g_sys->stage_no];

    PRINTF((" Enemy_wave1 %d\n", g_sys->stage_no));
    g_sys->load_waves_function = stage->load_waves_function;
    g_sys->load_waves_function();
    PRINTF((" Enemy_wave2 \n"));
}

void Enemy_main(Task *task, ObjSolid *obj)
{
    PRINTF((" Enemy_main start \n"));
    g_sys = &g_sys_real;

#ifdef JAPAN_0
    g_ene_mgr.main_task = task;
#endif

    g_ene_mgr.next_id = 1;
    g_ene_mgr.unk_10a = 0;
    g_ene_mgr.limits[0] = 20;
    g_ene_mgr.limits[1] = 15;
    g_ene_mgr.limits[2] = 20;
    g_ene_mgr.limits[3] = 5;
    g_ene_mgr.limits[4] = 20;
    g_ene_mgr.spawn_limit = 60;

#ifndef JAPAN_0
    g_ene_mgr.main_task = task;
#endif

    g_ene_mgr.unk_104 = 1.0f;

#ifdef JAPAN_0
    if (g_sys->controller[0].btn_held_down & R_CBUTTONS) {
        g_ene_mgr.col_root = task;
        g_ene_mgr.breakable_root = task;
        g_ene_mgr.water_root = task;
        g_ene_mgr.target_root = task;
        g_ene_mgr.touch_root = task;
        g_ene_mgr.enemy_root = task;
        g_ene_mgr.ride_root = task;
        g_ene_mgr.unk_d1[0] = 1;
        g_ene_mgr.attack_root = task;

        return;
    }
#endif
    g_ene_mgr.breakable_root = tsk_create_last_from(g_ene_mgr.col_root, ene_common_parent_idle, 0);
    g_ene_mgr.water_root = tsk_create_last(ene_common_parent_idle, 0);
    g_ene_mgr.target_root = tsk_create_last(ene_common_parent_idle, 0);
    g_ene_mgr.touch_root = tsk_create_last(ene_common_parent_idle, 0);
    g_ene_mgr.enemy_root = tsk_create_last_from(g_ene_mgr.touch_root, ene_common_parent_idle, 0);
    g_ene_mgr.ride_root = tsk_create_last_from(g_ene_mgr.col_root, ene_common_parent_idle, 0);
    g_ene_mgr.attack_root = tsk_create_last_from(g_ene_mgr.touch_root, ene_common_parent_idle, 0);
    flag_clear_all_temp();
    g_ene_mgr.rec_steps = 0;
    g_ene_mgr.rec_inputs = 0;

#ifdef JAPAN_0
    if (g_sys->controller[0].btn_held_down & U_CBUTTONS) {
        g_ene_mgr.unk_d1[0] = 1;
    }
#endif

    PRINTF((" Enemy_main start2 \n"));
    tsk_chg(ene_main_setup_stage);
}

void ene_main_setup_stage(Task *task, ObjSolid *obj)
{
    StageDef *stage;
    EneGrid *grid;
    Task *object;
    Task *holder;

    if (g_pl_1_sld == NULL && g_pl_2_sld == NULL) {
        PRINTF(("enemy no_player error \n"));
        return;
    }

    if (g_pl_1_sld != NULL) {
        g_ene_mgr.player = g_pl_1_sld;
    }

    g_sys = &g_sys_real;
    g_ene_mgr.unk_28 = 0;
    g_ene_mgr.spawns = NULL;
    g_ene_mgr.spawn_source_text = NULL;
    g_ene_mgr.wave_spawns = NULL;
    g_ene_mgr.cells = NULL;
    g_ene_mgr.grid_header = NULL;

    stage = g_ene_stage_defs[g_sys->stage_no];
    if (stage != NULL) {
        g_ene_mgr.spawns = stage->spawns;
        g_ene_mgr.spawn_source_text = stage->spawn_source_text;
        g_ene_mgr.wave_no = stage->wave_no;
        g_ene_mgr.grid_header = grid = (EneGrid *)GetAddress((int)stage->grid, stage->wave_no);
        g_ene_mgr.wave_spawns = (EneSpawn *)GetAddress((int)stage->wave_spawns, stage->wave_no);

        g_ene_mgr.cells = (EneSpawn **)GetAddress((int)stage->cells, stage->wave_no);
        if (g_ene_mgr.cells != NULL) {
            g_ene_mgr.cell_x = grid->cell_x;
            g_ene_mgr.cell_y = grid->cell_y;
            g_ene_mgr.cell_z = grid->cell_z;
            g_ene_mgr.center_x = grid->center_x;
            g_ene_mgr.center_y = grid->center_y;
            g_ene_mgr.center_z = grid->center_z;
            g_ene_mgr.size_x = grid->size_x;
            g_ene_mgr.size_y = grid->size_y;
            g_ene_mgr.size_z = grid->size_z;
        }

        g_ene_mgr.spawn_radius = 1;
        g_ene_mgr.flags = 0;

        if (g_ene_mgr.spawns != NULL) {
            for (g_ene_main_total_enemy_suu = 0;; g_ene_main_total_enemy_suu++) {
                g_ene_spawn = (EneSpawn *)((unsigned char *)g_ene_mgr.spawns
                                           + g_ene_main_total_enemy_suu * sizeof(EneSpawn));
                g_ene_def = g_ene_spawn->def;

                if (g_ene_spawn->def == NULL) {
                    break;
                }

                holder = ene_util_get_parent(task, g_ene_spawn_categories[g_ene_def->type - 1]);
                if (holder != NULL) {
                    object = tsk_create_model_wave_last_from(
                        holder, g_ene_spawn_funcs[g_ene_def->type - 1], 0,
                        (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
                        0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0,
                        g_ene_spawn_waves[g_ene_def->type - 1]);
                    if (object != NULL) {
                        ene_util_spawn_init(object, g_ene_spawn);
                    }
                }
            }
        }

        if (g_ene_mgr.wave_spawns != NULL) {
            for (g_ene_main_total_enemy_suu = 0;; g_ene_main_total_enemy_suu++) {
                g_ene_spawn = (EneSpawn *)((unsigned char *)g_ene_mgr.wave_spawns
                                           + g_ene_main_total_enemy_suu * sizeof(EneSpawn));
                g_ene_def = g_ene_spawn->def;
                g_ene_def = (EneDef *)GetAddress((int)g_ene_def, g_ene_mgr.wave_no);
                if (g_ene_def == NULL) {
                    break;
                }

                holder = ene_util_get_parent(task, g_ene_spawn_categories[g_ene_def->type - 1]);
                if (holder != NULL) {
                    object = tsk_create_model_wave_last_from(
                        holder, g_ene_spawn_funcs[g_ene_def->type - 1], 0,
                        (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
                        0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0,
                        g_ene_spawn_waves[g_ene_def->type - 1]);
                    if (object != NULL) {
                        ene_util_spawn_init(object, g_ene_spawn);
                    }
                }
            }
        }
    }

#ifdef JAPAN_0
    PRINTF(("total_enemy_suu %d\n", g_ene_main_total_enemy_suu));
#endif

    tsk_chg(ene_main_run);
}

int ene_main_search_id(Task *task, int step)
{
    unsigned char start = g_ene_mgr.search_id;
    Task *cur;
    unsigned short level;

    do {
        g_ene_mgr.search_id += step;
        level = task->level;
        for (cur = task->next; cur != NULL && cur->level >= level; cur = cur->next) {
            if (cur->exec[0] == ene_util_before && cur->Eid == g_ene_mgr.search_id) {
                return 1;
            }
        }

        cur = g_ene_mgr.col_root;
        level = cur->level;
        for (cur = cur->next; cur != NULL && cur->level >= level; cur = cur->next) {
            if (cur->exec[0] == ene_util_before && cur->Eid == g_ene_mgr.search_id) {
                return 1;
            }
        }
    } while (start != g_ene_mgr.search_id);

    return 0;
}

void ene_main_run(Task *task, ObjSolid *obj)
{
    g_ene_mgr.last_spawn_count = g_ene_mgr.spawn_count;
    g_ene_mgr.spawn_count = 0;
    g_ene_mgr.frame++;
    ene_util_rand(10);

    if (g_pl_1_sld != NULL) {
        g_ene_mgr.player = g_pl_1_sld;
        g_ene_mgr.pl_task = g_pl_1;
    }

    if (g_ene_mgr.cells != NULL) {
        ene_spawn_near_pl(task);
    }
}

void ene_main_next_mode(Task *task, ObjSolid *obj)
{
    g_sys = &g_sys_real;
    string_clear_all();
    game_step_next_mode();
}
