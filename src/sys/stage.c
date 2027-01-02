/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/stage.h"
#include "task.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/stage_setup.h"
#include "sys/stage_select.h"
#include "sys/sys.h"
#include "sys/vpak.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_stage_group_starts[16] = {
    STAGE_FIRST_SIRO,
    STAGE_FIRST_DOUCHU,
    STAGE_FIRST_MACHI,
    STAGE_FIRST_SHOP,
    STAGE_FIRST_BOMBER,
    STAGE_FIRST_BOSS3D,
    STAGE_FIRST_WORLD_MAP,
    STAGE_FIRST_OP,
    STAGE_FIRST_GAME_OP,
    STAGE_FIRST_BOSS3D_OP,
    STAGE_FIRST_DIARY,
    STAGE_FIRST_GOE_TEAM_LOGO,
    STAGE_FIRST_GAMEOVER,
    STAGE_COUNT,
    0,
    0,
};

// clang-format on

void stage_init_from_save(void)
{
    g_sys_real.disable_graphics_tasks = 1;
    g_sys->next_stage_no = g_save.stage_no;
    g_sys_real.stage_no = g_sys->next_stage_no;
    g_sys_real.next_pos.cam_yaw_step = g_save.cam_yaw;
    g_sys_real.next_pos.x = g_save.x;
    g_sys_real.next_pos.y = g_save.y;
    g_sys_real.next_pos.z = g_save.z;
    g_sys_real.next_pos.direction = g_save.pl_yaw;

    PRINTF(("STAGE_NO & GAME_KIND %d,%d \n", g_sys->next_stage_no, g_sys->mode));
    stage_set_group();
    g_sys->task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    stage_unlock_input();
    PRINTF(("GAME_INIT2_SYORI \n"));
    g_sys_real.pause_disabled = 1;
    vpak_init(0);
}

void stage_init_next(void)
{
    g_sys_real.disable_graphics_tasks = 1;
    g_sys_real.prev_stage_no = g_sys_real.stage_no;
    g_sys_real.stage_no = g_sys_real.next_stage_no;

    stage_set_group();
    g_sys_real.task_disabled_status = TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    g_sys_real.enter_voice_pending = 0;
    stage_select_set_save_pos();
    stage_unlock_input();
    g_sys_real.pause_disabled = 1;
    vpak_init(0);
}

void stage_set_group(void)
{
    unsigned short i;

    g_sys->stage_group = STAGE_GROUP_SIRO;
    g_sys->stage_nai_no = 0;

    for (i = 1; i < 14; i++) {
        if (g_sys->stage_no < g_stage_group_starts[i]) {
            g_sys->stage_group = i - 1;
            g_sys->stage_nai_no = g_sys->stage_no - g_stage_group_starts[g_sys->stage_group];
            return;
        }
    }
}

void stage_unlock_input(void)
{
    g_sys->pl_input_locked = 0;
    g_sys->event_input_locked = 0;
    g_sys->pl_event_mode = 0;
}

int stage_pl_died(void)
{
    if (g_sys_real.pl_dead == PL_DEAD_HEALTH) {
        return stage_lose_health();
    }

    return stage_lose_life();
}

int stage_lose_health(void)
{
    if (g_stats.health == 0 || --g_stats.health == 0) {
#ifdef JAPAN_0
        return stage_lose_life();
#else
        if (pl_input_use_heal_item(g_pl_1) == 0) {
            return stage_lose_life();
        }
#endif
    }

    return 2;
}

int stage_lose_life(void)
{
    if (--g_stats.lives != 0) {
        stage_refill_health();
        return 1;
    }

    return 0;
}

void stage_refill_health(void)
{
    g_stats.health = g_stats.max_health;
}
