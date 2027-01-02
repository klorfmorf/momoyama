/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/shop.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "douchu/cam_main.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "enemy/ocs_record.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/math.h"
#include "sys/scenario.h"
#include "sys/scenario_flags.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
float g_shop_tensouki_places[2][9] = {
    { -121.8f, 66.1f, 277.0f, 0.24f, -89.3f, 216.1f, 55.3f, -56.5f, 594.7f },
    { 121.8f, 66.1f, 227.0f, -0.24f, -89.3f, 216.1f, -55.3f, -56.5f, 594.7f },
};
// clang-format on

void shop_goods_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    if (task->Egoods_animated) {
        task->Etype2 = task->Egoods_model;
        (*ene_util_set_anim)(task, task->Egoods_anim, 0.0f, 0);
    } else {
        (*ene_util_set_parts_model)(task, task->Egoods_anim);
    }

    task->Etimer = 0;
    g_scenario_status = 0;
    task->Egoods_home_x = obj->tx;
    task->Egoods_home_y = obj->ty;
    task->Egoods_home_z = obj->tz;
    task->Egoods_home_rot_x = obj->rx;
    task->Egoods_home_rot_y = obj->ry;
    task->Egoods_home_rot_z = obj->rz;

    if (task->Egoods_small) {
        (*ene_util_scale_by)(task, 0.2f);
    }

    (*tsk_chg)(shop_goods_stand);
}

void shop_goods_stand(Task *task, ObjSolid *obj)
{
    obj->tx = task->Egoods_home_x;
    obj->ty = task->Egoods_home_y;
    obj->tz = task->Egoods_home_z;
    obj->rx = task->Egoods_home_rot_x;
    obj->ry = task->Egoods_home_rot_y;
    obj->rz = task->Egoods_home_rot_z;

    if (g_scenario_is_choosing != 0 && g_scenario_status != 0 && g_scenario_status != 2
        && g_scenario_choice_id == task->Egoods_id) {
        (*tsk_chg)(shop_goods_come_out);
    }
}

void shop_goods_come_out(Task *task, ObjSolid *obj)
{
    if (g_scenario_is_choosing == 0 || g_scenario_choice_id != task->Egoods_id) {
        (*tsk_chg)(shop_goods_go_back);
    }

    (*ene_talk_cam_to_world)(g_cam_obj, -10.0f, -5.0f, -30.0f, &task->Ewalk_x, &task->Ewalk_y,
                             &task->Ewalk_z);
    shop_goods_face_cam(task);
    shop_goods_nop(task);

    if (!(*ene_move_to_point)(task, task->Ewalk_x, task->Ewalk_y, task->Ewalk_z, 4.0f)) {
        (*tsk_chg)(shop_goods_wait);

#ifndef JAPAN_0
        task->exec[1](task, task->obj_head);
#endif
    }
}

void shop_goods_go_back(Task *task, ObjSolid *obj)
{
    if (g_scenario_is_choosing == 1 && g_scenario_choice_id == task->Egoods_id) {
        (*tsk_chg)(shop_goods_come_out);
    }

    shop_goods_face_cam(task);
    shop_goods_nop(task);

    if (!(*ene_move_to_point)(task, task->Egoods_home_x, task->Egoods_home_y, task->Egoods_home_z,
                              5.0f)) {
        (*tsk_chg)(shop_goods_stand);
    }
}

void shop_goods_wait(Task *task, ObjSolid *obj)
{
    shop_goods_face_cam(task);
    shop_goods_nop(task);

    if (g_scenario_status != 2
        && (g_scenario_is_choosing == 0 || g_scenario_choice_id != task->Egoods_id)) {
        (*tsk_chg)(shop_goods_go_back);
    }
}

void shop_goods_face_cam(Task *task)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Vec3f dir;
    Vec3f up;
    Vec3f out;
    ObjSolid *model;

    dir.x = key->eye.x - key->at.x;
    dir.y = key->eye.y - key->at.y;
    dir.z = key->eye.z - key->at.z;

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.3f;

    (*math_normalize)(&dir);
    (*math_normalize)(&up);
    (*math_dir_to_world)(&up, &out, &dir);

    model = (ObjSolid *)task->obj_head;
    (*math_tilt_rotation)(&model->rx, &out.x, 0, task->Etimer & 0x3FF, 0);
    task->Etimer += 8;
}

void shop_goods_nop(Task *task) {}

void shop_talker_init(Task *task, ObjSolid *obj)
{
    (*ene_talk_init)(task);
    (*tsk_chg)(shop_talker_main);
}

void shop_talker_main(Task *task, ObjSolid *obj)
{
    (*ene_talk_check)(task);
}

void shop_talker_setup(Task *task, unsigned int flags)
{
    task->Eflags_04 = flags;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    task->Emessage = task->Ebuf01I;
    task->hit_kind = HIT_KIND_TALK;
    task->Eflags_0c = ENE_STATE_CAN_TALK;
    (*ene_util_set_atk_sphere)(task, 1000, 100, 0);
    task->Ecol_width = 7;

    if (flags & ENE_FLAG_GRAVITY) {
        (*ene_move_ground_set)(task);
    }

    (*ene_util_shadow_create)(task, 5, 0);
}

void shop_talker_talk(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_check)(task);
}

void shop_drunk_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                                | ENE_FLAG_FALL_OUT | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_hostess_talk(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_check)(task);
}

void shop_hostess_init(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x34F);
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_hostess_talk);
}

void shop_uranai_dancer(Task *task, ObjSolid *obj)
{
    ShopUranaiDancerWork *L = SHOP_URANAI_DANCER_WORK(task);

    switch (L->step) {
        case 0:
            L->anim = (task->Ebuf02I != 0);
            shop_talker_setup(task, ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                                        | ENE_FLAG_FALL_OUT | ENE_FLAG_SOLID_BODY);
            (*ene_talk_set_anim)(task, L->anim, 0.0f, 0);
            (*ene_util_scale_by)(task, 0.9f);

            L->x = obj->tx;
            L->y = obj->ty;
            L->z = obj->tz;
            L->step++;
            break;

        case 1:
            if (g_pl_1_sld->tx >= 50.0f) {
                break;
            }

            PRINTF(("max frame: %.1f\n", (*anime_get_frame_count)(obj)));
            task->Eflags_04 |= ENE_FLAG_ANIMATE;
            (*ene_talk_set_anim)(task, L->anim, 0.1f, 1);
            L->frame = L->anim;
            L->step += 2;
            break;

        case 2:
            PRINTF(("frame: %.1f\n", obj->time));

            if (obj->ani_fg & ANI_FG_END) {
                L->frame++;
                if (L->frame == L->anim + 4) {
                    L->step++;
                } else {
                    (*ene_talk_set_anim)(task, L->frame, 0.1f, 0);
                    obj->tx = L->x + L->steps->x / 10.0f;
                    obj->ty = L->y + L->steps->y / 10.0f;
                    obj->tz = L->z + L->steps->z / 10.0f;
                    L->steps++;
                }
            }
            break;

        case 3:
            break;
    }
}

void shop_kneeling_woman_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_fan_woman_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_old_woman_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_omitchan_init(Task *task, ObjSolid *obj)
{
    if (g_sys_real.stage_no == 0x1B0 && (*flag_test)(SAVE_FLAG_KYUSHU_GONE)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    task->Etype2 = 795;
    (*ene_talk_set_anim)(task, 3, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_blue_kimono_man_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_tourism_woman_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_priest_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_sleeping_woman_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                                | ENE_FLAG_FALL_OUT | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_prop_idle(Task *task, ObjSolid *obj) {}

void shop_prop_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = task->Etree_model;

    if (task->Etree_speed != -1) {
        (*ene_util_set_anim)(task, task->Etree_arg, task->Etree_speed / 100.0f, 1);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    } else {
        (*ene_util_set_model_scaled)(task, task->Etree_arg);
        task->Eflags_04 = ENE_FLAG_VISIBLE;
    }

    task->wave.wave_no = WAVE_SHOP_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_SHOP_TLB);
    (*tsk_chg)(shop_prop_idle);
}

void shop_tensouki_receptionist(Task *task, ObjSolid *obj)
{
    ShopGymWork *L = SHOP_GYM_WORK(task);
    Task *solid;

    switch (L->step) {
        case 0:
            shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                                        | ENE_FLAG_SOLID_BODY);
            (*ene_talk_set_anim)(task, 0, 0.25f, 1);
            (*ene_util_scale_by)(task, 1.2f);
            solid = (*ene_util_create_child)(task, shop_tensouki_block_init, ENE_CATEGORY_COL);
            solid->wave.wave_no = WAVE_SHOP_TLB;
            solid->wave.data = (*wave_uty_get_addr)(WAVE_SHOP_TLB);
            solid->Eid = g_ene_mgr.next_id++;

            if ((*flag_test)(SAVE_FLAG_TRANSFER_ARRIVING)) {
                PRINTF(("441 に到着\n"));
                (*flag_clear_temp)(2);
                (*ene_talk_lock_input)();
                L->timer = 15;
                L->step++;
            } else {
                (*SdSet)(0x34F);
                (*flag_set_temp)(2);
                (*tsk_chg)(shop_tensouki_receptionist_talk);
            }
            break;

        case 1:
            if (L->timer--) {
                break;
            }

            L->step++;
            break;

        case 2:
            if ((*flag_test_temp)(1)) {
                if (g_sys_real.stage_no == 0x1B8) {
                    (*shopForceTalkWith2_ftw)(task, SC_MISE02_610, shop_tensouki_receptionist_end);
                } else {
                    (*shopForceTalkWith2_ftw)(task, SC_MISE02_614, shop_tensouki_receptionist_end);
                }
            }
            break;
    }
}

void shop_tensouki_receptionist_talk(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_check)(task);

    if (!(*flag_test_temp)(2)) {
        PRINTF(("受け付け嬢押し当たりOFF\n"));
        task->Eflags_04 &= ~ENE_FLAG_SOLID_BODY;
    }
}

void shop_tensouki_receptionist_end(Task *task, ObjSolid *obj)
{
    (*ene_talk_unlock_input)();
    (*flag_clear_temp)(1);
    (*flag_set_temp)(2);
    (*tsk_chg)(shop_tensouki_receptionist_talk);
}

void shop_table_people_init(Task *task, TaskFunc func)
{
    Task *part;

    task->Eflags_04 =
        ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE | ENE_FLAG_SOLID_BODY;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    (*ene_util_shadow_create)(task, 5, 0);

    part = (*ene_util_create_child)(task, func, ENE_CATEGORY_COL);
    if (part == NULL) {
        PRINTF(("shop_table_people_init error\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    part->wave.wave_no = WAVE_SHOP_TLB;
    part->wave.data = (*wave_uty_get_addr)(WAVE_SHOP_TLB);
    part->Eid = g_ene_mgr.next_id++;
    part->Etable_owner = task;
    part->Ebuf01I = (unsigned short)task->Ebuf01I;
}

void shop_table_people_main(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TALKING) {
        (*ene_talk_lip_sync)(task);
    } else {
        obj->ani_tm = task->Etalk_speed;
    }
}

void shop_yorozuya_init(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x352);
    shop_table_people_init(task, shop_yorozuya_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_table_people_main);
}

void shop_restaurant_init(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x353);
    shop_table_people_init(task, shop_restaurant_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_table_people_main);
}

void shop_yadoya_oyaji_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_table_oyaji_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_yadoya_oyaji);
}

void shop_yadoya_oyaji(Task *task, ObjSolid *obj)
{
    switch (g_scenario_flags_inn_room) {
        case 0:
            PRINTF(("shop_yadoya_oyaji: 通常\n"));
            (*tsk_chg)(shop_yadoya_oyaji_main);
            return;

        case -1:
            PRINTF(("shop_yadoya_oyaji: 部屋から戻ってきました\n"));
            (*gauge_show)();
            (*ene_talk_lock_input)();
            (*SdSet)(0x179);
            (*tsk_chg)(shop_yadoya_oyaji_late_start);
            return;
    }

    PRINTF(("shop_yadoya_oyaji: エラーです (%d)\n", g_scenario_flags_inn_room));
    g_scenario_flags_inn_room = 0;
}

void shop_yadoya_oyaji_main(Task *task, ObjSolid *obj)
{
    switch (g_scenario_flags_inn_room) {
        case 1:
            (*stage_setup_visit_mode)(0x1DA, 1);
            break;

        case 2:
            (*stage_setup_visit_mode)(0x1DB, 1);
            break;

        case 3:
            (*stage_setup_visit_mode)(0x1DC, 1);
            break;

        default:
            if (task->Eflags_0c & ENE_STATE_TALKING) {
                (*ene_talk_lip_sync)(task);
            } else {
                obj->ani_tm = task->Etalk_speed;
            }
            break;
    }
}

void shop_yadoya_oyaji_late_start(Task *task, ObjSolid *obj)
{
    g_scenario_flags_inn_room = 0;
    task->Etalk_late_delay = 15;
    (*tsk_chg)(shop_yadoya_oyaji_late_talk);
}

void shop_yadoya_oyaji_late_talk(Task *task, ObjSolid *obj)
{
    if (task->Etalk_late_delay--) {
        return;
    }

    PRINTF(("SC_H_YADO_ASA (%d)\n", 0x249));
    (*shopForceTalkWith2_ftw)(task, SC_MISE00_585, shop_yadoya_oyaji_talk_end);
}

void shop_yadoya_oyaji_talk_end(Task *task, ObjSolid *obj)
{
    PRINTF(("yadoya_demo_end_end\n"));
    (*ene_talk_unlock_input)();
    (*tsk_chg)(shop_yadoya_oyaji_main);
}

void shop_guard_init(Task *task, ObjSolid *obj)
{
    shop_talker_setup(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE
                                | ENE_FLAG_FALL_OUT | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(shop_talker_talk);
}

void shop_idle(Task *task, ObjSolid *obj) {}

void shop_gym_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_gym_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);

    if ((*flag_test)(SAVE_FLAG_TRAINING_ENDED)) {
        SHOP_GYM_WORK(task)->step = 0;
        (*tsk_chg)(shop_gym_scene);
    } else {
        (*tsk_chg)(shop_gym_main);
    }

    (*flag_clear)(SAVE_FLAG_TRAINING_ENDED);
}

void shop_gym_main(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TALKING) {
        (*ene_talk_lip_sync)(task);
    } else {
        obj->ani_tm = task->Etalk_speed;
    }

    if ((*flag_test)(SAVE_FLAG_TRAINING_START)) {
        (*flag_clear)(SAVE_FLAG_TRAINING_START);

        if (g_sys_real.stage_nai_no == 0x3F) {
            PRINTF(("ゴエ修行\n"));
            (*warp_to_goe_training)();
        } else {
            PRINTF(("さすけ修行\n"));
            (*warp_to_sas_training)();
        }

        (*tsk_chg)(tsk_nop);
    }
}

void shop_gym_scene(Task *task, ObjSolid *obj)
{
    ShopGymWork *L = SHOP_GYM_WORK(task);

    switch (L->step) {
        case 0:
            (*ene_talk_lock_input)();
            (*gauge_show)();
            L->timer = 0;
            L->step++;
            break;

        case 1:
            if (L->timer >= 15) {
                if (g_sys_real.stage_nai_no == 0x3F) {
                    (*shopForceTalkWith2_ftw)(task, SC_SYUGYO_370, shop_gym_scene_end);
                } else {
                    (*shopForceTalkWith2_ftw)(task, SC_SYUGYO_376, shop_gym_scene_end);
                }

                L->step++;
            }
            break;

        case 2:
            break;
    }

    L->timer++;
}

void shop_gym_scene_end(Task *task, ObjSolid *obj)
{
    (*ene_talk_unlock_input)();
    (*tsk_chg)(shop_gym_main);
}

void shop_uranai_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_table_uranai_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);

    task->Estep_speed = 60.0f;
    task->Estep_x = 0.0f;
    task->Estep_y = -100.0f;
    task->Estep_z = 150.0f;
    task->Euranai_unk_04 = 30.0f;
    (*tsk_chg)(shop_uranai_wait_pl);
}

void shop_uranai_wait_pl(Task *task, ObjSolid *obj)
{
    if (g_pl_1_sld->tx < 50.0f) {
        (*tsk_chg)(shop_uranai_approach);
    }
}

void shop_uranai_approach(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point)(task, 0.0f, -100.0f, 45.0f, 1.0f)) {
        (*tsk_chg)(shop_table_people_main);
    }
}

void shop_mokubei_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_mokubei_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_table_people_main);
}

void shop_witch_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_witch_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_table_people_main);
}

void shop_eboshi_priest_init(Task *task, ObjSolid *obj)
{
    shop_table_people_init(task, shop_eboshi_priest_table_init);
    (*ene_talk_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_scale_by)(task, 1.25f);
    (*tsk_chg)(shop_table_people_main);
}

void shop_table_setup(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Eflags_04 = ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etable_talking = 0;
    task->Emessage = task->Ebuf01I;
    model->sx = model->sy = model->sz = 1.0f;
}

void shop_yorozuya_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 753;
    (*ene_util_set_model)(task, 0);

    obj->tx = 15.0f;
    obj->ty = -52.0f;
    obj->tz = -18.0f;

    (*ene_util_scale_by)(task, 0.9f);
    (*tsk_chg)(shop_table_talk);
}

void shop_table_talk(Task *task, ObjSolid *obj)
{
    if (task->Etable_talking) {
        task->Etable_owner->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Etable_talking = 0;
    } else if ((*ene_talk_sign_check)(task)) {
        task->Etable_owner->Eflags_0c = ENE_STATE_TALKING;
        task->Etable_talking = 1;
    }
}

void shop_restaurant_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 755;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->rz = 0;
    obj->ry = 0x300;
    obj->tx = 2.0f;
    obj->ty = -47.0f;
    obj->tz = 44.0f;
    (*tsk_chg)(shop_table_talk);
}

void shop_table_oyaji_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 754;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 50.0f;
    obj->ty = -47.0f;
    obj->tz = -8.0f;
    (*tsk_chg)(shop_table_talk);
}

void shop_gym_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 754;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 0.0f;
    obj->ty = -46.0f;
    obj->tz = 71.0f;

    (*ene_util_scale_by)(task, 0.5f);
    (*tsk_chg)(shop_table_talk);
}

void shop_table_uranai_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 754;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 0.0f;
    obj->ty = -94.0f;
    obj->tz = 63.0f;

    (*ene_util_scale_by)(task, 0.5f);
    (*tsk_chg)(shop_table_talk);
}

void shop_mokubei_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 754;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 20.0f;
    obj->ty = -36.0f;
    obj->tz = -9.0f;

    (*ene_util_scale_by)(task, 0.5f);
    (*tsk_chg)(shop_table_talk);
}

void shop_eboshi_priest_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 753;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 0.0f;
    obj->ty = -38.0f;
    obj->tz = -3.0f;

    (*ene_util_scale_by)(task, 0.6f);
    (*tsk_chg)(shop_table_talk);
}

void shop_witch_table_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 754;
    (*ene_util_set_model)(task, 0);

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 4.0f;
    obj->ty = -34.0f;
    obj->tz = -12.0f;

    (*ene_util_scale_by)(task, 0.5f);
    (*tsk_chg)(shop_table_talk);
}

void shop_table_6_init(Task *task, ObjSolid *obj)
{
    shop_table_setup(task);
    task->Ecol_entry = 0;
    task->Etype2 = 780;
    (*ene_util_set_model)(task, 0);
    obj->tz = obj->ty = obj->tx = 0.0f;
    (*tsk_chg)(shop_table_talk);
}

void shop_tensouki_block_init(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    obj->sx = obj->sy = obj->sz = 1.0f;
#else
    obj->sx = obj->sy = obj->sz = 2.0f;
#endif

    task->Ecol_entry = 0;
    task->Etype2 = 781;
    (*ene_util_set_model)(task, 0);
    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = 0.0f;
    obj->ty = -34.0f;

#ifdef JAPAN_0
    obj->tz = -45.0f;
#else
    obj->tz = -51.0f;
#endif

    (*tsk_chg)(shop_tensouki_block_main);
}

void shop_tensouki_block_main(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(2)) {
        task->Eflags_04 = ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 &= ~(ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE);
    }
}

void shop_cam_delay(Task *task, ObjSolid *obj)
{
    if (task->Escene_camera_wait_delay++ < 10) {
        task->Escene_camera_wait_delay++;
    } else {
        (*tsk_chg)(shop_camera);
    }
}

void shop_camera(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    ShopSceneCamWork *L = SHOP_SCENE_CAM_WORK(task);
    ObjSolid *head = (ObjSolid *)task->obj_head;
    AnimeCamera *camera;
    Task *cam;
    int value = SHOP_SCENE_CAMERA_SPAWN(task)->value;
    float at_height;
    float pair_at_height;
    float pair_eye_height;
    float pair_distance;

    at_height = SHOP_SCENE_CAMERA_SPAWN(task)->at_height;
    pair_at_height = SHOP_SCENE_CAMERA_SPAWN(task)->pair_at_height;
    pair_eye_height = SHOP_SCENE_CAMERA_SPAWN(task)->pair_eye_height;
    pair_distance = SHOP_SCENE_CAMERA_SPAWN(task)->pair_distance;

    PRINTF(("camera: shop_camera\n"));
    PRINTF(("camera: pos: %.1f,%.1f,%.1f\n", head->tx, head->ty, head->tz));
    PRINTF(("camera: view: %d, ofs:%.1f, %.1f\n", value, at_height, pair_at_height));
    task->Eflags_04 = 0;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    cam = (*dracam_create)(task, 0);
    (*dracam_set_view)(cam, value << 6);
    L->cam = cam;
    (*dracam_set_pos)(L->cam, head->tx, head->ty + 20.0f, head->tz);
    (*dracam_set_ipos)(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 20.0f, g_pl_1_sld->tz);

    L->key = key;
    L->value = value;
    L->at_height = at_height;
    L->pair_at_height = pair_at_height;
    L->pair_eye_height = pair_eye_height;
    L->pair_distance = pair_distance;

    (*dracam_copy_cam)(L->cam, key);
    camera = (*dracam_get_cam)(L->cam);
    camera->scissor0 = 8;
    camera->scissor1 = 16;
    camera->scissor2 = 312;
    camera->scissor3 = 224;
    camera->near = 10.0f;

    (*tsk_chg_before_for)(task, shop_cam_before);
    (*tsk_chg)(shop_cam_follow);
}

void shop_cam_follow(Task *task, ObjSolid *obj)
{
    ShopSceneCamWork *L;

    if (g_pl_1 == NULL) {
        return;
    }

    L = SHOP_SCENE_CAM_WORK(task);

    if (g_pl_1->Pinteract_task != NULL) {
        set_talk_camera(task, g_pl_1->Pinteract_task, L->cam);
        (*tsk_chg)(shop_cam_unpair);
    } else {
        PRINTF(("pl1_sld: %08x, tx:%.1f\n", g_pl_1_sld, g_pl_1_sld->tx));
        (*dracam_set_steps)(L->cam, 15.0f);
        shop_cam_move_at(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + L->at_height, g_pl_1_sld->tz);
        (*dracam_copy_cam)(L->cam, L->key);
    }

    if ((*flag_test_temp)(0)) {
        (*tsk_chg)(shop_cam_end);
    }
}

void shop_cam_unpair(Task *task, ObjSolid *obj)
{
    ShopSceneCamWork *L = SHOP_SCENE_CAM_WORK(task);
    ObjSolid *head = (ObjSolid *)task->obj_head;

    if (g_pl_1->Pinteract_task == NULL) {
        (*dracam_set_steps)(L->cam, 30.0f);
        (*dracam_move_pos)(L->cam, head->tx, head->ty + 20.0f, head->tz);
        (*dracam_set_steps)(L->cam, 30.0f);
        shop_cam_move_at(L->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + L->at_height, g_pl_1_sld->tz);
        (*tsk_chg)(shop_cam_wait);
    }

    (*dracam_copy_cam)(L->cam, L->key);
}

void shop_cam_wait(Task *task, ObjSolid *obj)
{
    ShopSceneCamWork *L = SHOP_SCENE_CAM_WORK(task);

    if (g_pl_1->Pinteract_task != NULL) {
        set_talk_camera(task, g_pl_1->Pinteract_task, L->cam);
        (*tsk_chg)(shop_cam_unpair);
    } else if ((*dracam_is_moving)(L->cam)) {
        (*tsk_chg)(shop_cam_follow);
    }

    (*dracam_copy_cam)(L->cam, L->key);
}

void shop_cam_move_at(Task *cam, float x, float y, float z)
{
    (*dracam_move_ipos)(cam, x, y, z);
}

void set_talk_camera(Task *task, Task *pair, Task *cam)
{
    ObjSolid *pl_model = (ObjSolid *)g_pl_1->obj_head;
    float mid_x;
    float mid_y;
    float mid_z;
    float dist;
    float eye_x;
    float eye_y;
    float eye_z;
    float pair_distance;
    ObjSolid *pair_model;
    AnimeCamera *camera;
    ShopSceneCamWork *L = SHOP_SCENE_CAM_WORK(task);

    pair_model = (ObjSolid *)g_pl_1->Pinteract_task->obj_head;
    mid_x = (pl_model->tx + pair_model->tx) / 2;
    mid_y = (pl_model->ty + pair_model->ty) / 2;
    mid_z = (pl_model->tz + pair_model->tz) / 2;
    camera = (*dracam_get_cam)(cam);
    dist = (*sqrtf)((camera->eye.x - mid_x) * (camera->eye.x - mid_x)
                    + (camera->eye.y - mid_y) * (camera->eye.y - mid_y)
                    + (camera->eye.z - mid_z) * (camera->eye.z - mid_z));
    (*dracam_set_steps)(cam, 30.0f);
    PRINTF(("set_talk_camera: ofs: %.1f\n", L->pair_at_height));
    shop_cam_move_at(cam, mid_x, L->pair_at_height + mid_y, mid_z);
    pair_distance = L->pair_distance;
    eye_x = ((dist - pair_distance) * mid_x + pair_distance * camera->eye.x) / dist;
    eye_y = ((dist - pair_distance) * mid_y + pair_distance * camera->eye.y) / dist;
    eye_z = ((dist - pair_distance) * mid_z + pair_distance * camera->eye.z) / dist;
    (*dracam_set_steps)(cam, 30.0f);
    (*dracam_move_pos)(cam, eye_x, L->pair_eye_height + eye_y, eye_z);
}

void shop_cam_before(Task *task, ObjSolid *obj)
{
    (*ene_util_update_before)(task);
    g_cam_obj->hidden = 1;
}

void shop_cam_end(Task *task, ObjSolid *obj)
{
    ShopSceneCamWork *L = SHOP_SCENE_CAM_WORK(task);

    (*dracam_set_steps)(L->cam, 60.0f);
    (*dracam_move_ipos)(L->cam, -2.0f, -3.0f, -78.0f);
    (*dracam_set_steps)(L->cam, 120.0f);
    (*dracam_move_pos)(L->cam, (obj->tx * 2 - 2) / 3.0f, (obj->ty * 2 - 55) / 3.0f,
                       (obj->tz * 2 - 78) / 3.0f);
    (*flag_clear_temp)(0);
    (*tsk_chg)(tsk_nop);
}

void shop_tensouki_init(Task *task, ObjSolid *obj)
{
    PRINTF(("転送機\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    SHOP_DEPARTURE_WORK(task)->step = 0;

    if ((*flag_test)(SAVE_FLAG_TRANSFER_ARRIVING)) {
        PRINTF(("転送機到着デモモード\n"));
        task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 0, 0.0f, 0);
        (*tsk_chg)(shop_tensouki_arrival);
    } else {
        PRINTF(("転送機通常モード\n"));
        (*ene_util_set_anim)(task, 0, 0.0f, 1);
        (*flag_clear)(SAVE_FLAG_TRANSFER_START);
        (*tsk_chg)(shop_tensou_watch);
    }
}

void shop_tensou_watch(Task *task, ObjSolid *obj)
{
    ShopDepartureWork *L = SHOP_DEPARTURE_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("tensou_watch\n"));

            if ((*flag_test)(SAVE_FLAG_TRANSFER_START)) {
                (*flag_clear)(SAVE_FLAG_TRANSFER_START);
                L->step++;
            }
            break;

        case 1:
            g_sys->event_input_locked = 0;
            L->walk_done = 0;
            (*flag_clear_temp)(2);
            (*ocs_player_set_abs)(g_pl_1, 0x6C, &L->walk_done);
            L->timer = 180;
            L->step++;
            break;

        case 2:
            if (L->walk_done || --L->timer == 0) {
                PRINTF(("GET_ON\n"));
                (*ene_talk_lock_input)();
                task->Eflags_04 |= ENE_FLAG_ANIMATE;
                (*ene_util_set_anim)(task, 0, 0.01f, 0);
                L->step++;
            }
            break;

        case 3:
            if (obj->ani_fg & ANI_FG_END) {
                task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
                g_pl_1_sld->hidden = 1;
                (*flag_set_temp)(0);
                L->timer = 15;
                L->step++;
            }
            break;

        case 4:
            if (L->timer--) {
                break;
            }

            L->timer = 150;
            (*SdSet)(0x23D);
            L->step++;
            break;

        case 5:
            obj->ry = (obj->ry + (unsigned short)(*sqrtf)((150 - L->timer) * 24)) & 0x3FF;

            if (L->timer == 30) {
                (*SdSet)(0x108);
                L->fade = (*fade_start_color)(task, 255, 255, 255, 30);
            }

            if (L->timer == 60) {
                task->Evy = 0.2f;
            }
            if (L->timer-- == 0) {
                L->step++;
            }
            break;

        case 6:
            g_pl_1_sld->hidden = 0;

            if ((*flag_test)(SAVE_FLAG_KORYUTA_FREED)) {
                (*flag_set)(SAVE_FLAG_TRANSFER_ARRIVING);
                (*warp_to_world_map)();
            } else {
                (*stage_setup_set_start_pos)(0x155, 0x21, 0x3D4, -0x634, 0, 0);
            }

            (*ene_talk_unlock_input)();
            L->step++;
            break;

        case 7:
            break;
    }
}

void shop_tensouki_arrival(Task *task, ObjSolid *obj)
{
    ShopDepartureWork *L = SHOP_DEPARTURE_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF(("arrival demo\n"));
            L->timer = 0;
            g_pl_1_sld->hidden = 0;
            g_pl_1_sld->tx = 0.0f;
            g_pl_1_sld->ty = -40.0f;
            g_pl_1_sld->tz = -90.0f;

            (*flag_clear_temp)(1);
            g_ene_mgr.limits[0] = 35;
            L->step++;
            break;

        case 1:
            if (L->timer++ <= 64) {
                if (!(L->timer % 6)) {
                    shop_tensouki_puff_ring(task, obj->tx, -55.0f, obj->tz);
                }
            } else {
                PRINTF(("player disp\n"));
                L->step++;
            }

            if (L->timer == 40) {
                PRINTF(("arrival demo2\n"));
                (*ene_util_set_anim)(task, 0, 0.01f, 0);
            }
            break;

        case 2:
            PRINTF(("ocs set\n"));
            L->walk_done = 0;
            g_ocs_record_btn_mode = OCS_BTN_PLAY;
            (*ocs_player_set_abs)(g_pl_1, 0x6D, &L->walk_done);
            L->step++;
            break;

        case 3:
            if (L->walk_done) {
                PRINTF(("ocs end?\n"));
                L->timer = 30;
                L->step++;
            }
            break;

        case 4:
            if (L->timer--) {
                break;
            }

            PRINTF(("tensouki: 受け付け嬢と会話\n"));
            (*flag_set_temp)(1);
            L->step++;
            break;

        case 5:
            PRINTF(("tensouki: 到着後デモ終了しました\n"));
            (*flag_clear)(SAVE_FLAG_TRANSFER_ARRIVING);
            (*tsk_chg)(shop_tensouki_init);
            break;
    }
}

void shop_sound_spot(Task *task, ObjSolid *obj)
{
    (*SdSet)(task->Esound_spot_sound);
    (*tsk_kill_self_and_children)();
}

void shop_glass_init(Task *task, ObjSolid *obj)
{
    PRINTF(("店内透明\n"));
    task->Etype2 = 1021;
    (*ene_util_set_model)(task, task->Eglass_prop_arg);
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 100, 0, 0, 0) | ANIME_GLIST_COPY);
    obj->header.pri = 7;
    (*tsk_chg)(tsk_nop);
}

void shop_nop(void) {}

void shop_tensouki_puff_ring(Task *task, float x, float y, float z)
{
    int i;
    Task *puff;
    ObjSolid *node;
    float roll;

    for (i = 0; i < 8; i++) {
        puff = (*ene_util_create_child)(task, shop_white_puff_init, ENE_CATEGORY_EFFECT);
        if (puff == NULL) {
            return;
        }

        puff->wave.wave_no = WAVE_SHOP_TLB;
        puff->wave.data = (*wave_uty_get_addr)(WAVE_SHOP_TLB);
        node = (ObjSolid *)puff->obj_head;
        roll = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, roll / 10.0 + 0.5);

        node->tx = (*trig_cos)(i * 0x80) * 10.0 + x;
        node->ty = y;
        node->tz = (*trig_sin)(i * 0x80) * 10.0 + z;

        puff->Evx = (*trig_cos)(i * 0x80) * 3.0;
        puff->Evz = (*trig_sin)(i * 0x80) * 3.0;
    }
}

void shop_nop_2(void) {}

void shop_puff_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB4, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    (*tsk_chg)(shop_puff_appear);
}

void shop_puff_appear(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_range)(0x105, g_cam_main_cam, obj, 400.0f);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Epuff_alpha = 252;

    (*ene_util_set_model)(task, 3);
    (*ene_util_face_cam)(task);
    (*ocs_player_tex_anim_set)(task, 0, 1.5f, 0);
    (*tsk_chg)(shop_puff_fade);
}

void shop_puff_fade(Task *task, ObjSolid *obj)
{
    task->Epuff_alpha -= 4;
    (*ene_util_env_color_dl)(task, task->Epuff_alpha, 0, 0, 0);

    if (task->Epuff_alpha == 0 || obj->ty < -100.0f) {
        (*tsk_kill_self_and_children)();
    }
}

void shop_nop_3(void) {}

void shop_puff_grow_appear(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Epuff_alpha = 248;
    task->Epuff_scale = 1.0f;

    (*ene_util_set_model)(task, 6);
    (*ene_util_face_cam)(task);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*tsk_chg)(shop_puff_grow_fade);
}

void shop_puff_grow_fade(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Evy = 0.0f;
    }
    if (task->Epuff_scale > 0.0f) {
        task->Epuff_scale += 0.0004;
    }

    (*ene_util_scale_by)(task, task->Epuff_scale);
    task->Epuff_alpha -= 8;
    (*ene_util_env_color_dl)(task, task->Epuff_alpha, 0, 0, 0);

    if (task->Epuff_alpha == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void shop_white_puff_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB4, 0xFA, 0xFA, 0xFA)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    (*tsk_chg)(shop_white_puff_appear);
}

void shop_white_puff_appear(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Epuff_alpha = 240;

    (*ene_util_set_model)(task, 6);
    (*ene_util_face_cam)(task);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_scale_by)(task, 1.2f);
    (*tsk_chg)(shop_white_puff_fade);
}

void shop_white_puff_fade(Task *task, ObjSolid *obj)
{
    task->Epuff_alpha -= 16;
    (*ene_util_env_color_dl)(task, task->Epuff_alpha, 0xFA, 0xFA, 0xFA);
    (*ene_util_scale_by)(task, 1.1f);

    if (task->Epuff_alpha == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void shop_stand_idle(Task *task, ObjSolid *obj) {}

void shop_stand_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    (*ene_util_set_parts_model)(task, task->Estand_anim);
    obj->sz = obj->sy = obj->sx = 0.1f;
    (*tsk_chg)(tsk_nop);
}
