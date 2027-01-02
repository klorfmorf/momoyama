/*
 * Author: Noriyuki Gonda (possible)
 */

#include "enemy/ene_signboard.h"
#include "douchu/pl_init.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/pak.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/tsk.h"

void ene_signboard_sc_fovy_set(void)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    key->fovy = g_scenario_arg_1 * 4;
}

void ene_signboard_init(Task *task, ObjSolid *obj)
{
    PRINTF(("立て札をセットします\n"));
    ene_talk_init(task);
    task->Ecol_entry = 0;
    task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    ene_util_set_model_scaled(task, 0);
    tsk_chg(ene_signboard_wait);
}

void ene_signboard_wait(Task *task, ObjSolid *obj)
{
    ene_talk_sign_check(task);
}

void ene_signboard_two_legs_init(Task *task, ObjSolid *obj)
{
    PRINTF(("立て札（２本脚）をセットします\n"));
    ene_talk_init(task);
    task->Ecol_entry = 0;
    task->Eflags_04 |= ENE_FLAG_RIDEABLE;

    ene_util_set_model_scaled(task, 0);
    ene_util_scale_by(task, 10.0f);
    ene_util_set_atk_sphere(task, 100, 10, 0);

    task->Eflags_04 &= ~ENE_FLAG_SHADOW;
    tsk_chg(ene_signboard_wait);
}

void ene_signboard_stone_pillar_init(Task *task, ObjSolid *obj)
{
    PRINTF(("石柱をセットします\n"));
    ene_talk_init(task);
    task->Ecol_entry = 0;
    task->Eflags_04 |= ENE_FLAG_RIDEABLE;

    ene_util_set_model_scaled(task, 0);
    ene_util_scale_by(task, 10.0f);
    ene_util_set_atk_sphere(task, 100, 10, 0);

    task->Eflags_04 &= ~ENE_FLAG_SHADOW;
    tsk_chg(ene_signboard_wait);
}

void ene_signboard_nop(Task *task, ObjSolid *obj) {}

void ene_signboard_nop_2(void) {}

int sc_pak_save(void)
{
    PakSaveSlot *slot;
    PakSaveSlot *check;
    int i;
    unsigned int *written;
    unsigned int *read;

    PRINTF(("sc_pak_save: 開始\n"));

    if (pak_recheck() || pak_find_file() || pak_read_file_state()) {
        PRINTF(("(return: %d)\n", g_pak_mem_pak_ptr->error));
        g_scenario_result = g_pak_mem_pak_ptr->error;
        return g_scenario_result;
    }

    slot = amem_alloc(g_sys->memory_blocks, PAK_SLOT_SIZE * 2);
    check = (PakSaveSlot *)((unsigned char *)slot + PAK_SLOT_SIZE);

    if (slot == NULL) {
        PRINTF(("sc_pak_save: No work memory. Abort.\n"));
        return -1;
    }

    save_prepare();
    slot->save = g_save;
    slot->checksum = pak_calc_crc((unsigned char *)&slot->save, sizeof(slot->save));
    PRINTF(("sc_pak_save: 書き込み開始\n"));
    PRINTF(("sc_pak_save: 読み込み開始\n"));

    if (pak_write_slot((unsigned char *)slot, g_sys->pak_save_slot) == 0
        && pak_read_slot((unsigned char *)check, g_sys->pak_save_slot) == 0) {
        written = (unsigned int *)slot;
        read = (unsigned int *)check;

        for (i = 0; i < sizeof(PakSaveSlot) / 4; i++) {
            if (*written++ != *read++) {
                g_pak_mem_pak_ptr->error = 6;
                goto done;
            }
        }

        if (pak_write_header((ContPakHeader *)g_pak_header) == 0) {
            g_pak_mem_pak_ptr->error = 0;
            pak_nop();
        }
    }

done:
    amem_free(g_sys->memory_blocks, slot);
    g_scenario_result = g_pak_mem_pak_ptr->error;
    PRINTF(("return: %d\n", g_pak_mem_pak_ptr->error));
    PRINTF(("sc_pak_save: 終了\n"));

    return g_pak_mem_pak_ptr->error;
}

void ene_signboard_shop_init(Task *task, ObjSolid *obj)
{
    PRINTF(("as_omise_000\n"));
}

void ene_signboard_nop_3(Task *task, ObjSolid *obj) {}

void ene_signboard_nop_4(Task *task, ObjSolid *obj) {}

void ene_signboard_menu_press_b(void)
{
    PRINTF(("as menu: g\n"));
    g_ene_talk_controllers[0].btn_pressed = B_BUTTON;
}

void ene_signboard_nop_5(Task *task, ObjSolid *obj) {}

void ene_signboard_menu_wait(Task *task, ObjSolid *obj)
{
    if (scenario_get_choice_id() == -1) {
        PRINTF(("as menu finished\n"));
        tsk_kill_self_and_children();
    }

    PRINTF_DEAD(("as menu: current %d\n", scenario_get_choice_id()));
}

void ene_signboard_nop_6(Task *task, ObjSolid *obj) {}

void ene_signboard_nop_7(Task *task, ObjSolid *obj) {}

void ene_signboard_nop_8(Task *task, ObjSolid *obj) {}
