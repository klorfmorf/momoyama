/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/demo.h"
#include "segments.h"
#include "douchu/stage_setup.h"
#include "sys/fade.h"
#include "sys/game_step.h"
#include "sys/joypad.h"
#include "sys/math.h"
#include "sys/rom_file.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
DemoStart g_demo_starts[4] = {
#ifdef EUROPE
    {   325,         0, -560, -20, -790, 0x049,      750, FILE_DEMO_KEYS_325, FILE_RAM_START(demo_keys_325) },
    {   312,         0, -197, 125, -471, 0x300,     1000, FILE_DEMO_KEYS_312, FILE_RAM_START(demo_keys_312) },
    {     9,         0, -420, 105,  -40, 0x000,     1450, FILE_DEMO_KEYS_9, FILE_RAM_START(demo_keys_9) },
#else
    {   325,         0, -560, -20, -790, 0x049,      570, FILE_DEMO_KEYS_325, FILE_RAM_START(demo_keys_325) },
    {   312,         0, -197, 125, -471, 0x300,      960, FILE_DEMO_KEYS_312, FILE_RAM_START(demo_keys_312) },
#if defined(JAPAN_0) || defined(JAPAN_1)
    {     9,         0, -420, 105,  -40, 0x000,     1320, FILE_DEMO_KEYS_9, FILE_RAM_START(demo_keys_9) },
#else
    {     9,         0, -420, 105,  -40, 0x000,     1600, FILE_DEMO_KEYS_9, FILE_RAM_START(demo_keys_9) },
#endif
#endif
    {   545,         0,    0,   0,    0, 0x000,     3240, 0,         0                         },
};

// clang-format on

void demo_main(void)
{
    switch (g_sys_real.demo_state) {
        case 0:
            if (g_sys_real.demo_id >= 4) {
                g_sys_real.demo_id = 0;
            }

            demo_start();

            if (g_sys->controller[1].btn_held_down & A_BUTTON) {
                g_sys_real.demo_file = 0xFFFF;
            }

            g_sys_real.demo_frame_count = 0;
            g_sys_real.demo_state++;
            break;

        case 1:
            demo_play();

            if (g_sys_real.demo_file != 0xFFFF && g_sys_real.disable_graphics_tasks == 0) {
                if ((g_joypad_btns_1p & (A_BUTTON | B_BUTTON | START_BUTTON))
                    || g_demo_starts[g_sys_real.demo_id].end_frame < g_sys_real.demo_frame_count) {
                    SdSet2(SD_FADE_OUT_FAST);
                    fade_create_clear(g_tsk_list.head);
                    g_sys_real.demo_state++;

                    if (g_demo_starts[g_sys_real.demo_id].end_frame < g_sys_real.demo_frame_count) {
                        g_sys->demo_frame_count = 0xF000;
                    }
                }
            }

            g_sys->demo_frame_count = g_sys->demo_frame_count + 1;
            break;

        case 2:
            if (fade_out(g_tsk_list.head) == 0) {
                joypad_clear_demo_keys();
                g_joypad_demo_rec = 0;
                g_sys->wait_frames = 4;
                game_step_reset_scene();
                g_sys_real.demo_state++;
            }
            break;

        case 3:
            g_sys->wait_frames = g_sys->wait_frames - 1;
            if (g_sys->wait_frames == 0) {
                game_step_reset_all();
                g_sys_real.demo_id++;
                if (g_sys_real.demo_id >= 4 && g_sys->demo_frame_count > 0xE000) {
                    g_sys_real.demo_id = 0;
                    g_sys_real.demo_mode = DEMO_MODE_OFF;
                    game_step_set(GAME_STEP_KONAMI_LOGO);
                    break;
                }

                if (g_sys_real.demo_id >= 4) {
                    g_sys_real.demo_id = 0;
                }

                joypad_clear_demo_keys();
                g_sys_real.demo_id |= DEMO_ID_MOVIE_NEXT;
                g_sys_real.demo_mode = DEMO_MODE_OFF;
                game_step_set(GAME_STEP_TITLE);
            }
            break;
    }
}

void demo_start(void)
{
    unsigned char game_step = g_sys_real.stepw;
    unsigned char step_sub_saved = g_sys_real.step_sub;

    g_sys_real.game_loops_count = 0;
    g_sys_real.mode_frame_count = 0;
    g_math_rand_state = 0;
    g_ene_mgr.rand_state = 0;
    g_ene_mgr.frame = 0;
    save_init();
    save_start_game();
    demo_set_start(
        g_demo_starts[g_sys_real.demo_id].stage_no, g_demo_starts[g_sys_real.demo_id].x,
        g_demo_starts[g_sys_real.demo_id].y, g_demo_starts[g_sys_real.demo_id].z,
        g_demo_starts[g_sys_real.demo_id].angle, g_demo_starts[g_sys_real.demo_id].cam_yaw_step,
        g_demo_starts[g_sys_real.demo_id].keys_file, g_demo_starts[g_sys_real.demo_id].keys_addr);
    g_sys_real.demo_mode = DEMO_MODE_PLAY;
    string_clear_all();
    stage_init_next();
    game_step_reset_all();
    g_sys_real.stepw = game_step;
    g_sys_real.step_sub = step_sub_saved;
    game_step_set(GAME_STEP_DEMO);
}

void demo_play(void)
{
    game_step_play();
}

void demo_start_staff_roll(unsigned short stage, short x, short y, short z, unsigned short angle,
                           unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr)
{
    demo_set_start(stage, x, y, z, angle, cam_yaw_step, keys_file, keys_addr);
    g_sys_real.demo_mode = DEMO_MODE_STAFF_ROLL;
    game_step_set(GAME_STEP_STAFF_ROLL_START);
}

void demo_set_start(unsigned short stage, short x, short y, short z, unsigned short angle,
                    unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr)
{
    g_sys_real.next_stage_no = stage;
    g_sys_real.next_pos.cam_yaw_step = cam_yaw_step;
    g_sys_real.next_pos.x = x;
    g_sys_real.next_pos.y = y;
    g_sys_real.next_pos.z = z;
    g_sys_real.next_pos.direction = angle;
    g_sys_real.demo_file = keys_file;
    g_sys_real.demo_offset = keys_addr;
    g_sys_real.stage_change_flags = STAGE_CHANGE_START;
}

void demo_change_stage(unsigned short stage, short x, short y, short z, unsigned short angle,
                       unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr)
{
    demo_set_start(stage, x, y, z, angle, cam_yaw_step, keys_file, keys_addr);
}

void demo_warp_to_bomber(unsigned char index, unsigned short keys_file, int keys_addr)
{
    g_sys_real.disable_graphics_tasks = 1;
    demo_set_keys(keys_file, keys_addr);
    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = index + STAGE_FIRST_BOMBER;
}

void demo_warp_to_boss3d(unsigned char index, unsigned short keys_file, int keys_addr)
{
    g_sys_real.disable_graphics_tasks = 1;
    demo_set_keys(keys_file, keys_addr);
    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = index + STAGE_FIRST_BOSS3D;
}

void demo_start_boss3d(unsigned char index, unsigned short keys_file, int keys_addr)
{
    demo_set_keys(keys_file, keys_addr);
    g_sys->next_stage_no = index + STAGE_FIRST_BOSS3D;
    game_step_set(GAME_STEP_START_NEXT);
}

void demo_set_keys(unsigned short keys_file, int keys_addr)
{
    g_sys_real.disable_graphics_tasks = 1;
    g_sys_real.demo_file = keys_file;
    g_sys_real.demo_offset = keys_addr;
}

void demo_load_keys(void)
{
    int bank;
    int offset;

    if (g_sys_real.demo_file != 0 && g_sys_real.demo_offset != 0) {
        wave_uty_load(g_sys_real.demo_file);
        bank = rom_file_get_segment(g_sys_real.demo_file);
        offset = wave_uty_get_addr(g_sys_real.demo_file);
        joypad_set_demo_keys(0, (DemoKey *)(g_sys_real.demo_offset + offset - (bank << 24)));
    }
}

int demo_is_staff_roll(void)
{
    if (g_sys_real.demo_mode == DEMO_MODE_STAFF_ROLL) {
        return 1;
    }

    return 0;
}
