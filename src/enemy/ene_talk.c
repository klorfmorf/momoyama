/*
 * Author: Noriyuki Gonda (possible)
 */

#include "enemy/ene_talk.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/stage_main.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/scenario.h"
#include "sys/scenario_flags.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
EneBoardArea g_ene_talk_board_area    = { 30, 30, 50, 32 };
Vec3f          g_ene_talk_corners[8] = {
    { -1.0f, -1.0f, -1.0f },
    { -1.0f, -1.0f, 1.0f },
    { -1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, 1.0f },
    { 1.0f, -1.0f, -1.0f },
    { 1.0f, -1.0f, 1.0f },
    { 1.0f, 1.0f, -1.0f },
    { 1.0f, 1.0f, 1.0f },
};

// <<<<< bss >>>>>
Controller g_ene_talk_controllers[4];
Task      *g_ene_talk_controller_task;
// clang-format on

int ene_talk_check(Task *task)
{
    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    ene_talk_save_model(task);
    task->Evx = task->Evy = task->Evz = 0.0f;
    ene_talk_set_anim(task, 0, 0.5f, 1);
    ENE_TALK_SEQUENCE(task, turn_to_player, ene_board_talk_tsk);

    return 1;
}

void ene_talk_save_model(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Etalk_resume = task->exec[1];
    g_ene_mgr.talk_angle = model->ry;
    g_ene_mgr.talk_model = model->AModel;
    g_ene_mgr.talk_speed = model->ani_tm;
    g_ene_mgr.talk_ani_fg = model->ani_fg;
}

void ene_board_talk_tsk(Task *task, ObjSolid *obj)
{
    Task *talker = task->Etalker;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        ene_talk_set_anim(task, 1, 0.5f, 1);
        PRINTF(("ene_board_talk_tsk: D: %08x, Emessage: %d\n", task, task->Emessage));
        scTalkStartPl(task->Emessage, talker == g_pl_1 ? 1 : 2);
        tsk_chg(shop_talk_end_tsk2);
    }
}

void shop_talk_end_tsk2(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        PRINTF(("shop_talk_end_tsk2 (%08x)\n", task));
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;

        g_sys->pl_attach_task = NULL;
        task->Estep_angle = g_ene_mgr.talk_angle;
        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;
        ENE_TALK_SEQUENCE(task, ene_talk_turn_back, ene_talk_end);
    } else {
        ene_talk_lip_sync(task);
    }
}

void ene_talk_end(Task *task, ObjSolid *obj)
{
    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
    tsk_chg(task->Etalk_resume);
}

int shopForceTalkWith(Task *task, int unused)
{
    ene_talk_save_model(task);
    PRINTF(("shopForceTalkWith\n"));
    task->Evx = task->Evy = task->Evz = 0.0f;
    task->Etalker = g_pl_1;
    g_sys->pl_attach_task = task;
    ene_talk_set_anim(task, 0, 0.5f, 1);

    ENE_TALK_SEQUENCE(task, turn_to_player, ene_board_talk_tsk);
    PRINTF(("shopForceTalkWith 2\n"));
    return 1;
}

void ene_talk_attach(Task *task)
{
    g_sys->pl_attach_task = task;
    task->Etalker = g_sys->pl_attach_task;
    g_pl_1->Ptalk_fg = 0;
}

int ene_talk_check_locked(Task *task)
{
    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    g_sys->event_input_locked = 1;
    ene_talk_save_model(task);
    task->Evx = task->Evy = task->Evz = 0.0f;
    ene_talk_set_anim(task, 0, 0.5f, 1);
    ENE_TALK_SEQUENCE(task, turn_to_player, ene_board_talk_tsk);

    return 1;
}

int ene_talk_sign_check(Task *task)
{
    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    task->Etalk_resume = task->exec[1];
    tsk_chg(ene_talk_sign_start);
    return 1;
}

void ene_talk_sign_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Etalker;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        scTalkStartPl(task->Emessage, talker == g_pl_1 ? 1 : 2);
        tsk_chg(ene_talk_sign_wait);
    }
}

void ene_talk_sign_wait(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
        tsk_chg(task->Etalk_resume);
    }
}

int ene_talk_person_check(Task *task)
{
    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    ene_talk_save_model(task);
    task->Enext_exec = ene_talk_person_start;
    task->Evx = task->Evy = task->Evz = 0.0f;
    tsk_chg(turn_to_player);

    return 1;
}

void ene_talk_person_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Etalker;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        scTalkStartPl(task->Emessage, talker == g_pl_1 ? 1 : 2);
        tsk_chg(ene_talk_person_wait);
    }
}

void ene_talk_person_wait(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
        task->Estep_angle = g_ene_mgr.talk_angle;

        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;

        g_sys->pl_attach_task = NULL;
        ENE_TALK_SEQUENCE(task, ene_talk_turn_back, ene_talk_person_end);
    } else {
        ene_talk_lip_sync(task);
    }
}

void ene_talk_person_end(Task *task, ObjSolid *obj)
{
    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
    tsk_chg(task->Etalk_resume);
}

int shopForceTalkWith2(Task *task, TaskFunc resume)
{
    task->exec[1] = resume;
    ene_talk_save_model(task);
    PRINTF(("shopForceTalkWith2\n"));
    task->Evx = task->Evy = task->Evz = 0.0f;
    g_sys->pl_attach_task = task;
    task->Etalker = g_sys->pl_attach_task;
    ENE_TALK_SEQUENCE(task, turn_to_player, ene_talk_person_start);
    PRINTF(("shopForceTalkWith2 2\n"));

    return 1;
}

int shopForceTalkWith2_ftw(Task *task, short message, TaskFunc resume)
{
    task->exec[1] = resume;
    ene_talk_save_model(task);
    PRINTF(("shopForceTalkWith2_ftw\n"));
    task->Evx = task->Evy = task->Evz = 0.0f;
    task->Estep_message = message;
    task->Etalker = g_pl_1;

    g_sys->pl_attach_task = task;
    ENE_TALK_SEQUENCE(task, turn_to_player, ene_talk_shop_force_start);
    PRINTF(("shopForceTalkWith2_ftw %08x\n", resume));
    return 1;
}

void ene_talk_shop_force_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Etalker;

    if (talker->Ptalk_fg >= 3) {
        talker->Ptalk_fg = 4;
        scTalkStartPl(task->Estep_message, talker == g_pl_1 ? 1 : 2);
        tsk_chg(ene_talk_person_wait);
    }
}

int pseudoTalkWith(Task *task, short message, TaskFunc resume)
{
    ObjSolid *model;

    if (scTalkStart(message) == 0) {
        return 0;
    }

    PRINTF(("pseudoTalkWith\n"));
    model = (ObjSolid *)task->obj_head;
    g_ene_mgr.talk_model = model->AModel;
    g_ene_mgr.talk_speed = model->ani_tm;
    g_ene_mgr.talk_ani_fg = model->ani_fg;

    task->Etalk_resume = resume;
    task->Etalk_speed = model->ani_tm;
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;

    tsk_chg(ene_talk_pseudo_wait);
    return 1;
}

void ene_talk_pseudo_wait(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;
        tsk_chg(task->Etalk_resume);
    } else {
        ene_talk_lip_sync(task);
    }
}

void ene_talk_msg_wait(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        tsk_chg(task->Enext_exec);
    }
}

void ene_talk_msg_start(Task *task, ObjSolid *obj)
{
    scTalkStart(task->Emessage);
    tsk_chg(ene_talk_msg_wait);
}

void ene_talk_show_place_name(Task *task, ObjSolid *obj)
{
    EneTalkWait *wait = (EneTalkWait *)&task->Ebuf03;

    switch (wait->step) {
        case 0:
            wait->timer = 5;
            wait->step++;
            break;

        case 1:
            if (wait->timer--) {
                break;
            }

            wait->step++;
            break;

        case 2:
            if (scTalkStart(task->Earg_msg) == 0) {
                PRINTF(("地名表\示に失敗しました\n"));
                tsk_kill_self_and_children();
            } else {
                g_scenario_no_cancel = 1;
                g_scenario_char_wait = 1;
                g_scenario_char_timer[0] = 0;
                g_scenario_chars_per_frame = 100;
                tsk_kill_self();
            }
            break;
    }
}

void Ecastle_main(Task *task, ObjSolid *obj)
{
    PRINTF(("########Ecastle_main\n"));

    if (g_sys->prev_stage_group == STAGE_GROUP_DOUCHU) {
        PRINTF(("########Ecastle_main disp\n"));
        tsk_chg(ene_talk_show_place_name);
        task->exec[1](task, task->obj_head);
    } else {
        tsk_kill_self();
    }
}

void ene_talk_show_town_name(Task *task, ObjSolid *obj)
{
    if (g_sys->prev_stage_group != STAGE_GROUP_SIRO) {
        tsk_chg(ene_talk_show_place_name);
        task->exec[1](task, task->obj_head);
    } else {
        tsk_kill_self();
    }
}

void ene_talk_clear_flags(void)
{
    int flag;

    for (flag = SAVE_FLAG_TALK_CUE_1; flag <= SAVE_FLAG_TALK_CUE_5; flag++) {
        (*flag_clear)(flag);
    }
}

void ene_talk_init(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                    | ENE_FLAG_SOLID_BODY;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    task->Emessage = task->Earg_msg;
    task->hit_kind = HIT_KIND_TALK;
    task->Eflags_0c = ENE_STATE_CAN_TALK;

    if (model->tx != 0.0f || model->ty != 0.0f || model->tz != 0.0f) {
        ene_move_ground_set(task);
    }

    ene_util_shadow_create(task, 5, 0);
    ene_util_set_atk_sphere(task, 1000, 100, 0);
}

void ene_talk_person_init(Task *task)
{
    ene_talk_init(task);
    task->Ecol_width = 7;
    ene_ctrl_set(task, task->Earg_program);
}

Task *ene_talk_get_talker(Task *task)
{
    ObjSolid *model;
    Task *talker;

    if (task->Eflags_0c & ENE_STATE_TALKING) {
        if ((task->Etalker = task->hit) != g_pl_1) {
            return NULL;
        }

        return task->Etalker;
    }

    model = (ObjSolid *)task->obj_head;
    if (model->ani_fg & ANI_FG_TALK) {
        if (!(model->ani_fg & ANI_FG_TALK_2)) {
            talker = g_pl_1;
        } else {
            talker = g_pl_2;
        }

        task->Eflags_0c |= ENE_STATE_TALKING;
        task->Etalker = talker;
        model->ani_fg &= ~(ANI_FG_TALK | ANI_FG_TALK_2);
        return task->Etalker;
    }

    return NULL;
}

void ene_talk_set_anim(Task *task, int index, float scale, int loop)
{
    ene_util_set_anim(task, index, scale, loop);
    task->Etalk_speed = scale * 256.0f;
}

void ene_talk_lip_sync(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (scenario_get_last_char(0) != -1 || scenario_get_last_char(2) != -1
        || scenario_get_last_char(4) != -1 || scenario_get_last_char(8) != -1) {
        model->ani_tm = (float)task->Etalk_speed * 3;
    } else {
        model->ani_tm = (float)task->Etalk_speed * 1;
    }
}

void ene_talk_stop_enemies(void)
{
    g_ene_mgr.flags |= ENE_MGR_STOPPED;
}

void ene_talk_resume_enemies(void)
{
    g_ene_mgr.flags &= ~ENE_MGR_STOPPED;
}

void turn_to_player(Task *task, ObjSolid *obj)
{
    PRINTF(("turn_to_player\n"));
    task->Eplayer = (ObjSolid *)task->Etalker->obj_head;
    task->Estep_speed = 16.0f;
    tsk_chg(ene_talk_task_turn);
}

void ene_talk_turn_back(Task *task, ObjSolid *obj)
{
    if (ene_move_turn_to_angle(task, task->Estep_angle, 12)) {
        tsk_chg(task->Enext_exec);
    }
}

void ene_talk_lock_input(void)
{
    g_sys_real.event_input_locked = 1;
    g_pl_1->Pcontrol->forced_move = 0;
    g_sys_real.pl_controller[0].btn_pressed = 0;
    g_sys_real.pl_controller[0].btn_held_down = 0;
    g_sys_real.pl_controller[0].stick_raw_x = 0;
    g_sys_real.pl_controller[0].stick_raw_y = 0;
    g_sys_real.pause_disabled = 1;
}

void ene_talk_unlock_input(void)
{
    g_sys_real.event_input_locked = 0;
    g_sys_real.pause_disabled = 0;
    g_pl_1->Pcontrol->forced_move = 0;
}

void sc_money_add(void)
{
    int ryo = (short)g_scenario_arg_1 + g_stats.money;

    PRINTF(("sc_money_add: %d -> %d\n", g_stats.money, ryo));

    if (ryo < 0) {
        g_scenario_result = 1;
    } else {
        g_stats.money = ryo;
        if (g_stats.money >= 10000) {
            g_scenario_result = 2;
            g_stats.money = 9999;
        } else {
            g_scenario_result = 0;
        }
    }
}

void ene_talk_sc_money_get(void)
{
    g_scenario_result = g_stats.money;
}

void ene_talk_sc_helmet_check(void)
{
    if (g_stats.helmet < (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 0;
    } else if (g_stats.helmet == (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 1;
    } else {
        g_scenario_result = 2;
    }
}

void ene_talk_sc_healing_item_check(void)
{
    if (g_stats.healing_item < (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 0;
    } else if (g_stats.healing_item == (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 1;
    } else {
        g_scenario_result = 2;
    }
}

void ene_talk_sc_armor_check(void)
{
    if (g_stats.armor < (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 0;
    } else if (g_stats.armor == (unsigned char)g_scenario_arg_1) {
        g_scenario_result = 1;
    } else {
        g_scenario_result = 2;
    }
}

void ene_talk_sc_helmet_set(void)
{
    g_stats.helmet = (unsigned char)g_scenario_arg_1;
}

void ene_talk_sc_healing_item_set(void)
{
    g_stats.healing_item = (unsigned char)g_scenario_arg_1;
}

void ene_talk_sc_armor_set(void)
{
    g_stats.armor = (unsigned char)g_scenario_arg_1;
}

void ene_talk_sc_health_add(void)
{
    pl_change_add_health(g_scenario_arg_1);
}

void ene_talk_wait_touch_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_ATK;
    task->hit_kind = HIT_KIND_NONE;
    ene_util_set_atk_sphere(task, task->Estep_count, 0, 0);
    tsk_chg(ene_talk_wait_touch);
}

void ene_talk_wait_touch(Task *task, ObjSolid *obj)
{
    if (task->hit != NULL) {
        tsk_chg(task->Enext_exec);
        task->exec[1](task, task->obj_head);
    }
}

void ene_talk_wait_pl_near(Task *task, ObjSolid *obj)
{
    float dist;

    dist = sqrtf(SQ(g_pl_1_sld->tx - task->Estep_x) + SQ(g_pl_1_sld->ty - task->Estep_y)
                 + SQ(g_pl_1_sld->tz - task->Estep_z));
    if (dist <= task->Estep_speed) {
        tsk_chg(task->Enext_exec);
        task->exec[1](task, task->obj_head);
    }
}

float ene_talk_dist(ObjSolid *a, ObjSolid *b)
{
    float dx = a->tx - b->tx;
    float dy = a->ty - b->ty;
    float dz = a->tz - b->tz;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

int ene_talk_chance(float chance)
{
    return ene_util_rand(100 - (int)(chance * 100.0f)) == 0 ? 1 : 0;
}

void ene_talk_project(float x, float y, float z, float *out_x, float *out_y)
{
    if (z != 0.0f) {
        *out_x = g_stage_main_cam.near * x / z;
        *out_y = g_stage_main_cam.near * y / z;
    } else {
        *out_x = 10000.0f;
        *out_y = 10000.0f;
    }
}

void ene_talk_rotate_yaw_pitch(float *out, float pitch, float yaw, float *in)
{
    float sin_pitch = __sinf(pitch);
    float cos_pitch = __cosf(pitch);
    float sin_yaw = __sinf(yaw);
    float cos_yaw = __cosf(yaw);

    if (g_scenario_flags_pitch_first == 0) {
        out[0] = cos_yaw * in[0] + 0 * in[1] - in[2] * sin_yaw;
        out[1] = sin_pitch * sin_yaw * in[0] + cos_pitch * in[1] + in[2] * (sin_pitch * cos_yaw);
        out[2] = cos_pitch * sin_yaw * in[0] - sin_pitch * in[1] + in[2] * (cos_pitch * cos_yaw);
    } else {
        out[0] = cos_yaw * in[0] + sin_pitch * sin_yaw * in[1] - in[2] * (cos_pitch * sin_yaw);
        out[1] = 0 * in[0] + cos_pitch * in[1] + in[2] * sin_pitch;
        out[2] = sin_yaw * in[0] - sin_pitch * cos_yaw * in[1] + in[2] * (cos_pitch * cos_yaw);
    }
}

void ene_talk_nop(int unused0, int unused1, int unused2, int unused3) {}

void ene_talk_cam_to_world(ObjSolid *obj, float x, float y, float z, float *out_x, float *out_y,
                           float *out_z)
{
    float dir[3];
    float out[3];
    float in[3];
    AnimeCamera *camera;

    camera = (AnimeCamera *)(obj->AModel & ANIME_REF_MASK);
    dir[0] = camera->eye.x - camera->at.x;
    dir[1] = camera->eye.y - camera->at.y;
    dir[2] = camera->eye.z - camera->at.z;

    in[0] = x;
    in[1] = y;
    in[2] = z;

    math_normalize((Vec3f *)dir);
    math_dir_to_world((Vec3f *)in, (Vec3f *)out, (Vec3f *)dir);
    *out_x = out[0] + camera->eye.x;
    *out_y = out[1] + camera->eye.y;
    *out_z = out[2] + camera->eye.z;
}

void ene_talk_view_to_world(float x, float y, float z, float *out_x, float *out_y, float *out_z)
{
    float pad[4][4];
    float v[4];
    float pitch_x;
    float pitch_y;
    float pitch_z;
    float yaw_x;
    float yaw_y;
    float yaw_z;
    float len_sq;
    float dx;
    float dy;
    float dz;
    float horiz;
    float cos_pitch;
    float sin_pitch;
    float cos_yaw;
    float sin_yaw;
    float length;
    float eye_x;
    float eye_y;
    float eye_z;

    eye_x = g_stage_main_cam.eye.x;
    dx = g_stage_main_cam.at.x - eye_x;
    eye_y = g_stage_main_cam.eye.y;
    dy = g_stage_main_cam.at.y - eye_y;
    eye_z = g_stage_main_cam.eye.z;
    dz = g_stage_main_cam.at.z - eye_z;
    x = -x;
    z = -z;

    len_sq = dx * dx + dy * dy + dz * dz;
    length = sqrtf(len_sq);
    if (length != 0.0f) {
        horiz = sqrtf(dx * dx + dz * dz);
        cos_pitch = horiz / length;
        sin_pitch = dy / length;
    } else {
        cos_pitch = 10000.0f;
        sin_pitch = 10000.0f;
    }

    pitch_x = x;
    v[0] = pitch_x;
    pitch_y = y * cos_pitch + z * sin_pitch;
    pitch_z = -y * sin_pitch + z * cos_pitch;
    v[1] = pitch_y;
    v[2] = pitch_z;
    x = v[0];
    y = v[1];
    z = v[2];

    horiz = sqrtf(dx * dx + dz * dz);
    if (horiz != 0.0f) {
        cos_yaw = dz / horiz;
        sin_yaw = dx / horiz;
    } else {
        sin_yaw = cos_yaw = 10000.0f;
    }

    yaw_x = x * cos_yaw + z * sin_yaw;
    yaw_z = -sin_yaw * x + z * cos_yaw;
    v[0] = yaw_x;
    yaw_y = y;
    v[1] = yaw_y;
    v[2] = yaw_z;
    v[0] += eye_x;
    v[1] += eye_y;
    v[2] += eye_z;

    *out_x = v[0];
    *out_y = v[1];
    *out_z = v[2];
}

void ene_talk_mtx4_multiply(float out[4][4], float a[4][4], float b[4][4])
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            out[i][j] =
                a[0][j] * b[i][0] + a[1][j] * b[i][1] + a[2][j] * b[i][2] + a[3][j] * b[i][3];
        }
    }
}

void ene_talk_mtx3_multiply(float out[3][3], float a[3][3], float b[3][3])
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            out[i][j] = a[0][j] * b[i][0] + a[1][j] * b[i][1] + a[2][j] * b[i][2];
        }
    }
}

void ene_talk_mtx4_apply(float out[4], float m[4][4], float v[4])
{
    int i;

    for (i = 0; i < 4; i++) {
        out[i] = m[i][0] * v[0] + m[i][1] * v[1] + m[i][2] * v[2] + m[i][3] * v[3];
    }
}

void ene_talk_mtx2_apply(float out[2], float m[2][2], float v[2])
{
    out[0] = m[0][0] * v[0] + m[0][1] * v[1];
    out[1] = m[1][0] * v[0] + m[1][1] * v[1];
}

void ene_talk_rotate_xz(float x, float z, float angle, float *out_x, float *out_z)
{
    *out_x = __cosf(angle) * x + __sinf(angle) * z;
    *out_z = -__sinf(angle) * x + __cosf(angle) * z;
}

void ene_talk_task_wait(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        tsk_chg(task->Enext_exec);
    }
}

void tsk_enemy_moveX(Task *task, ObjSolid *obj)
{
    PRINTF(("tsk%f,%f,%f,%f,%08x\n", task->Estep_speed, task->Estep_x, task->Estep_y, task->Estep_z,
            task));

    if (ene_move_to_point(task, task->Estep_speed, task->Estep_x, task->Estep_y, task->Estep_z)
        == 0) {
        PRINTF(("tsk_enemy_moveX end\n"));
        tsk_chg(task->Enext_exec);
    }

    PRINTF(("tsk_enemy_moveX exit\n"));
}

void ene_talk_task_jump(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Eflags_0c & ENE_STATE_WAS_IN_AIR) {
            tsk_chg(task->Enext_exec);
        } else {
            task->Evy = task->Estep_speed;
        }
    }
}

void ene_talk_task_hop(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        task->Evy = task->Estep_speed;
    }
}

void ene_talk_task_turn(Task *task, ObjSolid *obj)
{
    if (ene_util_turn_to_pl(task, task->Estep_speed) == 0) {
        tsk_chg(task->Enext_exec);
    }
}

void ene_talk_set_anim_start(Task *task, int index, float scale, int loop)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->ani_tm = scale * 256.0f;

    if (loop) {
        model->ani_fg |= loop;
    } else {
        model->ani_fg = 0;
    }

    model->AModel = (unsigned int)g_ene_common_kinds[task->Etype2 - 1]->models[index];
    model->time = 0.0f;
    model->SegWave[0].wave_no = *g_ene_common_kinds[task->Etype2 - 1]->wave_no;
    model->SegWave[1].wave_no = g_ene_common_kinds[task->Etype2 - 1]->wave_no[1];

    model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    if (model->SegWave[0].wave_no == model->SegWave[1].wave_no
        || model->SegWave[0].wave_no == model->SegWave[2].wave_no) {
        model->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(model);
}

void ene_talk_controller_init(Task *task, ObjSolid *obj)
{
    int port;

    g_sys->pl_input_locked = 1;
    g_ene_talk_controller_task = task;

    for (port = 0; port < 4; port++) {
        ene_talk_controller_clear(port);
    }

    tsk_chg(ene_talk_controller_main);
}

void ene_talk_controller_main(Task *task, ObjSolid *obj)
{
    int port;

    if (g_sys->pl_input_locked == 0) {
        tsk_kill_self();

        for (port = 0; port < 4; port++) {
            ene_talk_controller_clear(port);
        }
    }

    g_sys_real.pl_controller[0] = g_ene_talk_controllers[0];
    g_sys_real.pl_controller[1] = g_ene_talk_controllers[1];
    g_sys_real.pl_controller[2] = g_ene_talk_controllers[2];
    g_sys_real.pl_controller[3] = g_ene_talk_controllers[3];
}

void ene_talk_controller_end(void)
{
    int port;

    g_sys->pl_input_locked = 0;
    tsk_kill_with_children(g_ene_talk_controller_task);

    for (port = 0; port < 4; port++) {
        ene_talk_controller_clear(port);
        g_sys_real.pl_controller[port] = g_ene_talk_controllers[port];
    }
}

void ene_talk_controller_clear(int port)
{
    Controller *controller = &g_ene_talk_controllers[port];

    controller->btn_held_down = 0;
    controller->btn_pressed = 0;
    controller->stick_raw_x = controller->stick_raw_y = 0;
}

void ene_talk_board_area_init(Task *task, ObjSolid *obj)
{
    ObjSolid *corner;
    int i;

    task->Eboard_area = &g_ene_talk_board_area;
    obj->tx = 0.0f;
    obj->ty = -50.0f;
    obj->tz = 50.0f;

    task->Etype2 = 303;
    ene_util_set_anim(task, 0, 1.0f, 1);
    corner = obj;
    obj->sx = obj->sy = obj->sz = 0.07f;

    for (i = 0; i < 8; i++) {
        if (!ene_talk_add_model(task, 0, 1.0f, 1)) {
            break;
        }

        corner = (ObjSolid *)corner->header.next;
        corner->sx = corner->sy = corner->sz = 0.07f;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    tsk_chg(ene_talk_board_area_main);
}

void ene_talk_board_area_main(Task *task, ObjSolid *obj)
{
    EneBoardArea *area = task->Eboard_area;
    ObjSolid *corner;
    int i;

    task->Eboard_touch_1p = 0;
    task->Eboard_touch_2p = 0;
    corner = (ObjSolid *)obj->header.next;

    for (i = 0; i < 8; i++) {
        corner->tx = g_ene_talk_corners[i].x * ((float)area->size_x * 0.5) + obj->tx;
        corner->ty = g_ene_talk_corners[i].y * ((float)area->size_y * 0.5) + obj->ty;
        corner->tz = g_ene_talk_corners[i].z * ((float)area->size_z * 0.5) + obj->tz;

        corner = (ObjSolid *)corner->header.next;
        if (corner == NULL) {
            break;
        }
    }

    if (g_pl_1 != NULL && block_atari(task, area, g_pl_1_sld)
        && ene_talk_board_area_facing(area, g_pl_1_sld)) {
        task->Eboard_touch_1p = 1;
    }

    if (g_pl_2 != NULL && g_pl_1 != g_pl_2 && block_atari(task, area, g_pl_2_sld)
        && ene_talk_board_area_facing(area, g_pl_2_sld)) {
        task->Eboard_touch_2p = 1;
    }
}

int block_atari(Task *task, EneBoardArea *area, ObjSolid *obj)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    short x = model->tx;
    short y = model->ty;
    short z = model->tz;

    PRINTF(("block_atari: %f,", obj->tx));
    PRINTF(("%f,", obj->ty));
    PRINTF(("%f\n", obj->tz));

    if ((short)obj->tx >= -area->size_x / 2 + x && area->size_x / 2 + x >= (short)obj->tx
        && (short)obj->ty >= -area->size_y / 2 + y && area->size_y / 2 + y >= (short)obj->ty
        && (short)obj->tz >= -area->size_z / 2 + z && area->size_z / 2 + z >= (short)obj->tz) {
        return 1;
    }

    return 0;
}

int ene_talk_board_area_facing(EneBoardArea *area, ObjSolid *obj)
{
    if ((ABS(-obj->ry) & ANGLE_MASK) < area->angle) {
        return 1;
    }

    return 0;
}

int ene_talk_is_pl_near(Task *task, float radius, float below, float above)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float dx;
    float dz;

    if (player->ty < model->ty + below) {
        return 0;
    }
    if (model->ty + above < player->ty) {
        return 0;
    }

    dx = model->tx - player->tx;
    dz = model->tz - player->tz;
    if (sqrtf(dx * dx + dz * dz) <= radius) {
        return 1;
    }

    return 0;
}

int ene_talk_is_pl_pressing_a(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (ene_talk_is_pl_near(task, task->Ecol_width + 15, model->ty - 5.0f,
                            task->Ecol_width + model->ty)
        && (g_scenario_controller.btn_pressed & A_BUTTON)) {
        return 1;
    }

    return 0;
}

int ene_talk_move_to(Task *task, float x, float y, float z, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist = sqrtf((x - model->tx) * (x - model->tx) + (y - model->ty) * (y - model->ty)
                       + (z - model->tz) * (z - model->tz));

    PRINTF(("YYYY0\n"));

    if (dist == 0.0f) {
        PRINTF(("YYYY1\n"));
        PRINTF(("Distance is Zero.\n"));
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;

        return 0;
    }

    task->Evx = (x - model->tx) / dist * speed;
    task->Evy = (y - model->ty) / dist * speed;
    task->Evz = (z - model->tz) / dist * speed;
    PRINTF(("YYYY2\n"));

    if ((x - (task->Evx + model->tx)) * (x - model->tx) <= 0.0f
        || (y - (task->Evy + model->ty)) * (y - model->ty) <= 0.0f
        || (z - (task->Evz + model->tz)) * (z - model->tz) <= 0.0f) {
        PRINTF(("YYYY3\n"));
        model->tx = x;
        model->ty = y;
        model->tz = z;

        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
        return 0;
    }

    return 1;
}

ObjSolid *ene_talk_add_model(Task *task, int index, float scale, int loop)
{
    ObjSolid *prev;
    ObjSolid *model;

    if (obj_alloc_back(task, 2, 1) != NULL) {
        prev = (ObjSolid *)task->obj_head;
        model = (ObjSolid *)prev->header.next;
        while (model->header.next != NULL) {
            prev = model;
            model = (ObjSolid *)model->header.next;
        }

        model->ani_tm = scale * 256.0f;
        model->ani_fg = loop;
        model->AModel =
            (unsigned int)g_ene_common_kinds[task->Etype2 - 1]->models[index] + ANIME_KIND_ANIME;
        model->time = 0.0f;
        model->SegWave[0].wave_no = *g_ene_common_kinds[task->Etype2 - 1]->wave_no;
        model->SegWave[1].wave_no = g_ene_common_kinds[task->Etype2 - 1]->wave_no[1];
        model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;

        if (prev->SegWave[0].wave_no == prev->SegWave[1].wave_no
            || prev->SegWave[0].wave_no == prev->SegWave[2].wave_no) {
            prev->SegWave[0].wave_no = 0;
        }

        model->init_glist = prev->init_glist;
        model->tx = prev->tx;
        model->ty = prev->ty;
        model->tz = prev->tz;
        model->rx = prev->rx;
        model->ry = prev->ry;
        model->rz = prev->rz;
        model->sx = prev->sx;
        model->sy = prev->sy;
        model->sz = prev->sz;

        wave_uty_set_solid_segments(model);
        return model;
    }

    return NULL;
}
