/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_change.h"
#include "memory_map.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_state.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/main.h"
#include "sys/rom_file.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/goemon/goemon.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_pl_change_model_file_ids[4] = { FILE_GOEMON, FILE_EBISUMARU, FILE_SASUKE, FILE_YAE };

// <<<<< bss >>>>>
int            g_pl_change_model_file_addrs[1];
unsigned char *g_pl_change_act_file_bufs[1];
unsigned int   g_pl_change_act_bufs[1][2][2];
unsigned char  g_pl_change_act_buf_idx[1][2];
unsigned int   g_pl_change_act_buf_files[1][2][2];

// clang-format on

void pl_change_init_memory(void)
{
    int i;
    int j;
    int k;
    unsigned int addr;

    wave_uty_init();

    for (i = 0; i < 1; i++) {
        g_pl_change_act_file_bufs[i] = g_wave_uty_buf;
    }

    addr = (unsigned int)&g_wave_uty_buf[0x1500];

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                g_pl_change_act_bufs[i][j][k] = addr;
                addr += 4096;
            }
        }
    }

    for (i = 0; i < 1; i++) {
        g_pl_change_model_file_addrs[i] = addr;
        addr += 98304;
    }

    WaveMem[0].data = addr;
    WaveMem[0].file_id = 0;
}

int pl_change_load_act_data(Task *task, unsigned char act)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;
    unsigned char character = task->Pcharacter;
    unsigned char busy;
    unsigned short files[4] = { FILE_GOEMON_MOTION, FILE_EBISUMARU_MOTION, FILE_SASUKE_MOTION,
                                FILE_YAE_MOTION };
    PlAct *action;
    unsigned int offset;
    int length;
    int size;
    unsigned int end;
    unsigned int start;

    action = &g_pl_act_chr_actions[task->Pcharacter][act];
    offset = action->data_start - 0x07000000;
    length = action->data_end - action->data_start;
    busy = g_rom_busy;
    g_rom_busy = 1;
    start = rom_file_get_start(files[character]);

    // clang-format off
#if defined(JAPAN_0) || defined(JAPAN_1)
    if (action->data_end == 0) { end = rom_file_get_end(files[character]); size = end - rom_file_get_start(files[character]) + 0x07000000; } else { size = length; }
#else
    if (action->data_end == 0) { end = rom_file_get_end(files[character]); size = end - rom_file_get_start(files[character]) - action->data_start + 0x07000000; } else { size = length; }
#endif
    // clang-format on

    main_read_rom(start + offset, g_pl_change_act_file_bufs[port], size);
    g_rom_busy = busy;
    head->SegWave[0].data = (unsigned int)g_pl_change_act_file_bufs[port] - offset;

    return 1;
}

// clang-format off
// Defined here to match the order of .data
unsigned int g_pl_change_model_swap_on[3] = { (unsigned int) g_goemon_head_dl, (unsigned int) g_goemon_isshoku_head_dl, 0 };

unsigned int g_pl_change_model_swap_off[3] = { (unsigned int) g_goemon_isshoku_head_dl, (unsigned int) g_goemon_head_dl, 0 };

unsigned int *g_pl_change_model_swaps[6] = { NULL, g_pl_change_model_swap_on, g_pl_change_model_swap_off, NULL, NULL, NULL };
// clang-format on

int pl_change_load_act_file(Task *task, unsigned int file, unsigned char slot)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;

    unsigned char buffer;

    if (file == 0) {
        return 0;
    }

    buffer = g_pl_change_act_buf_idx[port][slot - 3];
    if (file == g_pl_change_act_buf_files[port][buffer][slot - 3]) {
        return 0;
    }

    buffer = g_pl_change_act_buf_idx[port][slot - 3] ^= 1;
    wave_uty_read_file(file, (unsigned char *)g_pl_change_act_bufs[port][buffer][slot - 3]);
    head->SegWave[slot].data = g_pl_change_act_bufs[port][buffer][slot - 3];
    g_pl_change_act_buf_files[port][buffer][slot - 3] = file;

    return 1;
}

void pl_change_clear_file_bufs(void)
{
    int i, j;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            g_pl_change_act_buf_idx[i][j] = 0;
        }
    }
}

int pl_change_load_chr_model(Task *task, unsigned char character)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned char port = task->Pjoypad;
    unsigned int end;
    unsigned short delay = 16;

    head->SegWave[1].file_id = g_pl_change_model_file_ids[character];
    end = rom_file_load(g_pl_change_model_file_ids[character],
                        (void *)g_pl_change_model_file_addrs[port]);
    while (--delay) {
    }

    if (g_pl_change_model_file_addrs[port] + 98304 < end) {
        PRINTF(("************* pl_uni_exp_buf over error!!:[%x]H bytes OVER \n",
                end - (g_pl_change_model_file_addrs[port] + 98304)));
        return 0;
    }

    return 1;
}

int pl_change_load_model_resources(Task *task, unsigned char count, unsigned char *entry)
{
    int i = 0;
    unsigned char *buf = NULL;
    int loaded = 0;
    FileTex *res =
        (FileTex *)((unsigned int *)
                        g_wave_uty_textures[((ObjSolid *)task->obj_head)->SegWave[1].file_id - 1]
                    + *entry);
    unsigned int addr = ((ObjSolid *)task->obj_head)->SegWave[1].data;
    unsigned int base;

    while (((ObjSolid *)task->obj_head)->SegWave[1].file_id >= g_rom_file_segments[i]) {
        i += 2;

        if (g_rom_file_segments[i] == 0) {
            PRINTF(("************[%x] Wave No over setting error!!\n",
                    ((ObjSolid *)task->obj_head)->SegWave[1].file_id));
            return 0;
        }
    }

    base = addr - (g_rom_file_segments[i + 1] << 24);

    while (res->file_id != 0 && (count == 0 || loaded < count)) {
        if (wave_uty_get_file_size(res->file_id, NULL) <= 8192) {
            if (buf == NULL || buf == (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf]) {
                buf = amem_alloc(g_sys->memory_blocks, 8192);
            }
        } else {
            if (buf != NULL && buf != (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf]) {
                amem_free(g_sys->memory_blocks, buf);
            }

            buf = (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf];
        }

        wave_uty_load_tex(res->file_id, buf, (unsigned char *)(res->dest_addr + base));
        res++;
        loaded++;
        *entry += 2;
    }

    if (buf != NULL && buf != (unsigned char *)g_frame_bufs[g_sys->cur_frame_buf]) {
        amem_free(g_sys->memory_blocks, buf);
    }

    return res->file_id == 0;
}

int pl_change_add_ryo(short amount)
{
    g_stats.money += amount;

    if ((short)g_stats.money < 0) {
        g_stats.money = 0;
        return 1;
    }

    if ((short)g_stats.money >= 10000) {
        g_stats.money = 9999;
        return 1;
    }

    return 0;
}

int pl_change_add_health(signed char count)
{
    if (count > 0) {
        if ((signed char)g_stats.health >= g_stats.max_health) {
            g_stats.health = g_stats.max_health;
            return 1;
        }

        SdSet2(0x26A);
        g_stats.health += count;

        if ((signed char)g_stats.health > g_stats.max_health) {
            g_stats.health = g_stats.max_health;
            return 1;
        }
    } else {
        g_stats.health += count;

        if ((signed char)g_stats.health < 0) {
            g_stats.health = 0;
            return 1;
        }
    }

    return 0;
}

int pl_change_read_c_btns(Task *task)
{
    int kind = 0;

    if ((g_sys_real.pl_controller[task->Pjoypad].btn_held_down & R_TRIG)
        || (g_sys_real.pl_event_mode & 4)) {
        return 0;
    }

    if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & U_CBUTTONS) {
        kind = 2;
    } else if (g_sys_real.pl_controller[task->Pjoypad].btn_pressed & L_CBUTTONS) {
        kind = 3;
    } else if (g_sys_real.pl_controller[task->Pjoypad].btn_held_down & D_CBUTTONS) {
        kind = 4;
    }

    switch (kind) {
        case 2:
            if (pl_change_can_use_magic(task)) {
                pl_interact_magic_start(task);
                return 2;
            }

            if (pl_change_can_cancel_magic(task)) {
                pl_interact_magic_cancel(task);
                return 2;
            }

#ifndef JAPAN_0
            SdSet2(0x3AC);
#endif
            break;

        case 3:
            if (pl_change_is_weapon_switch_locked(task)) {
                return 0;
            }

            if (pl_change_switch_next_weapon(task) == 3) {
                SdSet2(0x2B1);
                return 3;
            }

            return 0;

        case 4:
            if (pl_change_can_switch_chr(task) && !pl_change_switch_next_chr(task)) {
                PRINTF(("CHR CHANGE[%d]\n", task->Pcharacter));
                atk_main_start(task, ATK_KIND_CHANGE_SMOKE);
                SdSet2(0x21A);
                return 4;
            }
            break;
    }

    return 0;
}

int pl_change_can_use_magic(Task *task)
{
#if !defined(JAPAN_0) && !defined(JAPAN_1)
    if (g_cam_task->Cjoy_cam_on != 0) {
        return 0;
    }
#endif

    switch (task->Pcharacter) {
        case CHR_YAE:
            return g_save.has_ability[task->Pcharacter] != 0 &&
#ifdef JAPAN_0
                   (task->Pcontrol->water_kind & 0x80) != 0 &&
#else
                   task->Pcontrol->water_kind != 0 &&
#endif
                   task->Pstate == PL_STATE_SWIM_IDLE && task->hit_by == NULL;

        case CHR_EBI:
#ifdef EUROPE
            PRINTF(("======== CmenuNo_joy=[%d]Ckeepz_switch=[%d]\n", g_cam_task->Cjoy_cam_on,
                    g_cam_task->Cjoy_cam_on));
#else
            PRINTF(("jyutu_time[%x]\n", task->Pcontrol->jyutu_time));
#endif

            if (g_save.has_ability[task->Pcharacter] != 0 && task->Pcontrol->jyutu_time == 0
                && task->Pstate == PL_STATE_SWIM_IDLE && task->hit_by == NULL) {
                return 1;
            }

            PRINTF((">>>> tibi swim rtn \n"));

        case CHR_GOE:
        case CHR_SAS:
            if (g_save.has_ability[task->Pcharacter] != 0 && task->Pstate >= PL_STATE_IDLE
                && task->Pstate < PL_STATE_IMPATIENT_IDLE_START && task->Pcontrol->jyutu_time == 0
                && task->Pground_kind != 0 && task->hit_by == NULL) {
                if (task->Pcharacter == CHR_GOE) {
                    return g_stats.money >= 10;
                }

                return 1;
            }

            return 0;
    }
}

int pl_change_can_cancel_magic(Task *task)
{
    switch (task->Pcharacter) {
        case CHR_EBI:
            if (!pl_interact_has_space(task)) {
                PRINTF(("tibi no space!!\n"));
                SdSet2(0x3AC);
                return 0;
            }

            if (task->Pcontrol->jyutu_time == PL_MAGIC_UNTIMED && task->Pstate == PL_STATE_SWIM_IDLE
                && task->hit_by == NULL) {
                return 1;
            }

            PRINTF((">>>> tibi swim rtn \n"));

        case CHR_GOE:
        case CHR_SAS:
            if (task->Pcontrol->jyutu_time == PL_MAGIC_UNTIMED && task->Pstate >= PL_STATE_IDLE
                && task->Pstate < PL_STATE_IMPATIENT_IDLE_START && task->hit_by == NULL) {
                return 1;
            }

            return 0;

        case CHR_YAE:
            PRINTF(("DPwater_kind[%x]\n", task->Pcontrol->water_kind));

            if (task->Pcontrol->jyutu_time != PL_MAGIC_UNTIMED) {
                return 0;
            }

            if (task->Pstate == PL_STATE_MERMAID_IDLE
                && ((task->Pcontrol->water_kind & 0x80) || task->Pcontrol->water_kind == 0)
                && task->hit_by == NULL) {
                return 1;
            }

            return 0;
    }
}

int pl_change_is_weapon_switch_locked(Task *task)
{
    if (task->Pweapon_switch_locked != 0
        || (task->Pstate >= PL_STATE_CHAIN_PIPE_START && task->Pstate < PL_STATE_THROW_KOBAN)
#ifndef JAPAN_0
        || (task->Pstate >= PL_STATE_FLUTE && task->Pstate < PL_STATE_BAZOOKA)
        || atk_main_count(task->Pattack, ATK_KIND_AFTERLINE) != 0
#endif

    ) {
        return 1;
    }
    return 0;
}

int pl_change_switch_next_weapon(Task *task)
{
    switch (g_stats.weapon) {
        case WEAPON_NONE:
            PRINTF(("** NO WEAPON!! **\n"));
            return 0;

        case WEAPON_MAIN:
#if !defined(JAPAN_0) && !defined(JAPAN_1)
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif

            if (g_save.has_weapon_2[task->Pcharacter]) {
                g_stats.weapon = WEAPON_SUB_1;
                return 3;
            }

            if (g_save.has_weapon_3[task->Pcharacter]) {
                g_stats.weapon = WEAPON_SUB_2;
                return 3;
            }
            break;

        case WEAPON_SUB_1:
#if !defined(JAPAN_0) && !defined(JAPAN_1)
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif

            if (g_save.has_weapon_3[task->Pcharacter]) {
                g_stats.weapon = WEAPON_SUB_2;
            } else {
                g_stats.weapon = WEAPON_MAIN;
            }

            return 3;

        case WEAPON_SUB_2:
#if !defined(JAPAN_0) && !defined(JAPAN_1)
            task->Pcontrol->charge_frames = 0;
            task->Pcontrol->charge_level = 0;
#endif

            g_stats.weapon = WEAPON_MAIN;
            return 3;
    }
}

int pl_change_can_switch_chr(Task *task)
{
#ifdef JAPAN_0
    if ((task->Pstate >= PL_STATE_IDLE && task->Pstate < PL_STATE_IMPATIENT_IDLE_START)
        || task->Pstate == PL_STATE_SWIM_IDLE) {
#else
    if ((task->Pstate >= PL_STATE_IDLE && task->Pstate < PL_STATE_HOT_IDLE)
        || task->Pstate == PL_STATE_SWIM_IDLE) {
#endif

        if (task->hit_by == NULL
            || (task->hit_by != NULL && task->hit_by->hit_kind == HIT_KIND_TALK)) {
            if (g_cam_task->Cjoy_cam_on == 0) {
                if (task->Pcharacter == CHR_EBI && task->Pcontrol->jyutu_time == PL_MAGIC_UNTIMED) {
                    return 0;
                }
                return 1;
            }
        }
    }

    return 0;
}

void pl_change_reset_work_flags(Task *task)
{
    pl_input_stop_vel(task);
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    task->Pinvincible_frames = 0;
}

void pl_change_replace_models(Task *task)
{
    unsigned char swap = task->Pcontrol->model_swap;
    ObjSolid *solid;

    if (swap != 0) {
        solid = task->obj_head;
        anime_replace_models(solid, 0, g_pl_change_model_swaps[swap]);
    }
}

void pl_change_set_chr(Task *task, unsigned char character)
{
    Pl_chr_change(task, character);
}

unsigned char pl_change_is_changing_chr(Task *task)
{
    return task->Pcontrol->changing_chr;
}

int pl_change_switch_next_chr(Task *task)
{
    int next = -1;
    int i;
    int character;

    for (i = 1; i < 4; i++) {
        character = task->Pcharacter + i >= 4 ? 0 : task->Pcharacter + i;
        if (g_save.chr_joined[character]) {
            next = character;
            break;
        }
    }

    if (next < 0) {
        return 1;
    }

    task->Pcharacter = next;
    g_stats.character = task->Pcharacter;
    g_stats.weapon = WEAPON_MAIN;
    Pl_chr_change(task, task->Pcharacter);

    return 0;
}

void Pl_chr_change(Task *task, unsigned char character)
{
    task->Pcharacter = character;
    g_stats.character = task->Pcharacter;
    task->Pcontrol->changing_chr = 1;
    task->Pcontrol->jyutu_time = 0;
    task->Pact_timer = 0;
    task->Pcontrol->state_timer = 0;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    task->hit_ref = 0;
    task->Panim_mode = 1;
    task->Pstate = PL_STATE_CHANGE_CHR;
    tsk_chg_for(task, pl_state_change_chr);
}

void pl_change_start_as_chr(Task *task, unsigned char character)
{
    task->Pcharacter = character;
    g_stats.character = task->Pcharacter;
    task->Pcontrol->changing_chr = 1;
    task->Pact_timer = 0;
    task->Pcontrol->state_timer = 0;
    task->Pmove_accel = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pcontrol->forced_move = 1;
    task->hit_flags &= ~HIT_FLAG_HITTABLE;
    task->Pstate = PL_STATE_START_AS_CHR;
    tsk_chg_for(task, pl_state_start_as_chr);
}
