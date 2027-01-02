/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/ushiwaka.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/fish.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/ushiwaka/ushiwaka.h"

void ushiwaka_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Ushiwaka]\n"));

    if ((*flag_test)(SAVE_FLAG_USHIWAKA_AT_TEMPLE) && !(*flag_test)(SAVE_FLAG_GOT_MINI_EBISU)) {
        PRINTF(("USHIWAKA DEMO KILL\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    USHIWAKA_WORK(task)->work = (*amem_alloc)(g_sys->memory_blocks, sizeof(UshiwakaSubWork));
    if (USHIWAKA_WORK(task)->work == NULL) {
        PRINTF(("牛若デモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    if ((*flag_test)(SAVE_FLAG_HEARD_OF_DWARF) || (*flag_test)(SAVE_FLAG_USHIWAKA_AT_TEMPLE)) {
        PRINTF(("USHIWAKA SMALL!!!!\n"));

        obj->sx = obj->sy = obj->sz = 0.03f;
        obj->tx = -6.0f;
        obj->ty = 21.0f;
        obj->tz = -107.0f;
    }

    if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH) || (*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)
        || (*flag_test)(SAVE_FLAG_SEEK_BLUE_FISH)) {
        PRINTF(("USHIWAKA FISH SET!!!!\n"));

        ushiwaka_fish_set(task);
    }

    ushiwaka_ikesu_fish_set(task);
    task->Etype2 = 655;
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_talk_init)(task);
    task->Ecol_width = 8;

    if ((*flag_test)(SAVE_FLAG_HEARD_OF_DWARF) || (*flag_test)(SAVE_FLAG_USHIWAKA_AT_TEMPLE)) {
        (*ene_util_set_atk_sphere)(task, 5000, 100, 0);
        task->Eshadow_size = 2;
    }

    (*tsk_chg)(ushiwaka_wait_talk);
}

void ushiwaka_wait_talk(Task *task, ObjSolid *obj)
{
    int *caught = g_save.fish_caught;

    if ((*flag_test)(SAVE_FLAG_HEARD_OF_DWARF) && !(*flag_test)(SAVE_FLAG_GOT_MINI_EBISU)) {
        ushiwaka_talk_start(task, 1);
    } else if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH) && caught[0] >= 8) {
        ushiwaka_talk_start(task, 0);
    } else {
        ushiwaka_talk_start(task, 2);
    }
}

void ushiwaka_normal_talk_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Ebuf07P;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        (*ene_talk_set_anim)(task, 0, 0.5f, 1);
        (*scTalkStartPl)(task->Emessage, 1);
        (*tsk_chg)(ushiwaka_normal_talk);
    }
}

void ushiwaka_normal_talk(Task *task, ObjSolid *obj)
{
    (*ene_util_2_lip_sync)(task, 0);

    if ((*scenario_is_running)() == 0) {
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
        g_sys->pl_attach_task = NULL;
        task->Estep_angle = g_ene_mgr.talk_angle;

        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;

        PRINTF(("会話終了\n"));
        ENE_TALK_SEQUENCE_FAR(task, ene_talk_turn_back, ushiwaka_normal_talk_end);
    }
}

void ushiwaka_normal_talk_end(Task *task, ObjSolid *obj)
{
    PRINTF(("TALK END\n"));
    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
    (*tsk_chg)(ushiwaka_talk_result);
}

void ushiwaka_talk_result(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_1)) {
        PRINTF(("USHIWAKA: 魚フラグすべて殺すようにする\n"));
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_1);
        ushiwaka_fish_flags_set();
        PRINTF(("USHIWAKA: FISH CLEAR\n"));
        (*tsk_chg)(ushiwaka_fish_reset);
    } else if ((*flag_test)(SAVE_FLAG_GOT_ACHILLES_HEEL)) {
        PRINTF(("TALK END 魚を消す\n"));
        ushiwaka_fish_flags_set();
        (*tsk_chg)(ushiwaka_wait_talk);
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
    } else {
        PRINTF(("TALK END 通常の会話モードに\n"));
        (*tsk_chg)(ushiwaka_wait_talk);
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
    }
}

void ushiwaka_fish_reset(Task *task, ObjSolid *obj)
{
    ushiwaka_fish_flags_clear();
    ushiwaka_fish_set(task);
    PRINTF(("TALK END 魚再セット 牛若いけす前にもセット\n"));
    task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
    (*tsk_chg)(ushiwaka_wait_talk);
}

void ushiwaka_koro_talk_start(Task *task, ObjSolid *obj)
{
    Task *talker;

    ushiwaka_fish_flags_set();
    ushiwaka_ikesu_flags_set();

    talker = task->Ebuf07P;
    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        (*ene_talk_set_anim)(task, 0, 0.5f, 1);
        (*scTalkStartPl)(task->Emessage, talker == g_pl_1 ? 1 : 2);
        (*tsk_chg)(ushiwaka_koro_talk);
    }
}

void ushiwaka_koro_talk(Task *task, ObjSolid *obj)
{
    float eye_x;
    float eye_z;
    float player_x;
    float player_z;
    unsigned short angle;
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    (*ene_util_2_lip_sync)(task, 0);

    if ((*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
        PRINTF(("牛若コロ渡す\n"));
        angle = (obj->ry + 0x40) & 0x3FF;
        eye_x = (*trig_sin)(angle) * 30.0f;
        eye_z = (*trig_cos)(angle) * 30.0f;
        player_x = (*trig_sin)(obj->ry) * 24.0f;
        player_z = (*trig_cos)(obj->ry) * 24.0f;

        (*dracam_set_pos)(work->cam, obj->tx + eye_x, obj->ty + 10.0f, obj->tz + eye_z);
        (*dracam_set_ipos)(work->cam, obj->tx, obj->ty + 15.0f, obj->tz);
        (*dracam_set_view)(work->cam, 0x1100);
        (*dracam_copy_cam)(work->cam, work->key);

        task->Eplayer->tx = obj->tx + player_x;
        task->Eplayer->tz = obj->tz + player_z;
        (*tsk_chg)(ushiwaka_koro_set);
    }
}

void ushiwaka_koro_set(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    (*ene_util_set_anim)(task, 1, 0.25f, 0);
    PRINTF(("コロセット\n"));

    work->koro = (*ene_util_2_effect_create)(task, ushiwaka_koro_init, -27.0f, 6.0f, 20.0f, 0);
    if (work->koro != NULL) {
        work->koro->wave.wave_no = WAVE_USHIWAKA_TLB;
        work->koro->wave.data = (*wave_uty_get_addr)(WAVE_USHIWAKA_TLB);
        work->koro->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    }

    task->Etimer = 0;
    (*tsk_chg)(ushiwaka_koro_hold);
}

void ushiwaka_koro_hold(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;
    ObjSolid hand;
    ObjSolid *node;

    if (task->Etimer++ >= 3.0) {
        work->koro->Eflags_04 |= ENE_FLAG_VISIBLE;
        (*anime_locate_joint)(&hand, obj, (unsigned int)g_ushiwaka_dl_34B8);
        node = (ObjSolid *)work->koro->obj_head;
        node->ry = obj->ry;
        node->tx = hand.tx;
        node->ty = hand.ty;
        node->tz = hand.tz;
        node->sx += 0.004;
        node->sy += 0.004;
        node->sz += 0.004;
    }

    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 45;
        (*tsk_chg)(ushiwaka_koro_give);
    }
}

void ushiwaka_koro_give(Task *task, ObjSolid *obj)
{
    Task *child;
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    if (task->Etimer-- > 0) {
        return;
    }

    child = (*ene_util_sparkle_create)(work->koro, 0);
    child->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    (*tsk_kill_with_children)(work->koro);
    (*SdSet2)(0x26C);
    (*ene_util_set_anim)(task, 2, 0.25f, 0);
    (*tsk_chg)(ushiwaka_koro_anim_end);
}

void ushiwaka_koro_anim_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*tsk_chg)(ushiwaka_koro_talk_end);
    }
}

void ushiwaka_koro_talk_end(Task *task, ObjSolid *obj)
{
    (*ene_util_2_lip_sync)(task, 0);

    if ((*scenario_is_running)() == 0) {
        PRINTF(("会話終了\n"));
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

        g_sys->pl_attach_task = NULL;
        task->Estep_angle = g_ene_mgr.talk_angle;
        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;

        (*SdSet2)(0x6B);
        g_cam_task->Ctarget_blend_frames = 30;

        ENE_TALK_SEQUENCE_FAR(task, ene_talk_turn_back, ushiwaka_koro_cam_back);
    }
}

void ushiwaka_koro_cam_back(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    PRINTF(("D->Earg00I [%d]\n", task->Earg00I));
    PRINTF(("コロ渡してTALK END\n"));
    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;

    (*dracam_destroy)(work->cam);
    (*tsk_kill_with_children)(work->light);
    g_cam_obj->hidden = 0;
    (*gauge_show)();
    (*tsk_chg)(ushiwaka_koro_done);
}

void ushiwaka_koro_done(Task *task, ObjSolid *obj)
{
    task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
    ushiwaka_ikesu_flags_clear();
    ushiwaka_ikesu_fish_set(task);
    (*tsk_chg)(ushiwaka_wait_talk);
}

void ushiwaka_demo_talk_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Ebuf07P;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        PRINTF(("チビえびすんかいわ\n"));
        (*ene_talk_set_anim)(task, 0, 0.5f, 1);
        (*scTalkStartPl)(task->Emessage, talker == g_pl_1 ? 1 : 2);
        task->Eflags_04 &= ~ENE_FLAG_SOLID_BODY;
        (*tsk_chg)(ushiwaka_demo_talk);
    }
}

void ushiwaka_demo_talk(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    (*ene_util_2_lip_sync)(task, 0);

    if ((*scenario_is_running)() == 0) {
        PRINTF(("会話終了\n"));
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

        g_sys->pl_attach_task = NULL;
        task->Estep_angle = g_ene_mgr.talk_angle;
        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;

        (*dracam_set_pos)(work->cam, -23.0f, 28.0f, -188.0f);
        (*dracam_set_ipos)(work->cam, -15.0f, 7.0f, 40.0f);
        (*dracam_set_view)(work->cam, 0xC00);
        (*dracam_copy_cam)(work->cam, work->key);
        (*dracam_set_steps)(work->cam, 120.0f);
        (*dracam_move_pos)(work->cam, -23.0f, 32.0f, -188.0f);

        PRINTF(("DEMO: OCS Root1 GO\n"));
        (*ene_ctrl_set)(task, 0x76);
        g_sys->pl_event_mode = 2;
        task->Eplayer->tx = -27.0f;
        g_pl_shadow_obj->tx = g_pl_follow_obj->tx = task->Eplayer->tx;
        g_pl_shadow_obj->ty = g_pl_follow_obj->ty = task->Eplayer->ty;
        g_pl_shadow_obj->tz = g_pl_follow_obj->tz = task->Eplayer->tz;
        g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

        (*tsk_kill_with_children)(work->light);
        task->Etimer = 0;
        (*tsk_chg)(ushiwaka_demo_leave);
    }
}

void ushiwaka_demo_leave(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    g_pl_1->Pcontrol->forced_move = 0;
    task->Eplayer->rx = 0;
    task->Eplayer->rz = 0;

    (*ene_util_turn_to_point)(g_pl_1, obj->tx, obj->ty, obj->tz, 5);
    g_pl_1->Pangle = task->Eplayer->ry;
    g_pl_shadow_obj->ry = g_pl_follow_obj->ry = task->Eplayer->ry;

    if (!(++task->Etimer % 4) && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_pos_yaw_range)(0x25B, work->key, obj->tx, obj->ty, obj->tz, 150.0f);
    }

    (*dracam_copy_cam)(work->cam, work->key);

    if ((*enemy_control)(task) == 1 && (*dracam_is_moving)(work->cam) == 0) {
        task->Etimer = 0;
        (*tsk_chg)(ushiwaka_demo_kill);
    }
}

void ushiwaka_demo_kill(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    if (task->Etimer == 0) {
        (*dracam_set_steps)(work->cam, 60.0f);
        (*dracam_move_view)(work->cam, 6208.0f);
        (*dracam_move_pos)(work->cam, -27.0f, 28.0f, -143.0f);
        (*dracam_move_ipos)(work->cam, -25.0f, 27.0f, -90.0f);
    }

    if (task->Etimer == 60.0) {
        (*dracam_copy_cam)(work->cam, work->key);
        (*dracam_destroy)(work->cam);
        g_cam_obj->hidden = 0;
        g_cam_task->Ctarget_blend_frames = 30;
        (*gauge_show)();
        g_sys->pl_event_mode = 0;
        (*ene_talk_unlock_input)();
        (*amem_free)(g_sys->memory_blocks, work);
        (*tsk_kill_self_and_children)();
    }

    task->Etimer++;
}

void ushiwaka_nop(void) {}

void ushiwaka_demo2_init(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work;
    unsigned short yaw;
    unsigned short angle;
    float eye_x;
    float eye_z;
    float at_x;
    float at_z;

    if (task != NULL) {
        PRINTF(("Set [ushiwaka_demo2]\n"));
    }

    if (!(*flag_test)(SAVE_FLAG_USHIWAKA_AT_TEMPLE) || (*flag_test)(SAVE_FLAG_GOT_MINI_EBISU)) {
        PRINTF(("修行フラグたってない or 和尚さんフラグたってる:牛若消去\n"));

        (*tsk_kill_self_and_children)();
        return;
    }

    USHIWAKA_WORK(task)->work = (*amem_alloc)(g_sys->memory_blocks, sizeof(UshiwakaSubWork));
    if (USHIWAKA_WORK(task)->work == NULL) {
        PRINTF(("チビ牛若デモのバッファ確保に失敗しました。\n"));

        (*tsk_kill_self_and_children)();
        return;
    }

    work = USHIWAKA_WORK(task)->work;
    task->Etype2 = 655;
    (*ene_talk_set_anim)(task, 0, 0.5f, 1);
    (*ene_talk_init)(task);
    task->Ecol_width = 8;
    obj->sx = obj->sy = obj->sz = 0.03f;
    (*ene_util_set_atk_sphere)(task, 4000, 100, 0);
    task->Eshadow_size = 2;
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    if ((*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_LATER)) {
        PRINTF(("DEMO: 休憩フラグたっている\n"));

        (*flag_clear)(SAVE_FLAG_MINI_EBISU_TRAINING_LATER);
        (*tsk_chg)(ushiwaka_demo2_wait_talk);
        return;
    }

    if ((*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_PASSED)
        || (*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_FAILED)) {
        PRINTF(("ちびえびしゅぎょうクリア or しっぱい\n"));

        (*ene_talk_lock_input)();
        (*gauge_hide)();
        (*scTalkStartPl)(SC_ZAZEN_352, 1);
        work->cam = (*dracam_create)(task, 0);
        work->light = (*dralig_create)(task, 0);
        (*dracam_set_cam)(work->cam, work->key);
        yaw = (*ene_move_atan2)(task->Eplayer->tx - obj->tx, task->Eplayer->tz - obj->tz);

        if (obj->tz <= task->Eplayer->tz) {
            angle = (yaw - 0x1C0) & 0x3FF;
        } else {
            angle = (yaw + 0x1C0) & 0x3FF;
        }

        eye_x = (*trig_sin)(angle) * 20.0f;
        eye_z = (*trig_cos)(angle) * 20.0f;
        at_x = (*trig_sin)(yaw) * 5.0f;
        at_z = (*trig_cos)(yaw) * 5.0f;
        g_cam_obj->hidden = 1;

        (*dracam_set_pos)(work->cam, obj->tx + eye_x, obj->ty + 5.0f, obj->tz + eye_z);
        (*dracam_set_ipos)(work->cam, obj->tx + at_x, task->Eplayer->ty + 15.0f, obj->tz + at_z);
        (*dracam_set_view)(work->cam, 0xE00);
        (*dracam_copy_cam)(work->cam, work->key);

        (*dralig_set_dir)(work->light, -at_x, 0.0f, -at_z);
        (*dralig_set_color)(work->light, 0xFB, 0xA1, 0x28);
        (*dralig_set_ambient)(work->light, 0, 0, 0);
        (*tsk_chg)(ushiwaka_demo2_result_talk);
    } else {
        PRINTF(("ノーマル\n"));

        (*tsk_chg)(ushiwaka_demo2_wait_talk);
    }
}

void ushiwaka_demo2_wait_talk(Task *task, ObjSolid *obj)
{
    ushiwaka_talk_start(task, 3);
}

void ushiwaka_demo2_talk_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Ebuf07P;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        (*ene_talk_set_anim)(task, 0, 0.5f, 1);
        (*scTalkStartPl)(task->Emessage, 1);
        (*tsk_chg)(ushiwaka_demo2_talk);
    }
}

void ushiwaka_demo2_talk(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    if (!(*flag_test)(SAVE_FLAG_SCENARIO_TRIGGER_2)) {
        (*ene_util_2_lip_sync)(task, 0);
    }

#ifdef JAPAN_0
    (*dracam_copy_cam)(work->cam, work->key);
#endif

    if ((*scenario_is_running)() == 0) {
        (*flag_clear)(SAVE_FLAG_SCENARIO_TRIGGER_2);
        PRINTF(("ノーマル会話終了\n"));

        if ((*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_START)) {
            PRINTF(("USHIWAKA: しゅぎょうＧＯならば\n"));
            (*flag_clear)(SAVE_FLAG_MINI_EBISU_TRAINING_START);
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            (*tsk_chg)(ushiwaka_go_to_tansu);
        } else {
            PRINTF(("USHIWAKA: きゅうけい or クリアしてるのね\n"));
            task->Eflags_0c &= ~ENE_STATE_TALKING;
            task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

            g_sys->pl_attach_task = NULL;
            task->Estep_angle = g_ene_mgr.talk_angle;
            obj->AModel = g_ene_mgr.talk_model;
            obj->ani_tm = g_ene_mgr.talk_speed;
            obj->ani_fg = g_ene_mgr.talk_ani_fg;
            obj->time = 0.0f;
            ENE_TALK_SEQUENCE_FAR(task, ene_talk_turn_back, ushiwaka_demo2_cam_back);
        }
    }
}

void ushiwaka_demo2_cam_back(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
    g_cam_task->Ctarget_blend_frames = 30;
    (*dracam_destroy)(work->cam);
    (*tsk_kill_with_children)(work->light);
    g_cam_obj->hidden = 0;
    (*tsk_chg)(ushiwaka_demo2_talk_done);
}

void ushiwaka_demo2_talk_done(Task *task, ObjSolid *obj)
{
    task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
    (*tsk_chg)(ushiwaka_demo2_wait_talk);
}

void ushiwaka_demo2_result_talk(Task *task, ObjSolid *obj)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;

    (*ene_util_2_lip_sync)(task, 0);

    if ((*scenario_is_running)() == 0) {
        if ((*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_START)) {
            (*flag_clear)(SAVE_FLAG_MINI_EBISU_TRAINING_START);
            (*tsk_chg)(ushiwaka_go_to_tansu);
        } else {
#ifdef JAPAN_0
            g_cam_task->Ctarget_blend_frames = 30;
#else
            work->key->eye.x = -32.0f;
            work->key->eye.y = 56.0f;
            work->key->eye.z = 15.0f;
            work->key->at.x = 6.0f;
            work->key->at.y = 31.0f;
            work->key->at.z = 4.0f;
            work->key->fovy = 0x1840;
            g_cam_task->Ctarget_blend_frames = 60;
#endif

            (*dracam_destroy)(work->cam);
            (*tsk_kill_with_children)(work->light);
            g_cam_obj->hidden = 0;
            (*gauge_show)();
            (*ene_talk_unlock_input)();
            (*tsk_chg)(ushiwaka_demo2_wait_talk);
        }
    }
}

void ushiwaka_go_to_tansu(Task *task, ObjSolid *obj)
{
    PRINTF(("USHIWAKA: GO TO TANSU\n"));
    (*stage_setup_set_pos_cam)(0x1E1, 0, 0, 0, 0, 0x50, 0);
    (*tsk_chg)(tsk_nop);
}

int ushiwaka_talk_start(Task *task, int talk)
{
    UshiwakaSubWork *work = USHIWAKA_WORK(task)->work;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float eye_x;
    float eye_z;
    float at_x;
    float at_z;
    Task *talker;
    unsigned short yaw;
    unsigned short angle;

    (*ene_util_set_pl)(task);
    yaw = (*ene_move_atan2)(task->Eplayer->tx - model->tx, task->Eplayer->tz - model->tz);
    PRINTF(("view [0x%x]\n", yaw));

    if (yaw >= 0x296 && yaw < 0x36C) {
        task->Eflags_0c |= ENE_STATE_CAN_TALK;
    } else {
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
    }

    if (talk == 1 && 10.0f < task->Eplayer->ty) {
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
    }

    talker = (*ene_talk_get_talker)(task);
    if (talker == NULL) {
        return 0;
    }
    if (talk == 1) {
        g_sys->event_input_locked = 1;
    }

    (*ene_talk_save_model)(task);
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_talk_set_anim)(task, 0, 0.5f, 1);
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    if (talk == 1) {
        work->cam = (*dracam_create)(task, 0);
        work->light = (*dralig_create)(task, 0);
        (*dracam_set_cam)(work->cam, work->key);

        if (model->tz <= task->Eplayer->tz) {
            angle = (yaw - 0x60) & 0x3FF;
        } else {
            angle = (yaw + 0x60) & 0x3FF;
        }

        eye_x = (*trig_sin)(angle) * 45.0f;
        eye_z = (*trig_cos)(angle) * 45.0f;
        at_x = (*trig_sin)(yaw) * 10.0f;
        at_z = (*trig_cos)(yaw) * 10.0f;
        g_cam_obj->hidden = 1;

        (*dracam_set_pos)(work->cam, model->tx + eye_x, model->ty - 12.0f, model->tz + eye_z);
        (*dracam_set_ipos)(work->cam, model->tx + at_x, model->ty, model->tz + at_z);
        (*dracam_set_view)(work->cam, 0xE00);
        (*dracam_copy_cam)(work->cam, work->key);

        (*dralig_set_dir)(work->light, eye_x, 0.0f, eye_z);
        (*dralig_set_color)(work->light, 0xFB, 0xA1, 0x28);
        (*dralig_set_ambient)(work->light, 0, 0, 0);
        (*gauge_hide)();

        ENE_TALK_SEQUENCE_FAR(task, turn_to_player, ushiwaka_demo_talk_start);
    } else if (talk == 0) {
        work->cam = (*dracam_create)(task, 0);
        work->light = (*dralig_create)(task, 0);
        (*dracam_set_cam)(work->cam, work->key);

        if (model->tz <= task->Eplayer->tz) {
            angle = (yaw - 0x80) & 0x3FF;
        } else {
            angle = (yaw + 0x80) & 0x3FF;
        }

        eye_x = (*trig_sin)(angle) * 35.0f;
        eye_z = (*trig_cos)(angle) * 35.0f;
        at_x = (*trig_sin)(yaw) * 5.0f;
        at_z = (*trig_cos)(yaw) * 5.0f;
        g_cam_obj->hidden = 1;

        (*dracam_set_pos)(work->cam, model->tx + eye_x, model->ty + 15.0f, model->tz + eye_z);
        (*dracam_set_ipos)(work->cam, model->tx + at_x, model->ty + 15.0f, model->tz + at_z);
        (*dracam_set_view)(work->cam, 0xE00);
        (*dracam_copy_cam)(work->cam, work->key);

        (*dralig_set_dir)(work->light, at_x, 0.0f, at_z);
        (*dralig_set_color)(work->light, 0xFB, 0xA1, 0x28);
        (*dralig_set_ambient)(work->light, 0, 0, 0);
        (*gauge_hide)();

        ENE_TALK_SEQUENCE_FAR(task, turn_to_player, ushiwaka_koro_talk_start);
    } else if (talk == 2) {
        ENE_TALK_SEQUENCE_FAR(task, turn_to_player, ushiwaka_normal_talk_start);
    } else if (talk == 3) {
        work->cam = (*dracam_create)(task, 0);
        work->light = (*dralig_create)(task, 0);
        (*dracam_set_cam)(work->cam, work->key);

        if (model->tz <= task->Eplayer->tz) {
            angle = (yaw - 0x1C0) & 0x3FF;
        } else {
            angle = (yaw + 0x1C0) & 0x3FF;
        }

        eye_x = (*trig_sin)(angle) * 20.0f;
        eye_z = (*trig_cos)(angle) * 20.0f;
        at_x = (*trig_sin)(yaw) * 5.0f;
        at_z = (*trig_cos)(yaw) * 5.0f;
        g_cam_obj->hidden = 1;

        (*dracam_set_pos)(work->cam, model->tx + eye_x, model->ty + 5.0f, model->tz + eye_z);
        (*dracam_set_ipos)(work->cam, model->tx + at_x, task->Eplayer->ty + 15.0f,
                           model->tz + at_z);
        (*dracam_set_view)(work->cam, 0xE00);
        (*dracam_copy_cam)(work->cam, work->key);

        (*dralig_set_dir)(work->light, -at_x, 0.0f, -at_z);
        (*dralig_set_color)(work->light, 0xFB, 0xA1, 0x28);
        (*dralig_set_ambient)(work->light, 0, 0, 0);

        if ((*flag_test)(SAVE_FLAG_MINI_EBISU_TRAINING_LATER)) {
            (*flag_clear)(SAVE_FLAG_MINI_EBISU_TRAINING_LATER);
        }

        ENE_TALK_SEQUENCE_FAR(task, turn_to_player, ushiwaka_demo2_talk_start);
    }

    return 1;
}

void ushiwaka_fish_flags_clear(void)
{
    PRINTF(("FISH: ALL RESET!!!!\n"));
    (*flag_clear)(SAVE_FLAG_FISH_1);
    (*flag_clear)(SAVE_FLAG_FISH_2);
    (*flag_clear)(SAVE_FLAG_FISH_3);
    (*flag_clear)(SAVE_FLAG_FISH_4);
    (*flag_clear)(SAVE_FLAG_FISH_5);
    (*flag_clear)(SAVE_FLAG_FISH_6);
    (*flag_clear)(SAVE_FLAG_FISH_7);
    (*flag_clear)(SAVE_FLAG_FISH_8);
    (*flag_clear)(SAVE_FLAG_FISH_9);
    (*flag_clear)(SAVE_FLAG_FISH_10);
    (*flag_clear)(SAVE_FLAG_FISH_11);
    (*flag_clear)(SAVE_FLAG_FISH_12);
    (*flag_clear)(SAVE_FLAG_FISH_13);
    (*flag_clear)(SAVE_FLAG_FISH_14);
    (*flag_clear)(SAVE_FLAG_FISH_15);
    (*flag_clear)(SAVE_FLAG_FISH_16);
    (*flag_clear)(SAVE_FLAG_FISH_17);
    (*flag_clear)(SAVE_FLAG_FISH_18);
    (*flag_clear)(SAVE_FLAG_FISH_19);
    (*flag_clear)(SAVE_FLAG_FISH_20);
    (*flag_clear)(SAVE_FLAG_FISH_21);
    (*flag_clear)(SAVE_FLAG_FISH_22);
    (*flag_clear)(SAVE_FLAG_FISH_23);
    (*flag_clear)(SAVE_FLAG_FISH_24);
    (*flag_clear)(SAVE_FLAG_FISH_25);
    (*flag_clear)(SAVE_FLAG_FISH_26);
    (*flag_clear)(SAVE_FLAG_FISH_27);
}

void ushiwaka_fish_flags_set(void)
{
    PRINTF(("FISH: ALL CLEAR!!!!\n"));
    (*flag_set)(SAVE_FLAG_FISH_1);
    (*flag_set)(SAVE_FLAG_FISH_2);
    (*flag_set)(SAVE_FLAG_FISH_3);
    (*flag_set)(SAVE_FLAG_FISH_4);
    (*flag_set)(SAVE_FLAG_FISH_5);
    (*flag_set)(SAVE_FLAG_FISH_6);
    (*flag_set)(SAVE_FLAG_FISH_7);
    (*flag_set)(SAVE_FLAG_FISH_8);
    (*flag_set)(SAVE_FLAG_FISH_9);
    (*flag_set)(SAVE_FLAG_FISH_10);
    (*flag_set)(SAVE_FLAG_FISH_11);
    (*flag_set)(SAVE_FLAG_FISH_12);
    (*flag_set)(SAVE_FLAG_FISH_13);
    (*flag_set)(SAVE_FLAG_FISH_14);
    (*flag_set)(SAVE_FLAG_FISH_15);
    (*flag_set)(SAVE_FLAG_FISH_16);
    (*flag_set)(SAVE_FLAG_FISH_17);
    (*flag_set)(SAVE_FLAG_FISH_18);
    (*flag_set)(SAVE_FLAG_FISH_19);
    (*flag_set)(SAVE_FLAG_FISH_20);
    (*flag_set)(SAVE_FLAG_FISH_21);
    (*flag_set)(SAVE_FLAG_FISH_22);
    (*flag_set)(SAVE_FLAG_FISH_23);
    (*flag_set)(SAVE_FLAG_FISH_24);
    (*flag_set)(SAVE_FLAG_FISH_25);
    (*flag_set)(SAVE_FLAG_FISH_26);
    (*flag_set)(SAVE_FLAG_FISH_27);
}

void ushiwaka_fish_set(Task *task)
{
    Task *fish;

    PRINTF(("FISH: 371 STAGE SET START!!!!\n"));
    fish = (*tsk_create_model_last_from)(
        task, fish_gen, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
        -138.0f, -45.0f, 66.0f, 0, 0x310, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    if (fish != NULL) {
        fish->wave.wave_no = WAVE_FISH_TLB;
        fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
        fish->Ebuf00I = SAVE_FLAG_FISH_14;
        fish->Ebuf01I = 1;
        fish->Ebuf02I = 0;
    }

    fish = (*tsk_create_model_last_from)(
        task, fish_gen, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
        96.0f, -45.0f, 79.0f, 0, 0x120, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    if (fish != NULL) {
        fish->wave.wave_no = WAVE_FISH_TLB;
        fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
        fish->Ebuf00I = SAVE_FLAG_FISH_15;
        fish->Ebuf01I = 2;
        fish->Ebuf02I = 0;
    }

    fish = (*tsk_create_model_last_from)(
        task, fish_gen, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
        187.0f, -45.0f, 211.0f, 0, 0x220, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    if (fish != NULL) {
        fish->wave.wave_no = WAVE_FISH_TLB;
        fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
        fish->Ebuf00I = SAVE_FLAG_FISH_16;
        fish->Ebuf01I = 2;
        fish->Ebuf02I = 0;
    }

    fish = (*tsk_create_model_last_from)(
        task, fish_gen, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
        -161.0f, -45.0f, -85.0f, 0, 0x210, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    if (fish != NULL) {
        fish->wave.wave_no = WAVE_FISH_TLB;
        fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
        fish->Ebuf00I = SAVE_FLAG_FISH_17;
        fish->Ebuf01I = 0;
        fish->Ebuf02I = 0;
    }
}

void ushiwaka_ikesu_fish_set(Task *task)
{
    Task *fish;

    PRINTF(("FISH: 371 STAGE いけす内 SET START!!!!\n"));

    if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
        fish = (*tsk_create_model_last_from)(
            task, fish_gen, 0,
            (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 111.0f, -20.0f,
            -144.0f, 0, 0x120, 0, 0.1f, 0.1f, 0.1f, 0, 0);
        PRINTF(("FISH: いけす内青色セット\n"));

        if (fish != NULL) {
            fish->wave.wave_no = WAVE_FISH_TLB;
            fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
            fish->Ebuf00I = SAVE_FLAG_IKESU_FISH_BLUE;
            fish->Ebuf01I = 2;
            fish->Ebuf02I = 1;
        }
    }

    if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
        fish = (*tsk_create_model_last_from)(
            task, fish_gen, 0,
            (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 22.0f, -19.0f,
            -143.0f, 0, 0x2F8, 0, 0.1f, 0.1f, 0.1f, 0, 0);
        PRINTF(("FISH: いけす内黄色セット\n"));

        if (fish != NULL) {
            fish->wave.wave_no = WAVE_FISH_TLB;
            fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
            fish->Ebuf00I = SAVE_FLAG_IKESU_FISH_YELLOW_1;
            fish->Ebuf01I = 1;
            fish->Ebuf02I = 1;
        }

        fish = (*tsk_create_model_last_from)(
            task, fish_gen, 0,
            (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 38.0f, -19.0f,
            -143.0f, 0, 0x230, 0, 0.1f, 0.1f, 0.1f, 0, 0);
        if (fish != NULL) {
            fish->wave.wave_no = WAVE_FISH_TLB;
            fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
            fish->Ebuf00I = SAVE_FLAG_IKESU_FISH_YELLOW_2;
            fish->Ebuf01I = 1;
            fish->Ebuf02I = 1;
        }
    }

    if ((*flag_test)(SAVE_FLAG_GOT_ACHILLES_HEEL)) {
        fish = (*tsk_create_model_last_from)(
            task, fish_gen, 0,
            (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 82.0f, -19.0f,
            -42.0f, 0, 0xC5, 0, 0.1f, 0.1f, 0.1f, 0, 0);
        PRINTF(("FISH: いけす内赤色セット\n"));

        if (fish != NULL) {
            fish->wave.wave_no = WAVE_FISH_TLB;
            fish->wave.data = (*wave_uty_get_addr)(WAVE_FISH_TLB);
            fish->Ebuf00I = SAVE_FLAG_IKESU_FISH_RED;
            fish->Ebuf01I = 0;
            fish->Ebuf02I = 1;
        }
    }
}

void ushiwaka_ikesu_flags_set(void)
{
    PRINTF(("FISH: IN IKESU CLEAR!!!!\n"));
    (*flag_set)(SAVE_FLAG_IKESU_FISH_BLUE);
    (*flag_set)(SAVE_FLAG_IKESU_FISH_YELLOW_1);
    (*flag_set)(SAVE_FLAG_IKESU_FISH_YELLOW_2);
    (*flag_set)(SAVE_FLAG_IKESU_FISH_RED);
}

void ushiwaka_ikesu_flags_clear(void)
{
    PRINTF(("FISH: IN IKESU SET!!!!\n"));
    (*flag_clear)(SAVE_FLAG_IKESU_FISH_BLUE);
    (*flag_clear)(SAVE_FLAG_IKESU_FISH_YELLOW_1);
    (*flag_clear)(SAVE_FLAG_IKESU_FISH_YELLOW_2);
    (*flag_clear)(SAVE_FLAG_IKESU_FISH_RED);
}

void ushiwaka_koro_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 451;
    PRINTF(("コロをセットします。\n"));
    (*ene_util_set_anim)(task, 0, 1.0f / 12, 0);
    (*ene_util_shadow_create)(task, 5, 0);

    obj->sx = obj->sy = obj->sz = 0.01f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(ushiwaka_koro_idle);
}

void ushiwaka_koro_idle(Task *task, ObjSolid *obj) {}

void ushiwaka_oshou2_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [oshou2]\n"));

    if ((*flag_test)(SAVE_FLAG_USHIWAKA_AT_TEMPLE) && !(*flag_test)(SAVE_FLAG_GOT_MINI_EBISU)) {
        PRINTF(("osho:まんじゅうフラグたってる & 和尚フラグたってない bye\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Etype2 = 768;
    (*ene_talk_set_anim)(task, 0, 0.5f, 1);
    (*ene_talk_init)(task);
    task->Ecol_width = 8;
    (*tsk_chg)(ushiwaka_oshou2_talk);
}

void ushiwaka_oshou2_talk(Task *task, ObjSolid *obj)
{
    (*ene_util_2_talk_anims)(task, 0, 0);

    if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
        task->Eflags_0c &= ~ENE_STATE_TALK_ENDED;
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
    }
}

void ushiwaka_daimonji_init(Task *task, ObjSolid *obj)
{
    UshiwakaDaimonjiWork *L = USHIWAKA_DAIMONJI_WORK(task);

    PRINTF(("大文字\n"));
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE;
    task->Eflags_08 |= ENE_ATTR_NO_LOCK_ON;

    (*ene_util_set_model)(task, 5);
    (*ocs_player_tex_anim_set)(task, 2, ((*ene_util_rand)(30) + 1.0f) / 100.0f + 0.9, 1);
    PRINTF(("tspeed [%f]\n"));
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB0, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    obj->sx = obj->sy = obj->sz = (*ene_util_rand)(4) / 100.0f + 0.15;
    PRINTF(("scale [%f]\n", obj->sx));
    obj->ry = ANGLE_BILLBOARD;

    if (task->Earg00I == 1) {
        L->light = (*dralig_create)(task, 0);
        (*dralig_set_dir)(L->light, 100.0f, 0.0f, 0.0f);
        (*dralig_set_color)(L->light, 0x80, 0, 0);
        (*dralig_set_ambient)(L->light, 0x30, 0x30, 0x30);
        (*stage_setup_light_color)(0x20, 0x20, 0x20);
    }

    task->Etimer = 0;
    (*tsk_chg)(ushiwaka_daimonji_flicker);
}

void ushiwaka_daimonji_flicker(Task *task, ObjSolid *obj)
{
    UshiwakaDaimonjiWork *L = USHIWAKA_DAIMONJI_WORK(task);

    if (task->Earg00I == 1) {
        if (task->Etimer % 10 || task->Etimer % 11 || task->Etimer % 16) {
            (*dralig_set_color)(L->light, 0xE0, 0, 0);
            (*dralig_set_ambient)(L->light, 0x60, 0x60, 0x60);
        } else {
            (*dralig_set_color)(L->light, 0x20, 0, 0);
            (*dralig_set_ambient)(L->light, 0x30, 0x30, 0x30);
        }
    }

    task->Etimer++;
}
