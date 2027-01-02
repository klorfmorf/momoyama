/*
 * Author: Kenya Maeda (likely)
 */

#include "enemy_tlb/daruma.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/daruma/daruma.h"

void Daruma_wait_pl(Task *task, ObjSolid *obj)
{
    PRINTF(("ダルマーニョ待機中\n"));

    if ((*flag_test)(SAVE_FLAG_DARUMA_GONE)) {
        g_ene_mgr.lift_lock = 1;
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    if (task->Eplayer->ty > 50.0f) {
#else
    if (task->Eplayer->ty > 50.0f && task->Eplayer->tz <= 28.0f && task->Eplayer->tz >= -38.0f
        && task->Eplayer->tx <= -143.0f) {
#endif

        (*ene_talk_lock_input)();
        task->Edaruma_walk_done = 0;
        task->Edaruma_walk = (*ocs_player_set_abs)(g_pl_1, 4, &task->Edaruma_walk_done);
        (*tsk_chg)(Daruma_entry);
    }
}

void Daruma_entry(Task *task, ObjSolid *obj)
{
    if (task->Edaruma_walk_done && !(task->Eplayer->ty < 180.0f)) {
        PRINTF(("ゆけっ！ダルマーニョ\n"));
        (*flag_set)(SAVE_FLAG_DARUMA_ENTRY);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
        task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
        task->Egravity = 0;

        obj->sx = obj->sy = obj->sz = 0.1f;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0) | ANIME_GLIST_COPY);
        (*tsk_chg_after_for)(task, Daruma_after);
        (*ene_util_set_anim)(task, 18, 0.25f, 2);

        task->Edaruma_core = (*ene_util_create_child)(task, Daruma_core_start, ENE_CATEGORY_CHILD);
        if (task->Edaruma_core != NULL) {
            task->Edaruma_core->wave.wave_no = WAVE_DARUMA_TLB;
            task->Edaruma_core->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
            task->Edaruma_core->Ecore_body = task;
        }

        (*ene_util_set_hit_cylinder)(task, 150, 300, 230);
        (*tsk_chg)(Daruma_born1);
    }
}

void Daruma_born1(Task *task, ObjSolid *obj)
{
    obj->ty = 287.0f;
    task->Edaruma_speed = 30.0f;
    (*ene_util_set_anim)(task, 18, 0.25f, 2);
    (*ene_util_set_hit_model)(task, 19);
    task->Edaruma_alpha = 0xFF;
    (*tsk_chg)(Daruma_born2);
}

void Daruma_born2(Task *task, ObjSolid *obj)
{
    unsigned short phase;

    if ((*flag_test)(SAVE_FLAG_DARUMA_STOP_ROCKING)) {
        phase = (g_ene_mgr.frame * 16) & 0x3FF;

        if (task->Edaruma_speed > 0.2) {
            task->Edaruma_speed -= 0.2;
            obj->rz = ((int)(task->Edaruma_speed * (*trig_cos)(phase)) + 0x400) & 0x3FF;
            PRINTF(("born2: 揺れ度 sld->rz %x\n", obj->rz));
        } else {
            obj->rz = 0;
            PRINTF(("born2: 揺れ度 sld->rz %x\n", obj->rz));
            (*SdSet)(0x236);
            (*flag_clear)(SAVE_FLAG_DARUMA_STOP_ROCKING);
            (*tsk_chg)(Daruma_born3);
        }
    }
}

void Daruma_born3(Task *task, ObjSolid *obj)
{
    int alpha;

    if ((alpha = (task->Edaruma_alpha -= 4)) < 0xFF) {
        PRINTF(("born3: 赤さ ENV_COL %x\n", alpha));
        (*ene_move_tint_dl)(task, alpha, 0xFF, 0, 0);
    } else {
        task->Edaruma_alpha = 0;
        PRINTF(("born3: 赤さ ENV_COL %x\n", task->Edaruma_alpha));
        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0, 0);
        task->Edaruma_speed = 12.0f;
        (*sd_location_play_solid_yaw_range)(0x2A1, g_cam_main_cam, obj, 1200.0f);
        (*flag_set)(SAVE_FLAG_DARUMA_TURNED_RED);
        (*tsk_chg)(Daruma_henkei1);
    }
}

void Daruma_henkei1(Task *task, ObjSolid *obj)
{
    obj->ty += task->Edaruma_speed -= 0.8;
    PRINTF(("henkei1: 高さ (sld->ty - YUKA) %f\n", obj->ty - 310.0f));

    if (task->Edaruma_speed <= 0.0f) {
        task->Edaruma_spin = 0x80;
        obj->ani_fg &= ~ANI_FG_END;
        (*tsk_chg)(Daruma_henkei2);
    }
}

void Daruma_henkei2(Task *task, ObjSolid *obj)
{
    if (!(obj->ani_fg & ANI_FG_END)) {
        PRINTF(("henkei2: 変形中\n"));

        if (task->Edaruma_spin - 4 >= 5) {
            task->Edaruma_spin -= 4;
        }

        obj->ry = (task->Edaruma_spin + obj->ry) & 0x3FF;

        if (g_ene_mgr.frame & 1) {
            task->Edaruma_core->Eshadow_size++;
            PRINTF(("henkei2: 影の半径 (CORE_D->Ekind_kake_r) %d\n",
                    task->Edaruma_core->Eshadow_size));
        }
    } else {
        obj->ry += task->Edaruma_spin;
        PRINTF(("henkei2: 高さ (sld->ty - YUKA) %f\n", obj->ty - 310.0f));

        if (obj->ry >= 0x180) {
            obj->ry = 0x180;
            (*ene_util_set_anim)(task, 16, 0.5f, 4);
            (*ene_util_set_hit_model)(task, 17);
            (*flag_set)(SAVE_FLAG_DARUMA_CHANGED);
            (*tsk_chg)(Daruma_henkei3);
        }
    }
}

void Daruma_henkei3(Task *task, ObjSolid *obj)
{
    if (obj->time >= 7.0f && obj->time < 8.0f) {
        obj->ani_fg = ANI_FG_END;
    }

    obj->ty += task->Edaruma_speed -= 0.8;
    PRINTF(("henkei3: 高さ (sld->ty - YUKA) %f\n", obj->ty - 310.0f));

    if (obj->ty < 310.0f) {
        obj->ty = 310.0f;
        obj->ani_fg &= ~ANI_FG_END;
        obj->time = 8.0f;
        task->Etimer = 0;
        (*sd_location_play_solid_yaw_range)(0x2A2, g_cam_main_cam, obj, 1200.0f);
        (*tsk_chg_run)(Daruma_henkei_land);
    }
}

void Daruma_henkei_land(Task *task, ObjSolid *obj)
{
    if (obj->time >= 12.0f) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        obj->ani_tm = 0x20;
    }

    if (obj->ani_fg & ANI_FG_END) {
        if (task->Etimer++ < 15) {
            return;
        }

        task->Etimer = 0;
        (*flag_set)(SAVE_FLAG_DARUMA_CHANGE_LANDED);
        (*tsk_chg)(Daruma_henkei_sound);
    }
}

void Daruma_henkei_sound(Task *task, ObjSolid *obj)
{
    if (task->Etimer++ < 10) {
        return;
    }

    task->Etimer = 0;
    (*SdSet)(0x274);
    (*tsk_chg)(Daruma_white_in);
}

void Daruma_white_in(Task *task, ObjSolid *obj)
{
    if (task->Edaruma_alpha + 0x30 < 0xFF) {
        task->Edaruma_alpha += 0x30;
        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
    } else {
        task->Edaruma_alpha = 0xFF;
        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
        (*tsk_chg)(Daruma_white_out);
    }
}

void Daruma_white_out(Task *task, ObjSolid *obj)
{
    if (task->Edaruma_alpha - 0x20 > 0) {
        task->Edaruma_alpha -= 0x20;
        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
    } else {
        task->Edaruma_alpha = 0;
        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
        task->Edaruma_attack = 0;
        DARUMA_FLAGS |= 1;
        (*tsk_chg)(Daruma_stand);
    }
}

void Daruma_stand(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*ene_util_set_hit_model)(task, 1);
        task->Etimer = 0;

        if (DARUMA_FLAGS & 8) {
            DARUMA_FLAGS |= 0x10;
        }

        (*tsk_chg)(Daruma_stand_wait);
    }
}

void Daruma_stand_wait(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->ani_fg & ANI_FG_LOOPED) {
            task->Etimer++;
        }

        if (task->Etimer == 2) {
            task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 0, 0.25f, 4);
            (*tsk_chg)(Daruma_choose_attack);
        }
    }
}

void Daruma_choose_attack(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;

        if (task->Edaruma_attack++ >= 4) {
            task->Edaruma_attack = 1;
        }

        switch (task->Edaruma_attack) {
            case 1:
                (*tsk_chg)(Daruma_jump1);
                break;

            case 3:
#if defined(JAPAN_0) || defined(JAPAN_1)
                if ((*ene_move_is_pl_within)(task, 60.0f)) {
#else
                if ((*ene_move_is_pl_within)(task, 80.0f)) {
#endif

                    (*tsk_chg)(Daruma_stab_start);
                } else {
                    (*tsk_chg)(Daruma_attack_B1);
                }
                break;

            case 2:
                task->Edaruma_thrown = 0;
                (*tsk_chg)(Daruma_bom00);
                break;
        }
    }
}

void Daruma_jump1(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && !(*ene_util_turn_to_pl)(task, 16)) {
        PRINTF(("jump1: ダルマーニョ座標 %f, %f\n", obj->tx, obj->tz));
        PRINTF(("jump1: 補正後座標 %f, %f\n", obj->tx, obj->tz));
        PRINTF(("jump1: プレイヤー座標 %f, %f\n", task->Eplayer->tx, task->Eplayer->tz));
        dz = task->Eplayer->tz - obj->tz;

        dx = task->Eplayer->tx - obj->tx;
        task->Edaruma_dist = (*_nsqrtf)(dz * dz + dx * dx) - 50.0f;
        PRINTF(("jump1: DIST %f\n", task->Edaruma_dist + 50.0f));
        PRINTF(("jump1: 補正後 %f\n", task->Edaruma_dist));
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;

        (*ene_util_set_anim)(task, 16, 0.5f, 4);
        (*ene_util_set_hit_model)(task, 17);
        (*tsk_chg)(Daruma_jump2);
    }
}

void Daruma_jump2(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time >= 8.0f) {
            return;
        }

        task->Edaruma_speed = 15.0f;
        DARUMA_JUMP_FRAMES = task->Edaruma_speed;
        (*ene_move_at_angle)(
            task, obj->ry, task->Edaruma_dist / ((int)(task->Edaruma_speed / 0.8 * 2 + 0.99)) / 2);

        PRINTF(("DIST %f, JMP_KOMA %d, DIST/KOMA %f\n", task->Edaruma_dist,
                (int)(task->Edaruma_speed / 0.8 * 2 + 0.99),
                task->Edaruma_dist / (int)(task->Edaruma_speed / 0.8 * 2 + 0.99)));
        obj->ani_tm = 0x100;
        obj->ty += task->Edaruma_speed -= 0.8;

        (*sd_location_play_solid_yaw_range)(0x2A1, g_cam_main_cam, obj, 1200.0f);
        (*tsk_chg)(Daruma_jump3);
    }
}

void Daruma_jump3(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        obj->ty += task->Edaruma_speed -= 0.8;

        if (task->Edaruma_speed < 0.0f) {
            task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 16, 0.5f, 4);
            (*ene_util_set_hit_model)(task, 17);
            (*tsk_chg)(Daruma_jump4);
        }
    }
}

void Daruma_jump4(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time >= 6.0f && obj->time < 7.0f) {
            obj->ani_fg = ANI_FG_END;
        }

        obj->ty += task->Edaruma_speed -= 0.8;

        if (obj->ty < 310.0f) {
            PRINTF(("jump4: 着地開始\n"));
            obj->ty = 310.0f;
            obj->ani_fg &= ~ANI_FG_END;
            obj->time = 7.0f;
            task->Evx = task->Evy = task->Evz = 0.0f;
            (*sd_location_play_solid_yaw_range)(0x2A2, g_cam_main_cam, obj, 1200.0f);

            if (DARUMA_FLAGS & 8) {
                DARUMA_FLAGS |= 0x80;
            }

            (*tsk_chg_run)(Daruma_jump5);
        }
    }
}

void Daruma_jump5(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time == 12.0f) {
            task->Evx = task->Evy = task->Evz = 0.0f;
            PRINTF(("jump5: 着地完了\n"));
            (*flag_set)(SAVE_FLAG_DARUMA_LANDED);
            obj->ani_tm = 0x20;
        }

        if (obj->ani_fg & ANI_FG_END) {
            (*tsk_chg)(Daruma_jump_recover);
        }
    }
}

void Daruma_jump_recover(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        (*ene_util_set_anim)(task, 10, 0.25f, 4);
        (*ene_util_set_hit_model)(task, 11);
        (*tsk_chg)(Daruma_jump_end);
    }
}

void daruma_nop(void) {}

void Daruma_jump_end(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (!(obj->ani_fg & ANI_FG_END)) {
            if (obj->time == 16.0) {
                (*sd_location_play_solid_yaw_range)(0x164, g_cam_main_cam, obj, 1200.0f);
            }
        } else {
            (*tsk_chg)(Daruma_stand);
        }
    }
}

void Daruma_attack_B1(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && !(*ene_util_turn_to_pl)(task, 16)) {
        task->Edaruma_speed = 10.0f;
        dz = task->Eplayer->tz - obj->tz;
        dx = task->Eplayer->tx - obj->tx;
        task->Edaruma_dist = (*_nsqrtf)(dz * dz + dx * dx) - 55.0f;
        PRINTF(("attack_B1: プレイヤー座標 %f, %f  距離 %f\n", task->Eplayer->tx, task->Eplayer->tz,
                task->Edaruma_dist + 55.0f));
        PRINTF(("attack_B1: 補正後距離 %f\n", task->Edaruma_dist));
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;

        (*ene_util_set_anim)(task, 16, 0.5f, 4);
        (*ene_util_set_hit_model)(task, 17);
        (*tsk_chg)(Daruma_attack_B2);
    }
}

void Daruma_attack_B2(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time >= 8.0f) {
            return;
        }

        DARUMA_JUMP_FRAMES = task->Edaruma_speed;
        (*ene_move_at_angle)(
            task, obj->ry, task->Edaruma_dist / ((int)(task->Edaruma_speed / 0.8 * 2 + 0.99)) / 2);
        PRINTF(("DIST %f, JMP_KOMA %d, DIST/KOMA %f\n", task->Edaruma_dist,
                (int)(task->Edaruma_speed / 0.8 * 2 + 0.99),
                task->Edaruma_dist / (int)(task->Edaruma_speed / 0.8 * 2 + 0.99)));
        obj->ani_tm = 0x100;
        obj->ty += task->Edaruma_speed -= 0.8;
        (*sd_location_play_solid_yaw_range)(0x2A1, g_cam_main_cam, obj, 1200.0f);

        if (DARUMA_FLAGS & 8) {
            DARUMA_FLAGS |= 0x40;
        }

        (*tsk_chg)(Daruma_attack_B3);
    }
}

void Daruma_attack_B3(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        obj->ty += task->Edaruma_speed -= 0.8;

        if (task->Edaruma_speed < 0.0f) {
            task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 12, 0.5f, 4);
            (*ene_util_set_hit_model)(task, 12);
            (*tsk_chg)(Daruma_attack_B4);
        }
    }
}

void Daruma_attack_B4(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        obj->ty += task->Edaruma_speed -= 0.8;

        if (obj->ty < 310.0f) {
            (*flag_set)(SAVE_FLAG_DARUMA_LANDED);
            (*sd_location_play_solid_yaw_range)(0x2A2, g_cam_main_cam, obj, 1200.0f);
            obj->ty = 310.0f;
            task->Evx = task->Evy = task->Evz = 0.0f;
            (*ene_util_set_anim)(task, 6, 0.25f, 4);
            (*ene_util_set_hit_model)(task, 7);
            (*tsk_chg)(Daruma_attack_B_recover);
        }
    }
}

void Daruma_attack_B_recover(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)) {
        (*ene_util_set_anim)(task, 8, 0.25f, 4);
        (*ene_util_set_hit_model)(task, 9);
        (*tsk_chg)(Daruma_attack_B_end);
    }
}

void Daruma_attack_B_end(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)) {
        (*tsk_chg)(Daruma_stand);
    }
}

void Daruma_stab_start(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;

        if (DARUMA_FLAGS & 8) {
            DARUMA_FLAGS |= 0x40;
        }

        (*ene_util_set_anim)(task, 8, 0.25f, 4);
        (*ene_util_set_hit_model)(task, 9);
        (*tsk_chg)(Daruma_stab_windup);
    }
}

void Daruma_stab_windup(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time > 4.0f) {
            return;
        }

        obj->ani_tm = 0;

        if ((*ene_util_turn_to_pl)(task, 16) == 0) {
            obj->ani_tm = 0x40;
            (*sd_location_play_solid_yaw_range)(0x271, g_cam_main_cam, obj, 1200.0f);
            (*tsk_chg)(Daruma_stab_1);
        }
    }
}

void Daruma_stab_1(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time > 1.0f) {
            obj->ry += 8;
        } else {
            obj->ani_tm /= 2;

            if (obj->ani_tm == 0) {
                task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
                (*ene_util_set_anim)(task, 8, 0.125f, 4);
                (*tsk_chg)(Daruma_stab_1_back);
            }
        }
    }
}

void Daruma_stab_1_back(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time < 4.0) {
            if (obj->time > 1.0) {
                obj->ry -= 4;
            }
        } else {
            task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 8, 0.25f, 4);
            obj->time = 4.0f;
            (*sd_location_play_solid_yaw_range)(0x271, g_cam_main_cam, obj, 1200.0f);
            (*tsk_chg)(Daruma_stab_2);
        }
    }
}

void Daruma_stab_2(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (!(obj->ani_fg & ANI_FG_END)) {
            if (obj->time > 1.0 && obj->time < 4.0) {
                obj->ry -= 8;
            }
        } else {
            obj->ani_tm /= 2;

            if (obj->ani_tm == 0) {
                task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
                (*ene_util_set_anim)(task, 8, 0.125f, 4);
                (*tsk_chg)(Daruma_stab_2_back);
            }
        }
    }
}

void Daruma_stab_2_back(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (!(obj->ani_fg & ANI_FG_END)) {
            if (obj->time > 1.0 && obj->time < 4.0) {
                obj->ry += 4;
            }
        } else {
            (*tsk_chg)(Daruma_stand);
        }
    }
}

void Daruma_bom00(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        task->Edaruma_target_x = -174 - (task->Eplayer->tx < -174.0f ? -1 : 1) * 100;
        task->Edaruma_target_z = -3 - (task->Eplayer->tz < -3.0f ? -1 : 1) * 100;
        dz = task->Edaruma_target_z - obj->tz;
        dx = task->Edaruma_target_x - obj->tx;
        task->Edaruma_dist = (*_nsqrtf)(dz * dz + dx * dx);
        PRINTF(("bom00: プレイヤー座標 %f, %f  距離 %f\n", task->Eplayer->tx, task->Eplayer->tz,
                task->Edaruma_dist));
        PRINTF(("bom00: 着地地点 %f, %f  距離 %f\n", task->Edaruma_target_x, task->Edaruma_target_z,
                task->Edaruma_dist));

        if ((*ene_move_is_pl_within)(task, 300.0f)) {
            task->Edaruma_target_x = obj->tx - task->Edaruma_target_x + obj->tx;
            task->Edaruma_target_z = obj->tz - task->Edaruma_target_z + obj->tz;
            (*tsk_chg_run)(Daruma_bom_turn);
        } else {
            (*tsk_chg_run)(Daruma_bom_throw_wait);
        }
    }
}

void Daruma_bom_turn(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)
        && !(*ene_util_turn_to_point)(task, task->Edaruma_target_x, obj->ty, task->Edaruma_target_z,
                                      16)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 16, 0.5f, 4);
        (*ene_util_set_hit_model)(task, 17);
        (*tsk_chg)(Daruma_bom01);
    }
}

void Daruma_bom01(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time >= 8.0f) {
            return;
        }

        task->Edaruma_speed = 10.0f;
        DARUMA_JUMP_FRAMES = task->Edaruma_speed;
        (*ene_move_at_angle)(task, (obj->ry + 0x200) & 0x3FF,
                             task->Edaruma_dist / ((int)(task->Edaruma_speed / 0.8 * 2 + 0.99))
                                 / 2);
        obj->ani_tm = 0x100;
        (*sd_location_play_solid_yaw_range)(0x2A1, g_cam_main_cam, obj, 1200.0f);
        (*tsk_chg)(Daruma_bom02);
    }
}

void Daruma_bom02(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        obj->ty += task->Edaruma_speed -= 0.8;

        if (task->Edaruma_speed < 0.0f) {
            task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
            (*ene_util_set_anim)(task, 16, 0.5f, 4);
            (*ene_util_set_hit_model)(task, 17);
            (*tsk_chg)(Daruma_bom03);
        }
    }
}

void Daruma_bom03(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time >= 6.0f && obj->time < 7.0f) {
            obj->ani_fg = ANI_FG_END;
        }

        obj->ty += task->Edaruma_speed -= 0.8;

        if (obj->ty < 310.0f) {
            obj->ty = 310.0f;
            obj->ani_fg &= ~ANI_FG_END;
            obj->time = 7.0f;
            task->Evx = task->Evy = task->Evz = 0.0f;
            (*sd_location_play_solid_yaw_range)(0x2A2, g_cam_main_cam, obj, 1200.0f);

            if (DARUMA_FLAGS & 8) {
                DARUMA_FLAGS |= 0x80;
            }

            (*tsk_chg_run)(Daruma_bom_land);
        }
    }
}

void Daruma_bom_land(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        if (obj->time == 10.0f) {
            (*flag_set)(SAVE_FLAG_DARUMA_LANDED);
        }

        if (obj->time >= 12.0f) {
            task->Evx = task->Evy = task->Evz = 0.0f;
            obj->ani_tm = 0x20;
        }

        if (obj->ani_fg & ANI_FG_END) {
            (*tsk_chg)(Daruma_bom_throw_wait);
        }
    }
}

void Daruma_bom_throw_wait(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)) {
        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*ene_util_set_hit_model)(task, 3);
        task->Etimer = 0;
        (*tsk_chg)(Daruma_bom_throw);
    }
}

void Daruma_bom_throw(Task *task, ObjSolid *obj)
{
    Task *ball;

    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)
        && !(*ene_util_turn_to_pl)(task, 16)) {
        if (task->Edaruma_thrown == 0 && task->Etimer++ < 10) {
            return;
        }

        (*sd_location_play_solid_yaw_range)(0x22D, g_cam_main_cam, obj, 1200.0f);
        ball = (*ene_move_bullet_create)(task, Daruma_tama1, ENE_CATEGORY_BULLET, -19.0f, 33.5f,
                                         50.0f, 0);
        if (ball != NULL) {
            ball->wave.wave_no = WAVE_DARUMA_TLB;
            ball->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
            ball->Etama_thrower = task;

#if defined(JAPAN_0) || defined(JAPAN_1)
            if ((*ene_util_rand)(16) == 0) {
#else
            if ((*ene_util_rand)(32) == 0) {
#endif

                ball->Etama_dud = 1;
            }
        }

        (*ene_util_set_anim)(task, 4, 0.5f, 4);
        (*ene_util_set_hit_model)(task, 5);

        if (++task->Edaruma_thrown < 3 && !ball->Etama_dud) {
            (*tsk_chg)(Daruma_bom_throw_wait);
        } else {
            task->Edaruma_thrown = 0;
            (*tsk_chg)(Daruma_bom_end);
        }
    }
}

void Daruma_bom_end(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN) && (obj->ani_fg & ANI_FG_END)) {
        (*tsk_chg)(Daruma_stand);
    }
}

void Daruma_tama1(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;
    float dist;
    Task *puff;
    ObjSolid *node;
    ObjSolid *player;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Etype2 = 204;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_move_two_color_dl)(task, 0xFF, 0xFF, 0xFF, 0xA0, 0, 0, 0xFF)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_model_scaled)(task, 21);

    task->hit_ref = -1;
    task->atk_radius = 6;
    task->atk_offset_y = 0;
    task->atk_offset_z = 0;

    obj->sx = obj->sy = obj->sz = 0.25f;
    player = task->Etama_thrower->Eplayer;
    dz = player->tz - obj->tz;
    dx = player->tx - obj->tx;
    dist = (*_nsqrtf)(dz * dz + dx * dx);
    task->Etama_target_x = (*trig_sin)(obj->ry) * dist + obj->tx;
    task->Etama_target_z = (*trig_cos)(obj->ry) * dist + obj->tz;
    PRINTF(("tama1: dist =%f, DIST_X =%f, DIST_Z =%f\n", dist, task->Etama_target_x,
            task->Etama_target_z));
    (*ene_util_face_cam)(task);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 4, 0);

    task->Etama_prev_x = obj->tx;
    task->Etama_prev_y = obj->ty;
    task->Etama_prev_z = obj->tz;

    if (task->Etama_dud) {
        (*tsk_chg)(Daruma_tama_dud);
        return;
    }

    puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        puff->wave.wave_no = WAVE_DARUMA_TLB;
        puff->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
        puff->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE;
        node = (ObjSolid *)puff->obj_head;
        node->ty -= 3.0f;
    }

    (*tsk_chg)(Daruma_tama_fly);
}

void Daruma_tama_fly(Task *task, ObjSolid *obj)
{
    Task *trail;
    ObjSolid *node;
    Task *burst;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    trail = (*ene_util_create_child)(task, Daruma_tama_eff0, ENE_CATEGORY_EFFECT);
    if (trail != NULL) {
        trail->wave.wave_no = WAVE_DARUMA_TLB;
        trail->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
        node = (ObjSolid *)trail->obj_head;
        node->tx = task->Etama_prev_x;
        node->ty = task->Etama_prev_y;
        node->tz = task->Etama_prev_z;
    }

    task->Etama_prev_x = obj->tx;
    task->Etama_prev_y = obj->ty;
    task->Etama_prev_z = obj->tz;

    if (!(*ene_move_to_point_xz)(task, task->Etama_target_x, task->Etama_target_z, 8.0f)
        || (*vram_is_inside)(obj->tx, obj->ty, obj->tz) || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 1200.0f);
        burst = (*ene_move_bullet_create)(task, Daruma_burst_start, ENE_CATEGORY_TOUCH, 0.0f, 0.0f,
                                          0.0f, 0);
        if (burst != NULL) {
            burst->wave.wave_no = WAVE_DARUMA_TLB;
            burst->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
            burst->Eburst_flags |= 0x80;
        }

        burst = (*ene_move_bullet_create)(task, Daruma_burst_start, ENE_CATEGORY_TOUCH, 0.0f, 0.0f,
                                          0.0f, 0);
        if (burst != NULL) {
            burst->wave.wave_no = WAVE_DARUMA_TLB;
            burst->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
            burst->Eburst_flags |= 0x100;
        }

        (*tsk_kill_self_and_children)();
    }
}

void Daruma_tama_dud(Task *task, ObjSolid *obj)
{
    Task *puff;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_move_to_point_xz)(task, task->Etama_target_x, task->Etama_target_z, 1.0f);
    obj->ty += task->Etama_speed -= 0.8;

    if (obj->ty < 312.0f) {
        obj->ty = 313.0f;
    }
    if (task->Etimer++ < 30) {
        return;
    }

    puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        (*ene_util_scale_by)(puff, 0.5f);
    }

    (*tsk_kill_self_and_children)();
}

void Daruma_tama_eff0(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 204;
    task->Etrail_alpha = 0x80;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_two_color_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF,
                                                                     0, 0, task->Etrail_alpha)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_model)(task, 21);
    obj->sx = obj->sy = obj->sz = 0.25f;
    (*ene_util_face_cam)(task);
    PRINTF(("Daruma_tama_eff0: 残像 %f, %f, %f\n", obj->tx, obj->ty, obj->tz));
    (*tsk_chg)(Daruma_tama_eff0_fade);
}

void Daruma_tama_eff0_fade(Task *task, ObjSolid *obj)
{
    if (task->Etrail_alpha - 16 > 0) {
        task->Etrail_alpha -= 16;
        (*ene_move_two_color_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, task->Etrail_alpha);
    } else {
        (*tsk_kill_self_and_children)();
    }
}

void Daruma_burst_start(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Etype2 = 126;
    obj->rx = obj->ry = obj->rz = 0;

    if (task->Eburst_flags & 0x20) {
        task->Eburst_alpha = 180;
        task->Etimer = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Eburst_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    } else if (task->Eburst_flags & 0x80 || task->Eburst_flags & 0x100) {
        task->Etimer = 60;
        task->Eburst_alpha = 180;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Eburst_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    } else {
        task->Etimer = 90;
        task->Eburst_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eburst_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    }

    (*ene_util_set_model)(task, 8);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_atk_sphere)(task, 900, 0, 0);
    obj->sx = obj->sy = obj->sz = 0.3f;

    if (task->Eburst_flags & 0x100) {
        obj->rx = 0x200;
    }

    (*tsk_chg)(Daruma_burst);
}

void Daruma_burst(Task *task, ObjSolid *obj)
{
    int alpha;

    if ((task->Eburst_flags & 0x80) || (task->Eburst_flags & 0x100)) {
        task->Eburst_alpha -= 3;
    } else {
        task->Eburst_alpha--;
    }

    alpha = task->Eburst_alpha;
    if (alpha <= 0) {
        task->Eburst_alpha = 1;
        alpha = task->Eburst_alpha;
    }

    if (task->Eburst_flags & 0x80) {
        (*ene_move_dither_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.002;
        obj->ry = (obj->ry - 0x20) & 0x3FF;
        obj->sy += 0.002;
        obj->sz += 0.002;
    } else if (task->Eburst_flags & 0x100) {
        (*ene_move_dither_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.002;
        obj->ry = (obj->ry + 0x20) & 0x3FF;
        obj->sy += 0.002;
        obj->sz += 0.002;
    } else if (task->Eburst_flags & 0x20) {
        (*ene_move_dither_dl)(task, alpha / 2, 0, 0, 0);
        obj->sx += 0.004;
        obj->ry = (obj->ry + 0x20) & 0x3FF;
        obj->sy += 0.004;
        obj->sz += 0.004;
    } else {
        (*ene_util_env_color_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.005;
        obj->ry = (obj->ry - 0x20) & 0x3FF;
        obj->sy += 0.005;
        obj->sz += 0.005;
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void Daruma_dead_start(Task *task, ObjSolid *obj)
{
    obj->ani_tm -= 4;

    if (task->Etimer++ < 10) {
        return;
    }

    task->Etimer = 0;
    PRINTF(("ダルマーニョ死亡タスク\n"));
    (*flag_set)(SAVE_FLAG_DARUMA_DEAD);
    task->Etype2 = 204;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*tsk_chg)(Daruma_dead_debris);
}

void Daruma_dead_debris(Task *task, ObjSolid *obj)
{
    Task *child;
    ObjSolid *node;

    if (obj->ani_tm != 0) {
        obj->ani_tm -= 2;
    }

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 10) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            child = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (child != NULL) {
                PRINTF(("ぼかーん\n"));
                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                node = (ObjSolid *)child->obj_head;
                node->tx =
                    (*trig_sin)((g_ene_mgr.boss_ry + 0x200) & 0x3FF) * 20.0f + g_ene_mgr.boss_x;
                node->tz =
                    (*trig_cos)((g_ene_mgr.boss_ry + 0x200) & 0x3FF) * 20.0f + g_ene_mgr.boss_z;
                node->sx = node->sy = node->sz = 1.5f;
            }
        } else {
            child =
                (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
            if (child != NULL) {
                PRINTF(("ぼこーん\n"));
                (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
                node = (ObjSolid *)child->obj_head;
                node->tx =
                    (*trig_sin)((g_ene_mgr.boss_ry + 0x200) & 0x3FF) * 20.0f + g_ene_mgr.boss_x;
                node->tz =
                    (*trig_cos)((g_ene_mgr.boss_ry + 0x200) & 0x3FF) * 20.0f + g_ene_mgr.boss_z;
                node->sx = node->sy = node->sz = 1.5f;
            }
        }
    }

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 7) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            if ((*ene_util_rand)(100) > 50) {
                child =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (child != NULL) {
                    PRINTF(("ばかーん\n"));
                    (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                    node = (ObjSolid *)child->obj_head;
                    node->sx = node->sy = node->sz = 0.5f;
                    node->tx = 26.0f;
                    node->ty = -70.0f;
                    node->tz = 15.0f;
                }
            } else {
                child = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (child != NULL) {
                    PRINTF(("びきーん\n"));
                    (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
                    node = (ObjSolid *)child->obj_head;
                    node->sx = node->sy = node->sz = 0.5f;
                    node->tx = 26.0f;
                    node->ty = -70.0f;
                    node->tz = 15.0f;
                }
            }
        } else {
            if ((*ene_util_rand)(100) > 50) {
                child =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (child != NULL) {
                    PRINTF(("いやーん\n"));
                    (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                    node = (ObjSolid *)child->obj_head;
                    node->sx = node->sy = node->sz = 0.5f;
                    node->tx = 70.0f;
                    node->tz = 70.0f;
                    node->ty = -40.0f;
                }
            } else {
                child = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (child != NULL) {
                    PRINTF(("だめーん\n"));
                    (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
                    node = (ObjSolid *)child->obj_head;
                    node->sx = node->sy = node->sz = 0.5f;
                    node->tx = 70.0f;
                    node->tz = 70.0f;
                    node->ty = -40.0f;
                }
            }
        }
    }

    if (task->Etimer++ < 120) {
        return;
    }

    task->Etimer = 0;
    (*SdSet)(0x10A);
    (*tsk_chg)(Daruma_dead_flash);
}

void Daruma_dead_flash(Task *task, ObjSolid *obj)
{
    (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
    (*SdSet)(SD_FADE_OUT_FAST);
    task->Etimer = 0;
    (*tsk_chg)(Daruma_dead_erase);
}

void Daruma_dead_erase(Task *task, ObjSolid *obj)
{
    if (task->Etimer++ == 25) {
        (*SdSet)(0x181);
    }

    if (!(*ene_util_2_fade_out_by)(task, 4)) {
        PRINTF(("ダルマ抹消します。\n"));
        task->Eflags_04 = 0;
        (*ene_util_shadow_hide)(&(*(task->Edaruma_core)));
        DARUMA_FLAGS &= ~2;
        DARUMA_FLAGS |= 0x1000;
        (*flag_set)(SAVE_FLAG_DARUMA_GONE);
        (*tsk_chg)(Daruma_dead04);
    }
}

void Daruma_dead04(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 20)) {
        PRINTF(("dead04: D->Estatus1 %x\n", task->Eflags_04));
        PRINTF(("Daruma_dead04: pl1D->Pmuki %x, EP->ry %x\n", g_pl_1->Pangle, task->Eplayer->ry));
        (*tsk_chg)(Daruma_dead_idle);
    }
}

void Daruma_dead_idle(Task *task, ObjSolid *obj) {}

void Daruma_after(Task *task, ObjSolid *obj)
{
    Task *hit_by = task->hit_by;

    if ((*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        g_ene_mgr.flags |= ENE_MGR_STOPPED;
        (*ene_util_update_hidden)(task);
    } else if (task->obj_head != NULL) {
        g_ene_mgr.flags &= ~ENE_MGR_STOPPED;

        if (task->Evx + obj->tx < -404.0f || task->Evx + obj->tx > 56.0f) {
            task->Evx = 0.0f;
        }
        if (task->Evz + obj->tz < -233.0f || task->Evz + obj->tz > 227.0f) {
            task->Evz = 0.0f;
        }

        (*ene_util_update)(task);
    }

    if (DARUMA_FLAGS & 0x1000) {
        PRINTF(("Daruma_after: もういません\n"));
        return;
    }

    if (task->Eflags_0c & ENE_STATE_HIT) {
        PRINTF(("Daruma_after: ダメージ！\n"));

        if (hit_by->hit_kind == HIT_KIND_PL_KOBAN) {
            PRINTF(("Daruma_after: 音ならす！\n"));
            (*sd_location_play_solid_yaw_range)(0x23B, g_cam_main_cam, obj, 1200.0f);
        }

        task->Eflags_0c &= ~ENE_STATE_HIT;
    }

    if (DARUMA_FLAGS & 2) {
        PRINTF(("Daruma_after: 死にます\n"));
        task->Eflags_04 &= ~ENE_FLAG_ATK;

        if ((DARUMA_FLAGS & 0x10) || (DARUMA_FLAGS & 0x20) || (DARUMA_FLAGS & 0x40)
            || (DARUMA_FLAGS & 0x80)) {
            if (task->Edaruma_alpha + 8 < 0xFF) {
                task->Edaruma_alpha += 8;
                PRINTF(("Daruma_after: 透け戻し中 %x\n", task->Edaruma_alpha));
            } else {
                task->Edaruma_alpha = 0xFF;
                DARUMA_FLAGS &= ~0xF0;
            }

            (*ene_move_fade_lit_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
        } else {
            PRINTF(("Daruma_after: 透けてないスキに心臓を消します\n"));
            task->Edaruma_core->Eflags_04 = 0;
        }

        if (DARUMA_FLAGS & 0x100) {
            PRINTF(("Daruma_after: キラッを戻します\n"));

            if (task->Edaruma_alpha - 16 > 0) {
                task->Edaruma_alpha -= 16;
            } else {
                task->Edaruma_alpha = 0;
                DARUMA_FLAGS &= ~0x100;
            }

            (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
        }

        return;
    }

    if (g_pl_1->hit_kind == HIT_KIND_PL_CAMERA && (DARUMA_FLAGS & 1) && !(DARUMA_FLAGS & 8)) {
        task->Edaruma_alpha = 0x130;
        DARUMA_FLAGS |= 4;
        DARUMA_FLAGS |= 8;
        (*flag_set)(SAVE_FLAG_DARUMA_CORE_SEEN);
        (*sd_location_play_solid_yaw_range)(0x2A4, g_cam_main_cam, obj, 1200.0f);
    }

    if (DARUMA_FLAGS & 4) {
        task->Eflags_04 &= ~ENE_FLAG_ATK;
        task->Eflags_04 &= ~ENE_FLAG_HITTABLE;
        task->Eflags_04 &= ~ENE_FLAG_NO_DMG;

        if (task->Edaruma_alpha - 4 > 0x90) {
            task->Edaruma_alpha -= 4;
        } else {
            task->Edaruma_alpha = 0x90;
            DARUMA_FLAGS &= ~4;
            DARUMA_FLAGS |= 0x20;
        }

        if (task->Edaruma_alpha >= 0x100) {
            (*ene_move_fade_lit_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            (*ene_move_fade_lit_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
        }
    }

    if (DARUMA_FLAGS & 0x10) {
        task->Eflags_04 &= ~ENE_FLAG_ATK;
        task->Eflags_04 &= ~ENE_FLAG_HITTABLE;
        task->Eflags_04 &= ~ENE_FLAG_NO_DMG;

        if (task->Edaruma_alpha < 0x90 || task->Edaruma_alpha >= 0x100) {
            task->Edaruma_alpha = 0xFF;
        }

        if (task->Edaruma_alpha - 4 > 0x90) {
            task->Edaruma_alpha -= 4;
        } else {
            task->Edaruma_alpha = 0x90;
            DARUMA_FLAGS &= ~0x10;
            DARUMA_FLAGS |= 0x20;
        }

        (*ene_move_fade_lit_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
    }

    if (DARUMA_FLAGS & (0x40 | 0x80)) {
        DARUMA_FLAGS &= ~0x20;

        if (task->Edaruma_alpha < 0x90 || task->Edaruma_alpha >= 0x100) {
            task->Edaruma_alpha = 0x90;
        }
        if (DARUMA_FLAGS & 0x40) {
            task->Edaruma_spin = 6;
        }
        if (DARUMA_FLAGS & 0x80) {
            task->Edaruma_spin = 4;
        }

        if (task->Edaruma_alpha + task->Edaruma_spin < 0xFF) {
            task->Edaruma_alpha += task->Edaruma_spin;
        } else {
            task->Edaruma_alpha = 0xFF;
            DARUMA_FLAGS &= ~(0x40 | 0x80);
            DARUMA_FLAGS |= 0x100;

#if !defined(JAPAN_0) && !defined(JAPAN_1)
            task->Eflags_04 |= ENE_FLAG_ATK;
            task->Eflags_04 |= ENE_FLAG_HITTABLE;
            task->Eflags_04 |= ENE_FLAG_NO_DMG;
#endif
        }

        (*ene_move_fade_lit_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
    }

    if (DARUMA_FLAGS & 0x100) {
        if (task->Edaruma_alpha - 16 > 0) {
            task->Edaruma_alpha -= 16;
        } else {
            task->Edaruma_alpha = 0;
            DARUMA_FLAGS &= ~0x100;

#if defined(JAPAN_0) || defined(JAPAN_1)
            task->Eflags_04 |= ENE_FLAG_ATK;
            task->Eflags_04 |= ENE_FLAG_HITTABLE;
            task->Eflags_04 |= ENE_FLAG_NO_DMG;
#endif
        }

        (*ene_move_tint_dl)(task, task->Edaruma_alpha, 0xFF, 0xFF, 0xFF);
    }

    g_ene_mgr.boss_x = obj->tx;
    g_ene_mgr.boss_y = obj->ty;
    g_ene_mgr.boss_z = obj->tz;
    g_ene_mgr.boss_ry = obj->ry;
    task->hit_by = NULL;
    task->hit = NULL;
}

void Daruma_core_start(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_HITTABLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 204;
    PRINTF(("Set [ Daruma_core ]\n"));
    task->Ecore_life = 12;
    task->Ehealth = 12;

    (*tsk_chg_after_for)(task, Daruma_core_after);
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_tint_prim_dl)(task, 0xFF, 0xFF, 0x40, 0xFF)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_hit_cylinder)(task, 40, 80, 0);
    (*ene_util_set_model_scaled)(task, 20);
    obj->sx = obj->sy = obj->sz = 0.285f;
    (*ene_util_shadow_create)(task, 35, 0);
    (*tsk_chg)(Daruma_core_idle);
}

void Daruma_core_idle(Task *task, ObjSolid *obj) {}

void Daruma_core_after(Task *task, ObjSolid *obj)
{
    float sine;
    float swell;

    if ((DARUMA_FLAGS & 0x10) || (DARUMA_FLAGS & 0x20) || (DARUMA_FLAGS & 0x40)
        || (DARUMA_FLAGS & 0x80)) {
        task->Eflags_04 |= ENE_FLAG_HITTABLE;
    } else {
        task->Eflags_04 &= ~ENE_FLAG_HITTABLE;
    }

    (*ene_util_update_hidden)(task);
    (*ene_util_animate)(task);
    (*ocs_player_tex_anim_update)(task);

    (*ene_util_save_pos)(task);
    (*ene_move_apply_gravity)(task);
    (*ene_move_apply_vel)(task);
    (*ene_move_stage_collide)(task);
    (*ene_util_carry_pl)(task);
    (*ene_util_stop_at_pl)(task);
    (*ene_move_check_fall_out)(task);
    (*ene_util_shadow_update)(task);
    (*ene_util_nop_4)(task);
    (*ene_util_dmg)(task);

    task->Ehealth = 10;
    task->Eflags_0c &= ~ENE_STATE_DEAD;
    sine = (*trig_sin)(task->Ecore_beat);
    task->Ecore_glow = sine * 63.0f + 64.0f;

    if (task->Eflags_0c & ENE_STATE_HIT) {
        (*Daruma_life_cheak)(task);
    }

    (*anime_locate_joint)(obj, (ObjSolid *)task->Ecore_body->obj_head,
                          (unsigned int)g_daruma_dl_F218);

    if (DARUMA_FLAGS & 0x800) {
        task->Ecore_beat = (task->Ecore_beat + 0x50) & 0x3FF;
    } else if (DARUMA_FLAGS & 0x400) {
        task->Ecore_beat = (task->Ecore_beat + 0x40) & 0x3FF;
    } else if (DARUMA_FLAGS & 0x200) {
        task->Ecore_beat = (task->Ecore_beat + 0x30) & 0x3FF;
    } else {
        task->Ecore_beat = (task->Ecore_beat + 0x20) & 0x3FF;
    }

    if (!(task->Eflags_0c & ENE_STATE_HIT)) {
        (*ene_move_tint_prim_dl)(task, 0xFF, 0xFF, task->Ecore_glow, task->Ecore_glow + 0x80);
    }

    obj->sy = (*trig_sin)(task->Ecore_beat) * 0.02 + 0.285;
    swell = (*trig_sin)((task->Ecore_beat + 0x340) & 0x3FF) * 0.05;
    if (swell > 0.0f) {
        obj->sx = swell + 0.285;
    } else {
        obj->sx = 0.285f;
    }

    task->hit_by = NULL;
    task->hit = NULL;
}

void Daruma_life_cheak(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int i;

    PRINTF(("Daruma_life_cheak\n"));
    task->Eflags_0c &= ~ENE_STATE_DEAD;

    if (task->Ecore_hit_timer == 0) {
        task->Ecore_life--;
        (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, model, 1200.0f);
        (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, model, 1200.0f);

        {
            Task *flash;
            ObjSolid *flash_model;

            flash = (*ene_util_create_child)(task, Daruma_flash_start, ENE_CATEGORY_EFFECT);
            if (flash != NULL) {
                flash->wave.wave_no = WAVE_DARUMA_TLB;
                PRINTF(("ビ\n"));
                flash->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);

                flash_model = (ObjSolid *)flash->obj_head;
                flash->Eflash_core = task;
                flash->Eflash_dist = 30.0f;

                flash_model->sx = 0.2f;
                flash_model->sy = 0.2f;
                flash_model->sz = 0.2f;
            }
        }

        {
            Task *flash;
            ObjSolid *flash_model;

            flash = (*ene_util_create_child)(task, Daruma_color_flash_start, ENE_CATEGORY_EFFECT);
            if (flash != NULL) {
                flash->wave.wave_no = WAVE_DARUMA_TLB;
                PRINTF(("カッ\n"));
                flash->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);

                flash_model = (ObjSolid *)flash->obj_head;
                flash->Eflash_core = task;
                flash->Eflash_r = 0x40;
                flash->Eflash_g = 0x40;
                flash->Eflash_b = 0x60;
                flash->Eflash_dist = 29.0f;
                flash_model->sx = flash_model->sy = flash_model->sz = 0.2f;
            }
        }

        PRINTF(("ライフあと %d\n", task->Ecore_life));

        switch (task->Ecore_life) {
            case 9: {
                Task *shard;

                for (i = 1; i < 7; i++) {
                    shard = (*ene_util_create_child)(task, Daruma_shard_start, ENE_CATEGORY_EFFECT);
                    if (shard != NULL) {
                        shard->wave.wave_no = WAVE_DARUMA_TLB;
                        shard->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
                        shard->Eshard_core = task;
                    }
                }
            }

                DARUMA_FLAGS |= 0x200;
                break;

            case 6: {
                Task *shard;

                for (i = 1; i < 7; i++) {
                    shard = (*ene_util_create_child)(task, Daruma_shard_start, ENE_CATEGORY_EFFECT);
                    if (shard != NULL) {
                        shard->wave.wave_no = WAVE_DARUMA_TLB;
                        shard->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
                        shard->Eshard_core = task;
                    }
                }
            }

                DARUMA_FLAGS &= ~0x200;
                DARUMA_FLAGS |= 0x400;
                break;

            case 3:
                DARUMA_FLAGS |= 0x800;

                {
                    Task *shard;

                    for (i = 1; i < 7; i++) {
                        shard =
                            (*ene_util_create_child)(task, Daruma_shard_start, ENE_CATEGORY_EFFECT);
                        if (shard != NULL) {
                            shard->wave.wave_no = WAVE_DARUMA_TLB;
                            shard->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
                            shard->Eshard_core = task;
                        }
                    }
                }

                DARUMA_FLAGS &= ~0x400;
                DARUMA_FLAGS |= 0x800;
                break;

            case 0: {
                Task *shard;

                for (i = 1; i < 7; i++) {
                    shard = (*ene_util_create_child)(task, Daruma_shard_start, ENE_CATEGORY_EFFECT);
                    if (shard != NULL) {
                        shard->wave.wave_no = WAVE_DARUMA_TLB;
                        shard->wave.data = (*wave_uty_get_addr)(WAVE_DARUMA_TLB);
                        shard->Eshard_core = task;
                    }
                }
            }

                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, model, 1200.0f);
                DARUMA_FLAGS &= ~1;
                task->Eflags_0c &= ~ENE_STATE_HIT;
                break;
        }
    }

    if (++task->Ecore_hit_timer < 90) {
        if (g_ene_mgr.frame & 2) {
            (*ene_move_tint_prim_dl)(task, 0xFF, 0xFF, task->Ecore_glow, task->Ecore_glow + 0x80);
        } else {
            (*ene_move_tint_prim_dl)(task, 0x80, 0, 0, 0xFF);
        }
    } else {
        (*ene_move_tint_prim_dl)(task, 0, 0xFF, 0xFF, 0xFF);
        PRINTF(("ビカビカ終り\n"));
        task->Ecore_hit_timer = 0;
        task->Eflags_0c &= ~ENE_STATE_HIT;
        (*tsk_chg)(Daruma_core_idle);
    }

    PRINTF(("生きてはいない(死んでもない) %f\n", task->Evy));

    if (!(DARUMA_FLAGS & 1) && !(DARUMA_FLAGS & 2) && task->Evx == 0.0f && task->Evy == 0.0f
        && task->Evz == 0.0f) {
        PRINTF(("よっしゃー「死」タスク\n"));
        DARUMA_FLAGS |= 2;
        (*tsk_chg_for)(&(*(task->Ecore_body)), Daruma_dead_start);
    }
}

void Daruma_color_flash_start(Task *task, ObjSolid *obj)
{
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE;
    PRINTF(("煙が、もくっ！\n"));
    task->Eflash_alpha = 0xFF;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eflash_alpha, task->Eflash_r,
                                                       task->Eflash_g, task->Eflash_b)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_model)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_face_cam)(task);
    (*tsk_chg)(Daruma_color_flash);
}

void Daruma_color_flash(Task *task, ObjSolid *obj)
{
    float dist;

    dist = (*_nsqrtf)(SQ(((ObjSolid *)task->Eflash_core->obj_head)->tx - task->Eplayer->tx)
                      + SQ(((ObjSolid *)task->Eflash_core->obj_head)->tz - task->Eplayer->tz));
    obj->tx = ((ObjSolid *)task->Eflash_core->obj_head)->tx
            - (task->Eflash_dist / dist)
                  * (((ObjSolid *)task->Eflash_core->obj_head)->tx - task->Eplayer->tx);
    obj->tz = ((ObjSolid *)task->Eflash_core->obj_head)->tz
            - (task->Eflash_dist / dist)
                  * (((ObjSolid *)task->Eflash_core->obj_head)->tz - task->Eplayer->tz);
    obj->sx += 0.002;
    obj->sy = obj->sx;
    obj->ty += 1.0;

    task->Eflash_alpha -= 10.08;
    PRINTF(("ani_fg %x\n", obj->ani_fg));
    PRINTF(("煙、濃さ %x\n", task->Eflash_alpha));
    (*ene_util_env_color_dl)(task, task->Eflash_alpha, task->Eflash_r, task->Eflash_g,
                             task->Eflash_b);

    if (task->Eflash_alpha < 10.08) {
        (*tsk_kill_self_and_children)();
    }
}

void Daruma_flash_start(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE;
    PRINTF(("火が、ボッ！。。。。。。。私は、ポッ (*^-^*)\n"));
    task->Eflash_alpha = 0xFF;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eflash_alpha, 0, 0, 0)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_model)(task, 4);
    (*ocs_player_tex_anim_set)(task, 1, 1.0f, 2);
    (*ene_util_face_cam)(task);
    (*tsk_chg)(Daruma_flash);
}

void Daruma_flash(Task *task, ObjSolid *obj)
{
    float dist;

    dist = (*_nsqrtf)(SQ(((ObjSolid *)task->Eflash_core->obj_head)->tx - task->Eplayer->tx)
                      + SQ(((ObjSolid *)task->Eflash_core->obj_head)->tz - task->Eplayer->tz));
    obj->tx = ((ObjSolid *)task->Eflash_core->obj_head)->tx
            - (task->Eflash_dist / dist)
                  * (((ObjSolid *)task->Eflash_core->obj_head)->tx - task->Eplayer->tx);
    obj->ty = ((ObjSolid *)task->Eflash_core->obj_head)->ty;
    obj->tz = ((ObjSolid *)task->Eflash_core->obj_head)->tz
            - (task->Eflash_dist / dist)
                  * (((ObjSolid *)task->Eflash_core->obj_head)->tz - task->Eplayer->tz);
    task->Eflash_alpha -= 10.08;

    if (task->Eflash_alpha < 10.08) {
        (*tsk_kill_self_and_children)();
    }
}

void Daruma_shard_start(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(
                                  task, 0xFF, 0xFF, task->Eshard_core->Ecore_glow,
                                  task->Eshard_core->Ecore_glow + 0x80)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    (*ene_util_set_model_scaled)(task, 0);

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY;
    task->Eshard_alpha = 0xF0;
    task->Evy = (float)(*ene_util_rand)(15) / 10.0 + 1.5;
    task->Egravity = 10;

    task->Eshard_spin_x = (*ene_util_rand)(40) & 0x3FF;
    task->Eshard_spin_y = (*ene_util_rand)(40) & 0x3FF;
    task->Eshard_spin_z = (*ene_util_rand)(40) & 0x3FF;
    obj->sx = ((float)(*ene_util_rand)(10) / 10.0 + 1.0) * 0.25;
    obj->sy = ((float)(*ene_util_rand)(10) / 10.0 + 1.0) * 0.25;
    obj->sz = ((float)(*ene_util_rand)(10) / 10.0 + 1.0) * 0.25;
    (*ene_move_at_angle)(task, (*ene_util_rand)(0x3FF), 1.5f);
    (*tsk_chg)(Daruma_shard);
}

void Daruma_shard(Task *task, ObjSolid *obj)
{
    Task *puff;

    obj->rx = (task->Eshard_spin_x + obj->rx) & 0x3FF;
    obj->ry = (task->Eshard_spin_y + obj->ry) & 0x3FF;
    obj->rz = (task->Eshard_spin_z + obj->rz) & 0x3FF;
    (*ene_util_env_color_dl)(task, 0xFF, 0xFF, task->Eshard_core->Ecore_glow,
                             task->Eshard_core->Ecore_glow + 0x80);

    if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz)) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(10) / 10.0 + 0.1);
        }

        (*tsk_kill_self_and_children)();
    }
}

void EBcamera_start(Task *task, ObjSolid *obj)
{
    AnimeCamera *key;
    float dir_x;
    float dir_y;
    float dir_z;

    if ((*flag_test)(SAVE_FLAG_DARUMA_ENTRY)) {
        PRINTF(("ボスカメラ、きゅうっ！\n"));
        (*flag_clear)(SAVE_FLAG_DARUMA_ENTRY);
        task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
        (*ene_talk_lock_input)();
        (*dracam_hide_pl_cam)();
        (*dracam_hide_stage_light)();
        task->Eplayer->tx = -174.0f;
        task->Eplayer->tz = -3.0f;
        g_pl_1->Pangle = 0;
        g_pl_1->Pcontrol->charge_frames = 0;

        task->Ebcamera_cam = (*dracam_create)(task, 0);
        (*dracam_set_view)(task->Ebcamera_cam, 0xB00);
        (*dracam_set_pos)(task->Ebcamera_cam, -154.0f, 420.0f, 42.0f);
        (*dracam_set_ipos)(task->Ebcamera_cam, -174.0f, 310.0f, -3.0f);
        (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

        task->Ebcamera_light = (*dralig_create)(task, 0);
        (*dralig_set_color)(task->Ebcamera_light, 0xFF, 0xFF, 0xFF);
        (*dralig_set_ambient)(task->Ebcamera_light, 0x20, 0x20, 0x20);

        dir_x = task->Eplayer->tx - g_ene_mgr.boss_x;
        dir_z = task->Eplayer->tz - g_ene_mgr.boss_z;
        dir_y = (*_nsqrtf)(dir_x * dir_x + dir_z * dir_z);
        (*solid_atari_rotate)(0, 0x50, 0, &dir_x, &dir_y, &dir_z);
        (*dralig_set_dir)(task->Ebcamera_light, dir_x, dir_y, dir_z);
        task->Ebcamera_cut_width = 0x36;

        key = (*dracam_get_cam)(task->Ebcamera_cam);
        key->scissor0 = 0;
        key->near = 10.0f;
        key->scissor1 = task->Ebcamera_cut_width;
        key->scissor2 = 320;
        key->scissor3 = 240 - task->Ebcamera_cut_width;

        (*SdSet2)(SD_FADE_OUT_SLOW);
        g_sys->pause_disabled = 1;
        task->Etimer = 0;
        (*tsk_chg)(EBcamera_rise);
    }
}

void EBcamera_rise(Task *task, ObjSolid *obj)
{
    task->Eplayer->tx = -174.0f;
    task->Eplayer->tz = -3.0f;
    g_pl_1->Pangle = 0;

    if (!(task->Eplayer->ty < 300.0f)) {
        (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
        (*dracam_set_steps)(task->Ebcamera_cam, 50.0f);
        (*dracam_move_pos)(task->Ebcamera_cam, -154.0f, 322.0f, 42.0f);
        (*dracam_move_ipos)(task->Ebcamera_cam, -199.0f, 327.0f, -38.0f);
        (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

        task->Etimer = 0;
        (*tsk_chg)(EBcamera01);
    }
}

void EBcamera01(Task *task, ObjSolid *obj)
{
    if (task->Etimer++ < 90) {
        return;
    }

    g_pl_1->Pangle = (g_pl_1->Pangle - 16) & 0x3FF;
    PRINTF(("EBcamera01: pl1D->Pmuki %x, EP->ry %x\n", g_pl_1->Pangle, task->Eplayer->ry));

    if (task->Eplayer->ry == 0x380) {
        task->Etimer = 0;
        (*tsk_chg)(EBcamera_wait);
    }
}

void EBcamera_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer++ < 10) {
        return;
    }

    task->Etimer = 0;
    (*flag_set)(SAVE_FLAG_DARUMA_STOP_ROCKING);
    (*tsk_chg)(EBcamera_shot1);
}

void EBcamera_shot1(Task *task, ObjSolid *obj)
{
    (*dracam_set_steps)(task->Ebcamera_cam, 30.0f);
    (*dracam_move_pos)(task->Ebcamera_cam, -149.0f, 325.0f, -13.0f);
    (*dracam_move_ipos)(task->Ebcamera_cam, -344.0f, 330.0f, 147.0f);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    if (task->Etimer++ < 120) {
        return;
    }

    task->Etimer = 0;
    (*SdSet2)(0x15);
    (*tsk_chg)(EBcamera_shot2);
}

void EBcamera_shot2(Task *task, ObjSolid *obj)
{
    (*dracam_set_pos)(task->Ebcamera_cam, -224.0f, 320.0f, 97.0f);
    (*dracam_set_ipos)(task->Ebcamera_cam, -334.0f, 335.0f, 157.0f);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    if ((*flag_test)(SAVE_FLAG_DARUMA_TURNED_RED)) {
        (*flag_clear)(SAVE_FLAG_DARUMA_TURNED_RED);
        (*tsk_chg)(EBcamera_shot3);
    }
}

void EBcamera_shot3(Task *task, ObjSolid *obj)
{
    (*dracam_set_steps)(task->Ebcamera_cam, 10.0f);
    (*dracam_move_ipos)(task->Ebcamera_cam, -334.0f, 410.0f, 157.0f);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    if ((*flag_test)(SAVE_FLAG_DARUMA_CHANGED)) {
        (*flag_clear)(SAVE_FLAG_DARUMA_CHANGED);
        (*tsk_chg)(EBcamera_shot4);
    }
}

void EBcamera_shot4(Task *task, ObjSolid *obj)
{
    (*dracam_set_steps)(task->Ebcamera_cam, 10.0f);
    (*dracam_move_ipos)(task->Ebcamera_cam, -334.0f, 325.0f, 157.0f);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    if ((*flag_test)(SAVE_FLAG_DARUMA_CHANGE_LANDED)) {
        (*flag_clear)(SAVE_FLAG_DARUMA_CHANGE_LANDED);
        (*scTalkStart)(SC_BOSSNAME_670);
        (*tsk_chg)(EBcamera_shot5);
    }
}

void EBcamera_shot5(Task *task, ObjSolid *obj)
{
    (*dracam_set_pos)(task->Ebcamera_cam, -254.0f, 310.0f, 37.0f);
    (*dracam_set_ipos)(task->Ebcamera_cam, -334.0f, 350.0f, 177.0f);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
    (*tsk_chg)(EBcamera_close_bars);
}

void EBcamera_close_bars(Task *task, ObjSolid *obj)
{
    AnimeCamera *key;

    if (task->Etimer++ < 80) {
        return;
    }

    key = (*dracam_get_cam)(task->Ebcamera_cam);
    task->Ebcamera_cut_width -= 2;
    PRINTF(("CUT_WIDTH %d", task->Ebcamera_cut_width));
    key->scissor0 = 0;
    key->near = 10.0f;
    key->scissor1 = task->Ebcamera_cut_width;
    key->scissor2 = 320;
    key->scissor3 = 240 - task->Ebcamera_cut_width;
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    if (task->Ebcamera_cut_width == 0) {
        g_ene_mgr.lift_lock = 1;
        (*ene_talk_unlock_input)();
        task->Etimer = 0;
        task->Ebcamera_zoom = 2;
        g_sys->pause_disabled = 1;
        (*tsk_chg)(EBcamera_fight);
    }
}

void EBcamera_fight(Task *task, ObjSolid *obj)
{
    float dist;
    float eye_x;
    float eye_z;
    float dir_x;
    float dir_y;
    float dir_z;

    if (g_stats.health == 0) {
        (*dracam_show_pl_cam)();
        (*dracam_show_stage_light)();
        (*dracam_move_pos)(task->Ebcamera_cam, task->Eplayer->tx + 30.0f, task->Eplayer->ty + 30.0f,
                           task->Eplayer->tz + 30.0f);
        (*dracam_move_ipos)(task->Ebcamera_cam, task->Eplayer->tx, task->Eplayer->ty + 10.0f,
                            task->Eplayer->tz);

        return;
    }

    if (g_sys->controller[0].btn_held_down & R_TRIG) {
        if (g_sys->controller[0].btn_pressed & U_CBUTTONS) {
            if (task->Ebcamera_zoom > 1) {
                task->Ebcamera_zoom--;
            }
        } else if (g_sys->controller[0].btn_pressed & D_CBUTTONS) {
            if (task->Ebcamera_zoom < 3) {
                task->Ebcamera_zoom++;
            }
        }
    }

    switch (task->Ebcamera_zoom) {
        case 1:
            task->Ebcamera_back = 100;
            break;
        case 2:
            task->Ebcamera_back = 200;
            break;
        case 3:
            task->Ebcamera_back = 300;
            break;
    }

    dist = (*_nsqrtf)(SQ(g_ene_mgr.boss_x - task->Eplayer->tx)
                      + SQ(g_ene_mgr.boss_z - task->Eplayer->tz));
    eye_x =
        task->Eplayer->tx - (task->Ebcamera_back / dist) * (g_ene_mgr.boss_x - task->Eplayer->tx);
    eye_z =
        task->Eplayer->tz - (task->Ebcamera_back / dist) * (g_ene_mgr.boss_z - task->Eplayer->tz);

    if ((*flag_test)(SAVE_FLAG_DARUMA_LANDED)) {
        (*flag_clear)(SAVE_FLAG_DARUMA_LANDED);
        task->Ebcamera_shake = DARUMA_JUMP_FRAMES / 20.0f;
    }

    if (ABS(task->Ebcamera_shake * -0.9) > 0.001) {
        task->Ebcamera_shake *= -0.9;
    } else {
        task->Ebcamera_shake = 0.0f;
    }

    (*dracam_move_ipos_xz)(task->Ebcamera_cam, g_ene_mgr.boss_x, g_ene_mgr.boss_z);
    (*dracam_set_ipos_y)(task->Ebcamera_cam, task->Ebcamera_shake + 335.0f);
    (*dracam_move_pos)(task->Ebcamera_cam, eye_x, task->Ebcamera_back / 10 + 310, eye_z);

    if ((*flag_test)(SAVE_FLAG_DARUMA_CORE_SEEN)) {
        (*tsk_chg)(EBcamera_close_up);
    }

    if ((*flag_test)(SAVE_FLAG_DARUMA_DEAD)) {
        (*flag_clear)(SAVE_FLAG_DARUMA_DEAD);
        task->Ebcamera_cut_width = 0;
        (*tsk_chg)(EBcamera_death);
    }

    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
    dir_x = eye_x - g_ene_mgr.boss_x;
    dir_z = eye_z - g_ene_mgr.boss_z;
    dir_y = (*_nsqrtf)(dir_x * dir_x + dir_z * dir_z);
    (*solid_atari_rotate)(0, 0x50, 0, &dir_x, &dir_y, &dir_z);
    PRINTF(("vx %f, vy %f, vz %f\n", dir_x, dir_y, dir_z));
    (*dralig_set_dir)(task->Ebcamera_light, dir_x, dir_y, dir_z);
}

void EBcamera_close_up(Task *task, ObjSolid *obj)
{
    float eye_x;
    float eye_y;
    float eye_z;
    float dir_x;
    float dir_y;
    float dir_z;

    (*ene_talk_lock_input)();
    eye_x = (*trig_sin)(g_ene_mgr.boss_ry) * 80.0f + g_ene_mgr.boss_x;
    eye_y = g_ene_mgr.boss_y + 20.0f;
    eye_z = (*trig_cos)(g_ene_mgr.boss_ry) * 80.0f + g_ene_mgr.boss_z;
    (*dracam_set_pos)(task->Ebcamera_cam, eye_x, eye_y, eye_z);
    (*dracam_set_ipos)(task->Ebcamera_cam, g_ene_mgr.boss_x, g_ene_mgr.boss_y + 35.0f,
                       g_ene_mgr.boss_z);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));

    dir_x = eye_x - g_ene_mgr.boss_x;
    dir_z = eye_z - g_ene_mgr.boss_z;
    dir_y = (*_nsqrtf)(dir_x * dir_x + dir_z * dir_z);
    (*solid_atari_rotate)(0, 0x50, 0, &dir_x, &dir_y, &dir_z);
    (*dralig_set_dir)(task->Ebcamera_light, dir_x, dir_y, dir_z);

    if (task->Etimer++ < 120) {
        return;
    }

    task->Etimer = 0;
    (*tsk_chg)(EBcamera_return);
}

void EBcamera_return(Task *task, ObjSolid *obj)
{
    float dist;
    float eye_x;
    float eye_y;
    float eye_z;
    float dir_x;
    float dir_y;
    float dir_z;

    dist = (*_nsqrtf)(SQ(g_ene_mgr.boss_x - task->Eplayer->tx)
                      + SQ(g_ene_mgr.boss_z - task->Eplayer->tz));
    eye_x =
        task->Eplayer->tx - (task->Ebcamera_back / dist) * (g_ene_mgr.boss_x - task->Eplayer->tx);
    eye_z =
        task->Eplayer->tz - (task->Ebcamera_back / dist) * (g_ene_mgr.boss_z - task->Eplayer->tz);

    (*dracam_move_ipos)(task->Ebcamera_cam, g_ene_mgr.boss_x, 335.0f, g_ene_mgr.boss_z);
    (*dracam_move_pos)(task->Ebcamera_cam, eye_x, task->Ebcamera_back / 10 + 310, eye_z);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
    (*dracam_get_pos)(task->Ebcamera_cam, &eye_x, &eye_y, &eye_z);

    dir_x = eye_x - g_ene_mgr.boss_x;
    dir_z = eye_z - g_ene_mgr.boss_z;
    dir_y = (*_nsqrtf)(dir_x * dir_x + dir_z * dir_z);
    (*solid_atari_rotate)(0, 0x50, 0, &dir_x, &dir_y, &dir_z);
    (*dralig_set_dir)(task->Ebcamera_light, dir_x, dir_y, dir_z);

    if (task->Etimer++ < 35) {
        return;
    }

    task->Etimer = 0;
    DARUMA_FLAGS &= ~4;
    (*flag_clear)(SAVE_FLAG_DARUMA_CORE_SEEN);
    (*ene_talk_unlock_input)();
    (*tsk_chg)(EBcamera_fight);
}

void EBcamera_death(Task *task, ObjSolid *obj)
{
    AnimeCamera *key;
    float dist;
    float eye_x;
    float eye_y;
    float eye_z;
    float dir_x;
    float dir_y;
    float dir_z;

    PRINTF(("ボス死亡カメラ開始▼\n"));
    (*ene_talk_lock_input)();
    (*dracam_set_steps)(task->Ebcamera_cam, 40.0f);
    (*dracam_move_pos)(task->Ebcamera_cam,
                       (*trig_sin)((g_ene_mgr.boss_ry + 0x40) & 0x3FF) * 100.0f + g_ene_mgr.boss_x,
                       310.0f,
                       (*trig_cos)((g_ene_mgr.boss_ry + 0x40) & 0x3FF) * 100.0f + g_ene_mgr.boss_z);
    (*dracam_move_ipos)(task->Ebcamera_cam,
                        (*trig_sin)(g_ene_mgr.boss_ry) * 10.0f + g_ene_mgr.boss_x, 355.0f,
                        (*trig_cos)(g_ene_mgr.boss_ry) * 10.0f + g_ene_mgr.boss_z);
    (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
    (*dracam_get_pos)(task->Ebcamera_cam, &eye_x, &eye_y, &eye_z);

    PRINTF(("cam_x %f, cam_y %f, cam_z %f\n", eye_x, eye_y, eye_z));
    dir_x = eye_x - g_ene_mgr.boss_x;
    dir_z = eye_z - g_ene_mgr.boss_z;
    dist = (*_nsqrtf)(dir_x * dir_x + dir_z * dir_z);
    dir_y = dist;
    PRINTF(("前 lig_x %f, lig_y %f, lig_z %f\n", dir_x, dir_y, dir_z));
    (*solid_atari_rotate)(0, 0x50, 0, &dir_x, &dir_y, &dir_z);
    PRINTF(("後 lig_x %f, lig_y %f, lig_z %f\n", dir_x, dir_y, dir_z));
    (*dralig_set_dir)(task->Ebcamera_light, dir_x, dir_y, dir_z);

    if (task->Ebcamera_cut_width < 0x36) {
        task->Ebcamera_cut_width += 2;
        key = (*dracam_get_cam)(task->Ebcamera_cam);
        key->scissor0 = 0;
        key->scissor1 = task->Ebcamera_cut_width;
        key->scissor2 = 320;
        key->scissor3 = 240 - task->Ebcamera_cut_width;
    }

    if ((*flag_test)(SAVE_FLAG_DARUMA_GONE)) {
        (*tsk_chg)(EBcamera_death_end);
    }
}

void EBcamera_death_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (*dracam_get_cam)(task->Ebcamera_cam);

    task->Ebcamera_cut_width -= 2;
    PRINTF(("CUT_WIDTH %d", task->Ebcamera_cut_width));
    key->scissor0 = 0;
    key->scissor1 = task->Ebcamera_cut_width;
    key->scissor2 = 320;
    key->scissor3 = 240 - task->Ebcamera_cut_width;

    if (task->Ebcamera_cut_width == 0) {
        (*dracam_copy_cam)(task->Ebcamera_cam, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
        (*flag_set)(SAVE_FLAG_DARUMA_CAM_DONE);
        (*ene_talk_unlock_input)();
        (*dracam_show_pl_cam)();
        (*dracam_show_stage_light)();
        (*tsk_chg)(EBcamera_done);
    }
}

void EBcamera_done(Task *task, ObjSolid *obj) {}
