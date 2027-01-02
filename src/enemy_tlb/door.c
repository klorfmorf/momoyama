/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/door.h"
#include "save_flags.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/water.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

void door_nop(Task *task, ObjSolid *obj) {}

void door_st1_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("１ステ普通のドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 2, 0.1f, 0);
        task->Ecol_entry = 0;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 5, 0.05f, 0);
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    (*tsk_chg)(door_st1_wait);
}

void door_st1_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;

        if (task->Edoor_kind == 0) {
            (*SdSet)(0x224);
        } else {
            (*SdSet)(0x15E);
        }

        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_key_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(task->Ekey_flag)) {
        PRINTF(("鍵[%d]は既にゲットされているので設置しません\n", task->Ekey_flag));
        (*tsk_kill_self_and_children)();
    } else {
        PRINTF(("鍵[%d]をセットします:[%x]\n", task->Ekey_flag, task));
        (*tsk_chg)(door_key_set);
    }
}

void door_key_set(Task *task, ObjSolid *obj)
{
    Task *camera;
    Task *glow;
    Task *flipped;
    ObjSolid *glow_model;
    ObjSolid *flipped_model;

    if (task->Ekey_dead_count != 0) {
        if (g_ene_mgr.dead_count < task->Ekey_dead_count) {
            return;
        }

        camera = (*ene_util_create_child)(task, door_key_cam_init, ENE_CATEGORY_ITEM);
        if (camera != NULL) {
            camera->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            camera->wave.wave_no = WAVE_DOOR_TLB;
            camera->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            camera->Etarget_x = obj->tx;
            camera->Etarget_y = obj->ty;
            camera->Etarget_z = obj->tz;
            PRINTF(("カメラセットします\n"));
        }

        glow = (*ene_util_create_child)(task, kouka_kagi, ENE_CATEGORY_ITEM);
        if (glow != NULL) {
            glow->wave.wave_no = WAVE_DOOR_TLB;
            glow->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            glow->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            glow_model = (ObjSolid *)glow->obj_head;
            glow_model->ty += 10.0f;
            (*SdSet)(0x12C);
            task->Ekey_effect = glow;

            flipped = (*ene_util_create_child)(task, kouka_kagi, ENE_CATEGORY_MAIN);
            if (flipped != NULL) {
                flipped->wave.wave_no = WAVE_DOOR_TLB;
                flipped->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                flipped->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                flipped->Ekey_glow_flipped = 1;
                flipped_model = (ObjSolid *)flipped->obj_head;
                flipped_model->ty += 10.0f;
            }
        }

        (*tsk_chg)(door_key_appear);
    } else {
        (*tsk_chg)(door_key_appear);
    }
}

void door_key_appear(Task *task, ObjSolid *obj)
{
    if (task->Ekey_dead_count && task->Ekey_effect != NULL
        && task->Ekey_effect->Ekey_glow_done != 1) {
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;

    switch (task->Ekey_kind) {
        case KEY_SILVER:
            (*ene_util_set_model_scaled)(task, 0);
            break;

        case KEY_GOLD:
            (*ene_util_set_model_scaled)(task, 1);
            break;

        case KEY_DIAMOND:
            obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0, 0, 0)
                                      | ANIME_GLIST_COPY);
            (*ene_util_set_model_scaled)(task, 2);
            break;
    }

    obj->sx = obj->sy = obj->sz = 0.15f;
    (*ene_util_set_atk_sphere)(task, 400, 40, 10);
    (*ene_util_shadow_create)(task, 7, 0);
    task->hit_kind = HIT_KIND_PICKUP;
    task->Ekey_effect = (*ene_util_sparkle_create)(task, 1);
    (*tsk_chg)(door_key_wait);
}

void door_key_wait(Task *task, ObjSolid *obj)
{
    if (task->Ekey_kind == KEY_DIAMOND) {
        (*ene_util_env_color_dl)(task, 0x80, 0, 0, 0);
    }

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        switch (task->Ekey_kind) {
            case KEY_SILVER:
                (*flag_set)(task->Ekey_flag);
                (*scTalkStart)(SC_KYOTU_109);
                PRINTF(("銀の鍵をゲットしました:[%d],no[%d]\n", task->Ekey_flag,
                        (*flag_test)(task->Ekey_flag)));
                break;

            case KEY_GOLD:
                (*flag_set)(task->Ekey_flag);
                (*scTalkStart)(SC_KYOTU_110);
                PRINTF(("金の鍵をゲットしました:[%x]\n", (*flag_test)(task->Ekey_flag)));
                break;

            case KEY_DIAMOND:
                (*flag_set)(task->Ekey_flag);
                (*scTalkStart)(SC_KYOTU_111);
                PRINTF(("ダイヤの鍵をゲットしました:[%x]\n", (*flag_test)(task->Ekey_flag)));
                break;

            default:
                PRINTF(("エラーじゃいやー！\n"));
                break;
        }

        (*tsk_chg)(door_key_end);
    }

    obj->ry = (obj->ry + 2) & 0x3FF;
}

void door_key_end(Task *task, ObjSolid *obj)
{
    (*ene_util_sparkle_create)(task, 0);

    if (task->Ekey_effect != NULL) {
        task->Ekey_effect->Eitem_sparkle_end = 1;
    }

    (*tsk_kill_self_and_children)();
}

void kouka_kagi(Task *task, ObjSolid *obj)
{
    PRINTF(("kouka_kagi \n"));
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x96, 0, 0, 0) | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    obj->rx = obj->ry = obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 1.0f;

    if (task->Ekey_glow_flipped) {
        obj->rx = 0x200;
    }

    task->Etimer = 0;
    task->Ekey_glow_growth = -0.03f;
    (*ene_util_set_model)(task, 9);
    (*tsk_chg)(door_key_glow_shrink);
}

void door_key_glow_shrink(Task *task, ObjSolid *obj)
{
    int i;
    Task *child;

    obj->ry = (obj->ry + 0x40) & 0x3FF;

    if (task->Ekey_glow_growth < 0.0f) {
        task->Ekey_glow_growth += 0.0005;
        (*ene_util_scale_add)(task, task->Ekey_glow_growth);
        return;
    }

    task->Ekey_glow_alpha = 150;

    for (i = 0; i < 6; i++) {
        child = (*ene_util_sparkle_create)(task, 0);
        if (child != NULL) {
            (*ene_util_scale_by)(child, 2.0f);
            child->Evx = (float)(*ene_util_rand)(10) / 10.0 - 0.5;
            child->Evy = (float)(*ene_util_rand)(10) / 10.0 - 0.5;
            child->Evz = (float)(*ene_util_rand)(10) / 10.0 - 0.5;
            child->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
            ((ObjSolid *)child->obj_head)->ty -= 20.0f;
        }
    }

    task->Ekey_glow_done = 1;
    (*tsk_chg)(door_key_glow_fade);
}

void door_key_glow_fade(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 0x40) & 0x3FF;
    task->Ekey_glow_alpha -= 2;
    (*ene_util_env_color_dl)(task, task->Ekey_glow_alpha, 0, 0, 0);

    if (task->Ekey_glow_alpha == 0) {
        (*tsk_chg)(door_key_glow_end);
        task->Etimer = 5;
        task->Eflags_04 = 0;
    }
}

void door_key_glow_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void door_nop_2(Task *task, ObjSolid *obj) {}

void door_locked_init(Task *task, ObjSolid *obj)
{
    Task *base = task;
    Task *lock;
    int open;

    PRINTF(("鍵の掛かったドアをセットします。\n"));
    base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    base->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    obj->sx = obj->sy = obj->sz = 0.1f;

    if (task->Edoor_kind == 0) {
        PRINTF(("....ステージ１,両開きをセット。[ 要 Normal_tobira ]\n"));
        base->Etype2 = 572;
        (*ene_util_set_anim)(base, 2, 0.1f, 0);
        base->Ecol_entry = 0;
    } else if (task->Edoor_kind == 1) {
        PRINTF(("....ステージ２,１Ｆ扉セット。[ 要 st2_door ]\n"));
        base->Etype2 = 801;
        (*ene_util_set_anim)(base, 0, 0.1f, 0);
        base->Ecol_entry = 0;
    } else if (task->Edoor_kind == 2) {
        PRINTF(("....ステージ２,２Ｆ扉セット。[ 要 st2_door ]\n"));
        base->Etype2 = 801;
        (*ene_util_set_anim)(base, 1, 0.1f, 0);
        obj->sx = obj->sy = obj->sz = 0.1f;
        base->Ecol_entry = 0;
    } else if (task->Edoor_kind == 3) {
        PRINTF(("....ステージ３,門扉セット。[ 要 st3_door ]\n"));
        base->Etype2 = 799;
        (*ene_util_set_anim)(base, 0, 0.05f, 0);
        base->Ecol_entry = 0;
    } else if (task->Edoor_kind == 4) {
        PRINTF(("....ステージ４,潜水艦城扉セット。[ 要 st4_door ]\n"));
        base->Etype2 = 815;
        (*ene_util_set_anim)(base, 0, 0.1f, 0);
        base->Ecol_entry = 0;
        obj->sx = 0.1f;
        obj->sy = 0.1f;
        obj->sz = 0.1f;
    } else if (task->Edoor_kind == 5) {
        PRINTF(("....道中の門(封印扉専用)セット。[ 要 door_dotyu ]\n"));
        base->Etype2 = 578;
        (*ene_util_set_anim)(base, 1, 0.25f, 0);
        base->Ecol_entry = 1;
    } else if (task->Edoor_kind == 6) {
        PRINTF(("....ステージ５,和風重セット。[ 要 st5_door ]\n"));
        base->Etype2 = 575;
        (*ene_util_set_anim)(base, 4, 0.05f, 0);
        base->Ecol_entry = 1;
    } else if (task->Edoor_kind == 7) {
        PRINTF(("....ステージ５,洋風重セット。[ 要 st5_door ]\n"));
        base->Etype2 = 575;
        (*ene_util_set_anim)(base, 7, 0.05f, 0);
        base->Ecol_entry = 2;
    } else if (task->Edoor_kind == 8) {
        PRINTF(("....ステージ４,潜水艦城扉フォグありバージョンセット。[ 要 st4_door ]\n"));
        base->Etype2 = 815;
        (*ene_util_set_anim)(base, 0, 0.1f, 0);
        base->Ecol_entry = 0;

        obj->sx = 0.1f;
        obj->sy = 0.1f;
        obj->sz = 0.1f;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
    }

    if (task->Edoor_lock_kind == 0) {
        open = (*flag_test)(task->Edoor_lock_flag);
        if (open) {
            PRINTF(("ダイヤの錠前は既にない。錠[%d]\n", (*flag_test)(task->Edoor_lock_flag)));
            (*tsk_chg)(door_locked_wait);
            return;
        }

        lock = (*ene_move_bullet_create)(base, door_diamond_padlock_init, ENE_CATEGORY_COL, 0.0f,
                                         8.0f, 5.0f, 0);
        if (lock != NULL) {
            lock->wave.wave_no = WAVE_DOOR_TLB;
            lock->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            lock->Epadlock_door = task;
        }
    } else if (task->Edoor_lock_kind == 1) {
        open = (*flag_test)(task->Edoor_lock_flag);
        if (open) {
            PRINTF(("金の錠前は既にない。錠[%d]\n", (*flag_test)(task->Edoor_lock_flag)));
            (*tsk_chg)(door_locked_wait);
            return;
        }

        lock = (*ene_move_bullet_create)(base, door_gold_padlock_init, ENE_CATEGORY_COL, 0.0f, 8.0f,
                                         5.0f, 0);
        if (lock != NULL) {
            lock->wave.wave_no = WAVE_DOOR_TLB;
            lock->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            lock->Epadlock_door = task;
        }
    } else if (task->Edoor_lock_kind == 2) {
        open = (*flag_test)(task->Edoor_lock_flag);
        if (open) {
            PRINTF(("銀の錠前は既にない。錠[%d]\n", (*flag_test)(task->Edoor_lock_flag)));
            (*tsk_chg)(door_locked_wait);
            return;
        }

        lock = (*ene_move_bullet_create)(base, door_silver_padlock_init, ENE_CATEGORY_COL, 0.0f,
                                         8.0f, 5.0f, 0);
        if (lock != NULL) {
            lock->wave.wave_no = WAVE_DOOR_TLB;
            lock->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            lock->Epadlock_door = task;
        }
    } else if (task->Edoor_lock_kind == 3) {
        open = (*flag_test)(task->Edoor_lock_flag);
        if (open) {
            PRINTF(("封印の錠前は既にない。錠[%d]\n", (*flag_test)(task->Edoor_lock_flag)));
            (*tsk_chg)(door_locked_wait);
            return;
        }

        lock = (*ene_move_bullet_create)(base, door_gold_padlock_init, ENE_CATEGORY_COL, 0.0f,
                                         15.0f, 5.0f, 0);
        if (lock != NULL) {
            lock->wave.wave_no = WAVE_DOOR_TLB;
            lock->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            lock->Epadlock_door = task;
        }
    }

    (*tsk_chg)(door_locked_wait);
}

void door_locked_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが鍵の掛かった扉または鍵と接触しました。\n"));
        task->Edoor_state |= DOOR_TOUCHED;
    }

    if (task->Edoor_state & DOOR_TOUCHED) {
        if ((*flag_test)(task->Edoor_lock_flag)) {
            PRINTF(("錠[%d]おや、既に錠前はないですね。\n", (*flag_test)(task->Edoor_lock_flag)));
            task->Edoor_state |= DOOR_LOCK_GONE;
            (*tsk_chg)(door_locked_unlock);
        } else if ((*flag_test)(task->Edoor_key_flag)) {
            PRINTF(("鍵を使用します。鍵[%d]\n", (*flag_test)(task->Edoor_key_flag)));
            (*flag_set)(task->Edoor_lock_flag);
            (*stage_setup_stop_pl)();

#ifdef JAPAN_0
            (*scTalkStart)(SC_KYOTU_112);
#else
            g_save.castle_key_held[g_sys_real.SIRO_NO] = 0;
#endif

            task->Edoor_state |= DOOR_KEY_USED;
            (*tsk_chg)(door_locked_unlock);
        } else {
            PRINTF(("鍵を持っていません。\n"));

            if (task->Edoor_lock_kind == 0 && !(*scenario_is_running)()) {
                (*scTalkStart)(SC_KYOTU_137);
            } else if (task->Edoor_lock_kind == 1 && !(*scenario_is_running)()) {
                (*scTalkStart)(SC_KYOTU_136);
            } else if (task->Edoor_lock_kind == 2 && !(*scenario_is_running)()) {
                (*scTalkStart)(SC_KYOTU_135);
            } else if (task->Edoor_lock_kind == 3 && !(*scenario_is_running)()) {
                (*scTalkStart)(SC_KURASHIKI_50);
            }

            task->Estage_change_hit = 0;

            if (task->Edoor_state & DOOR_TOUCHED) {
                task->Edoor_state &= ~DOOR_TOUCHED;
            } else {
                (*tsk_chg)(door_locked_wait);
            }
        }
    }
}

void door_locked_unlock(Task *task, ObjSolid *obj)
{
    (*ene_talk_lock_input)();
    (*ene_talk_stop_enemies)();
    g_ene_mgr.flags |= ENE_MGR_STOPPED;

    if (task->Edoor_state & DOOR_LOCK_GONE) {
        PRINTF(("鍵チェックを終了します。\n"));
        (*stage_setup_stop_pl)();
        (*tsk_chg)(door_locked_open);
    }
}

void door_locked_open(Task *task, ObjSolid *obj)
{
    g_ene_mgr.flags |= ENE_MGR_STOPPED;
    PRINTF(("ドアを開けます。\n"));

    if (task->Edoor_kind == 0) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 1) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 2) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 3) {
        (*SdSet)(0x227);
    } else if (task->Edoor_kind == 4) {
        (*SdSet)(0x15F);
    } else if (task->Edoor_kind == 6) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 7) {
        (*SdSet)(0x15D);
    } else if (task->Edoor_kind == 8) {
        (*SdSet)(0x15F);
    } else {
        (*SdSet)(0x15E);
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*tsk_chg)(door_teleport);
}

void door_diamond_padlock_init(Task *task, ObjSolid *obj)
{
    Task *gate = task->Epadlock_door;
    Task *part;
    ObjSolid *gate_model = (ObjSolid *)gate->obj_head;

    task->Etype2 = 404;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    task->hit_kind = HIT_KIND_NONE;
    task->Ecol_mask = ENE_COL_GROUND;

    obj->sx = obj->sy = obj->sz = 0.2f;
    obj->ry = gate_model->ry;

    part = (*ene_move_bullet_create)(task, door_diamond_inner_init, ENE_CATEGORY_COL, 0.0f, 0.0f,
                                     0.0f, 0);
    if (part != NULL) {
        part->wave.wave_no = WAVE_DOOR_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
        part->Einner_padlock = task;
        part->Einner_door = gate;
    }

    PRINTF(("..ダイヤの錠前をセットします。\n"));
    (*tsk_chg)(door_diamond_padlock_wait);
}

void door_diamond_padlock_wait(Task *task, ObjSolid *obj)
{
    Task *gate = task->Epadlock_door;
    ObjSolid *gate_model = (ObjSolid *)gate->obj_head;

    obj->ry = gate_model->ry;
    gate->Edoor_state &= ~DOOR_TOUCHED;

    if (task->Estage_change_hit) {
        gate->Edoor_state |= DOOR_TOUCHED;
        PRINTF(("プレイヤーが錠前に接触しました。\n"));
        PRINTF(("鍵チェック開始許可命令発信。[%d]\n", gate->Edoor_state));
        task->Estage_change_hit = 0;
    }

    if (gate->Edoor_state & DOOR_KEY_USED) {
        PRINTF(("錠前消去許可、出ました。\n"));
        (*tsk_chg)(door_padlock_open);
    }
}

void door_diamond_inner_init(Task *task, ObjSolid *obj)
{
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0, 0, 0) | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 404;
    task->Ecol_mask = ENE_COL_GROUND;

    (*ene_util_set_model)(task, 1);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);

    task->Enext_exec = door_diamond_inner_blink;
    obj->sx = obj->sy = obj->sz = 0.2f;
    PRINTF(("...ダイヤの錠前(内部)をセットします。\n"));
    (*tsk_chg)(door_diamond_inner_wait);
}

void door_diamond_inner_wait(Task *task, ObjSolid *obj)
{
    Task *root = task->Einner_door;
    Task *part = task->Einner_padlock;
    Task *base = task;
    ObjSolid *part_model = (ObjSolid *)part->obj_head;

    (*ene_util_env_color_dl)(base, 0x80, 0, 0, 0);
    obj->tx = part_model->tx;
    obj->ty = part_model->ty;
    obj->tz = part_model->tz;
    obj->ry = part_model->ry;

    if (root->Edoor_state & DOOR_KEY_USED) {
        PRINTF(("錠前(内)消去許可、出ました。\n"));
        base->Etimer = 20;
        (*tsk_chg)(door_diamond_inner_blink);
    }
}

void door_diamond_inner_blink(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.frame % 4 < 2) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
    }

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 15;
    (*tsk_chg)(door_diamond_inner_blink_fast);
}

void door_diamond_inner_blink_fast(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.frame % 2 < 1) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
    }

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 25;
    (*tsk_chg)(door_diamond_inner_fall);
}

void door_diamond_inner_fall(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        PRINTF(("錠前(内部)は消滅しました。\n"));
        (*tsk_kill_self_and_children)();
    }
}

void door_nop_3(void) {}

void door_nop_4(void) {}

void door_gold_padlock_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 404;
    task->Ecol_mask = ENE_COL_GROUND;

    (*ene_util_set_model)(task, 2);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);

    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.2f;
    task->hit_kind = HIT_KIND_NONE;
    PRINTF(("..金の錠前をセットします。\n"));
    (*tsk_chg)(door_gold_padlock_wait);
}

void door_gold_padlock_wait(Task *task, ObjSolid *obj)
{
    Task *gate = task->Epadlock_door;

    gate->Edoor_state &= ~DOOR_TOUCHED;

    if (task->Estage_change_hit) {
        gate->Edoor_state |= DOOR_TOUCHED;
        PRINTF(("プレイヤーが錠前に接触しました。\n"));
        PRINTF(("鍵チェック開始許可命令発信。[%d]\n", gate->Edoor_state));
        task->Estage_change_hit = 0;
    }

    if (gate->Edoor_state & DOOR_KEY_USED) {
        PRINTF(("錠前消去許可、出ました。\n"));
        (*tsk_chg)(door_padlock_open);
    }
}

void door_silver_padlock_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 404;

    (*ene_util_set_model)(task, 3);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);

    task->Ecol_mask = ENE_COL_GROUND;
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.2f;
    task->hit_kind = HIT_KIND_NONE;
    PRINTF(("..銀の錠前をセットします。\n"));
    (*tsk_chg)(door_silver_padlock_wait);
}

void door_silver_padlock_wait(Task *task, ObjSolid *obj)
{
    Task *gate = task->Epadlock_door;

    gate->Edoor_state &= ~DOOR_TOUCHED;

    if (task->Estage_change_hit) {
        gate->Edoor_state |= DOOR_TOUCHED;
        PRINTF(("プレイヤーが錠前に接触しました。\n"));
        PRINTF(("鍵チェック開始許可命令発信。[%d]\n", gate->Edoor_state));
        task->Estage_change_hit = 0;
    }

    if (gate->Edoor_state & DOOR_KEY_USED) {
        PRINTF(("錠前消去許可、出ました。\n"));
        (*tsk_chg)(door_padlock_open);
    }
}

void door_padlock_open(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x162);
    (*tsk_chg)(door_padlock_blink_init);
}

void door_padlock_blink_init(Task *task, ObjSolid *obj)
{
    task->Etimer = 20;
    PRINTF(("錠前点滅を開始します。\n"));
    (*tsk_chg)(door_padlock_blink);
}

void door_padlock_blink(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.frame % 4 < 2) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
    }

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 15;
    (*tsk_chg)(door_padlock_blink_fast);
}

void door_padlock_blink_fast(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.frame % 2 < 1) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
    }

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 25;
    (*tsk_chg)(door_padlock_fall);
}

void door_padlock_fall(Task *task, ObjSolid *obj)
{
    Task *gate = task->Epadlock_door;

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        gate->Edoor_state |= DOOR_LOCK_GONE;
        PRINTF(("錠前は消滅しました。\n"));
        (*tsk_kill_self_and_children)();
    }
}

void door_nop_5(void) {}

void door_nop_6(void) {}

void door_nop_7(void) {}

void door_dotyu_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("道中のドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 0, 1.0f, 0);
        task->Ecol_entry = 0;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 1, 0.25f, 0);
        task->Ecol_entry = 1;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 2) {
        (*ene_util_set_anim)(task, 2, 0.25f, 0);
        task->Ecol_entry = 2;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 3) {
        (*ene_util_set_anim)(task, 3, 0.25f, 0);
        task->Ecol_entry = 3;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 4) {
        (*ene_util_set_anim)(task, 4, 0.25f, 0);
        task->Ecol_entry = 4;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 5) {
        (*ene_util_set_anim)(task, 5, 0.25f, 0);
        task->Ecol_entry = 5;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 6) {
        (*ene_util_set_anim)(task, 6, 0.25f, 0);
        task->Ecol_entry = 6;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 7) {
        (*ene_util_set_anim)(task, 6, 0.25f, 0);
        task->Ecol_entry = 6;
        obj->sz = obj->sy = obj->sx = 0.1f;
    } else if (task->Edoor_kind == 8) {
        (*ene_util_set_anim)(task, 2, 0.25f, 0);
        task->Ecol_entry = 2;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 9) {
        (*ene_util_set_anim)(task, 0, 1.0f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 10) {
#ifdef JAPAN_0
        (*ene_util_set_anim)(task, 4, 0.05f, 0);
#else
        (*ene_util_set_anim)(task, 4, 0.25f, 0);
#endif

        task->Ecol_entry = 4;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 11) {
        (*ene_util_set_anim)(task, 8, 1.0f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    if (task->Edoor_closed == 1) {
        PRINTF(("この扉は開きません。\n"));
        (*tsk_chg)(door_nop_8);
    } else {
        (*tsk_chg)(door_dotyu_wait);
    }
}

void door_dotyu_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが道中扉と接触しました。\n"));
        (*stage_setup_stop_pl)();
        g_ene_mgr.flags |= ENE_MGR_STOPPED;

        if (task->Edoor_kind == 0 || task->Edoor_kind == 9 || task->Edoor_kind == 11) {
            (*SdSet)(0x224);
        } else {
            (*SdSet)(0x15E);
        }

        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_teleport(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        g_sys->unk_cf899 = 0;
        (*ene_talk_unlock_input)();
        (*ene_talk_resume_enemies)();
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("転送します。\n"));
        (*tsk_chg)(door_nop_8);
    }
}

void door_nop_8(Task *task, ObjSolid *obj) {}

void door_blast_init(Task *task, ObjSolid *obj)
{
    PRINTF(("爆破ドアをセットします。 あらかじめ bomb の展開が必要です。\n"));
    PRINTF(("既に破壊されています。\n"));
}

void door_blast_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(task->Eblast_flag)) {
        PRINTF(("破壊命令を受信しました。\n"));
        (*tsk_chg)(door_blast_break);
    }
}

void door_blast_break(Task *task, ObjSolid *obj)
{
    Task *burst;

    burst = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                      0.0f, 0);
    if (burst != NULL) {
        burst->wave.wave_no = WAVE_DOOR_TLB;
        burst->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
        burst->Eexplosion_kind |= DOOR_EXPLOSION_DOOR;
    }

    task->Eflags_04 &= ENE_FLAG_VISIBLE;
}

void door_nop_9(Task *task, ObjSolid *obj) {}

void door_bomb_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 409;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_util_set_anim)(task, 0, 1.0f, 0);
    (*ene_util_set_col_size)(task, 10, 10, 0, 0);
    (*ene_util_set_hit_cylinder)(task, 60, 120, 0);

    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("爆弾をセットします。\n"));
    (*tsk_chg)(door_bomb_wait);
}

void door_bomb_wait(Task *task, ObjSolid *obj)
{
    Task *burst = task->Ebomb_door;
    ObjSolid *burst_model = (ObjSolid *)burst->obj_head;
    float dist_sq;
    Task *spark;

    if (task->Eflags_0c & ENE_STATE_HIT) {
        PRINTF(("爆弾は攻撃されました。\n"));
        dist_sq = (burst_model->tx - obj->tx) * (burst_model->tx - obj->tx)
                + (burst_model->ty - obj->ty) * (burst_model->ty - obj->ty)
                + (burst_model->tz - obj->tz) * (burst_model->tz - obj->tz);
        if (dist_sq <= 2500.0f) {
            (*flag_set)(burst->Eblast_flag);
        }

        spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                          0.0f, 0);
        if (spark != NULL) {
            spark->wave.wave_no = WAVE_DOOR_TLB;
            spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            spark->Eexplosion_kind |= DOOR_EXPLOSION_LARGE;
        }

        spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                          0.0f, 0);
        if (spark != NULL) {
            spark->wave.wave_no = WAVE_DOOR_TLB;
            spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            spark->Eexplosion_kind |= DOOR_EXPLOSION_SMALL;
        }

        spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_TOUCH, 0.0f, 0.0f,
                                          0.0f, 0);
        if (spark != NULL) {
            spark->wave.wave_no = WAVE_DOOR_TLB;
            spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
            spark->Eexplosion_kind |= DOOR_EXPLOSION_DMG;
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void door_explosion_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Etype2 = 126;
    (*ene_util_set_model)(task, 8);

    if (task->Eexplosion_kind & DOOR_EXPLOSION_LARGE) {
        task->Eexplosion_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
        task->hit_kind = HIT_KIND_NONE;
        task->Etimer = 30;
        (*ene_move_explosions_create)(task, 0, 0, 0, 40, 40, 40, 1, 60, 1);
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_SMALL) {
        task->Eexplosion_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
        task->hit_kind = HIT_KIND_NONE;
        task->Etimer = 30;
        (*ene_move_explosions_create)(task, 0, 0, 0, 40, 40, 40, 1, 60, 1);
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_DMG) {
        task->Eexplosion_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Eexplosion_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
        task->Etimer = 30;
        task->Eatk_power = 6;
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_DOOR) {
        task->Eexplosion_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
        task->hit_kind = HIT_KIND_NONE;
        task->Etimer = 30;
    }

    (*tsk_chg)(door_explosion_main);
}

void door_explosion_main(Task *task, ObjSolid *obj)
{
    task->Eexplosion_alpha -= 2;

    if (task->Eexplosion_kind & DOOR_EXPLOSION_LARGE) {
        (*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0);
        obj->sx += 0.06;
        obj->sy += 0.06;
        obj->sz += 0.06;
        obj->ry = (obj->ry + 0x40) & 0x3FF;
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_SMALL) {
        (*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0);
        obj->sx += 0.02;
        obj->sy += 0.02;
        obj->sz += 0.02;
        obj->ry = (obj->ry - 0x40) & 0x3FF;
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_DMG) {
        (*ene_move_dither_dl)(task, task->Eexplosion_alpha, 0, 0, 0);
        obj->sx += 0.015;
        obj->sy += 0.015;
        obj->sz += 0.015;
        obj->ry = (obj->ry + 0x40) & 0x3FF;
        (*ene_util_set_atk_sphere)(task, 150, 0, 0);
        task->hit_kind = HIT_KIND_BODY;
    }

    if (task->Eexplosion_kind & DOOR_EXPLOSION_DOOR) {
        (*ene_util_env_color_dl)(task, task->Eexplosion_alpha, 0, 0, 0);
        obj->sx += 0.02;
        obj->sy += 0.02;
        obj->sz += 0.02;
        obj->ry = (obj->ry - 0x40) & 0x3FF;
    }

    if (task->Etimer--) {
        return;
    }

    task->Eflags_0c |= ENE_STATE_DEAD;
}

void door_bomb_set(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(door_bomb_init);
}

void door_edo_gate_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 576;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_anim)(task, 0, 0.05f, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.102f;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    PRINTF(("江戸共通門セット。あらかじめ edo_tobira の展開が必要です。\n"));
    (*tsk_chg)(door_edo_gate_wait);
}

void door_edo_gate_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが江戸共通門と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*stage_setup_stop_pl)();
        (*SdSet2)(0x15E);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_edo_gate_open);
    }
}

void door_edo_gate_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("転送を開始します。\n"));
    }
}

void door_edo_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("大江戸町のドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 0, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 2, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 2) {
        (*ene_util_set_anim)(task, 4, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 3) {
        (*ene_util_set_anim)(task, 5, 0.05f, 0);
        obj->sx = obj->sy = obj->sz = 0.1f;
        task->Ecol_entry = 2;
    } else if (task->Edoor_kind == 4) {
        (*ene_util_set_anim)(task, 1, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 5) {
        (*ene_util_set_anim)(task, 6, 0.05f, 0);
        task->Ecol_entry = 3;
        obj->sx = obj->sy = obj->sz = 1.0f;
    } else if (task->Edoor_kind == 6) {
        (*ene_util_set_anim)(task, 7, 0.05f, 0);
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                        | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        obj->sx = obj->sy = obj->sz = 0.2f;
    } else if (task->Edoor_kind == 7) {
        (*ene_util_set_anim)(task, 8, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    if (task->Edoor_closed == 1) {
        PRINTF(("この扉は開きません。\n"));
        (*tsk_chg)(door_nop_8);
    } else {
        (*tsk_chg)(door_edo_wait);
    }
}

void door_edo_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが江戸の町鍵のない普通扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;

        DOOR_SD(task->Edoor_kind == 0 || task->Edoor_kind == 1 || task->Edoor_kind == 2
                || task->Edoor_kind == 4 || task->Edoor_kind == 7);
        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_flag_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_BIG_GROUND
                    | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_RIDEABLE;
    PRINTF(("フラグ扉をセットします。条件は[%2d]\n", task->Eflag_door_count));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        task->Etype2 = 572;
        (*ene_util_set_anim)(task, 2, 0.1f, 0);
        task->Ecol_entry = 0;
        PRINTF(("....ステージ１両開き扉セット。[ 要 Normal_tobira ]\n"));
    } else if (task->Edoor_kind == 1) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_BREAK_BIG_GROUND
                        | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_RIDEABLE;
        task->Etype2 = 578;
        (*ene_util_set_anim)(task, 7, 0.1f, 0);
        task->Ecol_entry = 6;
        obj->sx = obj->sy = obj->sz = 0.11f;
        PRINTF(("....サスケ爆弾爆破扉セット。[ 要 door_dotyu ]\n"));
        (*tsk_chg)(door_flag_blast_wait);

        return;
    }

    if (task->Edoor_kind == 2) {
        task->Etype2 = 578;
        (*ene_util_set_anim)(task, 1, 0.05f, 0);
        task->Ecol_entry = 1;
        PRINTF(("....道中の門(封印扉専用)セット。[ 要 door_dotyu ]\n"));
    }

    if (task->Edoor_kind == 3) {
        PRINTF(("....レベル３爆破扉セット。[ 要 st5_bomb_door ]\n"));

        if ((*flag_test)(SAVE_FLAG_MUSICAL_1_BOMB_DOOR)) {
            PRINTF(("........既に爆破扉は爆破されています。\n"));
            (*tsk_kill_self_and_children)();
            return;
        }

        task->Etype2 = 983;
        (*ene_util_set_model)(task, 0);
        task->Ecol_entry = 1;
        (*tsk_chg)(door_flag_blast_wait);
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 4) {
        PRINTF(("....秋芳洞サスケ爆弾爆破扉セット。[ 要 door_dotyu ]\n"));

        if ((*flag_test)(SAVE_FLAG_AKIYOSHI_BOMB_DOOR)) {
            PRINTF(("........既に爆破扉は爆破されています。\n"));
            (*tsk_kill_self_and_children)();
            return;
        }

        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_BREAK_BIG_GROUND
                        | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_RIDEABLE;
        task->Etype2 = 578;
        (*ene_util_set_anim)(task, 7, 0.1f, 0);
        task->Ecol_entry = 6;
        obj->sx = obj->sy = obj->sz = 0.11f;
        (*tsk_chg)(door_flag_blast_wait);
    } else {
        obj->sx = obj->sy = obj->sz = 0.1f;
        (*tsk_chg)(door_flag_check);
    }
}

void door_flag_check(Task *task, ObjSolid *obj)
{
    PRINTF(("フラグ条件のチェック中....\n"));

    if (task->Eflag_door_condition == 0 && task->Eflag_door_count < g_ene_mgr.dead_count) {
        PRINTF(("すべてシナリオ通りだ。\n"));
        (*SdSet)(0x224);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_flag_open);
    } else {
        PRINTF(("....フラグ条件は満たされていません。\n"));
    }
}

void door_flag_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_flag_wait);
    }
}

void door_flag_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        g_sys->unk_cf899 = 0;
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("いきなり転送します。\n"));
        (*tsk_chg)(door_nop_10);
    }
}

void door_nop_10(Task *task, ObjSolid *obj) {}

void door_flag_blast_wait(Task *task, ObjSolid *obj)
{
    Task *hit_by;
    Task *spark;

    if (task->Edoor_kind == 1 && task->Estage_change_hit) {
        PRINTF(("プレイヤーが備前ヒビ扉と接触しました。\n"));

        if (!(*scenario_is_running)()) {
            (*scTalkStart)(SC_KURASHIKI_51);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Edoor_kind == 3 && task->Estage_change_hit) {
        PRINTF(("プレイヤーがレベル３爆破扉と接触しました。\n"));

        if (g_save.weapon_level[0] != 2 && !(*scenario_is_running)()) {
            (*scTalkStart)(SC_KYOTU_138);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Edoor_kind == 4 && task->Estage_change_hit) {
        PRINTF(("プレイヤーが秋芳洞ヒビ扉と接触しました。\n"));

        if (!(*scenario_is_running)()) {
            (*scTalkStart)(SC_KUNIMEI_687);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
        hit_by = task->hit_by;
        PRINTF(("何かに攻撃されました。\n"));

        if ((task->Edoor_kind == 1 || task->Edoor_kind == 4)
            && hit_by->hit_kind == HIT_KIND_PL_BOMB) {
            PRINTF(("サスケ爆弾に攻撃されました。\n"));
            (*SdSet)(0x10A);

            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_LARGE;
            }

            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_SMALL;
            }

            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_DMG;
            }

            task->Eflags_0c |= ENE_STATE_DEAD;

            if (task->Edoor_kind == 4) {
                (*flag_set)(SAVE_FLAG_AKIYOSHI_BOMB_DOOR);
            }

            (*tsk_chg)(door_nop_11);
        }

#if defined(JAPAN_0) || defined(JAPAN_1)
        if (task->Edoor_kind == 3
            && (hit_by->hit_kind == HIT_KIND_PL_BLUNT_3 || hit_by->hit_kind == HIT_KIND_PL_BLADE_3)
            && g_save.weapon_level[0] == 2) {
#else
        if (task->Edoor_kind == 3
            && (hit_by->hit_kind == HIT_KIND_PL_BLUNT_3 || hit_by->hit_kind == HIT_KIND_PL_BLADE_3
                || hit_by->hit_kind == HIT_KIND_PL_BLUNT_4)
            && g_save.weapon_level[0] == 2) {
#endif

            PRINTF(("レベル３武器に攻撃されました。\n"));
            (*SdSet)(0x107);
            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_LARGE;
            }
            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_SMALL;
            }
            spark = (*ene_move_bullet_create)(task, door_explosion_init, ENE_CATEGORY_MAIN, 0.0f,
                                              0.0f, 0.0f, 0);
            if (spark != NULL) {
                spark->wave.wave_no = WAVE_DOOR_TLB;
                spark->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
                spark->Eexplosion_kind |= DOOR_EXPLOSION_DMG;
            }
            task->Eflags_0c |= ENE_STATE_DEAD;
            (*flag_set)(SAVE_FLAG_MUSICAL_1_BOMB_DOOR);
            (*tsk_chg)(door_nop_11);
        }
    }
}

void door_nop_11(Task *task, ObjSolid *obj) {}

void door_nop_12(void) {}

void door_shop_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("店内用ドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 0, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 1, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    (*tsk_chg)(door_shop_wait);
}

void door_shop_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが店内扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x224);
        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_fusuma_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("ふすまをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    obj->sy = 0.11f;
    obj->sz = 0.05f;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Ecol_entry = 1;

    if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 3, 0.1f, 0);
        (*tsk_chg)(door_fusuma_flag_wait);
    } else if (task->Edoor_kind == 2) {
        (*ene_util_set_anim)(task, 3, 0.1f, 0);
        (*tsk_chg)(door_fusuma_2_wait);
    } else if (task->Edoor_kind == 3) {
        if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
            PRINTF(("フラグが成立しました。開きます。\n"));
            (*ene_util_set_anim)(task, 3, 0.1f, 0);
            (*tsk_chg)(door_fusuma_touch_wait);
        } else {
            task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 2, 0.1f, 0);
            task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
            (*tsk_chg)(door_fusuma_demo_wait);
        }
    } else {
        (*ene_util_set_anim)(task, 3, 0.1f, 0);
        (*tsk_chg)(door_fusuma_near_wait);
    }
}

void door_fusuma_near_wait(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 50.0f)) {
        PRINTF(("距離が近いので開きます。\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*SdSet)(0x124);
        (*tsk_chg)(door_fusuma_near_open);
    }
}

void door_fusuma_near_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_kill_self_and_children)();
    }
}

void door_fusuma_flag_wait(Task *task, ObjSolid *obj)
{
    (*flag_test)(task->Efusuma_flag);
}

void door_fusuma_nop(Task *task) {}

void door_fusuma_2_wait(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 20.0f)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*SdSet)(0x124);
        (*tsk_chg)(door_fusuma_2_open);
    }
}

void door_fusuma_2_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(door_fusuma_2_touch_wait);
    }
}

void door_fusuma_2_touch_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーがふすまと接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*stage_setup_stop_pl)();
        (*tsk_chg)(door_teleport);
    }
}

void door_fusuma_demo_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_DOOR_CLOSE)) {
        PRINTF(("デモ信号で閉じます。\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*SdSet)(0x124);
        (*tsk_chg)(door_fusuma_demo_close);
    }
}

void door_fusuma_demo_close(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                        | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        PRINTF(("デモ信号で閉じました。\n"));
        (*ene_util_set_anim)(task, 2, 0.1f, 0);
        (*tsk_chg)(door_fusuma_demo_flag_wait);
    }
}

void door_fusuma_demo_flag_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        PRINTF(("フラグ信号で開けます。\n"));
        (*ene_util_set_anim)(task, 3, 0.1f, 0);
        (*SdSet)(0x124);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_fusuma_demo_open);
    }
}

void door_fusuma_demo_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(door_fusuma_touch_wait);
    }
}

void door_fusuma_touch_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーがふすまと接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x124);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*stage_setup_stop_pl)();
        (*tsk_chg)(door_teleport);
    }
}

void door_st2_init(Task *task, ObjSolid *obj)
{
    Task *part;
    ObjSolid *part_model;
    Task *base = task;
    Task *header = base;

    PRINTF(("２ステのドアをセットします。\n"));
    base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    base->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        PRINTF(("door err 0\n"));
        (*ene_util_set_anim)(base, 0, 0.1f, 0);
        base->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
        (*tsk_chg)(door_st2_wait);
    }

    if (task->Edoor_kind == 1) {
        PRINTF(("door err 1\n"));
        (*ene_util_set_anim)(base, 1, 0.1f, 0);
        base->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
        (*tsk_chg)(door_st2_wait);
    }

    if (task->Edoor_kind == 2) {
        PRINTF(("door err 2\n"));
        (*ene_util_set_model)(base, 4);
        obj->sx = obj->sy = obj->sz = 1.0f;
        base->Ecol_entry = 4;
        part = (*ene_util_create_child)(header, door_face_wait, ENE_CATEGORY_COL);
        PRINTF(("door err 3\n"));

        if (part != NULL) {
            part->Ebuf03U = task->Ebuf00U;
            part->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                            | ENE_FLAG_RIDEABLE;
            (*ene_util_set_model)(part, 5);
            part_model = (ObjSolid *)part->obj_head;
            part->Ecol_entry = 5;
            part_model->sx = part_model->sy = part_model->sz = 1.0f;
            part->wave.wave_no = WAVE_DOOR_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
        }

        (*tsk_chg)(door_face_touch);
    }
}

void door_st2_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが２ステの鍵のない普通扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;

        DOOR_SD(task->Edoor_kind == 0 || task->Edoor_kind == 1);
        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_face_wait(Task *task, ObjSolid *obj)
{
    if (g_ene_mgr.dead_count >= 6) {
        (*SdSet)(0x15E);
        task->Etimer = 120;
        task->Evy = -0.5f;
        (*tsk_chg)(door_face_open);
    }
}

void door_face_open(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("開扉は終了しました。\n"));
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(door_nop_13);
}

void door_nop_13(Task *task, ObjSolid *obj) {}

void door_nop_14(void) {}

void door_nop_15(void) {}

void door_nop_16(Task *task, ObjSolid *obj) {}

void door_face_touch(Task *task, ObjSolid *obj)
{
    PRINTF(("顔面扉の口に接触しました。転送します。\n"));
    PRINTF(("door err end\n"));
}

void door_st3_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("３ステのドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
#ifdef EUROPE
        (*ene_util_set_anim)(task, 0, 0.06f, 0);
#else
        (*ene_util_set_anim)(task, 0, 0.05f, 0);
#endif
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 1, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 2) {
        (*ene_util_set_anim)(task, 2, 0.1f, 0);
        task->Ecol_entry = 2;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 3) {
        (*ene_util_set_anim)(task, 3, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 4) {
        (*ene_util_set_anim)(task, 4, 0.1f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    (*tsk_chg)(door_st3_wait);
}

void door_st3_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが３ステの鍵のない普通扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;

        if (task->Edoor_kind == 0) {
            (*SdSet)(0x227);
        } else {
            (*SdSet)(0x224);
        }

        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_st4_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("４ステのドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 0, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 0, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    (*tsk_chg)(door_st4_wait);
}

void door_st4_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが４ステの鍵のない普通扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x15F);
        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_st5_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("５ステのドアをセットします。\n"));
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Edoor_kind == 0) {
        (*ene_util_set_anim)(task, 1, 0.1f, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 1) {
        (*ene_util_set_anim)(task, 4, 0.05f, 0);
        task->Ecol_entry = 1;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 2) {
        (*ene_util_set_anim)(task, 7, 0.05f, 0);
        task->Ecol_entry = 2;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 3) {
        (*ene_util_set_anim)(task, 10, 0.05f, 0);
        task->Ecol_entry = 3;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 4) {
        (*ene_util_set_anim)(task, 13, 0.05f, 0);
        task->Ecol_entry = 4;
        obj->sx = obj->sy = obj->sz = 0.1f;
    } else if (task->Edoor_kind == 5) {
        task->Etype2 = 418;
        PRINTF(("５ステの鏡セット。[ mirror wave ]\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;

        (*ene_util_set_model)(task, 0);
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.1f;
        (*tsk_chg)(door_mirror_wait);

        return;
    }

    (*tsk_chg)(door_st5_wait);
}

void door_st5_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit == 0) {
        return;
    }

    PRINTF(("プレイヤーが５ｓｔの鍵のない普通扉と接触しました。\n"));

    if (task->Edoor_kind == 0) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 1) {
        (*SdSet)(0x224);
    } else if (task->Edoor_kind == 2) {
        (*SdSet)(0x15D);
    } else if (task->Edoor_kind == 3) {
        (*SdSet)(0x15D);
    } else if (task->Edoor_kind == 4) {
        (*SdSet)(0x224);
    }

    g_ene_mgr.flags |= ENE_MGR_STOPPED;
    (*stage_setup_stop_pl)();
    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*tsk_chg)(door_teleport);
}

void door_mirror_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが絵画と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x108);
        (*stage_setup_stop_pl)();
        g_sys_real.pause_disabled = 1;
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        (*tsk_chg)(door_mirror_flash_1);
    }
}

void door_mirror_flash_1(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 80)) {
        (*tsk_chg)(door_mirror_flash_2);
    }
}

void door_mirror_flash_2(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 80)) {
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        (*tsk_chg)(door_mirror_flash_3);
    }
}

void door_mirror_flash_3(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 80)) {
        (*tsk_chg)(door_mirror_flash_4);
    }
}

void door_mirror_flash_4(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 80)) {
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        (*tsk_chg)(door_mirror_flash_5);
    }
}

void door_mirror_flash_5(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 20)) {
        (*stage_setup_stop_pl)();
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(door_mirror_teleport);
    }
}

void door_mirror_teleport(Task *task, ObjSolid *obj)
{
    g_sys->unk_cf899 = 0;
    g_sys->trigger_id = task->Edoor_trigger;
    PRINTF(("転送します。\n"));
    (*tsk_chg)(door_nop_17);
}

void door_nop_17(Task *task, ObjSolid *obj) {}

void door_appearing_torii_init(Task *task, ObjSolid *obj)
{
    Task *child;
    ObjSolid *child_model;

    if (!(*flag_test)(SAVE_FLAG_TURTLE_STONE_TORII)) {
        PRINTF(("亀石を動かしていません。\n"));
        return;
    }

    task->Etype2 = 592;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Ecol_entry = 2;

    obj->ry = 0x30F;
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*ene_util_set_model)(task, 0);

    child = (*ene_util_create_child)(task, door_nop_19, ENE_CATEGORY_COL);
    if (child != NULL) {
        child_model = (ObjSolid *)child->obj_head;
        child->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                         | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                         | ENE_FLAG_RIDEABLE;
        child->Ecol_entry = 0;
        child_model->sx = child_model->sy = child_model->sz = 1.0f;
        child_model->ty = 783.0f;
        child->wave.wave_no = WAVE_DOOR_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_DOOR_TLB);
    }

    PRINTF(("出現鳥居をセットします。[vram_telepo]\n"));
    (*tsk_chg)(door_appearing_torii_wait);
}

void door_appearing_torii_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x108);
        (*stage_setup_stop_pl)();
        g_sys_real.pause_disabled = 1;
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        g_sys_real.bgm = 0;
        (*tsk_chg)(door_appearing_torii_teleport);
    }
}

void door_appearing_torii_teleport(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 20)) {
        (*stage_setup_set_pos_cam)(0x139, 80, 80, 250, 0, 80, 0x200);
        PRINTF(("転送します。\n"));
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(door_nop_18);
    }
}

void door_nop_18(Task *task, ObjSolid *obj) {}

void door_nop_19(Task *task, ObjSolid *obj) {}

void door_teleport_torii_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 592;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Ecol_entry = 2;
    obj->sx = obj->sy = obj->sz = 1.0f;
    PRINTF(("転送鳥居をセットします。[vram_telepo]\n"));
    (*tsk_chg)(door_teleport_torii_wait);
}

void door_teleport_torii_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x108);
        (*stage_setup_stop_pl)();
        g_sys_real.pause_disabled = 1;
        (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
        g_sys_real.bgm = 0;
        (*tsk_chg)(door_teleport_torii_teleport);
    }
}

void door_teleport_torii_teleport(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 20)) {
        (*stage_setup_set_pos_cam)(0x138, 284, -33, -544, 0, 80, 0x200);
        PRINTF(("転送します。\n"));
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(door_nop_18);
    }
}

void door_nop_20(void) {}

void door_tower_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 578;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_anim)(task, 4, 0.25f, 0);
    task->Ecol_entry = 4;
    obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("３重の塔のドア・フォグ付きをセットします。[door_dotyu]\n"));
    (*tsk_chg)(door_tower_wait);
}

void door_tower_wait(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_TURTLE_STONE_TOWER)) {
        PRINTF(("亀石が押されていません。\n"));
        return;
    }

    if ((*flag_test)(SAVE_FLAG_TURTLE_STONE_TOWER) && !(*flag_test)(SAVE_FLAG_TOWER_DOOR_OPEN)) {
        PRINTF(("いきなり扉を開けます。\n"));
        (*SdSet)(0x15E);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*flag_set)(SAVE_FLAG_TOWER_DOOR_OPEN);
        (*tsk_chg)(door_tower_touch_wait);
    } else if ((*flag_test)(SAVE_FLAG_TURTLE_STONE_TOWER) && (*flag_test)(SAVE_FLAG_TOWER_DOOR_OPEN)
               && task->Estage_change_hit) {
        PRINTF(("プレイヤーが４ステの鍵のない普通扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x15E);
        (*stage_setup_stop_pl)();
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_teleport);
    }
}

void door_tower_touch_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
#ifdef JAPAN_0
        (*stage_setup_set_pos_cam)(0x134, 52, -330, 211, 0, 80, 0x200);
#else
        (*stage_setup_set_pos_cam)(0x134, 52, -330, 211, 0x200, 80, 0x200);
#endif

        PRINTF(("転送します。\n"));
    }
}

void door_houseboat_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 592;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING | ENE_ATTR_CARRY_PL;

    (*ene_util_set_model)(task, 1);
    task->Ecol_entry = 1;
    obj->sx = obj->sy = obj->sz = 1.0f;
    OBJ_SET_POS(obj, 80.0f, 60.0f, 250.0f);
    PRINTF(("やかた船をセットします。[vram_telepo]\n"));
    (*tsk_chg)(door_houseboat_main);
}

void door_houseboat_main(Task *task, ObjSolid *obj)
{
    ColHit ground;
    ColHit back;
    ColHit side;

    ground = (*water_find_surface)(obj->tx, obj->ty - 6.0f, obj->tz);
    back = (*water_find_surface)(obj->tx, obj->ty - 6.0f, obj->tz - 4.0f);
    side = (*water_find_surface)(obj->tx + 4.0f, obj->ty - 6.0f, obj->tz);

    if (ground.result) {
        obj->ty += ground.ans_y;
        obj->rx = ((*ene_move_atan2)(30.0f, back.ans_y - ground.ans_y) - 0x100) & 0x3FF;
        obj->rz = ((*ene_move_atan2)(30.0f, side.ans_y - ground.ans_y) - 0x100) & 0x3FF;
    }
}

void door_key_cam_init(Task *task, ObjSolid *obj)
{
    EneDoorKeyCam *L = DOOR_KEY_CAM(task);

    L->camera = (*dracam_create)(g_ene_mgr.main_task, 0);
    if (L->camera != NULL) {
        PRINTF(("▼鍵カメラスタート▼\n"));
        (*dracam_get_cam)(L->camera);
        (*ene_talk_lock_input)();
        (*ene_talk_stop_enemies)();
        (*dracam_hide_pl_cam)();
        task->Etimer = 90;
        (*tsk_chg)(door_key_cam_main);
    } else {
        PRINTF(("▼鍵カメラの作成に失敗しました。▼\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    (*dracam_set_view)(L->camera, 0xB00);
    (*dracam_set_pos)(L->camera, g_cam_main_cam[0].eye.x, g_cam_main_cam[0].eye.y,
                      g_cam_main_cam[0].eye.z);
    (*dracam_set_ipos)(L->camera, g_cam_main_cam[0].at.x, g_cam_main_cam[0].at.y,
                       g_cam_main_cam[0].at.z);
}

void door_key_cam_main(Task *task, ObjSolid *obj)
{
    Task *base = task;
    EneDoorKeyCam *L = DOOR_KEY_CAM(task);
    AnimeCamera *key = g_cam_main_cam;

    (*dracam_move_ipos)(L->camera, task->Etarget_x, task->Etarget_y, task->Etarget_z);
    (*dracam_copy_cam)(L->camera, key);

    if (base->Etimer--) {
        return;
    }

    (*dracam_show_pl_cam)();
    (*ene_talk_unlock_input)();
    (*ene_talk_resume_enemies)();
    g_cam_task->Ctarget_blend_frames = 30;
    (*dracam_destroy)(L->camera);
    (*tsk_kill_self_and_children)();
}

void door_timer_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void door_flag_atari_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 786;
    PRINTF(("フラグ門当たりをセットします。[show_atari]\n"));
    task->Eflags_04 = ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Ecol_kind == 8) {
        (*ene_util_set_model_scaled)(task, 0);
        task->Eflags_04 = ENE_FLAG_RIDEABLE;
        task->Ecol_entry = 0;
        obj->sx = obj->sy = obj->sz = 0.4f;
        OBJ_SET_POS(obj, 3.0f, 604.0f, -540.0f);

        if ((*flag_test)(SAVE_FLAG_SARA_DEAD)) {
            if (task->Estage_change_hit) {
                PRINTF(("プレイヤーが幽霊ボス謎の当たりと接触しました。\n"));

                if (!(*scenario_is_running)()) {
                    (*scTalkStart)(SC_AGITO_226);
                }

                task->Estage_change_hit = 0;
            }
        } else {
            task->Eflags_0c |= ENE_STATE_DEAD;
        }
    } else if ((*flag_test)(task->Ecol_flag)) {
        PRINTF(("フラグは満たされています。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    } else {
        (*ene_util_set_model_scaled)(task, 0);
        task->Ecol_entry = 0;

        if (task->Ecol_kind == 0) {
            obj->sx = obj->sy = obj->sz = 0.275f;
            OBJ_SET_POS(obj, 283.0f, 30.0f, -136.0f);
        } else if (task->Ecol_kind == 1) {
            obj->sx = obj->sy = obj->sz = 0.2f;
            OBJ_SET_POS(obj, -497.0f, 45.0f, 195.0f);
        } else if (task->Ecol_kind == 2) {
            obj->sx = obj->sy = obj->sz = 0.2f;
            OBJ_SET_POS(obj, 72.0f, 46.0f, 3.0f);
        } else if (task->Ecol_kind == 3) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, 62.0f, -70.0f, 272.0f);
        } else if (task->Ecol_kind == 4) {
            obj->sx = obj->sy = obj->sz = 0.3f;
            OBJ_SET_POS(obj, 88.0f, -70.0f, -165.0f);
        } else if (task->Ecol_kind == 5) {
            obj->sx = obj->sy = obj->sz = 0.3f;
            OBJ_SET_POS(obj, 323.0f, -100.0f, 3.0f);
        } else if (task->Ecol_kind == 7) {
            obj->sx = obj->sy = obj->sz = 0.3f;
            OBJ_SET_POS(obj, -154.0f, 57.0f, -73.0f);
        } else if (task->Ecol_kind == 9) {
            obj->sx = obj->sy = obj->sz = 0.2f;
            OBJ_SET_POS(obj, -653.0f, -39.0f, -197.0f);
            OBJ_SET_ROT(obj, 0x289, 0x37F);
        } else if (task->Ecol_kind == 10) {
            obj->sx = obj->sy = obj->sz = 0.2f;
            OBJ_SET_POS(obj, 137.0f, 67.0f, -233.0f);
        } else if (task->Ecol_kind == 11) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, -245.0f, -11.0f, -227.0f);
        } else if (task->Ecol_kind == 12) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, 0.0f, 152.0f, 170.0f);
        } else if (task->Ecol_kind == 13) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, 1100.0f, -1084.0f, -240.0f);
#ifndef JAPAN_0
        } else if (task->Ecol_kind == 14) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, -96.0f, 58.0f, 37.0f);
        } else if (task->Ecol_kind == 15) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, -96.0f, 58.0f, 37.0f);
        } else if (task->Ecol_kind == 16) {
            obj->sx = obj->sy = obj->sz = 0.5f;
            OBJ_SET_POS(obj, 466.0f, -20.0f, -1079.0f);
#endif
        }

        (*tsk_chg)(door_flag_atari_wait);
    }
}

void door_flag_atari_wait(Task *task, ObjSolid *obj)
{
    if (task->Ecol_kind == 1) {
        if (!task->Estage_change_hit) {
            return;
        }

        PRINTF(("プレイヤーが温泉門と接触しました。\n"));

        if (!(*scenario_is_running)()) {
            (*scTalkStart)(SC_KUNIMEI_685);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Ecol_kind == 7) {
        if (!task->Estage_change_hit) {
            return;
        }

        PRINTF(("プレイヤーが三重の塔の扉と接触しました。\n"));

        if (!(*scenario_is_running)()) {
            (*scTalkStart)(SC_KUNIMEI_682);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Ecol_kind == 5) {
        if (!task->Estage_change_hit) {
            return;
        }

        PRINTF(("プレイヤーがおもちゃ城入口と接触しました。\n"));

        if ((*flag_test)(SAVE_FLAG_GHOST_TOYS_OPEN)) {
            (*tsk_kill_self_and_children)();
            return;
        }

        if (!(*scenario_is_running)()) {
            (*scTalkStart)(SC_AGITO_220);
        }

        task->Estage_change_hit = 0;
    }

    if (task->Ecol_kind == 9) {
        if (!task->Estage_change_hit) {
            return;
        }

        PRINTF(("プレイヤーが潜水艦城入口と接触しました。\n"));
        g_sys->unk_cf899 = 0;
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("転送します。\n"));
        (*tsk_chg)(door_nop_17);

        return;
    }

    if (task->Ecol_kind == 13) {
        if (obj != g_pl_1->Pfloor_solid) {
            return;
        }

        PRINTF(("プレイヤーが潜水艦城出口と接触しました。\n"));
        g_sys->unk_cf899 = 0;
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("転送します。\n"));
        (*tsk_chg)(door_nop_17);

        return;
    }

    if ((*flag_test)(task->Ecol_flag)) {
        PRINTF(("謎の当たりは解除されました。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void door_garden_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 575;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_anim)(task, 13, 0.05f, 0);
    task->Ecol_entry = 4;
    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("５ステ庭園門をセットします。[ tobira5 ]\n"));
    (*tsk_chg)(door_garden_wait);
}

void door_garden_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが５ステ庭園門と接触しました。\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
        (*SdSet)(0x15E);
        (*tsk_chg)(door_garden_open);
    }
}

void door_garden_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void door_congo_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 572;
    PRINTF(("仁王Ｘ専用扉をセットします。[ Normal_tobira ]\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_anim)(task, 2, 0.1f, 0);
    task->Ecol_entry = 0;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    obj->sx = obj->sy = obj->sz = 0.1f;

    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        (*tsk_chg)(door_congo_open_wait);
    } else {
        (*tsk_chg)(door_congo_flag_wait);
    }
}

void door_congo_flag_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        task->Etimer = 120;
        (*tsk_chg)(door_congo_open);
    }
}

void door_congo_open(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*SdSet)(0x224);
    (*tsk_chg)(door_congo_touch_wait);
}

void door_congo_touch_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        PRINTF(("プレイヤーが仁王Ｘ専用扉と接触しました。\n"));
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*stage_setup_stop_pl)();
        g_sys->unk_cf899 = 0;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("いきなり転送します。\n"));
    }
}

void door_congo_open_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*SdSet)(0x224);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_congo_teleport);
    }
}

void door_congo_teleport(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        g_sys->unk_cf899 = 0;
        (*ene_talk_unlock_input)();
        (*ene_talk_resume_enemies)();
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("転送します。\n"));
        (*tsk_chg)(door_nop_21);
    }
}

void door_nop_21(Task *task, ObjSolid *obj) {}

void door_toy_castle_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 801;
    PRINTF(("おもちゃ城入口専用扉をセットします。[st2_door]\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    (*ene_util_set_anim)(task, 0, 0.1f, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.1f;

    if ((*flag_test)(SAVE_FLAG_GHOST_TOYS_OPEN)) {
        PRINTF(("おもちゃ城入口専用扉は既に開いています。\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_toy_castle_open);
    } else {
        (*tsk_chg)(door_toy_castle_torch_wait);
    }
}

void door_toy_castle_torch_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GHOST_TOYS_TORCH_1) && (*flag_test)(SAVE_FLAG_GHOST_TOYS_TORCH_2)) {
        PRINTF(("両方のたいまつが点灯されました。\n"));
        (*flag_set)(SAVE_FLAG_GHOST_TOYS_OPEN);
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*SdSet)(0x224);
        (*tsk_chg)(door_toy_castle_open);
    }
}

void door_toy_castle_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        (*tsk_chg)(door_toy_castle_wait);
    }
}

void door_toy_castle_wait(Task *task, ObjSolid *obj)
{
    if (task->Estage_change_hit) {
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*stage_setup_stop_pl)();
        g_sys->unk_cf899 = 0;
        g_sys->trigger_id = task->Edoor_trigger;
        PRINTF(("いきなり転送します。\n"));
    }
}

void door_water_gate_init(Task *task, ObjSolid *obj)
{
    PRINTF(("水門扉をセットします。[st2_door]\n"));

    if ((*flag_test)(SAVE_FLAG_WATER_GATE_OPEN)) {
        PRINTF(("既に水門は開いています。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                        | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
        obj->init_glist = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
        (*ene_util_set_anim)(task, 0, 0.05f, 0);
        task->Ecol_entry = 0;
        OBJ_SET_POS(obj, -375.0f, -313.0f, 658.0f);
        obj->sx = obj->sy = obj->sz = 1.0f;
        OBJ_SET_ROT(obj, 0x3EC, 0x220);
        (*tsk_chg)(door_water_gate_wait);
    }
}

void door_water_gate_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_WATER_GATE_OPEN)) {
        PRINTF(("水門のスイッチが押されました。\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        task->Etimer = 30;
        (*tsk_chg)(door_water_gate_open);
    }
}

void door_water_gate_open(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x2A0, g_cam_main_cam, obj, 176.0f);
    (*sd_location_play_solid_yaw_range)(0x27F, g_cam_main_cam, obj, 1000.0f);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Eflags_0c |= ENE_STATE_DEAD;
}

void door_nop_22(void) {}

void door_nop_23(Task *task, ObjSolid *obj) {}

void door_nop_24(Task *task, ObjSolid *obj) {}
