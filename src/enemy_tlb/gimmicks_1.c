/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/gimmicks_1.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/cam_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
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
#include "sys/vram.h"
#include "sys/water.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/asiba5_uni_tex/asiba5_uni_tex.h"
#include "gfx/belcon4/belcon4.h"
#include "gfx/metal_tex/metal_tex.h"
#include "gfx/ufo_game/ufo_game.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_gimmicks_1_blade_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING | G_TEXTURE_GEN |
                        G_TEXTURE_GEN_LINEAR),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPPipeSync(),
    gsDPLoadTextureBlock(g_metal_tex_2, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 64, 0, G_TX_NOMIRROR | G_TX_WRAP,
                         G_TX_NOMIRROR | G_TX_WRAP, 5, 6, G_TX_NOLOD, G_TX_NOLOD),
    gsSPTexture(0x1800, 0x1800, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};
// clang-format on

void gimmicks_1_idle(Task *task, ObjSolid *obj) {}

void crab_platform_init(Task *task, ObjSolid *obj)
{
    PRINTF(("カブトガニ足場をセットします。\n"));
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    if (task->Ecrab_type == 0) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_RIDEABLE;
    } else if (task->Ecrab_type == 1) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    }

    (*ene_util_set_model)(task, 0);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    task->Ecol_entry = 0;
    obj->sx = 0.5f;
    obj->sy = 0.5f;
    obj->sz = 0.5f;

    if (task->Ecrab_mode == 3) {
        obj->sx = obj->sy = obj->sz = 0.15f;
    }

    task->hit_kind = HIT_KIND_NONE;

    if (task->Ecrab_mode == 2) {
        (*ene_ctrl_set)(task, task->Ecrab_path);
    }

    (*tsk_chg)(crab_platform_main);
}

void crab_platform_main(Task *task, ObjSolid *obj)
{
    ColHit ray;

    if (task->Ecrab_type == 0) {
        ray = (*water_find_surface)(obj->tx, obj->ty, obj->tz);
        if (ray.result) {
            obj->ty += ray.ans_y;
        }
    }

    if (task->Ecrab_mode == 1) {
        (*ene_move_hover)(task, 0.08f, 8.0f);
    } else if (task->Ecrab_mode == 2) {
        (*enemy_control)(task);
    }

    (*ene_move_wobble)(task, 0.5f, 0.01f, 0.01f, 0.01f, 16.0f);
}

void manji_block_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_UNK_200;
    PRINTF(("卍ブロックをセットします。\n"));
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;

    obj->sx = 0.1f;
    obj->sy = 0.1f;
    obj->sz = 0.1f;

    (*ene_util_set_atk_sphere)(task, 30, 30, 0);
    task->hit_kind = HIT_KIND_NONE;
    (*tsk_chg)(manji_block_idle);
}

void manji_block_idle(Task *task, ObjSolid *obj) {}

void carry_box_main(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_HELD) {
        task->Eflags_04 = ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    }
}

void carry_box_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    PRINTF(("もちあげられる木箱をセットします。"));
    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(carry_box_main);
}

void ladder_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 802;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("梯子をセットします。\n"));

    if (task->Eladder_type == 1) {
        task->Eflags_04 = ENE_FLAG_RIDEABLE;
    }

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    (*tsk_chg)(ladder_main);
}

void ladder_main(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_CLIMBED) {
        if (task->Eladder_type == 1) {
            task->Eflags_04 = 0;
        } else {
            task->Eflags_04 = ENE_FLAG_VISIBLE;
        }
    } else {
        if (task->Eladder_type == 1) {
            task->Eflags_04 = ENE_FLAG_RIDEABLE;
        } else {
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
        }
    }
}

void ladder_mid_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 827;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("梯子(中)をセットします。\n"));

    if (task->Eladder_type == 1) {
        task->Eflags_04 = ENE_FLAG_RIDEABLE;
    }

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    (*tsk_chg)(ladder_main);
}

void ladder_long_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 828;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("梯子(長)をセットします。\n"));

    if (task->Eladder_type == 1) {
        task->Eflags_04 = ENE_FLAG_RIDEABLE;
    }

    (*ene_util_set_model_scaled)(task, 0);
    (*tsk_chg)(ladder_main);
}

void push_box_main(Task *task, ObjSolid *obj)
{
    if (task->Ebox_prev_bit5 != 0.0f && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x2A0, g_cam_main_cam, obj, 400.0f);
    }

    if (task->Eflags_0c & ENE_STATE_PUSHED) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;

        if (g_sys->game_loops_count % 13 == 0) {
            if (task->Ebox_last_x != obj->tx || task->Ebox_last_y != obj->ty
                || task->Ebox_last_z != obj->tz) {
                (*sd_location_play_solid_yaw_range)(0x270, g_cam_main_cam, obj, 400.0f);
            }
        }

        task->Ebox_last_x = obj->tx;
        task->Ebox_last_y = obj->ty;
        task->Ebox_last_z = obj->tz;
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    }

    task->Ebox_prev_bit5 = task->Eflags_0c & ENE_STATE_IN_AIR;
}

void push_box_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 579;
    task->Ecol_entry = 0;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;

    PRINTF(("押せる木箱をセットします。\n"));
    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 0.2f;
    (*tsk_chg)(push_box_main);
}

void iron_box_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES | ENE_COL_WALLS;

    PRINTF(("鉄箱をセットします。\n"));
    (*ene_util_set_col_size)(task, 20, 10, 10, 0);
    (*ene_util_set_model_scaled)(task, 0);

    obj->sx = obj->sy = obj->sz = 0.2f;
    (*tsk_chg)(iron_box_main);
}

void iron_box_main(Task *task, ObjSolid *obj)
{
    if (task->Ebox_prev_bit5 != 0.0f && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x2A0, g_cam_main_cam, obj, 400.0f);
    }

    if (task->Eflags_0c & ENE_STATE_PUSHED) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;

        if (g_sys->game_loops_count % 13 == 0) {
            if (task->Ebox_last_x != obj->tx || task->Ebox_last_y != obj->ty
                || task->Ebox_last_z != obj->tz) {
                (*sd_location_play_solid_yaw_range)(0x270, g_cam_main_cam, obj, 400.0f);
            }
        }

        task->Ebox_last_x = obj->tx;
        task->Ebox_last_y = obj->ty;
        task->Ebox_last_z = obj->tz;
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    }

    task->Ebox_prev_bit5 = task->Eflags_0c & ENE_STATE_IN_AIR;
}

void gimmicks_1_nop(void) {}

void daibutu_hand_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
        PRINTF(("大仏は既に消滅しています。\n"));
        (*tsk_chg)(daibutu_hand_idle);
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model)(task, 0);
        task->Ecol_entry = 0;

        obj->sx = 1.1f;
        obj->sy = 1.1f;
        obj->sz = 1.1f;

        PRINTF(("大仏の手をセットします。\n"));
        (*tsk_chg)(daibutu_hand_idle);
    }
}

void daibutu_hand_idle(Task *task, ObjSolid *obj) {}

void ufo_game_init(Task *task, ObjSolid *obj)
{
    Task *arm;
    Task *pole;
    Task *base = task;
    Task *conveyor;
    Task *last;
    Task *header = base;

    PRINTF(("▽▲ミューティレートゲーム開始▼△\n"));
    arm = (*ene_util_create_child)(header, ufo_arm_init, ENE_CATEGORY_COL);
    if (arm != NULL) {
        arm->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        arm->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        arm->Efollower_parent = task;
    }

    pole = (*ene_util_create_child)(header, ufo_glass_init, ENE_CATEGORY_MAIN);
    if (pole != NULL) {
        pole->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        pole->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        pole->Efollower_parent = task;
    }

    conveyor = (*ene_util_create_child)(header, ufo_belcon_init, ENE_CATEGORY_COL);
    if (conveyor != NULL) {
        conveyor->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        conveyor->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        conveyor->Escroll_parent = task;
    }

    last = (*ene_util_create_child)(header, ufo_part_idle, ENE_CATEGORY_COL);
    if (last != NULL) {
        last->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        last->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        last->Efollower_parent = task;
    }

    (*tsk_chg)(ufo_game_idle);
}

void ufo_game_idle(Task *task, ObjSolid *obj) {}

void ufo_arm_init(Task *task, ObjSolid *obj)
{
    Task *child;

    PRINTF(("....アームが設置されました。\n"));
    task->Etype2 = 441;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;

    (*ene_util_set_anim)(task, 1, 1.0f / 30, 0);
    (*ene_util_shadow_create)(task, 30, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Ecol_entry = 1;

    obj->sx = 0.2f;
    obj->sy = 0.2f;
    obj->sz = 0.2f;
    obj->tx = -210.0f;
    obj->ty = -10.0f;
    obj->tz = 22.0f;

    child = (*ene_util_create_child)(task, ufo_pole_init, ENE_CATEGORY_MAIN);
    if (child != NULL) {
        child->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        child->Efollower_parent = task;
    }

    (*tsk_chg)(ufo_arm_control);
}

void ufo_arm_control(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CRANE_POWER)) {
        if ((*flag_test_temp)(0)) {
            PRINTF(("アームの右移動開始。\n"));
            obj->tx += 1.0f;
        }

        if ((*flag_test_temp)(1)) {
            PRINTF(("アームの奥移動開始。\n"));
            obj->tz -= 1.0f;
        }

        if (obj->tx > -20.0f) {
            obj->tx = -20.0f;

#ifdef JAPAN_0
            (*SdSet)(0x155);
#else
            (*SdSet)(0x154 | SD_SE_FADE_OUT);
#endif
        }

        if (obj->tz < -100.0f) {
            obj->tz = -100.0f;

#ifdef JAPAN_0
            (*SdSet)(0x155);
#else
            (*SdSet)(0x154 | SD_SE_FADE_OUT);
#endif
        }

        if ((*flag_test_temp)(2) && (*flag_test_temp)(3)) {
            (*flag_set_temp)(14);
            (*SdSet)(0x154);
            (*pl_act_set)(g_pl_1, PL_STATE_IDLE);

            if (obj->tx - 15.0f < -190.0f) {
                (*tsk_chg)(ufo_arm_out_start);
                (*SdSet)(0x154);
            } else {
                task->Eflags_04 |= ENE_FLAG_ANIMATE;
                (*tsk_chg)(ufo_arm_lower_start);
            }
        }
    }
}

void ufo_arm_lower_start(Task *task, ObjSolid *obj)
{
    UFO_ARM_X = obj->tx;
    UFO_ARM_Y = obj->ty;
    UFO_ARM_Z = obj->tz;
    PRINTF(("アームの降下を開始します。\n"));
    (*SdSet)(0x154);

    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(ufo_arm_lower);
    }
}

void ufo_arm_lower(Task *task, ObjSolid *obj)
{
    UFO_ARM_X = obj->tx;
    UFO_ARM_Y = obj->ty;
    UFO_ARM_Z = obj->tz;
    task->Evy = -0.2f;

    if (obj->ty < -20.0f) {
        (*flag_set_temp)(11);
    }
    if (obj->ty > -60.0f) {
        return;
    }

    obj->ty = -60.0f;
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*SdSet)(0x155);
    (*ene_util_set_anim)(task, 1, 1.0f / 30, 0);
    task->Etimer = 60;
    task->Evy = 0.0f;
    (*tsk_chg)(ufo_arm_grab);
}

void ufo_arm_grab(Task *task, ObjSolid *obj)
{
    int grabbed;

    UFO_ARM_X = obj->tx;
    UFO_ARM_Y = obj->ty;
    UFO_ARM_Z = obj->tz;

    if (task->Etimer--) {
        return;
    }

    if (obj->tx > -107.0f && obj->tx < -88.0f && obj->tz > -46.0f && obj->tz < -30.0f) {
        (*flag_set_temp)(6);
        grabbed = (*flag_test_temp)(6);
        PRINTF(("握った！[%d]\n", grabbed));
    }

    (*tsk_chg)(ufo_arm_raise_start);
}

void ufo_arm_raise_start(Task *task, ObjSolid *obj)
{
    UFO_ARM_X = obj->tx;
    UFO_ARM_Y = obj->ty;
    UFO_ARM_Z = obj->tz;

    if (obj->ani_fg & ANI_FG_END) {
        (*flag_set_temp)(7);
        (*SdSet)(0x154);
        (*flag_set)(SAVE_FLAG_CRANE_CLOSED);
        task->Evy = 0.2f;
        (*tsk_chg)(ufo_arm_raise);
    }
}

void ufo_arm_raise(Task *task, ObjSolid *obj)
{
    if (obj->ty < -10.0f) {
        return;
    }

    (*SdSet)(0x155);
    (*flag_set_temp)(8);
    (*flag_clear_temp)(11);
    (*flag_set)(SAVE_FLAG_CRANE_RAISED);

    obj->ty = -10.0f;
    task->Evy = 0.0f;
    (*SdSet)(0x154);
    (*tsk_chg)(ufo_arm_carry);
}

void ufo_arm_carry(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point_xz)(task, -210.0f, -90.0f, 0.5f)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*SdSet)(0x155);
        (*flag_set_temp)(9);
        (*ene_util_set_anim)(task, 1, 1.0f / 30, 0);
        (*tsk_chg)(ufo_arm_open_wait);
    }
}

void ufo_arm_open_wait(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 60;
        (*tsk_chg)(ufo_arm_release_wait);
    }
}

void ufo_arm_release_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*SdSet)(0x154);
    (*tsk_chg)(ufo_arm_return);
}

void ufo_arm_return(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point_xz)(task, -210.0f, 22.0f, 0.5f)) {
        (*SdSet)(0x155);
        task->Etimer = 20;
        (*tsk_chg)(ufo_arm_sink);
    }
}

void ufo_arm_sink(Task *task, ObjSolid *obj)
{
    obj->ty -= 0.5;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 20;
    (*tsk_chg)(ufo_arm_rise);
}

void ufo_arm_rise(Task *task, ObjSolid *obj)
{
    obj->ty += 0.5;

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(ufo_arm_game_end);
}

void ufo_arm_game_end(Task *task, ObjSolid *obj)
{
    PRINTF(("ＵＦＯゲーム終了。リセットします。\n"));
    (*flag_clear_temp)(14);
    (*flag_clear)(SAVE_FLAG_CRANE_AT_PANEL);
    (*flag_set)(SAVE_FLAG_CRANE_LEFT_PANEL);
    (*flag_clear_temp)(0);
    (*flag_clear_temp)(1);
    (*flag_clear_temp)(2);
    (*flag_clear_temp)(3);
    (*flag_clear_temp)(6);
    (*flag_clear_temp)(7);
    (*flag_clear_temp)(9);
    (*tsk_chg)(ufo_arm_control);
}

void ufo_arm_out_start(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*tsk_chg)(ufo_arm_out_wait);
}

void ufo_arm_out_wait(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x154);

    if (obj->ani_fg & ANI_FG_END) {
        task->Evy = -0.2f;
        (*tsk_chg)(ufo_arm_out_lower);
    }
}

void ufo_arm_out_lower(Task *task, ObjSolid *obj)
{
    if (obj->ty > -35.0f) {
        return;
    }

    obj->ty = -35.0f;
    task->Etimer = 30;
    task->Evy = 0.0f;
    (*SdSet)(0x154);
    (*tsk_chg)(ufo_arm_out_close);
}

void ufo_arm_out_close(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 1, 1.0f / 30, 0);
    (*tsk_chg)(ufo_arm_out_raise);
}

void ufo_arm_out_raise(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        task->Evy = 0.2f;
        (*SdSet)(0x154);
        (*tsk_chg)(ufo_arm_out_stop);
    }
}

void ufo_arm_out_stop(Task *task, ObjSolid *obj)
{
    if (obj->ty < -10.0f) {
        return;
    }

    obj->ty = -10.0f;
    task->Evy = 0.0f;
    (*SdSet)(0x155);
    (*tsk_chg)(ufo_arm_carry);
}

void gimmicks_1_nop_2(void) {}

void ufo_pole_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 441;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    PRINTF(("....ポールが設置されました。\n"));
    (*ene_util_set_model)(task, 0);

    obj->sx = obj->sy = obj->sz = 0.2f;
    obj->ty += 101.0f;
    obj->tz -= 140.0f;
    obj->ry = 0x100;
    (*tsk_chg)(ufo_pole_follow);
}

void ufo_pole_follow(Task *task, ObjSolid *obj)
{
    Task *parent = task->Efollower_parent;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    obj->tx = parent_model->tx;
}

void ebisu_camera_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_WIND_UP_CAMERA)) {
        PRINTF(("エビスカメラは回収済です。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    PRINTF(("....エビスカメラが設置されました。\n"));
    task->Etype2 = 979;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->hit_kind = HIT_KIND_TREASURE;

    (*ene_util_set_model)(task, 0);
    (*ene_util_set_atk_sphere)(task, 500, 25, 0);
    obj->sx = obj->sy = obj->sz = 0.2f;
    obj->tx = -99.0f;
    obj->ty = -59.0f;
    obj->tz = -38.0f;
    (*tsk_chg)(ebisu_camera_wait_grab);
}

void ebisu_camera_wait_grab(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    if ((*flag_test_temp)(6)) {
        PRINTF(("....カメラはゲットされました。\n"));
        (*tsk_chg)(ebisu_camera_wait_lift);
    }
}

void ebisu_camera_wait_lift(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(7)) {
        task->Evy = 0.2f;
        (*tsk_chg)(ebisu_camera_rise);
    }
}

void ebisu_camera_rise(Task *task, ObjSolid *obj)
{
    PRINTF(("....カメラ上昇中。\n"));

    if (obj->ty < -10.0f) {
        return;
    }

    task->Evy = 0.0f;
    obj->ty = -10.0f;
    (*tsk_chg)(ebisu_camera_carry);
}

void ebisu_camera_carry(Task *task, ObjSolid *obj)
{
    PRINTF(("....カメラアーム移動中。\n"));

    if (!(*ene_move_to_point_xz)(task, -207.0f, -87.0f, 0.5f)) {
        (*tsk_chg)(ebisu_camera_wait_drop);
        task->Etimer = 12;
        (*tsk_chg)(ebisu_camera_carry_wait);
    }
}

void ebisu_camera_carry_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(ebisu_camera_wait_drop);
}

void ebisu_camera_wait_drop(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(9)) {
        task->Evy = -1.0f;
        (*tsk_chg)(ebisu_camera_drop);
    }
}

void ebisu_camera_drop(Task *task, ObjSolid *obj)
{
    if (obj->ty > -33.0f) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x272, g_cam_main_cam, obj, 10000.0f);
    task->Evy = 0.0f;
    obj->ty = -33.0f;
    (*tsk_chg)(ebisu_camera_jump);
}

void ebisu_camera_jump(Task *task, ObjSolid *obj)
{
    task->Evz = 0.5f;
    PRINTF(("....カメラジャンプ中。\n"));

    if (obj->tz < 40.0f) {
        return;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    (*tsk_chg)(ebisu_camera_land);
}

void ebisu_camera_land(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x272, g_cam_main_cam, obj, 10000.0f);
        (*tsk_chg)(ebisu_camera_stop);
    }
}

void ebisu_camera_stop(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;

    obj->ty = -93.0f;
    PRINTF(("....カメラ停止中。\n"));
    (*tsk_chg)(ebisu_camera_wait_get);
}

void ebisu_camera_wait_get(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*ene_talk_lock_input)();
        (*scTalkStart)(SC_KYOTU_131);
        (*flag_set)(SAVE_FLAG_GOT_WIND_UP_CAMERA);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*ene_util_sparkle_create)(task, 0);
        (*tsk_chg)(ebisu_camera_get_end);
    }
}

void ebisu_camera_get_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
    }
}

void ufo_glass_init(Task *task, ObjSolid *obj)
{
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 100, 50, 50, 50) | ANIME_GLIST_COPY);
    task->Etype2 = 441;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    PRINTF(("....ガラスが設置されました。\n"));
    (*ene_util_set_model)(task, 3);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(ufo_glass_main);
}

void ufo_glass_main(Task *task, ObjSolid *obj)
{
    (*ene_util_env_color_dl)(task, 100, 50, 50, 50);
}

void gimmicks_1_idle_2(Task *task, ObjSolid *obj)
{
    PRINTF(("....球根台が設置されました。\n"));
}

void gimmicks_1_nop_3(void) {}

void ufo_belcon_scroll(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Escroll_t = (task->Escroll_t + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Escroll_gfx, 0,
        model->SegWave[0].data - 0x08000000 + (unsigned int)g_ufo_game_tex_1, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Escroll_s, task->Escroll_t, 0, 0, 0, 0, 5, 6, 0, 0);
}

void ufo_belcon_init(Task *task, ObjSolid *obj)
{
    Task *child;

    PRINTF(("....ベルトコンベアが設置されました。\n"));
    task->Etype2 = 441;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;

    (*ene_util_set_model)(task, 4);
    (*ene_util_set_tex)(task, (unsigned int)g_ufo_game_tex_1, 3, 2);
    obj->tx = -215.0f;
    obj->ty = -48.0f;
    obj->tz = -38.0f;

    child = (*ene_util_create_child)(task, ufo_belcon_side_init, ENE_CATEGORY_COL);
    if (child != NULL) {
        child->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        child->Efollower_parent = task;
    }

    task->Escroll_gfx = (*ene_util_2_scroll_dl_alloc)();
    if (task->Escroll_gfx == NULL) {
        PRINTF(("........ベルトコンベアメモリ確保に失敗しました。\n"));
        (*tsk_kill_self)();
    } else {
        PRINTF(("........ベルトコンベアメモリ確保に成功しました。\n"));
        obj->init_glist = (Gfx *)((unsigned int)task->Escroll_gfx | ANIME_GLIST_COPY);
        (*tsk_chg)(ufo_belcon_main);
    }
}

void ufo_belcon_main(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_CRANE_POWER)) {
        ufo_belcon_scroll(task, 0);
    } else {
        if (obj == g_pl_1->Pfloor_solid) {
            g_pl_1->Ppush_z = 0.6f;
        }

        ufo_belcon_scroll(task, 4);
    }
}

void ufo_belcon_side_idle(Task *task, ObjSolid *obj) {}

void ufo_belcon_side_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 441;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    PRINTF(("....ベルトコンベア固定面が設置されました。\n"));
    (*ene_util_set_model)(task, 5);

    obj->tx = -215.0f;
    obj->ty = -48.0f;
    obj->tz = -38.0f;
    (*tsk_chg)(ufo_belcon_side_idle);
}

void ufo_power_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CRANE_POWER)) {
        PRINTF(("ＵＦＯ電源は既にオン\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model)(task, 1);
        (*stage_setup_light_color)(0xFF, 0xFF, 0xFF);

#ifdef JAPAN_0
        task->Ecol_entry = 0;
#else
        task->Ecol_entry = 1;
#endif

        task->hit_kind = HIT_KIND_NONE;
        (*SdSet)(0x2AD);
        (*tsk_chg)(ufo_power_already_on);
    } else {
        PRINTF(("ＵＦＯ電源スイッチをセットします。\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model)(task, 0);
        (*stage_setup_light_color)(0x78, 0x78, 0xFF);
        task->Ecol_entry = 0;
        task->hit_kind = HIT_KIND_NONE;
        (*tsk_chg)(ufo_power_wait_pl);
    }
}

void ufo_power_wait_pl(Task *task, ObjSolid *obj)
{
    if (obj == g_pl_1->Pfloor_solid && 60.0f < g_ene_mgr.player->tx && g_ene_mgr.player->tx < 90.0f
        && -90.0f < g_ene_mgr.player->tz && g_ene_mgr.player->tz < -65.0f) {
        if (!(*scenario_is_running)()) {
            PRINTF(("電源上方にプレイヤー確認。\n"));
            (*SdSet)(0x2A5);
            (*scTalkStart)(SC_AGITO_213);
            (*tsk_chg)(ufo_power_on);
        }
    }
}

void ufo_power_on(Task *task, ObjSolid *obj)
{
    PRINTF(("ＵＦＯ電源スイッチオン\n"));
    (*flag_set)(SAVE_FLAG_CRANE_POWER);
    (*ene_util_set_model)(task, 1);
    task->Ecol_entry = 1;
    (*stage_setup_light_color)(0xFF, 0xFF, 0xFF);
    (*SdSet)(0x2AD);
    (*tsk_chg)(ufo_power_flash_start);
}

void ufo_power_flash_start(Task *task, ObjSolid *obj)
{
    g_sys_real.pause_disabled = 1;
    (*ene_util_2_fade_create)(task, 255, 255, 255);
    (*tsk_chg)(ufo_power_flash_in);
}

void ufo_power_flash_in(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 50)) {
        (*tsk_chg)(ufo_power_flash_out);
    }
}

void ufo_power_flash_out(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 50)) {
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(ufo_power_done);
    }
}

void ufo_power_done(Task *task, ObjSolid *obj) {}

void gimmicks_1_nop_4(void) {}

void ufo_power_already_on(Task *task, ObjSolid *obj) {}

void gimmicks_1_idle_3(Task *task, ObjSolid *obj) {}

void ufo_part_idle(Task *task, ObjSolid *obj) {}

void gimmicks_1_word_wait(Task *task, ObjSolid *obj)
{
    if (task->Ewait_word_go) {
        (*tsk_chg)(gimmicks_1_word_wait_done);
    }
}

void gimmicks_1_word_wait_done(Task *task, ObjSolid *obj) {}

void ufo_panel_init(Task *task, ObjSolid *obj)
{
    Task *part;
    Task *part2;

    PRINTF(("....操作盤が設置されました。\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->hit_kind = HIT_KIND_NONE;

    (*ene_util_set_model_scaled)(task, 2);
    task->Ecol_entry = 2;
    obj->sx = obj->sy = obj->sz = 0.15f;
    obj->tx = -96.0f;
    obj->ty = -100.0f;
    obj->tz = 86.0f;

    part = (*ene_util_create_child)(task, ufo_right_switch_init, ENE_CATEGORY_COL);
    if (part != NULL) {
        part->Efollower_parent = task;
        part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
    }

    part2 = (*ene_util_create_child)(task, ufo_back_switch_init, ENE_CATEGORY_COL);
    if (part2 != NULL) {
        part2->Efollower_parent = task;
        part2->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        part2->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
    }

    (*tsk_chg)(ufo_panel_main);
}

void ufo_panel_main(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(0xE)) {
        (*flag_set_temp)(0xC);
        (*flag_set)(SAVE_FLAG_CRANE_AT_PANEL);
        (*flag_clear)(SAVE_FLAG_CRANE_LEFT_PANEL);
    }

#ifdef JAPAN_0
    if (-151.0f < g_pl_1_sld->tx && g_pl_1_sld->tx < -30.0f && 34.0f < g_pl_1_sld->tz &&
#else
    if (-170.0f < g_pl_1_sld->tx && g_pl_1_sld->tx < 0.0f && 34.0f < g_pl_1_sld->tz &&
#endif

        g_pl_1_sld->tz < 123.0f) {
        PRINTF(("プレイヤーが操作パネルと接触しました。\n"));
        (*flag_set_temp)(0xC);
        (*flag_set)(SAVE_FLAG_CRANE_AT_PANEL);
        (*flag_clear)(SAVE_FLAG_CRANE_LEFT_PANEL);
    } else {
        (*flag_clear_temp)(0xC);
        (*flag_clear)(SAVE_FLAG_CRANE_AT_PANEL);
        (*flag_set)(SAVE_FLAG_CRANE_LEFT_PANEL);
    }

    if (!(*flag_test)(SAVE_FLAG_CRANE_POWER) && !(*flag_test_temp)(0xF)
        && obj == g_pl_1->Pfloor_solid) {
        (*flag_set_temp)(0xF);
        (*scTalkStart)(SC_AGITO_212);
    }
}

void ufo_right_switch_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 443;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("ＵＦＯ移動スイッチをセットします。\n"));
    PRINTF(("....右行きスイッチがセットされました。\n"));
    (*ene_util_set_model)(task, 0);

    task->Ecol_entry = 0;
    obj->sx = 0.15f;
    obj->sy = 0.15f;
    obj->sz = 0.15f;
    (*tsk_chg)(ufo_right_switch_wait);
}

void ufo_right_switch_wait(Task *task, ObjSolid *obj)
{
    if (obj == g_pl_1->Pfloor_solid && !(*flag_test)(SAVE_FLAG_CRANE_POWER)
        && !(*scenario_is_running)()) {
        return;
    }

    if ((*flag_test)(SAVE_FLAG_CRANE_POWER) && obj == g_pl_1->Pfloor_solid) {
        PRINTF(("右行きスイッチ上方にプレイヤー確認。\n"));
        (*flag_set_temp)(0);
        g_sys_real.pause_disabled = 1;
        (*SdSet)(0x2A5);
        (*SdSet)(0x154);
        task->Etimer = 10;
        (*tsk_chg)(ufo_right_switch_press);
    }
}

void ufo_right_switch_press(Task *task, ObjSolid *obj)
{
    obj->ty -= 0.3;
    (*flag_set_temp)(0);

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(ufo_right_switch_wait_off);
}

void ufo_right_switch_wait_off(Task *task, ObjSolid *obj)
{
    (*flag_set_temp)(0);

    if (obj != g_pl_1->Pfloor_solid) {
        (*SdSet)(0x155);
        g_sys_real.pause_disabled = 0;
        task->Etimer = 10;
        (*tsk_chg)(ufo_right_switch_release);
    }
}

void ufo_right_switch_release(Task *task, ObjSolid *obj)
{
    obj->ty += 0.3;

    if (task->Etimer--) {
        return;
    }

    PRINTF(("右行きスイッチ接続を切ります。\n"));
    (*flag_clear_temp)(0);
    (*flag_set_temp)(2);
    (*tsk_chg)(ufo_right_switch_rearm);
}

void ufo_right_switch_rearm(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(ufo_right_switch_wait);
}

void ufo_back_switch_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 443;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("....奥行きスイッチがセットされました。\n"));
    (*ene_util_set_model)(task, 1);
    task->Ecol_entry = 1;

    obj->sx = 0.15f;
    obj->sy = 0.15f;
    obj->sz = 0.15f;
    (*tsk_chg)(ufo_back_switch_wait);
}

void ufo_back_switch_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CRANE_POWER) && obj == g_pl_1->Pfloor_solid) {
        PRINTF(("奥行きスイッチ上方にプレイヤー確認。\n"));
        (*flag_set_temp)(1);
        (*SdSet)(0x2A5);
        (*SdSet)(0x154);
        g_sys_real.pause_disabled = 1;
        task->Etimer = 10;
        (*tsk_chg)(ufo_back_switch_press);
    }
}

void ufo_back_switch_press(Task *task, ObjSolid *obj)
{
    obj->ty -= 0.3;
    (*flag_set_temp)(1);

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(ufo_back_switch_wait_off);
}

void ufo_back_switch_wait_off(Task *task, ObjSolid *obj)
{
    (*flag_set_temp)(1);

    if (obj != g_pl_1->Pfloor_solid) {
        (*SdSet)(0x155);
        g_sys_real.pause_disabled = 1;
        task->Etimer = 10;
        (*tsk_chg)(ufo_back_switch_release);
    }
}

void ufo_back_switch_release(Task *task, ObjSolid *obj)
{
    obj->ty += 0.3;

    if (task->Etimer--) {
        return;
    }

    PRINTF(("奥行きスイッチ接続を切ります。\n"));
    (*flag_clear_temp)(1);
    (*flag_set_temp)(3);
    (*tsk_chg)(ufo_back_switch_rearm);
}

void ufo_back_switch_rearm(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(ufo_back_switch_wait);
}

void ufo_cam_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    UfoCamWork *L;
    Task *cam;

    if ((*flag_test_temp)(12)) {
        PRINTF(("▼ＵＦＯカメラスタート▼\n"));
        UFO_CAM_WORK(task)->unk_0c = 0;
        (*dracam_hide_pl_cam)();
        L = UFO_CAM_WORK(task);
        cam = (*dracam_create)(task, 0);
        L->cam = cam;
        (*dracam_get_cam)(L->cam);
        (*dracam_set_cam)(L->cam, key);
        (*tsk_chg)(ufo_cam_main);
    }
}

void ufo_cam_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    UfoCamWork *L = UFO_CAM_WORK(task);
    Task *cam;

    if (!(*flag_test_temp)(12)) {
        cam = L->cam;
        if (cam != NULL) {
            L->cam = (*dracam_destroy)(cam);
        }

        (*dracam_show_pl_cam)();
        g_cam_task->Ctarget_blend_frames = 30;
        (*tsk_chg)(ufo_cam_init);
    } else if (!(*flag_test)(SAVE_FLAG_CRANE_EXPLAINED) && (*flag_test)(SAVE_FLAG_CRANE_POWER)) {
        PRINTF(("説明モード\n"));
        (*flag_set)(SAVE_FLAG_CRANE_EXPLAINED);
        (*tsk_chg)(ufo_cam_explain);
    } else if ((*flag_test_temp)(14)) {
        PRINTF(("移動カメラモード\n"));
        (*tsk_chg)(ufo_cam_play_view);
    } else {
        (*dracam_set_view)(L->cam, 0x1600);
        (*dracam_move_pos)(L->cam, -11.0f, 45.0f, 185.0f);
        (*dracam_move_ipos)(L->cam, -103.0f, -37.0f, 13.0f);
        (*dracam_copy_cam)(L->cam, key);
    }
}

void gimmicks_1_nop_5(void) {}

void gimmicks_1_nop_6(void) {}

void gimmicks_1_nop_7(void) {}

void gimmicks_1_nop_8(void) {}

void gimmicks_1_nop_9(void) {}

void gimmicks_1_nop_10(void) {}

void gimmicks_1_nop_11(void) {}

void gimmicks_1_nop_12(void) {}

void ufo_cam_explain(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    UfoCamWork *L = UFO_CAM_WORK(task);
    Task *cam;

    PRINTF(("説明カメラモード\n"));
    (*ene_talk_lock_input)();
    cam = L->cam;
    (*dracam_move_pos)(cam, -100.0f, -47.0f, -67.0f);
    (*dracam_move_ipos)(L->cam, -88.0f, -82.0f, 100.0f);
    (*dracam_copy_cam)(L->cam, node);

    (*scTalkStart)(SC_AGITO_214);
    (*tsk_chg)(ufo_cam_explain_end);
}

void ufo_cam_explain_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        PRINTF(("通常モード\n"));
        (*ene_talk_unlock_input)();
        (*tsk_chg)(ufo_cam_main);
    }
}

void ufo_cam_play_view(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    UfoCamWork *L = UFO_CAM_WORK(task);
    int done;

    (*ene_talk_lock_input)();
    g_sys_real.pause_disabled = 1;
    g_pl_1_sld->tx = -97.0f;
    g_pl_1_sld->ty = -75.0f;
    g_pl_1_sld->tz = 84.0f;
    g_pl_1_sld->ry = 0x100;

    (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
    (*dracam_move_pos)(L->cam, -231.0f, 16.0f, 76.0f);
    (*dracam_move_ipos)(L->cam, -150.0f, -10.0f, -20.0f);

    if ((*flag_test_temp)(0xB)) {
        (*dracam_move_ipos)(L->cam, UFO_ARM_X, UFO_ARM_Y, UFO_ARM_Z);
    }

    (*dracam_copy_cam)(L->cam, key);
    done = (*flag_test)(SAVE_FLAG_CRANE_LEFT_PANEL);
    if (done) {
        (*ene_talk_unlock_input)();
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(ufo_cam_main);
    }
}

void gimmicks_1_nop_13(void) {}

void gimmicks_1_nop_14(void) {}

void gimmicks_1_nop_15(void) {}

void morph_asiba_init(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチで変形する足場をセットします。要[asiba5]\n"));
    task->Etype2 = 507;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    if (task->Eswitch_asiba_kind == 0 || task->Eswitch_asiba_kind == 1
        || task->Eswitch_asiba_kind == 2 || task->Eswitch_asiba_kind == 3
        || task->Eswitch_asiba_kind == 4 || task->Eswitch_asiba_kind == 5) {
        (*ene_util_set_model_scaled)(task, 1);
        task->Ecol_entry = 1;
    } else if (task->Eswitch_asiba_kind == 6 || task->Eswitch_asiba_kind == 7
               || task->Eswitch_asiba_kind == 8 || task->Eswitch_asiba_kind == 9
               || task->Eswitch_asiba_kind == 10 || task->Eswitch_asiba_kind == 11) {
        (*ene_util_set_model_scaled)(task, 3);
        task->Ecol_entry = 3;
    }

    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg)(morph_asiba_wait_switch);
}

void morph_asiba_wait_switch(Task *task, ObjSolid *obj)
{
    if (!(*flag_test_temp)(task->Eswitch_asiba_flag)) {
        return;
    }

    PRINTF(("スイッチオンを確認しました。\n"));
    (*SdSet)(0x154);

    if (task->Eswitch_asiba_kind == 0) {
        (*ene_move_glide_init)(task, -115.0f, -45.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 1) {
        (*ene_move_glide_init)(task, -105.0f, -55.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 2) {
        (*ene_move_glide_init)(task, -95.0f, -65.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 3) {
        (*ene_move_glide_init)(task, -85.0f, -75.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 4) {
        (*ene_move_glide_init)(task, -75.0f, -85.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 5) {
        (*ene_move_glide_init)(task, -65.0f, -95.0f, 0.0f, 120);
    } else if (task->Eswitch_asiba_kind == 6) {
        (*ene_move_glide_init)(task, 90.0f, -150.0f, 150.0f, 120);
    } else if (task->Eswitch_asiba_kind == 7) {
        (*ene_move_glide_init)(task, 68.0f, -130.0f, 150.0f, 120);
    } else if (task->Eswitch_asiba_kind == 8) {
        (*ene_move_glide_init)(task, 46.0f, -110.0f, 150.0f, 120);
    } else if (task->Eswitch_asiba_kind == 9) {
        (*ene_move_glide_init)(task, 24.0f, -90.0f, 150.0f, 120);
    } else if (task->Eswitch_asiba_kind == 10) {
        (*ene_move_glide_init)(task, 2.0f, -70.0f, 150.0f, 120);
    } else if (task->Eswitch_asiba_kind == 11) {
        (*ene_move_glide_init)(task, -20.0f, -50.0f, 150.0f, 120);
    }

    (*tsk_chg)(morph_asiba_move);
}

void morph_asiba_move(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_asiba_kind == 0) {
        if (!(*ene_move_glide_check)(task, -115.0f, -45.0f, 0.0f, 120)) {
            (*SdSet)(0x155);
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 1) {
        if (!(*ene_move_glide_check)(task, -105.0f, -55.0f, 0.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 2) {
        if (!(*ene_move_glide_check)(task, -95.0f, -65.0f, 0.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 3) {
        if (!(*ene_move_glide_check)(task, -85.0f, -75.0f, 0.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 4) {
        if (!(*ene_move_glide_check)(task, -75.0f, -85.0f, 0.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 5) {
        if (!(*ene_move_glide_check)(task, -65.0f, -95.0f, 0.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 6) {
        if (!(*ene_move_glide_check)(task, 90.0f, -150.0f, 150.0f, 120)) {
            (*SdSet)(0x155);
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 7) {
        if (!(*ene_move_glide_check)(task, 68.0f, -130.0f, 150.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 8) {
        if (!(*ene_move_glide_check)(task, 46.0f, -110.0f, 150.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 9) {
        if (!(*ene_move_glide_check)(task, 24.0f, -90.0f, 150.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 10) {
        if (!(*ene_move_glide_check)(task, 2.0f, -70.0f, 150.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    } else if (task->Eswitch_asiba_kind == 11) {
        if (!(*ene_move_glide_check)(task, -20.0f, -50.0f, 150.0f, 120)) {
            (*tsk_chg)(morph_asiba_stop);
        }
    }
}

void morph_asiba_stop(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
}

void switch_asiba_init(Task *task, ObjSolid *obj)
{
    PRINTF(("スイッチで出現する足場をセットします。要[asiba5]\n"));
    task->Etype2 = 507;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    (*ene_util_set_model_scaled)(task, 5);
    task->Ecol_entry = 5;
    obj->sx = obj->sy = obj->sz = 1.0f;

    if ((*flag_test)(task->Eswitch_asiba_flag)) {
        (*tsk_chg)(switch_asiba_in_place);
    } else {
        (*tsk_chg)(switch_asiba_wait_flag);
    }
}

void switch_asiba_wait_flag(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_asiba_kind == 0) {
        if ((*flag_test)(task->Eswitch_asiba_flag)) {
            PRINTF(("[game1_5st186_Switch]オンを確認しました。\n"));
            (*SdSet)(0x154);
            (*tsk_chg)(switch_asiba_move);
        }
    } else if (task->Eswitch_asiba_kind == 1) {
        if ((*flag_test)(task->Eswitch_asiba_flag)) {
            PRINTF(("[game1_5st187_Switch]を確認しました。\n"));
            (*SdSet)(0x154);
            (*tsk_chg)(switch_asiba_move);
        }
    } else if (task->Eswitch_asiba_kind == 2 || task->Eswitch_asiba_kind == 3
               || task->Eswitch_asiba_kind == 4 || task->Eswitch_asiba_kind == 5
               || task->Eswitch_asiba_kind == 6 || task->Eswitch_asiba_kind == 7) {
        if ((*flag_test)(task->Eswitch_asiba_flag)) {
            PRINTF(("[game1_5st189_Dkey]を確認しました。\n"));

            if (task->Eswitch_asiba_kind == 2) {
                (*SdSet)(0x154);
            }

            (*tsk_chg)(switch_asiba_move);
        }
    }
}

void switch_asiba_move(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_asiba_kind == 0) {
        if (!(*ene_move_to_point)(task, 130.0f, 38.0f, -190.0f, 0.1f)) {
            (*SdSet)(0x155);
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 1) {
        if (!(*ene_move_to_point)(task, -159.0f, -72.0f, -175.0f, 0.1f)) {
            (*SdSet)(0x155);
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 2) {
        (*ene_move_glide_init)(task, 0.0f, 138.0f, 110.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    } else if (task->Eswitch_asiba_kind == 3) {
        (*ene_move_glide_init)(task, 0.0f, 128.0f, 98.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    } else if (task->Eswitch_asiba_kind == 4) {
        (*ene_move_glide_init)(task, 0.0f, 118.0f, 86.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    } else if (task->Eswitch_asiba_kind == 5) {
        (*ene_move_glide_init)(task, 0.0f, 108.0f, 74.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    } else if (task->Eswitch_asiba_kind == 6) {
        (*ene_move_glide_init)(task, 0.0f, 98.0f, 62.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    } else if (task->Eswitch_asiba_kind == 7) {
        (*ene_move_glide_init)(task, 0.0f, 88.0f, 50.0f, 121);
        (*tsk_chg)(switch_asiba_move_far);
    }
}

void switch_asiba_move_far(Task *task, ObjSolid *obj)
{
    if (task->Eswitch_asiba_kind == 2) {
        if (!(*ene_move_glide_check)(task, 0.0f, 138.0f, 110.0f, 121)) {
            (*SdSet)(0x155);
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 3) {
        if (!(*ene_move_glide_check)(task, 0.0f, 128.0f, 98.0f, 121)) {
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 4) {
        if (!(*ene_move_glide_check)(task, 0.0f, 118.0f, 86.0f, 121)) {
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 5) {
        if (!(*ene_move_glide_check)(task, 0.0f, 108.0f, 74.0f, 121)) {
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 6) {
        if (!(*ene_move_glide_check)(task, 0.0f, 98.0f, 62.0f, 121)) {
            (*tsk_chg)(switch_asiba_in_place);
        }
    } else if (task->Eswitch_asiba_kind == 7) {
        if (!(*ene_move_glide_check)(task, 0.0f, 88.0f, 50.0f, 121)) {
            (*tsk_chg)(switch_asiba_in_place);
        }
    }
}

void switch_asiba_in_place(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if (task->Eswitch_asiba_kind == 0) {
        obj->tx = 130.0f;
        obj->ty = 38.0f;
        obj->tz = -190.0f;
    } else if (task->Eswitch_asiba_kind == 1) {
        obj->tx = -159.0f;
        obj->ty = -72.0f;
        obj->tz = -175.0f;
    } else if (task->Eswitch_asiba_kind == 2) {
        obj->tx = 0.0f;
        obj->ty = 138.0f;
        obj->tz = 110.0f;
    } else if (task->Eswitch_asiba_kind == 3) {
        obj->tx = 0.0f;
        obj->ty = 128.0f;
        obj->tz = 98.0f;
    } else if (task->Eswitch_asiba_kind == 4) {
        obj->tx = 0.0f;
        obj->ty = 118.0f;
        obj->tz = 86.0f;
    } else if (task->Eswitch_asiba_kind == 5) {
        obj->tx = 0.0f;
        obj->ty = 108.0f;
        obj->tz = 74.0f;
    } else if (task->Eswitch_asiba_kind == 6) {
        obj->tx = 0.0f;
        obj->ty = 98.0f;
        obj->tz = 62.0f;
    } else if (task->Eswitch_asiba_kind == 7) {
        obj->tx = 0.0f;
        obj->ty = 88.0f;
        obj->tz = 50.0f;
    }
}

void glass5_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 150, 100, 100, 230)
                              | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    obj->sx = obj->sy = obj->sz = 1.0f;

    if (task->Eglass_kind == 0) {
        (*ene_util_set_model)(task, 0);
    } else if (task->Eglass_kind == 1) {
        (*ene_util_set_model)(task, 1);
    } else if (task->Eglass_kind == 2) {
        (*ene_util_set_model)(task, 2);
    } else if (task->Eglass_kind == 3) {
        (*ene_util_set_model)(task, 3);
    } else if (task->Eglass_kind == 4) {
        (*ene_util_set_model)(task, 4);
    } else if (task->Eglass_kind == 5) {
        (*ene_util_set_model)(task, 5);
    }

    PRINTF(("５ステガラスが設置されました。\n"));
    (*tsk_chg)(glass5_main);
}

void glass5_main(Task *task, ObjSolid *obj)
{
    (*ene_util_env_color_dl)(task, 150, 100, 100, 230);
}

void ufo_belcon_scroll_2(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Escroll_t = (task->Escroll_t + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Escroll_gfx, 0,
        model->SegWave[0].data - 0x08000000 + (unsigned int)g_ufo_game_tex_1, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Escroll_s, task->Escroll_t, 0, 0, 0, 0, 5, 6, 0, 0);
}

void blade_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)g_gimmicks_1_blade_dl | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Etimer = task->Eemitter_delay;
    PRINTF(("刃物をセットします。\n"));

    if (task->Eemitter_kind == 0) {
        obj->tx = -40.0f;
        obj->ty = 18.0f;
        obj->tz = -190.0f;
        obj->rx = 0x4B;
    }

    if (task->Eemitter_kind == 1) {
        obj->tx = -40.0f;
        obj->ty = 5.0f;
        obj->tz = -190.0f;
        obj->rx = 0x4B;
    }

    (*tsk_chg)(blade_delay);
}

void blade_delay(Task *task, ObjSolid *obj)
{
    if ((task->Etimer -= 2) <= 0) {
        (*tsk_chg)(blade_launch);
    }
}

void blade_launch(Task *task, ObjSolid *obj)
{
    Task *child = (Task *)(*ene_move_bullet_create)(task, blade_shot_init, ENE_CATEGORY_TOUCH, 0.0f,
                                                    0.0f, 0.0f, 0);

    if (child != NULL) {
        (*sd_location_play_solid_yaw_range)(0x271, g_cam_main_cam, obj, 400.0f);
        child->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        child->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        child->Efollower_parent = task;
    }

    task->Etimer = task->Eemitter_interval;
    (*tsk_chg)(blade_interval);
}

void blade_interval(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(blade_launch);
}

void blade_shot_init(Task *task, ObjSolid *obj)
{
    Task *parent = (Task *)task->Efollower_parent;
    Task *base = task;

#if defined(JAPAN_0) || defined(JAPAN_1)
    obj->init_glist =
        (Gfx *)((unsigned int)g_gimmicks_1_blade_dl | ANIME_GLIST_COPY | ANIME_GLIST_LOOKAT);
#else
    obj->init_glist = (Gfx *)((unsigned int)g_gimmicks_1_blade_dl | ANIME_GLIST_COPY);
#endif

    base->Etype2 = 413;
    base->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    base->Etimer = 120;

    (*ene_util_set_anim)(base, 0, 1.0f, 0);
    (*ene_util_set_hit_model)(base, 1);
    base->hit_kind = HIT_KIND_BODY;
    obj->sx = obj->sy = obj->sz = 0.1f;

    if (parent->Eemitter_speed == 0) {
        base->Evx = (*trig_sin)(obj->ry) * 2.0;
        base->Evz = (*trig_cos)(obj->ry) * 2.0;
    }

    if (parent->Eemitter_speed == 1) {
        base->Evx = (*trig_sin)(obj->ry) * 4.0;
        base->Evz = (*trig_cos)(obj->ry) * 4.0;
    }

    if (parent->Eemitter_speed == 2) {
        base->Evx = (*trig_sin)(obj->ry) * 6.0;
        base->Evz = (*trig_cos)(obj->ry) * 6.0;
    }

    (*tsk_chg)(blade_shot_fly);
}

void blade_shot_fly(Task *task, ObjSolid *obj)
{
    Task *parent = (Task *)task->Efollower_parent;

    if (parent->Eemitter_kind == 0) {
        obj->rx = 0x4B;

        if (!(*ene_move_to_point)(task, -40.0f, -154.0f, 160.0f, 2.0f)) {
            (*tsk_kill_self_and_children)();
        }
    } else if (parent->Eemitter_kind == 1) {
        obj->rx = 0x4B;

        if (!(*ene_move_to_point)(task, -40.0f, -167.0f, 160.0f, 4.0f)) {
            (*tsk_kill_self_and_children)();
        }
    } else if (parent->Eemitter_kind == 2) {
        obj->rx = 0;

        if (task->Etimer--) {
            return;
        }

        (*tsk_kill_self_and_children)();
    }
}

void gimmicks_1_idle_4(Task *task, ObjSolid *obj) {}

void gimmicks_1_idle_5(Task *task, ObjSolid *obj) {}

void gimmicks_1_idle_6(Task *task, ObjSolid *obj) {}

void propeller_init(Task *task, ObjSolid *obj)
{
    Task *part;
    ObjSolid *part_model;
    Gfx *list;

    PRINTF(("プロペラをセットします。\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_model_scaled)(task, 1);
    task->Ecol_entry = 0;

    obj->sx = 0.12f;
    obj->sy = 0.12f;
    obj->sz = 0.12f;

    list = (Gfx *)((unsigned int)g_ene_move_fog_dl | ANIME_GLIST_RELOAD);
    obj->init_glist = list;

    part = (*ene_util_create_child)(task, propeller_part_turn, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        part_model = (ObjSolid *)part->obj_head;
        part->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
        (*ene_util_set_model)(part, 0);
        part_model->init_glist = list;
    }

    (*tsk_chg)(propeller_idle);
}

void propeller_idle(Task *task, ObjSolid *obj) {}

void gimmicks_1_nop_16(void) {}

void propeller_part_turn(Task *task, ObjSolid *obj)
{
    obj->rx = (obj->rx + 0x20) & 0x3FF;
    obj->sx = obj->sy = obj->sz = 0.12f;
}

void gimmicks_1_nop_17(void) {}

void sub_entrance_idle(Task *task, ObjSolid *obj) {}

void sub_entrance_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_THAISAMBA_BEATEN)) {
        PRINTF(("潜水艦城入口は爆破されました。\n"));
        (*tsk_chg)(sub_entrance_idle);
        return;
    }

    PRINTF(("４ステ入口をセットします。[vram_stone]の展開が必要\n"));
    task->Etype2 = 591;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;

    (*ene_util_set_model_scaled)(task, 4);
    task->Ecol_entry = 2;
    obj->sx = 1.0f;
    obj->sy = 1.0f;
    obj->sz = 1.0f;
    obj->tx = -602.0f;
    obj->ty = -84.0f;
    obj->tz = -48.0f;
    obj->ry = 0x37F;
    (*tsk_chg)(sub_entrance_idle);
}

void entrance_sign_init(Task *task, ObjSolid *obj)
{
    PRINTF(("４ステ入口表示をセットします。\n"));
    task->Elamp_alpha = 0;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Elamp_alpha, 0, 0xC8, 0)
                | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;

    if (task->Elamp_kind == 0) {
        (*ene_util_set_model_scaled)(task, 0);
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    if (task->Elamp_kind == 1) {
        (*ene_util_set_model_scaled)(task, 0);
        obj->sx = obj->sy = obj->sz = 0.05f;
    }

    if (task->Elamp_kind == 2) {
        (*ene_util_set_model_scaled)(task, 1);
        obj->sx = obj->sy = obj->sz = 0.1f;
    }

    (*tsk_chg)(entrance_sign_red_up);
}

void entrance_sign_red_up(Task *task, ObjSolid *obj)
{
    task->Elamp_alpha += 8;
    (*ene_util_env_color_dl)(task, task->Elamp_alpha, 0xC8, 0, 0);

    if (task->Elamp_alpha >= 0xF0) {
        task->Elamp_alpha = 0xF0;
        (*tsk_chg)(entrance_sign_red_down);
    }
}

void entrance_sign_red_down(Task *task, ObjSolid *obj)
{
    task->Elamp_alpha -= 8;
    (*ene_util_env_color_dl)(task, task->Elamp_alpha, 0xC8, 0, 0);

    if (task->Elamp_alpha <= 8) {
        task->Elamp_alpha = 8;
        (*tsk_chg)(entrance_sign_blue_up);
    }
}

void entrance_sign_blue_up(Task *task, ObjSolid *obj)
{
    task->Elamp_alpha += 8;
    (*ene_util_env_color_dl)(task, task->Elamp_alpha, 0, 0, 0xC8);

    if (task->Elamp_alpha >= 0xF0) {
        task->Elamp_alpha = 0xF0;
        (*tsk_chg)(entrance_sign_blue_down);
    }
}

void entrance_sign_blue_down(Task *task, ObjSolid *obj)
{
    task->Elamp_alpha -= 8;
    (*ene_util_env_color_dl)(task, task->Elamp_alpha, 0, 0, 0xC8);

    if (task->Elamp_alpha <= 8) {
        task->Elamp_alpha = 8;
        (*tsk_chg)(entrance_sign_red_up);
    }
}

void pillar5_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("５ステ回転柱をセットします。\n"));
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->ry = 1;
    obj->sx = obj->sy = obj->sz = 0.1f;
    obj->tz = obj->tx = 0.0f;
    obj->ty = -272.0f;
    (*tsk_chg)(pillar5_wait);
}

void pillar5_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(0)) {
        task->Evy = 0.3f;
        (*SdSet)(0x2AD);
        (*tsk_chg)(pillar5_spin);
    }
}

void pillar5_spin(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 2) & 0x3FF;

    if (obj->ty > 80.0f) {
        task->Evy = 0.0f;
    }
}

void miracle_moon_init(Task *task, ObjSolid *obj)
{
    if (!(*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        PRINTF(("ミラクルムーンをセットします。 [miracle_item]\n"));
        task->Etype2 = 848;
        obj->tx = 80.0f;
        obj->ty = 20.0f;
        obj->tz = 0.0f;
        (*tsk_chg)(miracle_moon_wait_appear);
    }
}

void miracle_moon_wait_appear(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_GONE)) {
        PRINTF(("仁王は死にました。ミラクルムーンをセットします。\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        (*ene_util_set_model_scaled)(task, 2);
        (*ene_util_set_atk_sphere)(task, 500, 25, 0);
        obj->sx = obj->sy = obj->sz = 0.2f;
        task->hit_kind = HIT_KIND_TREASURE;
        task->Etimer = 90;
        (*SdSet)(0x39);
        (*tsk_chg)(miracle_moon_wait_fall);
    }
}

void miracle_moon_wait_fall(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 0x20) & 0x3FF;

    if (task->Etimer == 20) {
        (*flag_set)(SAVE_FLAG_MIRACLE_MOON_FELL);
    }
    if (task->Etimer--) {
        return;
    }

    PRINTF(("ミラクルムーンは落下します。\n"));
    (*SdSet)(0x12D);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 10;
    (*tsk_chg)(miracle_moon_fall);
}

void miracle_moon_fall(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 8) & 0x3FF;

    if (!(g_sys->game_loops_count & 3)) {
        (*ene_util_sparkle_create)(task, 0);
    }
    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*tsk_chg)(miracle_moon_get);
    }
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*tsk_chg)(miracle_moon_wait_get);
    }
}

void miracle_moon_wait_get(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    unsigned short held = g_sys->controller[1].btn_held_down;

    if (!(held & A_BUTTON) && (held & Z_TRIG)) {
#else
    unsigned short held = g_sys->controller[2].btn_held_down;

    if ((held & R_TRIG) && (held & L_TRIG)) {
#endif

        obj->ry = (obj->ry + 0x80) & 0x3FF;
    } else {
        obj->ry = (obj->ry + 8) & 0x3FF;
    }

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        task->Eflags_04 = 0;
        (*tsk_chg)(miracle_moon_get);
    }
}

void miracle_moon_get(Task *task, ObjSolid *obj)
{
    PRINTF(("ミラクルムーンをゲットしました。\n"));
    (*scTalkStart)(SC_KYOTU_113);
    (*SdSet)(0x26B);
    (*ene_talk_lock_input)();
    (*ene_util_sparkle_create)(task, 0);
    (*tsk_chg)(miracle_moon_get_end);
}

void miracle_moon_get_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
        (*flag_set)(SAVE_FLAG_GOT_MIRACLE_MOON);
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void rotating_room_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("５ステ回転部屋をセットします。\n"));
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 1.0f;
    obj->tx = 0.0f;
    obj->ty = 0.0f;
    obj->tz = 0.0f;

    task->Etimer = 360;
    task->Eroom_step = 1.0f;
    (*tsk_chg)(rotating_room_spin);
}

void rotating_room_spin(Task *task, ObjSolid *obj)
{
    obj->rz += 2;

    if (obj->rz < (int)task->Eroom_step * 128) {
        return;
    }

    obj->rz &= ANGLE_MASK;
    task->Etimer = 30;
    (*SdSet)(0x2A0);
    (*tsk_chg)(rotating_room_pause);
}

void rotating_room_pause(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eroom_step += 1.0f;

    if (task->Eroom_step > 8.0f) {
        task->Eroom_step = 1.0f;
    }

    (*tsk_chg)(rotating_room_spin);
}

void enemy_fusuma_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 575;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("５ステ敵発生ふすまをセットします。[ tobira5 ]\n"));
    (*ene_util_set_anim)(task, 14, 0.02f, 0);
    task->Ecol_entry = 5;

    obj->sx = 0.1f;
    obj->sy = 0.1f;
    obj->sz = 0.1f;

    task->Etimer = 60;
    (*tsk_chg)(enemy_fusuma_open);
}

void enemy_fusuma_open(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*SdSet)(0x124);
    (*tsk_chg)(enemy_fusuma_opened);
}

void enemy_fusuma_opened(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 90;
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        (*ene_util_set_anim)(task, 14, 0.05f, 0);
        (*tsk_chg)(enemy_fusuma_spawn);
    }
}

void enemy_fusuma_spawn(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer == 30 && task->Espawn_words_word0 == 1) {
        (*ene_util_smoke_in_front)(task, 1.0f);
        child = (*apper_set)(task, 0xFC, ENE_CATEGORY_ENEMY);
        if (child != NULL) {
            ObjSolid *child_model = (ObjSolid *)child->obj_head;

            child->Espawn_words_word0 = 0x39;
            child->Espawn_words_word1 = 1;
            child_model->tx = 0.0f;
            child_model->ty = 0.0f;
            child_model->tz = 0.0f;
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*SdSet)(0x124);
    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*tsk_chg)(enemy_fusuma_close);
}

void enemy_fusuma_close(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 14, 0.05f, 0);
        task->Etimer = 60;
        (*tsk_chg)(enemy_fusuma_open);
    }
}

void hanging_ceiling_init(Task *task, ObjSolid *obj)
{
    PRINTF(("吊り天井をセットします。\n"));
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    if (task->Elift_mode == 1) {
        task->Eflags_04 =
            ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 =
            ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    }

    task->Elift_top_y = obj->ty;
    task->Egravity = 10;

    if (task->Elift_quiet == 1) {
        task->Etype2 = 420;
        task->Ecol_entry = 0;
        (*ene_util_set_anim)(task, 2, 1.0f, 0);
        obj->sx = 1.0f;
        obj->sy = 1.0f;
        obj->sz = 1.0f;
    } else {
        (*ene_util_set_anim)(task, 0, 0.0f, 2);
        task->Ecol_entry = 0;
        obj->sx = 0.2f;
        obj->sy = 0.2f;
        obj->sz = 0.2f;
    }

    task->hit_kind = HIT_KIND_FATAL;
    task->Etimer = task->Elift_first_wait;
    if (task->Etimer == 0) {
        task->Etimer = 1;
    }

    (*tsk_chg)(hanging_ceiling_wait);
}

void hanging_ceiling_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }
    if (task->Elift_mode == 1) {
        return;
    }
    if (task->Elift_mode == 2) {
        task->Etimer = task->Elift_wait;
    }

    if (task->Elift_quiet == 1) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                        | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                        | ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                        | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                        | ENE_FLAG_RIDEABLE;
    }

    (*tsk_chg)(hanging_ceiling_check_pl);
}

void hanging_ceiling_check_pl(Task *task, ObjSolid *obj)
{
    if (task->Elift_quiet == 0 && hanging_ceiling_is_pl_under(task, task->Elift_quiet, 37.0f)) {
        PRINTF(("プレーヤーが下にいる\n"));
        g_pl_1->Pkill_req = 1;
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    }

    if (task->Elift_quiet == 1 && hanging_ceiling_is_pl_under(task, task->Elift_quiet, 33.0f)) {
        PRINTF(("プレーヤーが下にいる\n"));
        g_pl_1->Pkill_req = 1;
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    }

    if (task->Elift_mode == 2) {
        if (task->Etimer--) {
            return;
        }
        if (task->Elift_quiet == 0) {
            (*SdSet)(0x15C);
        }

        task->Evy = 0.0f;
        task->Etimer = task->Elift_top_wait;
        task->Eflags_04 &= ~ENE_FLAG_GRAVITY;
        (*tsk_chg)(hanging_ceiling_rise_start);

        return;
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Elift_quiet == 0) {
            (*SdSet)(0x15C);
        } else {
            (*sd_location_play_solid_yaw_range)(0x2A0, g_cam_main_cam, obj, 800.0f);
        }

        task->Eflags_04 &= ~(ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY);
        task->Etimer = task->Elift_top_wait;
        if (task->Etimer == 0) {
            task->Etimer = 1;
        }

        (*tsk_chg)(hanging_ceiling_rise_start);
    }
}

void hanging_ceiling_rise_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }
    if (!task->Elift_quiet) {
        (*SdSet)(0x256);
    }

    task->Evy = 0.3f;
    (*tsk_chg)(hanging_ceiling_rise);
}

void hanging_ceiling_rise(Task *task, ObjSolid *obj)
{
    if (obj->ty < task->Elift_top_y) {
        return;
    }

    obj->ty = task->Elift_top_y;
    task->Etimer = task->Elift_top_wait;
    task->Evy = 0.0f;

    if (task->Etimer == 0) {
        task->Etimer = 1;
    }

    (*tsk_chg)(hanging_ceiling_rewait);
}

void hanging_ceiling_rewait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 1;
    (*tsk_chg)(hanging_ceiling_wait);
}

int hanging_ceiling_is_pl_under(Task *task, int test, float range)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    (*ene_util_set_pl)(task);

    switch (test) {
        case 0:
            if (model->tx + range > task->Eplayer->tx && model->tx - range < task->Eplayer->tx
                && model->tz + range > task->Eplayer->tz && model->tz - range < task->Eplayer->tz &&
#ifdef JAPAN_0
                model->ty - 10.0f + 2.0f <= task->Eplayer->ty + task->height / 10.0f &&
#else
                model->ty - 10.0f + 2.0f <= task->Eplayer->ty + task->Eplayer->sx * task->height &&
#endif
                task->Eplayer->ty <= model->ty - 10.0f + 2.0f
                && task->Eplayer->ty <= model->ty + 20.0f && g_pl_1->Pground_kind != 0) {
                return 1;
            }
            break;

        case 1:
            if ((*ene_move_is_pl_within_xz)(task, range) &&
#ifdef JAPAN_0
                model->ty - 10.0f + 2.0f <= task->Eplayer->ty + task->height / 10.0f &&
#else
                model->ty - 10.0f + 2.0f <= task->Eplayer->ty + task->Eplayer->sx * task->height &&
#endif
                task->Eplayer->ty <= model->ty - 10.0f + 2.0f
                && task->Eplayer->ty <= model->ty + 20.0f && g_pl_1->Pground_kind != 0) {
                return 1;
            }
            break;

        default:
            return 0;
    }

    return 0;
}

void wave5_scroll(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Escroll_t = (task->Escroll_t + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Escroll_gfx, 0,
        model->SegWave[0].data - 0x08000000 + (unsigned int)g_asiba5_uni_tex_2, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Escroll_s, task->Escroll_t, 0, 0, 0, 0, 5, 5, 0, 0);
}

void wave5_idle(Task *task, ObjSolid *obj)
{
    PRINTF(("５ステ波流れをセットします。\n"));
    PRINTF(("1５ステ波流れ。\n"));
    PRINTF(("2５ステ波流れ。\n"));
    PRINTF(("3５ステ波流れ。\n"));
    PRINTF(("........メモリ確保に失敗しました。\n"));
    PRINTF(("........メモリ確保に成功しました。\n"));
    PRINTF(("5５ステ波流れ。\n"));
    PRINTF(("6５ステ波流れ。\n"));
    PRINTF(("7５ステ波流れ。\n"));
    PRINTF(("8５ステ波流れ。\n"));
}

void wave5_main(Task *task, ObjSolid *obj)
{
    (*wave5_scroll)(task, 4);
}

void magma5_scroll(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Escroll_t = (task->Escroll_t + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Escroll_gfx, 0,
        model->SegWave[1].data - 0x09000000 + (unsigned int)g_asiba5_uni_tex_5, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Escroll_s, task->Escroll_t, 0, 0, 0, 0, 5, 5, 0, 0);
}

void magma5_idle(Task *task, ObjSolid *obj)
{
    PRINTF(("５ステマグマをセットします。\n"));
    PRINTF(("........メモリ確保に失敗しました。\n"));
    PRINTF(("........メモリ確保に成功しました。\n"));
}

void magma5_main(Task *task, ObjSolid *obj)
{
    (*magma5_scroll)(task, 4);
}

void belcon4_scroll(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Escroll_t = (task->Escroll_t + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Escroll_gfx, 0,
        model->SegWave[0].data - 0x08000000 + (unsigned int)g_belcon4_tex_1, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Escroll_t, task->Escroll_s, 0, 0, 0, 1, 5, 5, 0, 0);
}

void belcon4_init(Task *task, ObjSolid *obj)
{
    float scale = 0.1f;
    Task *part;

    PRINTF(("４ステベルコンをセットします。\n"));

    if (task->Escroll_kind == 0) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model_scaled)(task, 0);
        task->Ecol_entry = 0;
        obj->tz = obj->tx = 0.0f;
        obj->ty = -14.0f;
        (*SdSet)(0x2AD);

        part = (*ene_util_create_child)(task, belcon4_part_init, ENE_CATEGORY_MAIN);
        if (part != NULL) {
            part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            part->Econveyor_part_conveyor = task;
        }
    }

    if (task->Escroll_kind == 1) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model_scaled)(task, 0);
        task->Ecol_entry = 0;

        OBJ_SET_ROT(obj, 0x25, 0x300);
        obj->tx = -194.0f;
        obj->ty = -43.0f;
        obj->tz = -100.0f;

        part = (*ene_util_create_child)(task, belcon4_part_init, ENE_CATEGORY_MAIN);
        if (part != NULL) {
            part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            part->Econveyor_part_conveyor = task;
        }
    }

    if (task->Escroll_kind == 2) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        (*ene_util_set_model_scaled)(task, 0);
        task->Ecol_entry = 0;

        OBJ_SET_ROT(obj, 0x25, 0x300);
        obj->tx = -185.0f;
        obj->ty = -43.0f;
        obj->tz = 100.0f;

        part = (*ene_util_create_child)(task, belcon4_part_init, ENE_CATEGORY_MAIN);
        if (part != NULL) {
            part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            part->Econveyor_part_conveyor = task;
        }
    }

    if (task->Escroll_kind == 3) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        task->Ecol_entry = 0;
        (*ene_util_set_model_scaled)(task, 0);

        OBJ_SET_ROT(obj, 0x3E4, 0x300);
        obj->tx = 171.0f;
        obj->ty = -43.0f;
        obj->tz = -100.0f;

        part = (*ene_util_create_child)(task, belcon4_part_init, ENE_CATEGORY_MAIN);
        if (part != NULL) {
            part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            part->Econveyor_part_conveyor = task;
        }
    }

    if (task->Escroll_kind == 4) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
        task->Ecol_entry = 1;

        OBJ_SET_ROT(obj, 0x3E4, 0x300);
        obj->tx = 113.0f;
        obj->ty = -43.0f;
        obj->tz = 100.0f;
        (*ene_util_set_model_scaled)(task, 2);

        part = (*ene_util_create_child)(task, belcon4_part_init, ENE_CATEGORY_MAIN);
        if (part != NULL) {
            part->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            part->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            part->Econveyor_part_conveyor = task;
        }
    }

    obj->sx = obj->sy = obj->sz = scale;
    task->Escroll_gfx = (*ene_util_2_scroll_dl_alloc)();
    if (task->Escroll_gfx == NULL) {
        PRINTF(("........メモリ確保に失敗しました。\n"));
        (*tsk_kill_self)();
        return;
    }

    PRINTF(("........メモリ確保に成功しました。\n"));
    obj->init_glist = (Gfx *)((unsigned int)task->Escroll_gfx | ANIME_GLIST_COPY);
    (*tsk_chg)(belcon4_main);
}

void belcon4_main(Task *task, ObjSolid *obj)
{
    (*belcon4_scroll)(task, 12);

    if (task->Escroll_kind == 0 && obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_z = -1.66f;
    }
    if (task->Escroll_kind == 1 && obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_x = 1.63f;
    }
    if (task->Escroll_kind == 2 && obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_x = 1.64f;
    }
    if (task->Escroll_kind == 3 && obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_x = 1.65f;
    }
    if (task->Escroll_kind == 4 && obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_x = -1.4f;
    }
}

void belcon4_part_idle(Task *task, ObjSolid *obj) {}

void belcon4_part_init(Task *task, ObjSolid *obj)
{
    Task *conveyor = task->Econveyor_part_conveyor;

    PRINTF(("....ベルトコンベア固定面を設置します。\n"));
    task->Etype2 = 818;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;

    if (conveyor->Escroll_kind == 0) {
        (*ene_util_set_anim)(task, 1, 0.1f, 1);
    }
    if (conveyor->Escroll_kind == 1) {
        (*ene_util_set_anim)(task, 1, 0.1f, 1);
    }
    if (conveyor->Escroll_kind == 2) {
        (*ene_util_set_anim)(task, 1, 0.1f, 1);
    }
    if (conveyor->Escroll_kind == 3) {
        (*ene_util_set_anim)(task, 1, 0.1f, 1);
    }
    if (conveyor->Escroll_kind == 4) {
        (*ene_util_set_anim)(task, 3, 0.1f, 1);
    }

    (*tsk_chg)(belcon4_part_idle);
}

void yusou_asiba_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    PRINTF(("元球根輸送足場をセットします。\n"));
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    (*ene_util_set_model)(task, 0);
    obj->sx = obj->sy = obj->sz = 0.1f;
    obj->tx = 194.0f;
    obj->ty = -104.0f;
    obj->tz = 396.0f;

    task->Ecol_entry = 0;
    task->hit_kind = HIT_KIND_NONE;
    (*tsk_chg)(yusou_asiba_wait_pl);
}

void yusou_asiba_wait_pl(Task *task, ObjSolid *obj)
{
    if (obj == g_pl_1->Pfloor_solid) {
        (*sd_location_play_solid_yaw_range)(0x2BA, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(yusou_asiba_move_back);
    }
}

void yusou_asiba_move_back(Task *task, ObjSolid *obj)
{
    task->Evz = -4.0f;

    if (obj->tz == -404.0f) {
        task->Evz = 0.0f;
        (*tsk_chg)(yusou_asiba_return_start);
        task->Etimer = 60;
    }
}

void yusou_asiba_return_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evz = 4.0f;
    (*sd_location_play_solid_yaw_range)(0x2BA, g_cam_main_cam, obj, 400.0f);
    (*tsk_chg)(yusou_asiba_return);
}

void yusou_asiba_return(Task *task, ObjSolid *obj)
{
    if (obj->tz == 396.0f) {
        task->Etimer = 60;
        task->Evz = 0.0f;
        (*tsk_chg)(yusou_asiba_rewait);
    }
}

void yusou_asiba_rewait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(yusou_asiba_wait_pl);
}

void bulb_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 449;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE
                    | ENE_FLAG_SHADOW | ENE_FLAG_RIDEABLE;
    PRINTF(("球根から花が咲くをセットします。[ ufo_seed ]\n"));
    (*ene_util_set_model)(task, 0);
    task->Ecol_entry = 0;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    (*ene_util_set_col_size)(task, 20, 20, 10, 0);

    obj->tx = 170.0f;
    obj->ty = -100.0f;
    obj->tz = 135.0f;

    task->Eslide_countdown = 0;
    task->Eslide_vel_x = task->Evx;
    task->Eslide_vel_z = task->Evz;

    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg)(bulb_slide);
}

void bulb_slide(Task *task, ObjSolid *obj)
{
    ObjSolid *ground;

    if (g_stats.health == 0) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
        return;
    }

    if (task->Eflags_0c & ENE_STATE_HELD) {
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_SHADOW;
        task->Eslide_countdown = 5;
        task->Eslide_vel_x = task->Evx;
        task->Eslide_vel_z = task->Evz;
    } else {
        if (task->Eslide_countdown) {
            task->Eslide_countdown--;
        }

        if (task->Eslide_countdown == 3
            && (task->Eflags_0c & (ENE_STATE_ON_FLOOR | ENE_STATE_AT_WALL))) {
            task->Eflags_0c |= ENE_STATE_DEAD;
            (*ene_util_smoke_in_front)(task, 1.0f);
            return;
        }

        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                        | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE
                        | ENE_FLAG_SHADOW;
        task->Evx = task->Eslide_vel_x;
        task->Evz = task->Eslide_vel_z;
        (*ene_move_bounce_off_walls)(task, 15.0f, 15.0f, 0.0f, 0);

        if (!(task->Eflags_0c & ENE_STATE_IN_AIR) && task->Evy <= 0.0f) {
            ground = (ObjSolid *)obj->header.next;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE
                            | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE
                            | ENE_FLAG_SHADOW | ENE_FLAG_RIDEABLE;

            if (ground->rx == 0 && ground->rz == 0) {
                task->Evz = 0.0f;
                task->Evx = 0.0f;
            } else {
                if (ground->rx > 0x200) {
                    task->Evz = (float)(ground->rx - 0x400) / 512 * 2.0;
                } else {
                    task->Evz = (float)ground->rx / 512 * 3.0;
                }

                if (ground->rz > 0x200) {
                    task->Evx = (float)(ground->rz - 0x400) / 512;
                } else {
                    task->Evx = (float)ground->rz / 512 * 3.0;
                }

                task->Evy = 3.0f;
            }
        }

        task->Eslide_vel_x = task->Evx;
        task->Eslide_vel_z = task->Evz;
    }

    if (-4.0f < obj->tx && obj->tx < 18.0f && 103.0f < obj->tz && obj->tz < 120.0f
        && obj->ty == 8.0f) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                        | ENE_FLAG_RIDE_COLLIDE;
        task->Eflags_0c |= ENE_STATE_NO_LIFT;
        task->Evx = task->Evy = task->Evz = 0.0f;
        PRINTF(("球根が目的地に到着しました。[%f][%f][%f]\n", obj->tx, obj->ty, obj->tz));
        (*tsk_chg)(bulb_bloom);
    }
}

void bulb_bloom(Task *task, ObjSolid *obj)
{
    obj->sx *= 0.95;
    obj->sy *= 0.95;
    obj->sz *= 0.95;

    if (obj->sx > 0.05) {
        return;
    }

    (*SdSet)(0x122);
    obj->rx = 0;
    obj->ry = 0;
    obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 0.2f;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    (*ene_util_set_anim)(task, 1, 1.0f / 30, 0);
    (*tsk_chg)(flower_open);
}

void flower_open(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 2, 1.0f / 30, 0);
        PRINTF(("花が咲きました。\n"));
        (*tsk_chg)(flower_wait);
    }
}

void flower_wait(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 200;
        (*SdSet)(0x122 | SD_SE_FADE_OUT);
        (*tsk_chg)(flower_scatter);
    }
}

void flower_scatter(Task *task, ObjSolid *obj)
{
    Task *thrown;
    unsigned short angle = (*ene_util_rand)(0x400);

    if (task->Etimer % 10 == 0) {
        (*SdSet)(0x23C);

        if ((*ene_util_rand)(100) < 80) {
            PRINTF(("..ばらまき小判射出。\n"));
            thrown = (*ene_move_bullet_create)(task, ene_common_koban_init, ENE_CATEGORY_ITEM, 0.0f,
                                               8.0f, 0.0f, angle);
            if (thrown != NULL) {
                thrown->Evy = 5.0f;
                thrown->Evx = (*trig_sin)(angle) * 0.9;
                thrown->Evz = (*trig_cos)(angle) * 0.9;
            }
        } else {
            PRINTF(("..ばらまきだんご射出。\n"));
            thrown = (*ene_move_bullet_create)(task, ene_common_bouncing_dango_init,
                                               ENE_CATEGORY_ITEM, 0.0f, 8.0f, 0.0f, angle);
            if (thrown != NULL) {
                thrown->Evy = 5.0f;
                thrown->Evx = (*trig_sin)(angle) * 0.9;
                thrown->Evz = (*trig_cos)(angle) * 0.9;
            }
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(flower_idle);
}

void flower_idle(Task *task, ObjSolid *obj) {}

void gimmicks_1_nop_18(void) {}

void gimmicks_1_nop_19(void) {}

void gimmicks_1_nop_20(void) {}

void meat_hammer_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_MEAT_HAMMER)) {
        PRINTF(("ミートの小槌は回収済です。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    } else {
        PRINTF(("ミートの小槌が設置されました。\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        task->hit_kind = HIT_KIND_TREASURE;

        (*ene_util_set_model)(task, 0);
        (*ene_util_set_atk_sphere)(task, 500, 25, 0);
        task->Eflag_pickup_child = (*ene_util_sparkle_create)(task, 1);

        obj->sx = 0.15f;
        obj->sy = 0.15f;
        obj->sz = 0.15f;
        (*tsk_chg)(meat_hammer_wait_get);
    }
}

void meat_hammer_wait_get(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*ene_talk_lock_input)();
        (*scTalkStart)(SC_KYOTU_134);
        (*flag_set)(SAVE_FLAG_GOT_MEAT_HAMMER);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*ene_util_sparkle_create)(task, 0);

        if (task->Eflag_pickup_child != NULL) {
            task->Eflag_pickup_child->Ebuf00B[0] = 1;
        }

        (*tsk_chg)(meat_hammer_get_end);
    }
}

void meat_hammer_get_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
    }
}

void ebisu_camera_to_init(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(ebisu_camera_init);
}

void ice_kunai_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_ICE_KUNAI)) {
        PRINTF(("氷のクナイは回収済です。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    } else {
        PRINTF(("氷のクナイが設置されました。\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        task->hit_kind = HIT_KIND_TREASURE;

        (*ene_util_set_model)(task, 0);
        (*ene_util_set_atk_sphere)(task, 500, 25, 0);
        task->Eflag_pickup_child = (*ene_util_sparkle_create)(task, 1);

        obj->sx = 0.15f;
        obj->sy = 0.15f;
        obj->sz = 0.15f;
        (*tsk_chg)(ice_kunai_wait_get);
    }
}

void ice_kunai_wait_get(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*ene_talk_lock_input)();
        (*scTalkStart)(SC_KYOTU_132);
        (*flag_set)(SAVE_FLAG_GOT_ICE_KUNAI);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*ene_util_sparkle_create)(task, 0);

        if (task->Eflag_pickup_child != NULL) {
            task->Eflag_pickup_child->Ebuf00B[0] = 1;
        }

        (*tsk_chg)(ice_kunai_get_end);
    }
}

void ice_kunai_get_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
    }
}

void yae_bazooka_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_GOT_BAZOOKA)) {
        PRINTF(("ヤエバズーカは回収済です。\n"));
        task->Eflags_0c |= ENE_STATE_DEAD;
    } else {
        PRINTF(("ヤエバズーカが設置されました。\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        task->hit_kind = HIT_KIND_TREASURE;

        (*ene_util_set_model)(task, 0);
        (*ene_util_set_atk_sphere)(task, 500, 25, 0);
        task->Eflag_pickup_child = (*ene_util_sparkle_create)(task, 1);

        obj->sx = 0.15f;
        obj->sy = 0.15f;
        obj->sz = 0.15f;
        (*tsk_chg)(yae_bazooka_wait_get);
    }
}

void yae_bazooka_wait_get(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        (*ene_talk_lock_input)();
        (*scTalkStart)(SC_KYOTU_133);
        (*flag_set)(SAVE_FLAG_GOT_BAZOOKA);
        (*ene_util_set_atk_sphere)(task, 0, 0, 0);
        (*ene_util_shadow_hide)(task);
        task->Eflags_04 = 0;
        (*ene_util_sparkle_create)(task, 0);

        if (task->Eflag_pickup_child != NULL) {
            task->Eflag_pickup_child->Ebuf00B[0] = 1;
        }

        (*tsk_chg)(yae_bazooka_get_end);
    }
}

void yae_bazooka_get_end(Task *task, ObjSolid *obj)
{
    if (!(*scenario_is_running)()) {
        (*ene_talk_unlock_input)();
    }
}

void shade_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 150, 200, 200, 200)
                              | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    obj->sx = obj->sy = obj->sz = 1.0f;
    PRINTF(("４ステガラスが設置されました。\n"));

    if (task->Eshade_type == 0) {
        (*ene_util_set_model)(task, 0);
    }

    (*tsk_chg)(shade_main);
}

void shade_main(Task *task, ObjSolid *obj)
{
    if (task->Eshade_type == 0) {
        (*ene_util_env_color_dl)(task, 50, 180, 180, 180);
    }
}

void uni_spawner_init(Task *task, ObjSolid *obj)
{
    PRINTF(("潜水艦城ながされうにチックンが設置されました。[d_uni]\n"));
    (*tsk_chg)(uni_spawner);
}

void uni_spawner(Task *task, ObjSolid *obj)
{
    Task *child;
    ObjSolid *child_model;

    if (g_sys->game_loops_count % ((*ene_util_rand)(20) + 30) == 0) {
        child = (*ene_util_create_child)(task, uni_init, ENE_CATEGORY_TOUCH);
        if (child != NULL) {
            child->wave.wave_no = WAVE_GIMMICKS_1_TLB;
            child->wave.data = (*wave_uty_get_addr)(WAVE_GIMMICKS_1_TLB);
            child_model = (ObjSolid *)child->obj_head;
            child_model->tx = 280.0f;
            child_model->ty = (*ene_util_rand)(50) - 780;
            child_model->tz = (*ene_util_rand)(40) - 260;
        }
    }
}

void gimmicks_1_nop_21(void) {}

void gimmicks_1_nop_22(void) {}

void uni_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 303;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    PRINTF(("....流されうにチックンセット\n"));
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_set_atk_sphere)(task, 400, 40, 0);
    task->Etimer = 90;
    task->Evx = 7.5f;
    (*tsk_chg)(uni_drift);
}

void uni_drift(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 16);

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}
