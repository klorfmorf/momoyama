/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/play.h"
#include "segments.h"
#include "bomber/bomber.h"
#include "boss3d/boss3d_battle.h"
#include "diary/diary.h"
#include "douchu/pl_init.h"
#include "douchu/stage_main.h"
#include "gameover/gameover.h"
#include "opening/opening.h"
#include "pause/atlas.h"
#include "pause/sketch.h"
#include "pause/status.h"
#include "sys/demo.h"
#include "sys/fade.h"
#include "sys/game_step.h"
#include "sys/main.h"
#include "sys/obj_alloc.h"
#include "sys/rom_file.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "title/title.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>

// clang-format on

void play_main(void)
{
    void (*table[3])(void) = { play_init, play_run, play_end };

    table[g_sys->mode]();
}

void play_init(void)
{
    play_start_stage();
    g_sys_real.disable_graphics_tasks = 0;
    game_step_next_mode();
}

void play_run(void)
{
    save_update_play_time();

    if (g_sys_real.paused == 0) {
        if ((g_sys_real.controller[0].btn_pressed & START_BUTTON)
            && (g_sys_real.stage_change_flags == 0) && (g_sys_real.stage_group != STAGE_GROUP_SHOP)
            && (g_sys_real.stage_group < STAGE_GROUP_BOMBER) && (scenario_is_running() == 0)
            && (g_sys_real.pause_disabled == 0) && (g_sys_real.stage_change_flags == 0)
            && (g_sys_real.pl_dead == 0) && (g_sys_real.demo_mode == DEMO_MODE_OFF)) {
            PRINTF(("PAUSE ON\n"));
            g_sys_real.paused = 1;
            g_sys_real.pause_state = PAUSE_FADE_OUT;
            g_sys_real.pause_close_state = PAUSE_CLOSE_NONE;
            SdSet2(SD_VOLUME_DOWN);
        }
    } else {
        play_pause();
    }
}

void play_end(void)
{
    string_clear_all();
    tsk_kill_with_children(g_tsk_list.head);
    g_sys->mode_end = 1;
}

void play_pause(void)
{
    unsigned short delay;
    unsigned short count;
    LoadedFile *entry;

    switch (g_sys->pause_state) {
        case PAUSE_FADE_OUT:
            fade_create_clear(g_tsk_list.head);
            g_sys_real.task_disabled_status |= TASK_STATUS_GAME_UPDATE;
            g_sys_real.pause_state++;
            break;

        case PAUSE_STOP_DRAW:
            if (fade_out(g_tsk_list.head) == 0) {
                g_sys->task_disabled_status |= TASK_STATUS_GAME_DRAW;
                scenario_stop();
                g_sys_real.disable_graphics_tasks = 1;
                osViBlack(1);
                g_sys_real.pause_state++;
            }
            break;

        case PAUSE_DELETE_TASKS:
            if (g_main_gfx_busy == 0) {
                obj_alloc_free_from(g_tsk_list.head, &g_sys->fade->header, 1);
                tsk_kill_with_children(g_sys_real.menu_tasks[2]);
                tsk_kill_with_children(g_sys_real.menu_tasks[3]);
                tsk_kill_with_children(g_sys_real.menu_tasks[4]);
                tsk_kill_with_children(g_sys_real.menu_tasks[5]);
                tsk_kill_with_children(g_sys_real.menu_tasks[6]);
                tsk_kill_with_children(g_sys_real.menu_tasks[7]);

                g_sys->pause_file_clobber_end = 0;
                g_sys->wait_frames = 3;
                g_sys->pause_state++;
                g_sys->retraces_per_game_step = 1;
            }
            break;

        case PAUSE_LOAD_OBJ:
            if (g_sys->wait_frames-- == 0) {
                rom_file_load(FILE_PAUSE_OBJ, _pause_objSegmentStart);
                PRINTF(("ATLAS RAM %08x\n", _pause_objSegmentStart));
                g_sys->pause_state++;
            }
            break;

        case PAUSE_CREATE:
            play_use_temp_file_slot(WaveMem[g_sys->stage_file_base + 1].data);
            g_tsk_default_status[0] = TASK_STATUS_MENU_UPDATE | TASK_STATUS_MENU_DRAW;
            g_sys_real.disable_graphics_tasks = 0;

            if (g_sys_real.pause_show_map == 0
                || (g_sys_real.stage_group == STAGE_GROUP_SIRO
                    && g_save.has_area_map[g_sys_real.SIRO_NO] == 0)
                || ((g_sys_real.stage_group == STAGE_GROUP_DOUCHU
                     || g_sys_real.stage_group == STAGE_GROUP_MACHI)
                    && g_save.has_large_map == 0)) {
                g_sys_real.pause_show_map = 0;
                init_sp_screen();
                status_create(g_sys_real.menu_tasks[1]);
            } else if (g_sys->stage_group == STAGE_GROUP_SIRO) {
                init_sp_screen();
                sketch_create(g_sys_real.menu_tasks[1], g_stats.character, 0, 0, 0, g_sys->SIRO_NO,
                              g_sys->floor, g_sys->room, g_save.area_map_flags[g_sys->SIRO_NO]);
            } else {
                for (count = 0; g_save.map_point_reached[count] != 0; count++) {
                }
                atlas_create(g_sys_real.menu_tasks[1], 0, count, g_stats.character, g_sys->stage_no,
                             g_pl_1_sld->tx, g_pl_1_sld->tz);
            }

            g_sys_real.wait_frames = 3;
            g_sys_real.pause_state++;
            break;

        case PAUSE_RUN:
            if (g_sys->wait_frames-- == 0) {
                osViBlack(0);
            }

            if ((g_sys_real.stage_group == STAGE_GROUP_SIRO
                 && g_save.has_area_map[g_sys_real.SIRO_NO] != 0)
                || ((g_sys_real.stage_group == STAGE_GROUP_DOUCHU
                     || g_sys_real.stage_group == STAGE_GROUP_MACHI)
                    && g_save.has_large_map != 0)) {
                if (g_sys->controller[0].btn_pressed & Z_TRIG) {
                    g_sys_real.pause_show_map = (g_sys->pause_show_map & 1) ^ 1;
                    g_sys_real.pause_close_state = PAUSE_CLOSE_START;
                    g_sys_real.pause_state++;
                }
            }

            if (g_sys->controller[0].btn_pressed & START_BUTTON) {
                if (g_sys->pause_close_state != PAUSE_CLOSE_START) {
                    g_sys_real.pause_close_state = PAUSE_CLOSE_START;
                    g_sys_real.pause_state = PAUSE_END;
                }
            }
            break;

        case PAUSE_CHANGE:
            if (g_sys->pause_close_state == PAUSE_CLOSE_DONE) {
                g_sys_real.disable_graphics_tasks = 1;
                g_sys_real.wait_frames = 5;
                osViBlack(1);
                g_sys_real.pause_state++;
            }
            break;

        case PAUSE_CHANGE_DELETE:
            if (g_main_gfx_busy == 0) {
                tsk_kill_with_children(g_sys_real.menu_tasks[1]);
                g_sys_real.menu_tasks[1] =
                    tsk_create_last_from(g_sys_real.menu_tasks[0], play_task_nop, 0);
                play_track_file_clobber();
                WaveMem[g_sys_real.temp_file_slot].file_id = 0;
                g_sys->pause_state = PAUSE_CREATE;
                g_sys->pause_close_state = PAUSE_CLOSE_NONE;
            }
            break;

        case PAUSE_END:
            if (g_sys->pause_close_state == PAUSE_CLOSE_DONE) {
                g_sys_real.disable_graphics_tasks = 1;
                g_sys_real.wait_frames = 5;
                osViBlack(1);
                g_sys_real.pause_state++;
            }
            break;

        case PAUSE_END_DELETE:
            if (g_main_gfx_busy == 0) {
                tsk_kill_with_children(g_sys_real.menu_tasks[1]);
                g_sys_real.wait_frames = 4;
                g_sys_real.disable_graphics_tasks = 0;
                g_sys_real.pause_state++;
            }
            break;

        case PAUSE_RELOAD_OBJ:
            rom_file_load(FILE_ENEMY_OBJ, _enemy_objSegmentStart);
            PRINTF(("DOUTHYU RAM %08x\n", _enemy_objSegmentStart));

            delay = 0x7FFF;
        wait:
            if (delay != 0) {
                delay--;
                goto wait;
            }

            stage_main_create_menu_tasks();
            play_track_file_clobber();
            g_sys_real.pause_state++;
            break;

        case PAUSE_RESTORE_SLOT:
            g_sys_real.pause_file_reload_idx = 1;
            WaveMem[g_sys_real.temp_file_slot].file_id = 0;
            WaveMem[g_sys_real.temp_file_slot].data = g_sys_real.temp_file_slot_addr;
            g_sys_real.pause_state++;
            break;

        case PAUSE_RELOAD_FILES:
            PRINTF(("WAVE_WRITE %d,%d \n", g_sys->stage_file_base, g_sys->pause_file_reload_idx));
            wave_uty_redecode(g_sys->stage_file_base + g_sys_real.pause_file_reload_idx);
            g_sys_real.pause_file_reload_idx++;
            entry = &WaveMem[g_sys->stage_file_base + g_sys_real.pause_file_reload_idx];
            PRINTF(("WRITE %p,%p,%d,%d \n", entry->data, g_sys->pause_file_clobber_end,
                    g_sys->pause_file_reload_idx, entry->file_id));

            if ((entry->data & ~LOADED_FILE_TLB) >= g_sys_real.pause_file_clobber_end
                || entry->file_id == 0) {
                fade_create_black(g_tsk_list.head);
                g_sys_real.task_disabled_status =
                    TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW | TASK_STATUS_GAME_UPDATE;
                g_sys_real.pause_state++;
            }
            break;

        case PAUSE_FADE_IN:
            if (fade_in(g_tsk_list.head) == 0) {
                PRINTF(("PAUSE OFF\n"));
                g_sys_real.paused = 0;
                g_sys_real.task_disabled_status =
                    TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
                g_sys_real.wait_frames = 0;
                g_sys->retraces_per_game_step = 2;
                SdSet2(SD_VOLUME_UP);
            }
            break;
    }
}

void play_use_temp_file_slot(int data)
{
    unsigned short i;

    i = 0;
    while (WaveMem[i].file_id != 0) {
        i++;
    }

    g_sys_real.temp_file_slot = i;
    g_sys_real.temp_file_slot_addr = WaveMem[i].data;
    WaveMem[i].data = data;
    PRINTF(("WAVE MEN1 %d,%p \n", i, data));
}

void play_track_file_clobber(void)
{
    unsigned short i;

    i = 0;
    while (WaveMem[i].file_id != 0) {
        i++;
    }

    PRINTF(("WAVE MEN2 %d,%p \n", i, WaveMem[i].data));

    if (g_sys->pause_file_clobber_end < WaveMem[i].data) {
        PRINTF(("CRASH WAVE %i %p \n", i, WaveMem[i].data));
        g_sys->pause_file_clobber_end = WaveMem[i].data;
    }
}

void play_load_overlays(unsigned short file_0, unsigned short file_1)
{
    unsigned short i;

    if (file_0 != 0) {
        rom_file_load(file_0, _douchu_objSegmentStart);
        PRINTF(("CODE MAX1 %08x \n"));
    }

    if (file_1 != 0) {
        rom_file_load(file_1, _enemy_objSegmentStart);
        PRINTF(("CODE MAX2 %08x \n2"));
    }

    i = 0xFFFF;

    while (1) {
        if (i == 0) {
            break;
        }

        i--;
    }
}

void play_start_stage(void)
{
    // clang-format off
    unsigned short overlays[27] = {
        FILE_DOUCHU_OBJ, FILE_ENEMY_OBJ, // 0
        FILE_DOUCHU_OBJ, FILE_ENEMY_OBJ, // 1
        FILE_DOUCHU_OBJ, FILE_ENEMY_OBJ, // 2
        FILE_DOUCHU_OBJ, FILE_ENEMY_OBJ, // 3
        FILE_BOMBER_OBJ, 0,       // 4
        FILE_BOSS3D_OBJ, 0,       // 5
        0,       FILE_PAUSE_OBJ, // 6
        FILE_DOUCHU_OBJ, FILE_OPENING_OBJ, // 7
        FILE_DOUCHU_OBJ, FILE_TITLE_OBJ, // 8
        FILE_BOSS3D_OBJ, 0,       // 9
        FILE_DIARY_OBJ, 0,       // 10
        FILE_DOUCHU_OBJ, FILE_ENEMY_OBJ, // 11
        FILE_GAMEOVER_OBJ, 0,       // 12
        0,
    };
    // clang-format on
    unsigned short count;

    g_sys->task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    play_load_overlays(overlays[g_sys_real.stage_group * 2],
                       overlays[g_sys_real.stage_group * 2 + 1]);
    g_sys->mode_frame_count = 0;

    switch (g_sys->stage_group) {
        case STAGE_GROUP_SIRO:
        case STAGE_GROUP_DOUCHU:
        case STAGE_GROUP_MACHI:
        case STAGE_GROUP_SHOP:
            tsk_init(stage_main_init_step_1);
            break;

        case STAGE_GROUP_BOMBER:
            tsk_init(Bomber_game);
            break;

        case STAGE_GROUP_BOSS3D:
        case STAGE_GROUP_BOSS3D_OP:
            if (g_sys->demo_mode != DEMO_MODE_STAFF_ROLL) {
                tsk_init(boss3d_battle_init);
            } else {
                tsk_init(boss3d_battle_staff_roll_init);
            }
            break;

        case STAGE_GROUP_WORLD_MAP:
            if (g_sys_real.prev_stage_no == 0x1B8) {
                PRINTF(("ERAI\n"));
                atlas_create_flight(g_tsk_list.head, 1);
            } else if (g_sys_real.prev_stage_no == 0x1B9) {
                PRINTF(("OMATURI\n"));
                atlas_create_flight(g_tsk_list.head, 0);
            } else {
                for (count = 0; g_save.map_point_reached[count] != 0; count++) {
                }
                atlas_create(g_tsk_list.head, 1, count, g_stats.character, g_sys_real.prev_stage_no,
                             g_sys_real.next_pos.x, g_sys_real.next_pos.z);
            }
            break;

        case STAGE_GROUP_OP:
            tsk_init(opening_entry_main);
            break;

        case STAGE_GROUP_GAME_OP:
            tsk_init(title_demo_init);
            break;

        case STAGE_GROUP_DIARY:
            tsk_init(Dtsk_start_diary);
            break;

        case STAGE_GROUP_GOE_TEAM_LOGO:
            tsk_init(title_demo_init);
            break;

        case STAGE_GROUP_GAMEOVER:
            tsk_init(GAMEOVER_INIT_tsk);
            break;

        default:
            tsk_init(stage_main_init_step_1);
            break;
    }
}

void play_stop_game_update(void)
{
    g_sys->task_disabled_status |= TASK_STATUS_GAME_UPDATE;
}

void play_stop_game_draw(void)
{
    g_sys->task_disabled_status |= TASK_STATUS_GAME_DRAW;
}

void play_task_nop(Task *task, Obj *obj) {}
