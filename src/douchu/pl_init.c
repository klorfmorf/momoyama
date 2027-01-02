/*
 * Author: Koichi Yagi
 */

#include "douchu/pl_init.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_main.h"
#include "douchu/pl_move.h"
#include "douchu/pl_state.h"
#include "douchu/pl_yae.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Task     *g_pl_tasks[1] = { NULL };

Task     *g_pl[2] = { NULL, NULL };
ObjSolid *g_pl_sld[2] = { NULL, NULL };
ObjSolid *g_pl_init_follow_objs[2] = { NULL, NULL };
ObjSolid *g_pl_init_shadow_objs[2] = { NULL, NULL };
Task     *g_cam_task    = NULL;
ObjSolid *g_cam_obj    = NULL;
ObjSolid *g_pl_init_head_cam_objs[2] = { NULL, NULL };
ObjSolid *g_pl_init_joy_cam_model    = NULL;
Task     *g_pl_init_atk_holders[2] = { NULL, NULL };
float     g_pl_init_hit_vector[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

unsigned short g_pl_init_col_radii[4] = { 50, 65, 40, 40 };
unsigned short g_pl_init_col_heights[4] = { 200, 160, 140, 180 };
short          g_pl_init_slide_heights[4] = { 120, 120, 100, 100 };
unsigned short g_pl_init_height_steps[4] = { 80, 40, 40, 80 };

Gfx g_pl_init_render_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_INTER, G_RM_AA_ZB_TEX_INTER2),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, ENVIRONMENT, 1, ENVIRONMENT, TEXEL0, 0, TEXEL0, 0, SHADE, ENVIRONMENT, 1,
                       ENVIRONMENT, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsSPEndDisplayList(),
};

Gfx g_pl_init_render_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(Z_UPD | G_RM_AA_ZB_XLU_INTER, Z_UPD | G_RM_AA_ZB_XLU_INTER2),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, ENVIRONMENT, 1, ENVIRONMENT, TEXEL0, 0, TEXEL0, 0, SHADE, ENVIRONMENT, 1,
                       ENVIRONMENT, TEXEL0, 0),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 0),
    gsSPEndDisplayList(),
};

// clang-format on

void pl_init_rebind_waves(void)
{
    Task *task = g_pl_1;
    ObjSolid *solid;

    if (task != NULL) {
        task->wave.data = wave_uty_get_addr(task->wave.wave_no);
        solid = task->obj_head;

        solid->SegWave[2].wave_no = g_sys->common_wave_no;
        solid->SegWave[1].wave_no = g_pl_change_model_wave_nos[task->Pcharacter];
        solid->SegWave[1].data = g_pl_change_model_wave_addrs[task->Pjoypad];
        pl_change_load_chr_model(task, task->Pcharacter);
        pl_change_load_model_resources(task, 0, g_pl_state_res_load_entry);
    } else {
        PRINTF(("**** pl1D is NULL!! ****\n"));
    }
}

void pl_init_load_wave_list(void)
{
    unsigned short list[] = { WAVE_EFFECT_UNI, 0 };

    wave_uty_load_list(list);
}

void pl_init_clear_globals(void)
{
    g_pl_tasks[0] = NULL;
    g_pl_2 = NULL;
    g_pl_1 = NULL;
    g_pl_2_sld = NULL;
    g_pl_1_sld = NULL;
    g_pl_follow_obj_2 = NULL;
    g_pl_follow_obj = NULL;
    g_pl_shadow_obj_2 = NULL;
    g_pl_shadow_obj = NULL;
    g_cam_task = NULL;
    g_cam_obj = 0;
    pl_change_clear_wave_bufs();
}

void pl_init_reset_to_entry(void)
{
    Task *task = g_pl_1;

    if (task != NULL) {
        pl_change_clear_wave_bufs();
        PRINTF(("PL_DEBUG1\n"));
        pl_interact_clear_pad(task);

        PRINTF(("PL_DEBUG2\n"));
        g_pl_1_sld->tx = g_sys->next_pos.x;
        g_pl_1_sld->ty = g_sys->next_pos.y - 2;
        g_pl_1_sld->tz = g_sys->next_pos.z;

        PRINTF(("PL_DEBUG3\n"));
        task->Pangle = g_sys->next_pos.direction;
        task->Pcontrol->swim_yaw = task->Pangle << 6;
        PRINTF(("PL_DEBUG4\n"));

        if (task->Pcharacter != CHR_EBI || task->Pcontrol->jyutu_time != PL_MAGIC_UNTIMED) {
            g_pl_1_sld->sz = 0.1f;
            g_pl_1_sld->sx = g_pl_1_sld->sy = g_pl_1_sld->sz;
        }

        PRINTF(("PL_DEBUG5\n"));
        pl_init_respawn(task);
        PRINTF(("PL_DEBUG6\n"));
        g_pl_1_sld->hidden = 0;

        PRINTF(("PL_DEBUG7\n"));
        g_pl_follow_obj->tx = g_pl_shadow_obj->tx = g_pl_1_sld->tx;
        g_pl_follow_obj->ty = g_pl_shadow_obj->ty = g_pl_1_sld->ty;
        g_pl_follow_obj->tz = g_pl_shadow_obj->tz = g_pl_1_sld->tz;
        PRINTF(("PL_DEBUG8\n"));
    }
}

void pl_init_respawn(Task *task)
{
    pl_tsk_buf_init(task);
    PRINTF(("COMDEBUG1\n"));
    pl_init_set_body_height(task);
    PRINTF(("COMDEBUG2\n"));
    pl_move_update(task, task->Pmax_speed, task->Pmove_accel);
    PRINTF(("COMDEBUG3\n"));
    pl_move_apply(task);
    PRINTF(("COMDEBUG4\n"));

#ifdef JAPAN_0
    if (pl_interact_is_in_mermaid_or_faint_state(task)) {
        pl_yae_mermaid_enter(task);
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
        PRINTF(("COMDEBUG5\n"));
    } else if (task->Pcontrol->jyutu_time == 0) {
        pl_act_set(task, PL_STATE_IDLE);
        PRINTF(("COMDEBUG6\n"));
    }
#else
    if (pl_interact_is_in_mermaid_or_faint_state(task) != 0) {
        pl_yae_mermaid_enter(task);
        pl_act_set(task, PL_STATE_MERMAID_IDLE);
        return;
    }

    PRINTF(("COMDEBUG5\n"));

    if (task->Pcharacter == CHR_GOE) {
        if (task->Pcontrol->jyutu_time == 0) {
            task->Pcontrol->model_swap = 2;
        }
    }

    PRINTF(("COMDEBUG6\n"));

    if (pl_interact_is_ebi_magic_on(task) != 0 || task->Pcontrol->jyutu_time == 0) {
        pl_act_set(task, PL_STATE_IDLE);
    }
#endif
}

void pl_init_set_body_height(Task *task)
{
    unsigned char heights[] = { 105, 110, 90, 125 };

    task->Pcontrol->body_height = heights[task->Pcharacter];
}

void pl_tsk_buf_init(Task *task)
{
    PRINTF(("**** pl_tsk_buf_init ****\n"));
    task->Pmermaid = 0;
    task->Ppushed = 0;
    task->Pkill_req = 0;
    task->Pcamera = g_cam_task;
    task->Pact_timer = 0;
    task->Punk_26 = 0;
    task->Pjoypad = 0;
    task->Pwall_group = 0;
    task->Pground_kind = 1;
    task->Pledge_kind = 0;
    task->Pwall_solid = 0;
    task->Pfloor_solid = 0;
    task->Ptalk_fg = 0;
    task->Pfacing_override = 0;
    task->Pinvincible_frames = 0;
    task->Pinteract_task = 0;
    task->Pweapon_switch_locked = 0;
    task->Pjoy_cam_req = 0;
    task->Pidle_frames = 0;
    task->Paccel_z = 0.0f;
    task->Paccel_y = 0.0f;
    task->Paccel_x = 0.0f;
    task->Pvel_z = 0.0f;
    task->Pvel_y = 0.0f;
    task->Pvel_x = 0.0f;
    task->Pground_normal.z = 0.0f;
    task->Pground_normal.x = 0.0f;
    task->Pvertical_speed = 0.0f;
    task->Pwall_normal.z = 0.0f;
    task->Pwall_normal.x = 0.0f;
    task->Pfloor_normal.z = 0.0f;
    task->Pfloor_normal.x = 0.0f;
    task->Ppush_z = 0.0f;
    task->Ppush_y = 0.0f;
    task->Ppush_x = 0.0f;
    task->Pmove_accel = 0.0f;
    task->Pmax_speed = 0.0f;
    task->Pground_normal.y = 1.0f;
    task->Pwall_normal.y = 1.0f;
    task->Pfloor_normal.y = 1.0f;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = 0;
    task->Pcontrol->forced_speed = 0.0f;
    task->Pcontrol->input_angle = 0;
    task->Pcontrol->raw_vel_x = task->Pcontrol->raw_vel_y = task->Pcontrol->raw_vel_z = 0.0f;
    task->Pcontrol->slide_flags = 0;
    task->Pcontrol->wall_push_flags = 0;
    task->Pcontrol->angle = 0;
    task->Pcontrol->speed = task->Pcontrol->speed_prev = task->Pcontrol->speed_prev2 = 0.0f;
    task->Pcontrol->state_step = task->Pcontrol->input_frames = task->Pcontrol->jump_cut = 0;
    task->Pcontrol->up_mode = PL_UP_STRAIGHT;
    task->Pcontrol->state_timer = 0;
    task->Pcontrol->jump_start_y = 0;
    task->Pcontrol->aim_angle = 0;
    task->Pcontrol->charge_frames = 0;
    task->Pcontrol->interact_solid = 0;
    task->Pcontrol->up.x = task->Pcontrol->up.z = 0.0f;
    task->Pcontrol->up.y = 1.0f;
    task->Pcontrol->gravity = -PL_GRAVITY;
    task->Pcontrol->water_task = 0;

    if (pl_interact_is_in_mermaid_or_faint_state(task) != 0) {
        task->Pcontrol->buoyancy = PL_GRAVITY;
    } else {
        task->Pcontrol->buoyancy = 1.3f * PL_GRAVITY;
    }

    task->Pcontrol->water_height = 0.0f;
    task->Pcontrol->body_height = 0;
    task->Pcontrol->water_kind = 0;
    task->Pcontrol->contact_x = task->Pcontrol->contact_z = 0.0f;
    task->Pcontrol->contact_y = 1;
    task->Pcontrol->charge_level = 0;
    task->Pcontrol->changing_chr = 0;
    task->Pcontrol->held_stick_angle = 0;
    task->Pcontrol->held_dir.x = 0.0f;
    task->Pcontrol->held_dir.x = task->Pcontrol->held_dir.y = task->Pcontrol->held_dir.z = 0.0f;
    task->Pcontrol->held_dir_frames = 0;
    task->Pcontrol->wall_task = NULL;
    task->Pcontrol->floor_task = 0;
    task->Pcontrol->walk_frames = 0;
    task->Pcontrol->ene_D = 0;
    task->Pcontrol->held_task = 0;
    task->Pcontrol->push_task = 0;
    task->Pcontrol->ladder_task = 0;
    task->Pcontrol->effect_tasks[0] = task->Pcontrol->effect_tasks[1] =
        task->Pcontrol->effect_tasks[2] = 0;
    task->Pcontrol->swim_pitch = task->Pcontrol->swim_turn = 0;
    task->Pcontrol->water_hit = 0;
    task->Pcontrol->swim_speed = task->Pcontrol->vel_len = 0;
    task->Pcontrol->weapon_trail = NULL;
    pl_init_set_col(task);
}

void pl_init_setup_task(Task *task)
{
    ObjSolid *solid = task->obj_head;

    pl_init_set_col(task);

#ifdef JAPAN_0
    solid->init_glist = g_pl_init_render_dl;
#else
    solid->init_glist = (Gfx *)((unsigned int)g_pl_init_render_dl | ANIME_GLIST_RELOAD);
#endif

    solid->header.pri = 2;
    task->Pprobe_height = 185;
    task->Pbox_probe_height = 180;
    task->Pcontrol->contact_x = solid->tx;
    task->Pcontrol->contact_y = solid->ty;
    task->Pcontrol->contact_z = solid->tz;

#ifdef JAPAN_0
    task->Pfloor_normal.x = task->Pground_normal.x = 0.0f;
    task->Pfloor_normal.z = task->Pground_normal.z = 0.0f;
    task->Pfloor_normal.y = task->Pground_normal.y = 1.0f;
#else
    task->Pfloor_normal.y = 1.0f;
    task->Pground_normal.y = 1.0f;
    task->Pfloor_normal.x = 0.0f;
    task->Pground_normal.x = 0.0f;
    task->Pfloor_normal.z = 0.0f;
    task->Pground_normal.z = 0.0f;
#endif

    task->Pcontrol->gravity = -PL_GRAVITY;
    math_normalize(&task->Pfloor_normal);
    tsk_chg_before_for(task, pl_main_before);
    tsk_chg_after_for(task, pl_main_to_after);
    task->Pstate = PL_STATE_TIPTOE;

    if (g_sys_real.pl_event_mode == 1) {
#ifdef JAPAN_0
        pl_act_set(task, PL_STATE_DEMO_IDLE);
    } else {
        pl_act_set(task, PL_STATE_IDLE);
    }
#else
        pl_act_set(task, PL_STATE_DEMO_IDLE);
        return;
    }
    pl_act_set(task, PL_STATE_IDLE);
#endif
}

void pl_init_clear_controls(Task *task)
{
    PRINTF(("** Pl ctrl buf init **\n"));
    task->Pfacing_override = 0;
    task->Pcontrol->forced_move = 0;
    task->Pcontrol->forced_angle = 0;
    task->Pcontrol->forced_speed = 0.0f;
    task->Pcontrol->aim_angle = 0;
    task->Pweapon_switch_locked = 0;
}

void pl_init_set_col(Task *task)
{
    task->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
    task->hit_by = 0;
    task->hit = 0;
    task->width = g_pl_init_col_radii[task->Pcharacter];
    task->height = g_pl_init_col_heights[task->Pcharacter];
    task->atk_offset_z = 0;
    task->offset_y = 0;
    task->offset_z = 0;
    task->hit_idx = 0;
    task->hit_ref = 0;
    task->hit_kind = HIT_KIND_PL_NONE;
    task->contact = 0;
    task->anim_se = 0;
    task->atk_offset_y = task->atk_offset_z;
    task->atk_radius = task->atk_offset_z;
}
