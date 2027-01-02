/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/sys.h"
#include "enemy/ene_spawn.h"

// clang-format off

// <<<<< bss >>>>>
Sys                g_sys_real;
Sys               *g_sys;
Gfx               *g_glistp;
int                g_sys_unused;
char               g_rom_busy;
SaveStats          g_stats;
SaveFile           g_save;
SaveFile           g_save_backup;
unsigned char      g_pak_header[0x18];
EneMgr             g_ene_mgr;
EneSpawn          *g_ene_spawn;
EneDef            *g_ene_def;
int                g_scenario_status;
unsigned char      g_ene_event_done[8];
unsigned long long g_rsp_yield_data[512];
unsigned long long g_rsp_output[1173];
int                g_sys_unused_2[3];
int                g_sys_unused_3;
int                g_sys_unused_4[0x1BB2];

// clang-format on

void sys_init(void)
{
    sys_clear_mem(&g_sys_real, sizeof(Sys));
    g_sys = &g_sys_real;
    g_rom_busy = 0;
    g_sys->fill_color_alpha = 1;
    g_sys->frame_buf_bits_per_pixel = 2;
}

void sys_clear_mem(unsigned char *dst, int size)
{
    while (size--) {
        *dst++ = 0;
    }
}

void sys_copy_mem(unsigned char *src, unsigned char *dst, int size)
{
    while (size--) {
        *dst++ = *src++;
    }
}
