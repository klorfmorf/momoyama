/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/game_step.h"
#include "memory_map.h"
#include "segments.h"
#include "task.h"
#include "diary/diary.h"
#include "diary/option.h"
#include "diary/pak_check.h"
#include "glogo/glogo.h"
#include "konami/konami.h"
#include "pakfiler/pakfiler.h"
#include "sys/amem.h"
#include "sys/demo.h"
#include "sys/fade.h"
#include "sys/file_queue.h"
#include "sys/joypad.h"
#include "sys/main.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/pak.h"
#include "sys/pic.h"
#include "sys/play.h"
#include "sys/rom_file.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/stage_select.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/window.h"
#include "title/title.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_game_step_unused_dl[] = {
    gsSPEndDisplayList(),
};

int g_game_step_default_pal[40] = {
    0x00000001, 0x20013001, 0x40015001, 0x60017001, 0x80019001, 0xA001B001, 0xC001D001, 0xE001FFFF,
    0x00801081, 0x20813081, 0x40815081, 0x60817081, 0x80819081, 0xA081B081, 0xC081D081, 0xE081F83F,
    0x01001101, 0x21013101, 0x41015101, 0x61017001, 0x81019101, 0xA101B101, 0xC101D101, 0xE10107C1,
    0x01801181, 0x21813181, 0x41815181, 0x61817181, 0x81819181, 0xA181B181, 0xC181D181, 0xE181FFC1,
    0x02001201, 0x22013201, 0x42015201, 0x62017201, 0x82019201, 0xA201B201, 0xC201D201, 0xE201003F,
};

GameStepTable g_game_step_funcs = {
    {
        game_step_boot,
        game_step_pakfiler,
        game_step_pak_check,
        game_step_konami_logo,
        game_step_goemon_logo,
        game_step_title,
        game_step_title_demo,
        game_step_demo,
        game_step_diary,
        game_step_opening,
        game_step_stage_select,
        game_step_start_saved,
        game_step_start_next,
        game_step_play,
        game_step_game_over,
        game_step_options,
        game_step_staff_roll_start,
        game_step_staff_roll,
    },
};

// clang-format on

void game_step_main(void)
{
    int pad[2];
    GameStepTable table = g_game_step_funcs;

    table.funcs[g_sys->stepw]();
}

void game_step_boot(void)
{
    string_clear_all();
    amem_init(g_sys->memory_blocks, g_amem_heap, 0xA000);
    file_queue_add(&g_pic_ascii_req);
    g_sys->default_pal = g_game_step_default_pal;
    window_init();
    obj_init_all();
    game_step_next();
}

void game_step_pakfiler(void)
{
    unsigned short i;

    switch (g_sys->step_sub) {
        case 0:
            PRINTF(("ROM TENSO \n"));
            rom_file_load(FILE_PAKFILER_OBJ, _pakfiler_objSegmentStart);
            i = 0xFFFF;

            while (1) {
                if (i == 0) {
                    break;
                }

                i--;
            }

            do {
                g_sys_real.step_sub++;
            } while (0);

            return;

        case 1:
            string_clear_all();
            wave_uty_init();

            if (g_sys->controller[0].btn_held_down & START_BUTTON) {
                if (g_sys_real.pak_status == 0) {
                    if (pakfiler_init() != 0) {
                        game_step_next();
                        return;
                    }

                    game_step_next_sub();
                    return;
                }
            }

            game_step_next();
            return;

        case 2:
            g_sys_real.dont_process_draw_lists = 1;

            if (pakfiler_main(&g_glistp, (unsigned char *)wave_uty_get_addr(FILE_PAKFILER_TEX))
                != 0) {
                game_step_next_sub();
            }

            return;

        case 3:
            g_sys_real.disable_graphics_tasks = 1;
            g_sys_real.dont_process_draw_lists = 0;

            g_sys_real.pak_status = pak_start();
            if (g_sys_real.pak_status != 0 || pak_recheck() != 0 || pak_find_file() != 0
                || pak_read_file_state() != 0 || pak_read_header(g_pak_header) != 0) {
                int j;
                unsigned char *p;

                p = g_pak_header;
                j = 0;

                do {
                    *p++ = 0;
                } while (++j < 12);
            }

            i = 0xFFFF;

            while (1) {
                if (i == 0) {
                    break;
                }

                i--;
            }

            game_step_next_sub();
            return;

        case 4:
            game_step_next();
            break;
    }
}

void game_step_pak_check(void)
{
    unsigned short i;

    switch (g_sys->step_sub) {
        case 0:
            rom_file_load(FILE_DIARY_OBJ, _diary_objSegmentStart);
            i = 0xFFFF;

            while (1) {
                if (i == 0) {
                    break;
                }

                i--;
            }

            g_sys_real.disable_graphics_tasks = 0;

        case 1:
            g_sys_real.step_sub++;
            return;

        case 2:
            if (pak_is_alive() != 0) {
                g_sys_real.disable_graphics_tasks = 1;
                g_sys_real.step_sub++;
                return;
            }

            return;

        case 3:
            game_step_set(GAME_STEP_KONAMI_LOGO);
            break;
    }
}

void game_step_konami_logo(void)
{
    unsigned short i;

    if (g_sys->step_sub == 0) {
        rom_file_load(FILE_KONAMI_OBJ, _konami_objSegmentStart);
        i = 0xFFFF;

        while (1) {
            if (i == 0) {
                break;
            }

            i--;
        }

        g_sys_real.disable_graphics_tasks = 0;
    }

    konami_main();
    g_glistp = konami_draw(g_sys_real.cur_graphics_pool, g_glistp);

    if (g_sys->stepw != GAME_STEP_KONAMI_LOGO) {
        g_sys->retraces_per_game_step = 2;
        osViSetSpecialFeatures(OS_VI_GAMMA_OFF | OS_VI_GAMMA_DITHER_OFF | OS_VI_DIVOT_ON
                               | OS_VI_DITHER_FILTER_ON);
    }

    g_sys_real.demo_id = DEMO_ID_MOVIE_NEXT;
}

void game_step_goemon_logo(void)
{
    unsigned short i;
    unsigned short input;

    switch (g_sys_real.step_sub) {
        case 0:
            g_sys->retraces_per_game_step = 1;
            rom_file_load(FILE_GLOGO_OBJ, _glogo_objSegmentStart);
            i = 0x7FFF;

            while (1) {
                if (i == 0) {
                    break;
                }

                i--;
            }

            g_sys->step_sub++;
            return;

        case 1:
            game_step_reset_all();
            glogo_new();
            g_sys->retraces_per_game_step = 0;
            fade_create_black(g_tsk_list.head);
            g_sys->step_sub++;
            return;

        case 2:
            g_sys->retraces_per_game_step = 0;
            dispatcher();

            if (fade_in(g_tsk_list.head) == 0) {
                g_sys->step_sub++;
            }

            return;

        default:
            return;

        case 3:
            input = (g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed)
                  & (A_BUTTON | B_BUTTON | START_BUTTON);
            if (input != 0) {
                g_sys_real.stepw_end = 2;
            }

            game_step_run_until_end();
            return;

        case 4:
            game_step_run_fade_out();
            return;

        case 5:
            if (g_main_gfx_busy == 0) {
                g_sys_real.disable_graphics_tasks = 0;
                game_step_reset_all();

                if (g_sys_real.stepw_end == 1) {
                    game_step_set(GAME_STEP_TITLE_DEMO);
                } else {
                    game_step_set(GAME_STEP_TITLE);
                }
            }
            break;
    }
}

void game_step_title(void)
{
    unsigned char delay = 0;

    switch (g_sys->step_sub) {
        case 0:
            game_step_reset_all();
            joypad_clear_demo_keys();

            if (g_sys->step_sub == 0) {
                rom_file_load(FILE_DOUCHU_OBJ, _douchu_objSegmentStart);
                rom_file_load(FILE_TITLE_OBJ, _title_objSegmentStart);
                while (--delay) {
                }
            }

        case 1:
            g_sys->step_sub++;
            break;

        case 2:
            g_sys->retraces_per_game_step = 2;
            g_sys_real.demo_mode = DEMO_MODE_OFF;
            g_sys_real.disable_graphics_tasks = 0;
            tsk_init(title_init);
            g_sys->step_sub++;
            break;

        case 3:
            game_step_run_until_end();
            break;

        case 4:
            game_step_run_fade_out();
            break;

        case 5:
            g_sys->wait_frames--;
            if (g_sys->wait_frames == 0) {
                g_sys_real.disable_graphics_tasks = 0;
                game_step_reset_all();

                if (g_sys_real.stepw_end == 1) {
                    if (g_sys_real.demo_id & DEMO_ID_MOVIE_NEXT) {
                        game_step_set(GAME_STEP_TITLE_DEMO);
                    } else {
                        g_sys_real.demo_state = 0;
                        game_step_set(GAME_STEP_DEMO);
                    }
                }

                if (g_sys_real.stepw_end == 2) {
                    game_step_set(GAME_STEP_DIARY);
                }
                if (g_sys_real.stepw_end == 3) {
                    game_step_set(GAME_STEP_OPTIONS);
                }
            }
            break;
    }
}

void game_step_title_demo(void)
{
    switch (g_sys->step_sub) {
        case 0:
            PRINTF(("LOOP DEMO111111\n"));
            game_step_reset_all();
            g_sys->stage_no = STAGE_FIRST_GAME_OP;
            stage_set_group();
            play_start_stage();
            g_sys_real.disable_graphics_tasks = 0;
            g_sys->step_sub++;
            return;

        case 1:
            if (g_sys_real.disable_graphics_tasks == 0
                && ((g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed)
                    & (A_BUTTON | B_BUTTON | START_BUTTON))) {
                PRINTF(("LOOP DEMO2222222222\n"));
                g_sys->stepw_end++;
            }

            game_step_run_until_end();
            return;

        case 2:
            game_step_run_fade_out();
            return;

        case 3:
            if (g_main_gfx_busy == 0) {
                game_step_reset_all();
                g_sys_real.disable_graphics_tasks = 0;
                g_sys_real.demo_id &= DEMO_ID_MASK;
                PRINTF(("TITLE GO\n"));
                game_step_set(GAME_STEP_TITLE);
            }

            return;
    }
}

void game_step_demo(void)
{
    demo_main();
}

void game_step_diary(void)
{
    unsigned char delay = 0;

    switch (g_sys->step_sub) {
        case 0:
            game_step_reset_all();
            rom_file_load(FILE_DIARY_OBJ, _diary_objSegmentStart);
            while (--delay) {
            }
            g_sys->step_sub++;
            break;

        case 1:
            g_sys->stage_nai_no = DIARY_SCREEN_MEMPACK;
            tsk_init(Dtsk_start_diary);
            g_sys->step_sub++;
            break;

        case 2:
            dispatcher();

            if (g_sys_real.stepw_end != 0) {
                SdSet2(SD_FADE_OUT_FAST);
                g_sys->step_sub++;
            }
            break;

        case 3:
            if (g_sys_real.stepw_end != 0) {
                game_step_reset_all();

                if (g_sys_real.stepw_end == 1) {
                    g_sys_real.demo_id = DEMO_ID_MOVIE_NEXT;
                    game_step_set(GAME_STEP_TITLE);
                }

                if (g_sys_real.stepw_end == 2) {
                    if (g_save.stage_no == 0x1D1) {
                        PRINTF(("OPENING GO\n"));
                        game_step_set(GAME_STEP_OPENING);
                    } else {
                        PRINTF(("GAME GO\n"));
                        game_step_set(GAME_STEP_START_SAVED);
                    }
                }
            }
            break;
    }
}

void game_step_opening(void)
{
    switch (g_sys->step_sub) {
        case 0:
            game_step_reset_all();
            g_sys->stage_no = STAGE_FIRST_OP;
            stage_set_group();
            play_start_stage();
            g_sys->step_sub++;
            return;

        case 1:
            if ((g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed)
                & START_BUTTON) {
                g_sys->stepw_end++;
            }

            game_step_run_until_end();
            return;

        case 2:
            game_step_run_fade_out();
            return;

        case 3:
            if (g_main_gfx_busy == 0) {
                game_step_reset_all();
                game_step_set(GAME_STEP_START_SAVED);
            }

            return;
    }
}

void game_step_stage_select(void)
{
    stage_select_main();

    if (g_sys->stepw_end != 0) {
        g_sys->mode_frame_count = 0;
        game_step_set(GAME_STEP_KONAMI_LOGO);
    }
}

void game_step_start_saved(void)
{
    if (g_sys_real.step_sub == 0 && g_sys_real.disable_graphics_tasks == 0) {
        g_sys_real.disable_graphics_tasks = 1;
        g_sys_real.step_sub++;
        return;
    }

    if (g_main_gfx_busy == 0) {
#ifndef JAPAN_0
        PRINTF(("Game 2 Init1\n"));
#endif
        stage_init_from_save();
        g_sys_real.step_sub = 1;
        game_step_reset_all();
        game_step_set(GAME_STEP_PLAY);
    }
}

void game_step_start_next(void)
{
#ifdef EUROPE
    switch (g_sys_real.step_sub) {
        case 0:
            g_sys_real.disable_graphics_tasks = 1;
            g_sys_real.step_sub++;
            break;

        case 1:
            if (g_main_gfx_busy == 0) {
                g_sys_real.step_sub++;
            }
            break;

        case 2:
        case 3:
            g_sys_real.step_sub++;
            break;

        case 4:
            PRINTF(("Game 2 Init2\n"));
            stage_init_next();
            g_sys_real.step_sub = 1;
            game_step_reset_all();
            game_step_set(GAME_STEP_PLAY);
            break;
    }
#else
    if (g_sys_real.step_sub == 0 && g_sys_real.disable_graphics_tasks == 0) {
        g_sys_real.disable_graphics_tasks = 1;
        g_sys_real.step_sub++;
        return;
    }

    if (g_main_gfx_busy == 0) {
#ifndef JAPAN_0
        PRINTF(("Game 2 Init2\n"));
#endif
        stage_init_next();
        g_sys_real.step_sub = 1;
        game_step_reset_all();
        game_step_set(GAME_STEP_PLAY);
    }
#endif
}

void game_step_play(void)
{
    play_main();
    dispatcher();

    if (g_sys->mode_end != 0) {
        g_sys->mode_frame_count = 0;
        game_step_set(GAME_STEP_KONAMI_LOGO);
    }
}

void game_step_game_over(void)
{
    switch (g_sys->step_sub) {
        case 0:
            g_sys_real.disable_graphics_tasks = 1;
            g_sys_real.step_sub++;
            return;

        case 1:
            if (g_main_gfx_busy == 0) {
                game_step_reset_all();
                g_sys->stage_group = STAGE_GROUP_GAMEOVER;
                g_sys->stage_nai_no = 0;
                play_start_stage();
                fade_create_black(g_tsk_list.head);
                g_sys->step_sub++;

                return;
            }

        default:
            return;

        case 2:
            g_sys_real.disable_graphics_tasks = 0;
            fade_in(g_tsk_list.head);
            game_step_run_until_end();
            return;

        case 3:
            game_step_run_fade_out();
            return;

        case 4:
            if (g_main_gfx_busy == 0) {
                game_step_reset_all();

                if (g_sys_real.stepw_end == 1) {
                    save_restore_backup();
                    g_sys_real.enter_voice_pending++;
                    game_step_set(GAME_STEP_START_SAVED);
                    return;
                }

                game_step_set(GAME_STEP_KONAMI_LOGO);
            }
            break;
    }
}

#ifdef JAPAN_0
void game_step_options(void)
{
    unsigned char delay = 0;
    int choice;

    switch (g_sys->step_sub) {
        case 0:
            game_step_reset_all();
            rom_file_load(FILE_DIARY_OBJ, _diary_objSegmentStart);
            while (--delay) {
            }
            g_sys->step_sub++;
            break;

        case 1:
            g_sys->stage_nai_no = DIARY_SCREEN_OPTION;
            tsk_init(Dtsk_start_diary);
            g_sys->step_sub++;
            break;

        case 2:
            choice = g_sys_real.stepw_end;
            switch (choice) {
                case OPTIONS_END_REOPEN:
                    game_step_reset_all();
                    g_sys->stage_nai_no = DIARY_SCREEN_OPTION;
                    g_sys_real.stepw_end = OPTIONS_END_NONE;
                    tsk_init(Dtsk_start_diary);
                    break;

                case OPTIONS_END_ERASE:
                    game_step_reset_all();
                    g_sys->stage_nai_no = DIARY_SCREEN_GNOTE;
                    g_sys_real.stepw_end = OPTIONS_END_NONE;
                    tsk_init(Dtsk_start_diary);
                    break;

                case OPTIONS_END_TITLE:
                    game_step_reset_all();
                    g_sys_real.demo_id = DEMO_ID_MOVIE_NEXT;
                    game_step_set(GAME_STEP_TITLE);
                    break;

                case OPTIONS_END_NONE:
                    dispatcher();
                    break;
            }
            break;
    }
}
#else
void game_step_options(void)
{
    unsigned int step;
    unsigned short i;

    step = g_sys_real.step_sub;
    switch (step) {
        case 0:
            g_sys_real.disable_graphics_tasks = 1;
            g_sys_real.step_sub++;
            g_sys_real.stepw_end = OPTIONS_END_NONE;
            return;

        case 1:
            if (g_main_gfx_busy == 0) {
                game_step_reset_all();
                rom_file_load(FILE_DIARY_OBJ, _diary_objSegmentStart);
                i = 0xFFFF;

                while (1) {
                    if (i == 0) {
                        break;
                    }

                    i--;
                }

                g_sys->step_sub++;
                return;
            }

        default:
            return;

        case 2:
            g_sys_real.disable_graphics_tasks = 0;
            g_sys->step_sub++;
            return;

        case 3:
            g_sys->stage_nai_no = DIARY_SCREEN_OPTION;
            tsk_init(Dtsk_start_diary);
            g_sys->step_sub++;
            return;

        case 4:
            switch (g_sys_real.stepw_end) {
                case OPTIONS_END_NONE:
                    dispatcher();
                    return;

                case OPTIONS_END_REOPEN:
                    game_step_reset_all();
                    g_sys->stage_nai_no = DIARY_SCREEN_OPTION;
                    g_sys_real.stepw_end = OPTIONS_END_NONE;
                    tsk_init(Dtsk_start_diary);
                    return;

                case OPTIONS_END_ERASE:
                    game_step_reset_all();
                    g_sys->stage_nai_no = DIARY_SCREEN_GNOTE;
                    g_sys_real.stepw_end = OPTIONS_END_NONE;
                    tsk_init(Dtsk_start_diary);
                    return;

                case OPTIONS_END_TITLE:
                    game_step_reset_all();
                    g_sys_real.demo_id = DEMO_ID_MOVIE_NEXT;
                    game_step_set(GAME_STEP_TITLE);
                    break;
            }
            break;
    }
}
#endif

void game_step_staff_roll_start(void)
{
    PRINTF(("SR DEMO1\n"));
    stage_init_next();
    game_step_reset_all();
    game_step_set(GAME_STEP_STAFF_ROLL);
}

void game_step_staff_roll(void)
{
    PRINTF(("SR DEMO2\n"));
    play_main();
    dispatcher();
}

void game_step_set_pause_state(unsigned char state)
{
    g_sys->pause_state = state;
    g_sys->pause_close_state = PAUSE_CLOSE_NONE;
}

void game_step_next_pause_state(void)
{
    g_sys->pause_state++;
    g_sys->pause_close_state = PAUSE_CLOSE_NONE;
}

void game_step_prev_pause_state(void)
{
    g_sys->pause_state--;
    g_sys->pause_close_state = PAUSE_CLOSE_NONE;
}

void game_step_set_mode(unsigned char mode)
{
    g_sys->mode = mode;
    g_sys->mode_end = 0;
    game_step_set_pause_state(PAUSE_FADE_OUT);
}

void game_step_next_mode(void)
{
    g_sys->mode++;
    g_sys->mode_end = 0;
    game_step_set_pause_state(PAUSE_FADE_OUT);
}

void game_step_prev_mode(void)
{
    g_sys->mode--;
    g_sys->mode_end = 0;
    game_step_set_pause_state(PAUSE_FADE_OUT);
}

void game_step_set_sub2(unsigned char step_sub2)
{
    g_sys->step_sub2 = step_sub2;
    g_sys->step_sub2_end = 0;
    game_step_set_mode(0);
}

void game_step_next_sub2(void)
{
    g_sys->step_sub2++;
    g_sys->step_sub2_end = 0;
    game_step_set_mode(0);
}

void game_step_prev_sub2(void)
{
    g_sys->step_sub2--;
    g_sys->step_sub2_end = 0;
    game_step_set_mode(0);
}

void game_step_set_sub(unsigned char step_sub)
{
    g_sys->step_sub = step_sub;
    g_sys->step_sub_end = 0;
    game_step_set_sub2(0);
}

void game_step_next_sub(void)
{
    g_sys->step_sub++;
    g_sys->step_sub_end = 0;
    game_step_set_sub2(0);
}

void game_step_prev_sub(void)
{
    g_sys->step_sub--;
    g_sys->step_sub_end = 0;
    game_step_set_sub2(0);
}

void game_step_set(unsigned char step)
{
    g_sys->stepw = step;
    g_sys->stepw_end = 0;
    g_sys->retraces_per_game_step = 2;
    game_step_set_sub(0);
}

void game_step_next(void)
{
    g_sys->stepw++;
    g_sys->stepw_end = 0;
    game_step_set_sub(0);
}

void game_step_prev(void)
{
    g_sys->stepw--;
    g_sys->stepw_end = 0;
    game_step_set_sub(0);
}

void game_step_reset_all(void)
{
    game_step_reset_scene();
    amem_init(g_sys->memory_blocks, g_amem_heap, 0xA000);
}

void game_step_reset_scene(void)
{
    string_clear_all();
    tsk_init(NULL);
    obj_init_all();
    obj_alloc_init();
    window_init();
    window_set_styles(g_window_styles);
    g_sys_real.task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    wave_uty_init();
    osViBlack(FALSE);
}

void game_step_run_until_end(void)
{
    dispatcher();

    if (g_sys_real.stepw_end != 0) {
        fade_create_clear(g_tsk_list.head);
        g_sys->step_sub++;
        SdSet2(SD_FADE_OUT_FAST);
    }
}

void game_step_run_fade_out(void)
{
    dispatcher();

    if (fade_out(g_tsk_list.head) == 0) {
        g_sys_real.wait_frames = 5;
        g_sys_real.disable_graphics_tasks = 1;
        game_step_reset_scene();
        g_sys->step_sub++;
    }
}
