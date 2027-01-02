/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/save.h"
#include "douchu/pl_input.h"
#include "sys/stage.h"
#include "sys/sys.h"

// clang-format off

// <<<<< data >>>>>
EntryPoint g_save_entry_points[18] = {
    { 0, 0, 0, 0, 0, 0 },
    { 351, -20, 0, -190, 256, 19 },
    { 358, 150, 171, -85, 512, 19 },
    { 358, 150, 171, -85, 512, 19 },
    { 569, 0, 0, 0, 0, 0 },
    { 306, 1732, 434, 5, 512, 19 },
    { 361, 30, 35, -63, 768, 19 },
    { 375, -151, 112, -163, 0, 19 },
    { 322, 151, 231, -494, 0, 20 },
    { 322, 151, 231, -494, 0, 20 },
    { 327, 967, -165, 68, 768, 19 },
    { 327, 967, -165, 68, 768, 19 },
    { 377, 0, 70, -164, 0, 19 },
    { 570, 0, 0, 0, 0, 0 },
    { 333, 211, 200, -492, 0, 19 },
    { 332, -1, -47, -596, 0, 19 },
    { 183, 356, -60, -335, 902, 19 },
    { 571, 0, 0, 0, 0, 0 },
};

// clang-format on

void save_start_game(void)
{
    g_sys->used_stage_select = 0;
    g_save.stats.weapon = WEAPON_MAIN;
    sys_copy_mem(&g_save.stats, &g_stats, sizeof(SaveStats));
    sys_copy_mem(&g_save, &g_save_backup, 0x304);
    g_stats.pl_count = 1;
    PRINTF(("GST INT OK \n"));
}

void save_init(void)
{
    sys_clear_mem(&g_save, 0x304);
    g_save.stats.pl_count = 1;
    g_save.stats.lives = 3;
    g_save.stats.health = 10;
    g_save.stats.max_health = 10;
    g_save.stats.money = 100;
    g_save.stats.weapon = WEAPON_MAIN;
    g_save.chr_joined[0] = 1;
    g_save.chr_joined[1] = 1;
    g_save.has_weapon_3[0] = 1;
    g_save.stage_group = STAGE_GROUP_MACHI;
    g_save.stage_no = 0x1D1;
    g_save.x = -2;
    g_save.y = -40;
    g_save.z = 8;
    g_save.pl_yaw = 0;

    sys_copy_mem(&g_save, &g_save_backup, 0x304);
    PRINTF(("SAVE INT OK \n"));
}

void save_restore_backup(void)
{
    sys_copy_mem(&g_save_backup, &g_save, 0x304);
    save_start_game();
}

void save_prepare(void)
{
    g_save.stage_no = g_save_entry_points[g_save.entry_id].stage_no;
    g_save.x = g_save_entry_points[g_save.entry_id].x;
    g_save.y = g_save_entry_points[g_save.entry_id].y;
    g_save.z = g_save_entry_points[g_save.entry_id].z;
    g_save.pl_yaw = g_save_entry_points[g_save.entry_id].pl_yaw;
    g_save.cam_yaw = g_save_entry_points[g_save.entry_id].cam_yaw;
    sys_copy_mem(&g_stats, &g_save.stats, sizeof(SaveStats));

    if (g_save.stats.lives < 3) {
        g_save.stats.lives = 3;
    }
    if (g_save.stats.health < 10) {
        g_save.stats.health = 10;
    }

    sys_copy_mem(&g_save, &g_save_backup, 0x304);
}

void save_update_play_time(void)
{
    if (g_sys_real.retrace_count >= 60) {
        g_sys_real.retrace_count -= 60;
        g_save.play_seconds++;
    }
}

void save_check_lucky_cats(void)
{
    if (g_save.lucky_cats >= 4) {
        g_save.lucky_cats -= 4;
        g_stats.health = g_stats.max_health += 2;
        PRINTF(("MANEKI NEKO CHECK \n"));
    }
}

void save_init_impact(void)
{
    g_save.inpact_oil = 400;
    g_save.inpact_money = 200;
}
