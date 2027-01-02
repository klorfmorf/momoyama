/*
 * Author: Masaru Moriwaki (possible)
 */

#include "enemy_tlb/sensha.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/sensha/sensha.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_sensha_ranges[ENE_RANGE_COUNT] = {
    { sensha_turn_then_advance, 100 },
    { sensha_aim, 300 },
    { sensha_idle, 0x4240 },
    { sensha_idle, 2 },
};
// clang-format on

void sensha_init(Task *task, ObjSolid *obj)
{
    Task *rbelt;
    ObjSolid *rbelt_model;
    Task *lbelt;
    ObjSolid *lbelt_model;
    int spawn = task->Esensha_spawn;

    PRINTF(("Set [Sensha]\n"));
    PRINTF(("sensya status [%x]\n", task->Eflags_0c));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES | ENE_COL_WALLS | ENE_COL_CEILING;
    task->Ehit_exec = sensha_hit;
    task->Ehealth = 3;
    task->Esensha_word = task->Esensha_spawn;

    (*ene_util_set_hit_cylinder)(task, 200, 200, 0);
    (*ene_util_set_atk_sphere)(task, 1200, 200, 0);
    (*ene_util_set_col_size)(task, 20, 20, 20, 0);

    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("戦車がけチェックします\n"));
    (*ene_move_ground_set)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 6, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;

    rbelt = (*ene_util_create_child)(task, sensha_rbelt_init, ENE_CATEGORY_MAIN);
    if (rbelt != NULL) {
        rbelt->wave.wave_no = WAVE_SENSHA_TLB;
        rbelt->wave.data = (*wave_uty_get_addr)(WAVE_SENSHA_TLB);
        task->Esensha_rbelt = rbelt;
        rbelt->Ebelt_tank = task;
        (*ene_util_set_model)(rbelt, 1);
        rbelt_model = (ObjSolid *)rbelt->obj_head;
        rbelt_model->sx = rbelt_model->sy = rbelt_model->sz = 0.1f;
        rbelt->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                         | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                         | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    }

    lbelt = (*ene_util_create_child)(task, sensha_lbelt_init, ENE_CATEGORY_MAIN);
    if (lbelt != NULL) {
        lbelt->wave.wave_no = WAVE_SENSHA_TLB;
        lbelt->wave.data = (*wave_uty_get_addr)(WAVE_SENSHA_TLB);
        task->Esensha_lbelt = lbelt;
        lbelt->Ebelt_tank = task;
        (*ene_util_set_model)(lbelt, 2);
        lbelt_model = (ObjSolid *)lbelt->obj_head;
        lbelt_model->sx = lbelt_model->sy = lbelt_model->sz = 0.1f;
        lbelt->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                         | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                         | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    }

    if (spawn) {
        task->Eflags_08 |= ENE_ATTR_LEDGE_CHECK;
    }

    (*ene_move_range_init)(task, g_sensha_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void sensha_turn_then_advance(Task *task, ObjSolid *obj)
{
    PRINTF(("S Range\n"));

    if (task->Eflags_0c & ENE_STATE_HIT) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
    }

    (*ene_util_set_pl)(task);

    if ((*ene_util_turn_to_pl)(task, 5) == 1) {
        task->Esensha_belt_move = 8;
    } else if ((*ene_util_turn_to_pl)(task, 5) == 2) {
        task->Esensha_belt_move = 4;
    } else {
        task->Etimer = 30;
        (*tsk_chg)(sensha_advance);
    }
}

void sensha_advance(Task *task, ObjSolid *obj)
{
    task->Esensha_belt_move = 1;
    PRINTF(("Ej_sensha_S0\n"));
    (*ene_move_forward)(task, 1.0f);

    if (--task->Etimer == 0) {
        task->Etimer = 30;
        (*tsk_chg)(sensha_back_up);
    }
}

void sensha_back_up(Task *task, ObjSolid *obj)
{
    task->Esensha_belt_move = 2;
    PRINTF(("Ej_sensha_S1\n"));
    (*ene_move_forward)(task, -1.0f);

    if (--task->Etimer == 0) {
        task->Esensha_belt_move = 0;
        task->Etimer = 30;
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(sensha_rest);
    }
}

void sensha_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("Ej_sensha_S2\n"));
    task->Eflags_04 &= ~(ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS);
    PRINTF(("enemy_Rlauncher\n"));
    (*ene_move_range_check)(task, 0, 1);
}

void sensha_aim(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    float screen_x;
    float screen_y;

    PRINTF(("M Range\n"));

    if (task->Eflags_0c & ENE_STATE_HIT) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
    }

    if ((*math_project_to_screen)(camera, obj->tx, obj->ty, obj->tz, &screen_x, &screen_y) < 0.0f) {
        return;
    }

    (*ene_util_set_pl)(task);

    if ((*ene_util_turn_to_pl)(task, 5) == 1) {
        task->Esensha_belt_move = 8;
    } else if ((*ene_util_turn_to_pl)(task, 5) == 2) {
        task->Esensha_belt_move = 4;
    } else {
        task->Esensha_belt_move = 0;
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*ene_util_set_anim)(task, 0, 1.0f / 18, 0);
        (*tsk_chg)(sensha_aim_wait);
    }
}

void sensha_aim_wait(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        PRINTF(("M Range A\n"));
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
        (*tsk_chg)(sensha_fire);
    }
}

void sensha_fire(Task *task, ObjSolid *obj)
{
    Task *bullet;
    AnimeCamera *camera = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    PRINTF(("M Range B\n"));
    bullet = (*ene_move_bullet_create)(task, sensha_bullet_init, ENE_CATEGORY_BULLET, 0.0f, 45.0f,
                                       30.0f, 0);
    if (bullet != NULL) {
        bullet->wave.wave_no = WAVE_SENSHA_TLB;
        bullet->wave.data = (*wave_uty_get_addr)(WAVE_SENSHA_TLB);
        PRINTF(("M Range BULLET\n"));
    }

    (*sd_location_play_pos_yaw_range)(0x22E, camera, obj->tx, obj->ty, obj->tz, 1000.0f);
    task->Etimer = 3;
    (*tsk_chg)(sensha_recoil_back);
}

void sensha_recoil_back(Task *task, ObjSolid *obj)
{
    task->Esensha_belt_move = 2;
    PRINTF(("M Range C\n"));
    (*ene_move_forward)(task, -1.5f);

    if (--task->Etimer == 0) {
        task->Etimer = 3;
        (*tsk_chg)(sensha_recoil_return);
    }
}

void sensha_recoil_return(Task *task, ObjSolid *obj)
{
    task->Esensha_belt_move = 1;
    PRINTF(("M Range D\n"));
    (*ene_move_forward)(task, 1.5f);

    if (--task->Etimer == 0) {
        task->Esensha_belt_move = 0;
        task->Etimer = 60;
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(sensha_after_fire);
    }
}

void sensha_after_fire(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("M Range E\n"));

    if ((*ene_move_is_pl_within)(task, 100.0f)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 0, 1.0f / 18, 0);
        task->Etimer = 0;
        (*ene_move_range_check)(task, 0, 1);
    } else if (++task->Esensha_count <= 0) {
        (*tsk_chg)(sensha_fire);
    } else {
        task->Esensha_count = 0;
        task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 0, 1.0f / 18, 0);
        (*tsk_chg)(sensha_reload_wait);
    }
}

void sensha_reload_wait(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        PRINTF(("M Range F\n"));
        task->Eflags_04 &= ~(ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS);
        task->Etimer = 15;
        (*tsk_chg)(sensha_reload_end);
    }
}

void sensha_reload_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void sensha_idle(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_HIT) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
    }

    PRINTF(("L Range\n"));
    (*ene_util_set_anim)(task, 0, 1.0f / 6, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Etimer = 60;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(sensha_look_around);
}

void sensha_look_around(Task *task, ObjSolid *obj)
{
    task->Esensha_belt_move = 4;
    obj->ry = (obj->ry + 3) & 0x3FF;

    if ((*ene_move_is_pl_within)(task, 300.0f)) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void sensha_bullet_init(Task *task, ObjSolid *obj)
{
    Task *puff;

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.15f;
    (*ene_util_face_cam)(task);

    task->Etimer = 120;
    task->Ebuf07FL = 0.0f;
    task->Ebuf03FL = obj->ty;

    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);

    puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(10) / 10.0 + 3.0);
    }

    (*ene_util_set_pl)(task);
    task->Ebuf04FL = task->Eplayer->tx + (*trig_sin)(task->Eplayer->ry) * (*ene_util_rand)(80);
    task->Ebuf05FL = task->Eplayer->tz + (*trig_cos)(task->Eplayer->ry) * (*ene_util_rand)(80);
    (*tsk_chg)(sensha_bullet_fly);
}

void sensha_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *burst;

    (*ene_util_2_throw_at)(task, 0.4f, 2, task->Ebuf04FL, task->Ebuf05FL, task->Ebuf03FL);

    if (task->Etimer-- == 0 || (*ene_util_check_ahead)(task, 5) == 2
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        burst = (*ene_util_create_child)(task, sensha_blast_init, ENE_CATEGORY_TOUCH);
        if (burst != NULL) {
            burst->wave.wave_no = WAVE_SENSHA_TLB;
            burst->wave.data = (*wave_uty_get_addr)(WAVE_SENSHA_TLB);
        }

        burst = (*ene_util_create_child)(task, sensha_blast_init, ENE_CATEGORY_TOUCH);
        if (burst != NULL) {
            burst->wave.wave_no = WAVE_SENSHA_TLB;
            burst->wave.data = (*wave_uty_get_addr)(WAVE_SENSHA_TLB);
        }

        ((ObjSolid *)burst->obj_head)->rx = 0x200;
        (*tsk_kill_self_and_children)();
    }
}

void sensha_blast_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    (*sd_location_play_pos_yaw_range)(0x106, camera, obj->tx, obj->ty, obj->tz, 200.0f);
    task->Eblast_alpha = 250;
    task->Eblast_scale = 0.95f;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eblast_start_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model)(task, 8);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*tsk_chg)(sensha_blast_fade);
}

void sensha_blast_fade(Task *task, ObjSolid *obj)
{
    obj->ry += 0x40;
    task->Eblast_alpha -= 10;
    (*ene_util_env_color_dl)(task, task->Eblast_alpha, 0, 0, 0);

    if (task->Eblast_scale < 1.11) {
        task->Eblast_scale += 0.0068;
        (*ene_util_scale_by)(task, task->Eblast_scale);
    }

    if (task->Eblast_alpha == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void sensha_hit(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f / 12, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    PRINTF(("戦車ライフ[%d]\n", task->Ehealth));

    if (task->Ehealth == 0) {
        PRINTF(("戦車BODY DIE!\n"));
        task->Esensha_rbelt->Ebelt_flags = 0x10;
        task->Esensha_lbelt->Ebelt_flags = 0x10;
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_BIG_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                        | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        (*ene_EB_clear)(task);
    } else {
        PRINTF(("sensya status [%x]\n", task->Eflags_0c));
        task->Esensha_belt_move = 0;
        task->Etimer = 20;
        task->Eflags_04 |= ENE_FLAG_CUTTABLE;

        (*ene_util_play_hit_sd)(task);
        task->Eflags_04 &= ~ENE_FLAG_CUTTABLE;
        sensha_smoke(task);
        (*sd_location_play_pos_yaw_range)(0x15C, camera, obj->tx, obj->ty, obj->tz, 1000.0f);
        (*tsk_chg)(sensha_hit_shake);
    }
}

void sensha_hit_shake(Task *task, ObjSolid *obj)
{
    switch (task->Etimer % 1) {
        case 0:
            PRINTF(("jsensha_dmg0 0!\n"));
            obj->ty += 3.0f;
            break;
        case 1:
            PRINTF(("jsensha_dmg0 1!\n"));
            obj->ty -= 3.0f;
            break;
    }

    if (task->Etimer--) {
        return;
    }

    PRINTF(("jsensha_dmg0 2!\n"));
    task->Eflags_0c &= ~ENE_STATE_HIT;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_move_range_check)(task, 0, 1);
}

void sensha_rbelt_init(Task *task, ObjSolid *obj)
{
    task->Ebelt_flags = 0;
    PRINTF(("Set [rbelt]\n"));

    task->Ebelt_gfx = (*ene_util_2_scroll_dl_alloc)();
    if (task->Ebelt_gfx == NULL) {
        PRINTF(("R BELT NO MEM!\n"));
        (*tsk_kill_self)();
    } else {
        obj->init_glist = (Gfx *)((unsigned int)task->Ebelt_gfx | ANIME_GLIST_COPY);
        (*tsk_chg)(sensha_rbelt_main);
    }
}

void sensha_rbelt_main(Task *task, ObjSolid *obj)
{
    Task *tank;

    if (task->Ebelt_flags & 0x10) {
        PRINTF(("R BELT DIE!\n"));
        (*ene_util_2_scroll_dl_free)(task, task->Ebelt_gfx);
        (*tsk_kill_self_and_children)();
    } else {
        tank = task->Ebelt_tank;
        if ((tank->Esensha_belt_move & 1) || (tank->Esensha_belt_move & 8)) {
            (*sensha_belt_scroll)(task, -6);
        } else if ((tank->Esensha_belt_move & 2) || (tank->Esensha_belt_move & 4)) {
            (*sensha_belt_scroll)(task, 6);
        } else {
            (*sensha_belt_scroll)(task, 0);
        }

        (*sensha_belt_follow)(task);
    }
}

void sensha_lbelt_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [lbelt]\n"));
    task->Ebelt_gfx = (*ene_util_2_scroll_dl_alloc)();
    if (task->Ebelt_gfx == NULL) {
        PRINTF(("L BELT NO MEM!\n"));
        (*tsk_kill_self)();
    } else {
        obj->init_glist = (Gfx *)((unsigned int)task->Ebelt_gfx | ANIME_GLIST_COPY);
        (*tsk_chg)(sensha_lbelt_main);
    }
}

void sensha_lbelt_main(Task *task, ObjSolid *obj)
{
    Task *tank;

    if (task->Ebelt_flags & 0x10) {
        PRINTF(("L BELT DIE!\n"));
        (*ene_util_2_scroll_dl_free)(task, task->Ebelt_gfx);
        (*tsk_kill_self_and_children)();
    } else {
        tank = task->Ebelt_tank;
        if ((tank->Esensha_belt_move & 1) || (tank->Esensha_belt_move & 4)) {
            (*sensha_belt_scroll)(task, -6);
        } else if ((tank->Esensha_belt_move & 2) || (tank->Esensha_belt_move & 8)) {
            (*sensha_belt_scroll)(task, 6);
        } else {
            (*sensha_belt_scroll)(task, 0);
        }

        (*sensha_belt_follow)(task);
    }
}

void sensha_belt_scroll(Task *task, int scroll)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ebelt_scroll_t = (task->Ebelt_scroll_t + scroll) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Ebelt_gfx, 0,
        model->SegWave[0].data - WAVE_SEGMENT_ADDR + (unsigned int)g_sensha_tex_1, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Ebelt_scroll_s, task->Ebelt_scroll_t, 0, 0, 2, 0, 5, 4, 0, 0);
}

void sensha_belt_follow(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *tank = task->Ebelt_tank;
    ObjSolid *tank_model = (ObjSolid *)tank->obj_head;

    model->tx = tank_model->tx;
    model->ty = tank_model->ty;
    model->tz = tank_model->tz;
    model->rx = tank_model->rx;
    model->ry = tank_model->ry;
    model->rz = tank_model->rz;
}

Task *sensha_smoke(Task *task)
{
    int i;
    Task *piece;

    for (i = 0; i < 4; i++) {
        piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            piece->Eflags_08 |= ENE_ATTR_SMOKE_BLACK;
            (*ene_util_scale_by)(piece, 1.0f);
            (*ene_move_set_vel)(piece, 2.0f, 0x3F0, i * 170);
        }
    }

    return piece;
}
