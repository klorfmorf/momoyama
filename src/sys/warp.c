/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/warp.h"
#include "math_types.h"
#include "task.h"
#include "diary/option.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "sys/game_step.h"
#include "sys/save.h"
#include "sys/stage.h"
#include "sys/sys.h"

// clang-format off

// <<<<< data >>>>>
EntryPoint g_warp_entry_points[16] = {
    { 350, -440, 0, 57, 512, 19 },
    { 300, 730, 222, 334, 135, 19 },
    { 358, 150, 171, -55, 512, 19 },
    { 359, 3, 0, 191, 512, 19 },
    { 312, 1033, 68, 52, 512, 19 },
    { 375, -227, 112, -54, 256, 19 },
    { 318, 5, 53, -153, 0, 19 },
    { 321, 89, 73, -273, 768, 19 },
    { 322, 150, 231, -493, 0, 19 },
    { 328, -993, 0, 569, 0, 19 },
    { 327, 967, -165, 68, 768, 19 },
    { 377, -372, 70, -129, 0, 19 },
    { 331, 602, 257, -730, 0, 19 },
    { 334, -231, 15, 724, 512, 19 },
    { 440, 0, -40, -75, 0, 19 },
    { 441, 0, -40, -75, 0, 19 },
};

// clang-format on

void warp_to_next_boss3d_op(void)
{
    if (g_sys->stage_no >= STAGE_FIRST_BOSS3D_OP + 4) {
        g_sys->next_stage_no = STAGE_FIRST_BOSS3D_OP;
    } else {
        g_sys->next_stage_no = g_sys->stage_no + 1;
    }

    game_step_set(GAME_STEP_START_NEXT);
}

void warp_options_to_erase(void)
{
    g_sys_real.stepw_end = OPTIONS_END_ERASE;
}

void warp_erase_to_options(void)
{
    g_sys_real.stepw_end = OPTIONS_END_REOPEN;
}

void warp_options_to_title(void)
{
    g_sys_real.stepw_end = OPTIONS_END_TITLE;
}

void warp_to_options(void)
{
    game_step_set(GAME_STEP_OPTIONS);
}

void warp_to_first_boss3d_op(void)
{
    g_sys->next_stage_no = STAGE_FIRST_BOSS3D_OP + 1;
    game_step_set(GAME_STEP_START_NEXT);
}

void warp_to_goe_training(void)
{
    g_sys->cont_pos.x = g_pl_1_sld->tx;
    g_sys->cont_pos.y = g_pl_1_sld->ty;
    g_sys->cont_pos.z = g_pl_1_sld->tz;
    g_sys->cont_pos.direction = g_pl_1->Pangle;
    stage_setup_set_start_pos(0x1E0, 0, 25, 0, 0, 1);
}

void warp_to_sas_training(void)
{
    g_sys->cont_pos.x = g_pl_1_sld->tx;
    g_sys->cont_pos.y = g_pl_1_sld->ty;
    g_sys->cont_pos.z = g_pl_1_sld->tz;
    g_sys->cont_pos.direction = g_pl_1->Pangle;
    stage_setup_set_start_pos(0x1E2, -213, 0, -357, 0x60, 1);
}

int warp_try_to_world_map(void)
{
    if (g_sys->stage_group != STAGE_GROUP_DOUCHU && g_sys->stage_group != STAGE_GROUP_MACHI) {
        return 0;
    }

    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = STAGE_FIRST_WORLD_MAP + 1;
    return 1;
}

void warp_to_world_map(void)
{
    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = STAGE_FIRST_WORLD_MAP + 1;
}

void warp_to_entry_point(unsigned char index)
{
    EntryPoint *params = &g_warp_entry_points[index];

    g_sys->next_stage_no = params->stage_no;
    g_sys->next_pos.x = params->x;
    g_sys->next_pos.y = params->y;
    g_sys->next_pos.z = params->z;
    g_sys->next_pos.direction = params->pl_yaw;
    g_sys->next_pos.cam_yaw_step = params->cam_yaw;
    game_step_set(GAME_STEP_START_NEXT);
}

void warp_to_ending(void)
{
    g_sys->next_stage_no = STAGE_FIRST_OP + 15;
    game_step_set(GAME_STEP_START_NEXT);
}

void warp_to_boss3d_1(void)
{
    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = STAGE_FIRST_BOSS3D + 1;
}

void warp_to_konami_logo(void)
{
    game_step_reset_all();
    game_step_set(GAME_STEP_KONAMI_LOGO);
}

void warp_to_geton(unsigned char index)
{
    g_sys->stage_change_flags = STAGE_CHANGE_WARP;
    g_sys->next_stage_no = index + (STAGE_FIRST_OP + 8);
}

void warp_to_bomber(unsigned char index)
{
    g_sys->next_stage_no = index + STAGE_FIRST_BOMBER;
    game_step_set(GAME_STEP_START_NEXT);
}

void warp_retry_or_game_over(void)
{
    if (stage_lose_life() == 0) {
        game_step_set(GAME_STEP_GAME_OVER);
    } else {
        g_sys->next_stage_no = g_sys->stage_no;
        game_step_set(GAME_STEP_START_NEXT);
    }
}

void warp_after_boss(void)
{
    game_step_set(GAME_STEP_START_NEXT);

    if (g_sys->stage_group == STAGE_GROUP_BOMBER) {
        g_save.bomber_reached[g_sys->stage_nai_no] = 1;
        g_sys->next_stage_no = g_sys->stage_nai_no + (STAGE_FIRST_BOSS3D + 1);
    } else {
        g_save.stage_reached[g_sys->stage_nai_no] = 1;

        switch (g_sys->stage_nai_no) {
            case 0:
                break;

            case 1:
                g_sys_real.next_stage_no = 0x132;
                g_sys_real.next_pos.cam_yaw_step = 0;
                g_sys_real.next_pos.x = 0x6C4;
                g_sys_real.next_pos.y = 0x1B2;
                g_sys_real.next_pos.z = 5;
                g_sys_real.next_pos.direction = ANGLE_HALF;
                break;

            case 2:
                g_sys_real.bgm = 0x49;
                g_sys_real.next_stage_no = 0x14D;
                g_sys_real.next_pos.cam_yaw_step = 0;
                g_sys_real.next_pos.x = 0xE1;
                g_sys_real.next_pos.y = 0x202;
                g_sys_real.next_pos.z = -0x1F3;
                g_sys_real.next_pos.direction = ANGLE_HALF;
                break;

            case 3:
                break;
        }
    }
}

int warp_is_same_stage(void)
{
    if (g_sys_real.prev_stage_no == g_sys_real.stage_no) {
        return 1;
    }

    return 0;
}
