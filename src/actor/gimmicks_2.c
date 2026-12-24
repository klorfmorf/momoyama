/*
 * Author: Kenya Maeda (likely)
 */

#include "actor/gimmicks_2.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"

void gimmicks_2_idle(Task *task, ObjSolid *obj) {}

void taimatu_init(Task *task, ObjSolid *obj)
{
    float scale = 0.2f;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [taimatu]\n"));
    task->Ecol_entry = 0;
    task->hit_kind = HIT_KIND_NONE;

    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_set_hit_cylinder)(task, 90, 350, -90);
    obj->sx = scale;
    obj->sy = 0.15f;
    obj->sz = scale;

    task->Eflags_0c |= ENE_STATE_HIT;
    (*tsk_chg)(taimatu_wait_hit);

    if ((*flag_test)(task->Etaimatu_flag)) {
        task->Etaimatu_flame =
            (*ene_util_create_child)(task, taimatu_flame_init, ENE_CATEGORY_EFFECT);
        if (task->Etaimatu_flame != NULL) {
            task->Etaimatu_flame->file.file_id = FILE_GIMMICKS_2_TLB;
            task->Etaimatu_flame->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
            (*tsk_chg)(taimatu_lit);
        }
    }
}

void taimatu_wait_hit(Task *task, ObjSolid *obj)
{
    if (task->hit_by != NULL && (task->Eflags_0c & ENE_STATE_HIT)) {
        if (task->hit_by->hit_kind == HIT_KIND_PL_FIRE) {
            (*flag_set)(task->Etaimatu_flag);
            (*sd_location_play_solid_yaw_range)(0x204, g_cam_main_cam, obj, 400.0f);

            task->Etaimatu_flame =
                (*ene_util_create_child)(task, taimatu_flame_init, ENE_CATEGORY_EFFECT);
            if (task->Etaimatu_flame != NULL) {
                task->Etaimatu_flame->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Etaimatu_flame->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                (*tsk_chg)(taimatu_lit);
            }
        } else {
            task->Eflags_0c &= ~ENE_STATE_HIT;
        }
    }
}

void taimatu_lit(Task *task, ObjSolid *obj) {}

void taimatu_flame_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xFF, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE;
    (*ene_util_set_model)(task, 5);
    (*ocs_player_tex_anim_set)(task, 2, 0.5f, 1);

    obj->ty += 30.0f;
    obj->ry = ANGLE_BILLBOARD;
    obj->sx = obj->sy = 0.0f;
    (*tsk_chg)(taimatu_flame_grow);
}

void taimatu_flame_grow(Task *task, ObjSolid *obj)
{
    obj->sx += 0.01;
    obj->sy += 0.01;
    (*stage_setup_light_color)(obj->sy * 1000.0f, obj->sy * 1000.0f, obj->sy * 1000.0f);

    if (obj->sx >= 0.25) {
        obj->sx = obj->sy = 0.2f;
    }
}

void fall_bomb_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    PRINTF(("Set [ fall bomb ]\n"));
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Ehealth = 2;
    task->Ehit_exec = fall_bomb_on_hit;
    task->Efall_bomb_alpha = 0;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_move_tint_dl)(task, task->Efall_bomb_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    (*ene_util_set_model_scaled)(task, 0);

    task->width = 30;
    task->height = 60;
    task->offset_y = 0;
    task->hit_ref = 0;

    obj->sx = obj->sy = obj->sz = 0.2f;
    (*tsk_chg)(fall_bomb_wait_approach);
}

void fall_bomb_wait_approach(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within_xz)(task, 80.0f)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
        (*tsk_chg)(fall_bomb_wait_touch);
    }
}

void fall_bomb_wait_touch(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within_xz)(task, 10.0f)) {
        (*tsk_chg)(fall_bomb_burst);
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x272, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(fall_bomb_glow);
    }
}

void fall_bomb_glow(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within_xz)(task, 10.0f)) {
        (*tsk_chg)(fall_bomb_burst);
    }

    if (task->Efall_bomb_alpha + 4 < 0xB0) {
        task->Efall_bomb_alpha += 4;
        (*ene_move_tint_dl)(task, task->Efall_bomb_alpha, 0xFF, 0x20, 0);
    } else {
        task->Efall_bomb_alpha = 0xB0;
        (*ene_move_tint_dl)(task, task->Efall_bomb_alpha, 0xFF, 0x20, 0);
        (*tsk_chg)(fall_bomb_burst);
    }
}

void fall_bomb_burst(Task *task, ObjSolid *obj)
{
    Task *piece;
    int i;

    PRINTF(("D->Eboss_flag %x\n"));
    (*sd_location_play_solid_yaw_range)(0x10C, g_cam_main_cam, obj, 400.0f);

    piece = (*ene_util_create_child)(task, fall_bomb_piece_init, ENE_CATEGORY_EFFECT);
    if (piece != NULL) {
        piece->file.file_id = FILE_GIMMICKS_2_TLB;
        piece->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        piece->Ebuf06U |= 0x1;
        ((ObjSolid *)piece->obj_head)->sx = obj->sx;
        ((ObjSolid *)piece->obj_head)->sy = obj->sy;
        ((ObjSolid *)piece->obj_head)->sz = obj->sz;
    }

    piece = (*ene_util_create_child)(task, fall_bomb_piece_init, ENE_CATEGORY_TOUCH);
    if (piece != NULL) {
        piece->file.file_id = FILE_GIMMICKS_2_TLB;
        piece->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        piece->Ebuf06U |= 0x4;
        ((ObjSolid *)piece->obj_head)->sx = obj->sx;
        ((ObjSolid *)piece->obj_head)->sy = obj->sy;
        ((ObjSolid *)piece->obj_head)->sz = obj->sz;
    }

    for (i = 0; i < 8; i++) {
        piece = (*ene_util_create_child)(task, fall_bomb_debris_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            piece->file.file_id = FILE_GIMMICKS_2_TLB;
            piece->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
            ((ObjSolid *)piece->obj_head)->sx = obj->sx;
            ((ObjSolid *)piece->obj_head)->sy = obj->sy;
            ((ObjSolid *)piece->obj_head)->sz = obj->sz;
        }
    }

    piece = (*ene_util_create_child)(task, fall_bomb_piece_init, ENE_CATEGORY_EFFECT);
    if (piece != NULL) {
        piece->file.file_id = FILE_GIMMICKS_2_TLB;
        piece->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        piece->Ebuf06U |= 0x2;
        ((ObjSolid *)piece->obj_head)->sx = obj->sx;
        ((ObjSolid *)piece->obj_head)->sy = obj->sy;
        ((ObjSolid *)piece->obj_head)->sz = obj->sz;
    }

    piece = (*ene_util_create_child)(task, fall_bomb_piece_init, ENE_CATEGORY_TOUCH);
    if (piece != NULL) {
        piece->file.file_id = FILE_GIMMICKS_2_TLB;
        piece->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        piece->Ebuf06U |= 0x8;
        ((ObjSolid *)piece->obj_head)->sx = obj->sx;
        ((ObjSolid *)piece->obj_head)->sy = obj->sy;
        ((ObjSolid *)piece->obj_head)->sz = obj->sz;
    }

    task->Eflags_0c |= ENE_STATE_DEAD;
}

void fall_bomb_on_hit(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(fall_bomb_burst);
}

void fall_bomb_piece_init(Task *task, ObjSolid *obj)
{
    obj->rx = obj->ry = obj->rz = 0;
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;

    if ((task->Ebuf06U & 0x1) || (task->Ebuf06U & 0x2)) {
        task->Ebuf00B[0] = 0xFF;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Ebuf00B[0], 0, 0, 0)
                    | ANIME_GLIST_COPY);
    } else if ((task->Ebuf06U & 0x4) || (task->Ebuf06U & 0x8)) {
        task->Etimer = 90;
        task->Ebuf00B[0] = 0xC0;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Ebuf00B[0], 0, 0, 0)
                    | ANIME_GLIST_COPY);
        task->hit_kind = HIT_KIND_SHOT;
        (*ene_util_set_atk_sphere)(task, 900, 0, 0);
    }

    (*ene_util_set_model)(task, 8);

    if ((task->Ebuf06U & 0x2) || (task->Ebuf06U & 0x8)) {
        obj->rx = 0x200;
    }

    (*tsk_chg)(fall_bomb_piece_spread);
}

void fall_bomb_piece_spread(Task *task, ObjSolid *obj)
{
    PRINTF(("kouka_explosion_loop: EFFECT %d\n"));

    if ((task->Ebuf06U & 0x1) || (task->Ebuf06U & 0x2)) {
        task->Ebuf00B[0] -= 0x30;
        (*ene_util_env_color_dl)(task, task->Ebuf00B[0], 0, 0, 0);
        obj->sx *= 1.2;
        obj->sy *= 1.2;
        obj->sz *= 1.2;

        if (task->Ebuf00B[0] < 0x30) {
            (*tsk_kill_self_and_children)();
        }
    }

    if ((task->Ebuf06U & 0x4) || (task->Ebuf06U & 0x8)) {
        task->Ebuf00B[0] -= 2;

        if (task->Ebuf00B[0] < 2) {
            task->Ebuf00B[0] = 2;
        }

        (*ene_move_dither_dl)(task, task->Ebuf00B[0], 0, 0, 0);
        obj->sx *= 1.005;
        obj->sy *= 1.005;
        obj->sz *= 1.005;

        if (task->Etimer-- == 0) {
            (*tsk_kill_self_and_children)();
        }
    }

    obj->ry = (obj->ry + 0x20) & 0x3FF;
}

void fall_bomb_debris_init(Task *task, ObjSolid *obj)
{
    task->Ebuf00B[0] = 0xFF;
    obj->rx = obj->ry = obj->rz = 0;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Ebuf00B[0], 0, 0, 0)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 15;

    (*ene_util_set_model_scaled)(task, 0);
    obj->sx += obj->sx * (*ene_util_rand)(3);
    obj->sy += obj->sx * (*ene_util_rand)(3);
    obj->sz += obj->sx * (*ene_util_rand)(3);

    (*ene_move_set_vel)(task, (float)(*ene_util_rand)(10) / 10.0 + 3.0,
                        0x400 - (*ene_util_rand)(0x1FF), (*ene_util_rand)(0x3FF));
    (*tsk_chg)(fall_bomb_debris_fade);
}

void fall_bomb_debris_fade(Task *task, ObjSolid *obj)
{
    task->Ebuf00B[0] -= 0x10;
    (*ene_util_env_color_dl)(task, task->Ebuf00B[0], 0, 0, 0);

    if (task->Ebuf00B[0] < 0x10) {
        (*tsk_kill_self_and_children)();
    }
}

void koi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ koi ]\n"));
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Eswing_middle_r = obj->ry;
    task->Eswing_middle_h = obj->ty;

    PRINTF(("R_初期位置     : %d\n", obj->ry));
    PRINTF(("H_初期位置     : %d\n", (int)obj->ty));
    PRINTF(("移動セクタ SECT: %d\n"));
    PRINTF(("R-移動量       : %d\n"));
    PRINTF(("H-移動量       : %d\n"));
    PRINTF(("スピード       : %d\n"));
    PRINTF(("R-真中         : %d\n", task->Eswing_middle_r));
    PRINTF(("H-真中         : %d\n", (int)task->Eswing_middle_h));
    task->Eswing_angle = 0x300;
    (*tsk_chg)(koi_swing);
}

void koi_swing(Task *task, ObjSolid *obj)
{
    obj->ry =
        (unsigned short)((unsigned short)(task->Eswing_middle_r
                                          + (unsigned short)((unsigned short)(task->Eswing_size
                                                                              * 205)
                                                             / 2))
                         + (unsigned short)((unsigned short)(task->Eswing_size * 205) / 2)
                               * (*trig_sin)(task->Eswing_angle))
        & 0x3FF;
    obj->ty = (task->Eswing_middle_h + task->Eswing_size * 50 / 2)
            + (task->Eswing_size * 50 / 2) * (*trig_sin)(task->Eswing_angle);
    task->Eswing_angle = (task->Eswing_angle - task->Eswing_size + 6) & 0x3FF;
}

void gimmicks_2_idle_2(Task *task, ObjSolid *obj) {}

void gimmicks_2_idle_3(Task *task, ObjSolid *obj) {}

void sensu_parent_init(Task *task, ObjSolid *obj)
{
    Task *base = task;

    base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [Sensu:親]\n"));
    base->Eflags_08 = ENE_ATTR_CARRY_PL;

    if (task->Esensu_reverse) {
        task->Esensu_step = -4;
    } else {
        task->Esensu_step = 4;
    }

    (*ene_util_set_model_scaled)(base, 0);
    obj->sx = obj->sy = obj->sz = 0.5f;
    base->Ecol_entry = 0;

    task->Esensu_blades_0 = (*ene_util_create_child)(base, sensu_blade_init, ENE_CATEGORY_COL);
    if (task->Esensu_blades_0 != NULL) {
        task->Esensu_blades_0->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Esensu_blades_0->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Esensu_blades_0->Esensu_prev = task;
        task->Esensu_blades_0->Esensu_pivot = task;
        task->Esensu_blades_0->Esensu_index = 1;
        task->Esensu_blades_0->Esensu_step = task->Esensu_step;
    }

    task->Esensu_blades_1 = (*ene_util_create_child)(base, sensu_blade_init, ENE_CATEGORY_COL);
    if (task->Esensu_blades_1 != NULL) {
        task->Esensu_blades_1->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Esensu_blades_1->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Esensu_blades_1->Esensu_prev = task->Esensu_blades_0;
        task->Esensu_blades_1->Esensu_pivot = task;
        task->Esensu_blades_1->Esensu_index = 2;
        task->Esensu_blades_1->Esensu_step = task->Esensu_step;
    }

    task->Esensu_blades_2 = (*ene_util_create_child)(base, sensu_blade_init, ENE_CATEGORY_COL);
    if (task->Esensu_blades_2 != NULL) {
        task->Esensu_blades_2->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Esensu_blades_2->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Esensu_blades_2->Esensu_prev = task->Esensu_blades_1;
        task->Esensu_blades_2->Esensu_pivot = task;
        task->Esensu_blades_2->Esensu_index = 3;
        task->Esensu_blades_2->Esensu_step = task->Esensu_step;
    }

    (*tsk_chg)(sensu_parent_idle);
}

void sensu_parent_idle(Task *task, ObjSolid *obj) {}

void sensu_blade_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.5f;
    obj->ty = ((ObjSolid *)task->Esensu_prev->obj_head)->ty - 0.5;
    PRINTF(("Set [ Sensu : %d ]\n", task->Esensu_index));

    PRINTF(("Set [ r_Sensu : 親 ]\n"));
    PRINTF(("Set [ r_Sensu : %d ]\n", task->Esensu_index));
    task->Esensu_state = 1;
    task->Etimer = 300;
    (*tsk_chg)(sensu_blade_main);
}

void sensu_blade_main(Task *task, ObjSolid *obj)
{
    int gap;

    switch (task->Esensu_state) {
        case 1:
            obj->ry = (task->Esensu_step + obj->ry) & 0x3FF;
            gap = (((ObjSolid *)task->Esensu_prev->obj_head)->ry - obj->ry) & 0x3FF;
            if (gap >= 0x4C && gap < 0x3B5) {
                if (task->Esensu_index == 3) {
                    task->Esensu_state = 2;
                    task->Etimer = 0;
                } else {
                    task->Esensu_state = 3;
                }
            }
            break;

        case 2:
            if (task->Etimer++ < 60) {
                break;
            }

            obj->ry = (obj->ry - task->Esensu_step) & 0x3FF;
            if (((ObjSolid *)task->Esensu_prev->obj_head)->ry == obj->ry) {
                if (((ObjSolid *)task->Esensu_pivot->obj_head)->ry != obj->ry) {
                    task->Esensu_prev->Esensu_state = 2;
                } else {
                    task->Esensu_state = 1;
                }
            }
            break;

        case 3:
            break;
    }
}

void koma_init(Task *task, ObjSolid *obj)
{
    Task *base = task;

    base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    base->Eflags_08 = ENE_ATTR_CARRY_PL;
    base->Etype2 = 414;
    PRINTF(("Set [ koma ]\n"));

    if (task->Ekoma_reverse) {
        task->Ekoma_step = -4;
    } else {
        task->Ekoma_step = 4;
    }

    (*ene_util_set_model_scaled)(base, 0);
    obj->sx = obj->sy = obj->sz = 0.5f;
    base->Ecol_entry = 0;

    task->Ekoma_rings_0 = (*ene_util_create_child)(base, koma_ring_init, ENE_CATEGORY_COL);
    if (task->Ekoma_rings_0 != NULL) {
        task->Ekoma_rings_0->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Ekoma_rings_0->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Ekoma_rings_0->Ekoma_prev = task;
        task->Ekoma_rings_0->Ekoma_top = task;
        task->Ekoma_rings_0->Ekoma_index = 1;
        task->Ekoma_rings_0->Ekoma_step = task->Ekoma_step;
    }

    task->Ekoma_rings_1 = (*ene_util_create_child)(base, koma_ring_init, ENE_CATEGORY_COL);
    if (task->Ekoma_rings_1 != NULL) {
        task->Ekoma_rings_1->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Ekoma_rings_1->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Ekoma_rings_1->Ekoma_prev = task->Ekoma_rings_0;
        task->Ekoma_rings_1->Ekoma_top = task;
        task->Ekoma_rings_1->Ekoma_index = 2;
        task->Ekoma_rings_1->Ekoma_step = task->Ekoma_step;
    }

    task->Ekoma_rings_2 = (*ene_util_create_child)(base, koma_ring_init, ENE_CATEGORY_COL);
    if (task->Ekoma_rings_2 != NULL) {
        task->Ekoma_rings_2->file.file_id = FILE_GIMMICKS_2_TLB;
        task->Ekoma_rings_2->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        task->Ekoma_rings_2->Ekoma_prev = task->Ekoma_rings_1;
        task->Ekoma_rings_2->Ekoma_top = task;
        task->Ekoma_rings_2->Ekoma_index = 3;
        task->Ekoma_rings_2->Ekoma_step = task->Ekoma_step;
    }

    (*tsk_chg)(koma_wobble);
}

void koma_wobble(Task *task, ObjSolid *obj)
{
    obj->rx =
        ((int)((*trig_cos)(((unsigned short)(unsigned int)task + g_ene_mgr.frame * 96) & 0x3FF)
               * 8.0f)
         + 0x400)
        & 0x3FF;
    obj->ry += task->Ekoma_step;
}

void koma_ring_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.5f;
    obj->ty = ((ObjSolid *)task->Ekoma_prev->obj_head)->ty + 0.5;
    (*tsk_chg)(koma_ring_main);
}

void koma_ring_main(Task *task, ObjSolid *obj)
{
    obj->rx = ((ObjSolid *)task->Ekoma_top->obj_head)->rx;

    if (((((ObjSolid *)task->Ekoma_prev->obj_head)->ry - obj->ry) & 0x3FF) >= 0x50
        && ((((ObjSolid *)task->Ekoma_prev->obj_head)->ry - obj->ry) & 0x3FF) < 0x3B1) {
        obj->ry += task->Ekoma_step;
    }
}

void udon_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ udon ]\n"));
    task->Eflags_08 = ENE_ATTR_CARRY_PL;

    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Eudon_x = obj->tx;
    task->Eudon_z = obj->tz;
    PRINTF(("tx : %f\n", task->Eudon_x));
    PRINTF(("tz : %f\n", task->Eudon_z));

    switch (task->Eudon_kind) {
        case UDON_X:
        case UDON_Z:
            task->Eudon_angle = 0;
            break;
        case UDON_X_BACK:
        case UDON_Z_BACK:
            task->Eudon_angle = 0x200;
            break;
    }

    (*tsk_chg)(udon_swing);
}

void udon_swing(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;

    switch (task->Eudon_kind) {
        case UDON_X:
        case UDON_X_BACK:
            obj->tx = task->Eudon_x + task->Eudon_range * (*trig_sin)(task->Eudon_angle);
            break;
        case UDON_Z:
        case UDON_Z_BACK:
            obj->tz = task->Eudon_z + task->Eudon_range * (*trig_sin)(task->Eudon_angle);
            break;
    }

    task->Eudon_angle = (task->Eudon_angle + task->Eudon_speed) & 0x3FF;
}

void taketonbo_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    PRINTF(("Set [ taketonbo ]\n"));
    task->Etype2 = 819;

    (*ene_util_set_model_scaled)(task, 1);
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Ecol_entry = 1;
    task->Eudon_x = obj->tx;
    task->Eudon_z = obj->tz;

    switch (task->Eudon_kind) {
        case UDON_X:
        case UDON_Z:
            task->Eudon_angle = 0;
            break;
        case UDON_X_BACK:
        case UDON_Z_BACK:
            task->Eudon_angle = 0x200;
            break;
    }

    (*tsk_chg)(taketonbo_swing);
}

void taketonbo_swing(Task *task, ObjSolid *obj)
{
    unsigned short rock;

    rock = ((unsigned short)(unsigned int)task->Espawn * 16 + g_ene_mgr.frame * 16) & 0x3FF;

    switch (task->Eudon_kind) {
        case UDON_X:
        case UDON_X_BACK:
            obj->rx = ((int)((*trig_cos)(rock) * 16.0f) + 0x400) & 0x3FF;
            obj->tx = task->Eudon_x + task->Eudon_range * (*trig_sin)(task->Eudon_angle);
            break;
        case UDON_Z:
        case UDON_Z_BACK:
            obj->rz = ((int)((*trig_cos)(rock) * 16.0f) + 0x400) & 0x3FF;
            obj->tz = task->Eudon_z + task->Eudon_range * (*trig_sin)(task->Eudon_angle);
            break;
    }

    task->Eudon_angle = (task->Eudon_angle + task->Eudon_speed) & 0x3FF;
}

void turner_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(turner_turn);
}

void turner_turn(Task *task, ObjSolid *obj)
{
    if (task->Eturn_reverse) {
        obj->ry = (obj->ry + 2) & 0x3FF;
    } else {
        obj->ry = (obj->ry - 2) & 0x3FF;
    }
}

void hina_init(Task *task, ObjSolid *obj)
{
    Task *hina_a;
    Task *hina_b;
    Task *hina_c;
    Task *hina_d;
    Task *hina_e;
    Task *hina_f;

    PRINTF(("Set [ hina ]\n"));
    hina_a = (*ene_util_create_child)(task, hina_a_init, ENE_CATEGORY_COL);
    if (hina_a != NULL) {
        PRINTF(("hina: apper hinaA\n"));
        hina_a->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_a->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_a)->hina = task;
    }

    hina_b = (*ene_util_create_child)(task, hina_b_init, ENE_CATEGORY_COL);
    if (hina_b != NULL) {
        PRINTF(("hina: apper hinaB\n"));
        hina_b->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_b->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_b)->hina = task;
    }

    hina_c = (*ene_util_create_child)(task, hina_c_init, ENE_CATEGORY_COL);
    if (hina_c != NULL) {
        PRINTF(("hina: apper hinaC\n"));
        hina_c->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_c->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_c)->hina = task;
    }

    hina_d = (*ene_util_create_child)(task, hina_d_init, ENE_CATEGORY_COL);
    if (hina_d != NULL) {
        PRINTF(("hina: apper hinaD\n"));
        hina_d->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_d->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_d)->hina = task;
    }

    hina_e = (*ene_util_create_child)(task, hina_e_init, ENE_CATEGORY_COL);
    if (hina_e != NULL) {
        PRINTF(("hina: apper hinaE\n"));
        hina_e->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_e->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_e)->hina = task;
    }

    hina_f = (*ene_util_create_child)(task, hina_f_init, ENE_CATEGORY_COL);
    if (hina_f != NULL) {
        PRINTF(("hina: apper hinaF\n"));
        hina_f->file.file_id = FILE_GIMMICKS_2_TLB;
        hina_f->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        HINA_DOLL_WORK(hina_f)->hina = task;
    }

    (*tsk_chg)(hina_idle);
}

void hina_idle(Task *task, ObjSolid *obj) {}

void hina_a_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaA ]\n"));
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty + 100.0f;
    HINA_DOLL_WORK(task)->bottom = obj->ty;
    (*tsk_chg)(hina_a_main);
    PRINTF(("hinaA: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_a_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x01;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 2.4f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x01;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        default:
            value = obj->ty - 0.4;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;
    }
}

void hina_b_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaB ]\n"));
    (*ene_util_set_model_scaled)(task, 1);
    task->Ecol_entry = 1;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty + 60.0f;
    HINA_DOLL_WORK(task)->bottom = obj->ty;
    (*tsk_chg)(hina_b_main);
    PRINTF(("hinaB: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_b_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x02;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 1.6f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x02;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed * 3.0 / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed * 3.0 / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        default:
            value = obj->ty - 0.4 * 3.0 / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;
    }
}

void hina_c_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaC ]\n"));
    (*ene_util_set_model_scaled)(task, 2);
    task->Ecol_entry = 2;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty + 20.0f;
    HINA_DOLL_WORK(task)->bottom = obj->ty;
    (*tsk_chg)(hina_c_main);
    PRINTF(("hinaC: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_c_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x04;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 0.8f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x04;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        default:
            value = obj->ty - 0.4 / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;
    }
}

void hina_d_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaD ]\n"));
    (*ene_util_set_model_scaled)(task, 3);
    task->Ecol_entry = 3;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty;
    HINA_DOLL_WORK(task)->bottom = obj->ty - 20.0f;
    (*tsk_chg)(hina_d_main);
    PRINTF(("hinaD: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_d_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x08;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 0.8f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x08;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        default:
            value = obj->ty + 0.4 / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;
    }
}

void hina_e_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaE ]\n"));
    (*ene_util_set_model_scaled)(task, 4);
    task->Ecol_entry = 4;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty;
    HINA_DOLL_WORK(task)->bottom = obj->ty - 60.0f;
    (*tsk_chg)(hina_e_main);
    PRINTF(("hinaE: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_e_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x10;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 1.6f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x10;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed * 3.0 / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed * 3.0 / 5.0;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        default:
            value = obj->ty + 0.4 * 3.0 / 5.0;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;
    }
}

void hina_f_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    PRINTF(("Set [ hinaF ]\n"));
    (*ene_util_set_model_scaled)(task, 5);
    task->Ecol_entry = 5;
    obj->sx = obj->sy = obj->sz = 1.0f;
    HINA_DOLL_WORK(task)->top = obj->ty;
    HINA_DOLL_WORK(task)->bottom = obj->ty - 100.0f;
    (*tsk_chg)(hina_f_main);
    PRINTF(("hinaF: TOP %f, BTM %f\n", HINA_DOLL_WORK(task)->top, HINA_DOLL_WORK(task)->bottom));
}

void hina_f_main(Task *task, ObjSolid *obj)
{
    float value;

    value = ABS_DIFF(task->Eplayer->tx, obj->tx);
    if (value > 160.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
    }

    if (obj == g_pl_1->Pfloor_solid) {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood = 0x20;
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed = 2.4f;
    } else {
        HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood &= ~0x20;
    }

    switch (HINA_WORK(HINA_DOLL_WORK(task)->hina)->stood) {
        case 0x01:
        case 0x02:
        case 0x04:
            value = obj->ty + HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;

        case 0x08:
        case 0x10:
        case 0x20:
            value = obj->ty - HINA_WORK(HINA_DOLL_WORK(task)->hina)->speed;
            obj->ty = value;

            if (value < HINA_DOLL_WORK(task)->bottom) {
                obj->ty = HINA_DOLL_WORK(task)->bottom;
            }
            break;

        default:
            value = obj->ty + 0.4;
            obj->ty = value;

            if (HINA_DOLL_WORK(task)->top < value) {
                obj->ty = HINA_DOLL_WORK(task)->top;
            }
            break;
    }
}

void st4_susi_init(Task *task, ObjSolid *obj)
{
    Task *plate;
    ObjSolid *node;
    int i;
    int step;
    unsigned short angle;

    PRINTF(("Est4_susi\n"));
    PRINTF(("st4_susi: 皿セット：後半の直線\n"));

    for (i = 0; i * 0.4 + -115.0 < -10.0; i++) {
        if (i % 150 == 0) {
            plate = (*ene_util_create_child)(task, susi_sara_init, ENE_CATEGORY_COL);
            if (plate != NULL) {
                plate->file.file_id = FILE_GIMMICKS_2_TLB;
                plate->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);

                if (++task->Esusi_count >= 10) {
                    task->Esusi_count = 1;
                }

                node = (ObjSolid *)plate->obj_head;
                plate->Esusi_sara_index = task->Esusi_count;
                plate->Esusi_sara_route = 2;
                node->tx = i * 0.4 + -115.0;
                node->ty = 10.0f;
                node->tz = 75.0f;
                PRINTF(("st4_susi: sara tx %f, tz %f\n", node->tx, node->tz));
            }

            PRINTF(("st4_susi: cnt %d\n", task->Esusi_count));
        }
    }

    while (i >= 150) {
        i -= 150;
    }

    PRINTF(("st4_susi: flow %d\n", i));
    PRINTF(("st4_susi: 皿セット：ぐるーっと回るとこ\n"));

    step = 150 - i;
    for (i = 0; step + i <= 0x200; i++) {
        if (i % 150 == 0) {
            plate = (*ene_util_create_child)(task, susi_sara_init, ENE_CATEGORY_COL);
            if (plate != NULL) {
                plate->file.file_id = FILE_GIMMICKS_2_TLB;
                plate->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);

                if (++task->Esusi_count >= 10) {
                    task->Esusi_count = 1;
                }

                angle = step + i;
                plate->Esusi_sara_index = task->Esusi_count;
                plate->Esusi_sara_route = 1;
                plate->Esusi_sara_angle = angle;

                node = (ObjSolid *)plate->obj_head;
                node->tx = (*trig_sin)(angle) * 70.0f + -10.0f;
                node->ty = 10.0f;
                node->tz = (*trig_cos)(angle) * 70.0f + 5.0f;
                PRINTF(("st4_susi: sara tx %f, tz %f\n", node->tx, node->tz));
            }

            PRINTF(("st4_susi: cnt %d\n", task->Esusi_count));
        }
    }

    while (i >= 150) {
        i -= 150;
    }

    PRINTF(("st4_susi: flow %d\n", i));
    PRINTF(("st4_susi: 皿セット前半の直線\n"));

    step = 150 - i;
    for (i = 0; -10.0 - (step + i) * 0.4 > -175.0; i++) {
        if (i % 150 == 0) {
            plate = (*ene_util_create_child)(task, susi_sara_init, ENE_CATEGORY_COL);
            if (plate != NULL) {
                plate->file.file_id = FILE_GIMMICKS_2_TLB;
                plate->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);

                if (++task->Esusi_count >= 10) {
                    task->Esusi_count = 1;
                }

                node = (ObjSolid *)plate->obj_head;
                plate->Esusi_sara_index = task->Esusi_count;
                node->tx = -10.0 - (step + i) * 0.4;
                node->ty = 10.0f;
                node->tz = -65.0f;
                PRINTF(("st4_susi: sara tx %f, tz %f\n", node->tx, node->tz));
            }

            PRINTF(("st4_susi: cnt %d\n", task->Esusi_count));
        }
    }

    while (i >= 150) {
        i -= 150;
    }

    task->Etimer = i;
    PRINTF(("st4_susi: flow (D->Etimer) %d\n", task->Etimer));
    (*tsk_chg)(st4_susi_spawn_plates);
}

void st4_susi_spawn_plates(Task *task, ObjSolid *obj)
{
    Task *plate;
    ObjSolid *node;

    if (task->Etimer++ < 150) {
        return;
    }

    plate = (*ene_util_create_child)(task, susi_sara_init, ENE_CATEGORY_COL);
    if (plate != NULL) {
        if (++task->Esusi_count >= 10) {
            task->Esusi_count = 1;
        }

        plate->file.file_id = FILE_GIMMICKS_2_TLB;
        plate->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
        plate->Esusi_sara_index = task->Esusi_count;

        node = (ObjSolid *)plate->obj_head;
        node->tx = -175.0f;
        node->ty = 10.0f;
        node->tz = -65.0f;

        PRINTF(("st4_susi1: appear sara 皿\n"));
        task->Etimer = 0;
    }
}

void susi_sara_init(Task *task, ObjSolid *obj)
{
    ObjSolid *node;

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    task->Ecol_entry = 1;
    (*tsk_chg_after_for)(task, susi_sara_after);
    (*ene_util_set_model_scaled)(task, 5);
    obj->sx = obj->sy = obj->sz = 0.11f;

    switch (task->Esusi_sara_index) {
        case 1:
        case 4:
        case 7:
            task->Esusi_sara_rider =
                (*ene_util_create_child)(task, susi_neta_init, ENE_CATEGORY_COL);
            if (task->Esusi_sara_rider != NULL) {
                task->Esusi_sara_rider->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider->Esusi_rider_plate = task;
                ((ObjSolid *)task->Esusi_sara_rider->obj_head)->ty += 5.0f;
                PRINTF(("susi_sara: appear susi 寿司\n"));
            }
            break;

        case 3:
            task->Esusi_sara_rider = (*ene_util_create_child)(task, jtoro_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider != NULL) {
                task->Esusi_sara_rider->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider->Esusi_rider_plate = task;
                node = (ObjSolid *)task->Esusi_sara_rider->obj_head;
                node->tx += 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 1-A\n"));
            }

            task->Esusi_sara_rider2 =
                (*ene_util_create_child)(task, jtoro_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider2 != NULL) {
                task->Esusi_sara_rider2->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider2->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider2->Esusi_rider_plate = task;

                node = (ObjSolid *)task->Esusi_sara_rider2->obj_head;
                node->ry = 0x200;
                node->tx -= 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 1-B\n"));
            }
            break;

        case 6:
            task->Esusi_sara_rider =
                (*ene_util_create_child)(task, jgyoku_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider != NULL) {
                task->Esusi_sara_rider->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider->Esusi_rider_plate = task;
                node = (ObjSolid *)task->Esusi_sara_rider->obj_head;
                node->tx += 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 2-A\n"));
            }

            task->Esusi_sara_rider2 =
                (*ene_util_create_child)(task, jgyoku_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider2 != NULL) {
                task->Esusi_sara_rider2->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider2->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider2->Esusi_rider_plate = task;

                node = (ObjSolid *)task->Esusi_sara_rider2->obj_head;
                node->ry = 0x200;
                node->tx -= 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 2-B\n"));
            }
            break;

        case 9:
            task->Esusi_sara_rider = (*ene_util_create_child)(task, jebi_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider != NULL) {
                task->Esusi_sara_rider->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider->Esusi_rider_plate = task;
                node = (ObjSolid *)task->Esusi_sara_rider->obj_head;
                node->tx += 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 3-A\n"));
            }

            task->Esusi_sara_rider2 = (*ene_util_create_child)(task, jebi_init, ENE_CATEGORY_ENEMY);
            if (task->Esusi_sara_rider2 != NULL) {
                task->Esusi_sara_rider2->file.file_id = FILE_GIMMICKS_2_TLB;
                task->Esusi_sara_rider2->file.data = (*wave_uty_get_addr)(FILE_GIMMICKS_2_TLB);
                task->Esusi_sara_rider2->Esusi_rider_plate = task;
                node = (ObjSolid *)task->Esusi_sara_rider2->obj_head;
                node->tx -= 5.5;
                node->ty += 5.0f;
                PRINTF(("susi_sara: appear enemy_susi 敵寿司 3-B\n"));
            }
            break;
    }

    switch (task->Esusi_sara_route) {
        case 2:
            (*tsk_chg)(susi_sara_slide_out);
            break;
        case 1:
            (*tsk_chg)(susi_sara_circle);
            break;
        default:
            (*tsk_chg)(susi_sara_slide_in);
            break;
    }
}

void susi_sara_slide_in(Task *task, ObjSolid *obj)
{
    obj->tx += 0.4;

    if ((-10.0f) <= obj->tx) {
        task->Esusi_sara_angle = 0x200;
        (*tsk_chg)(susi_sara_circle);
    }
}

void susi_sara_circle(Task *task, ObjSolid *obj)
{
    task->Esusi_sara_angle = (task->Esusi_sara_angle - 1) & 0x3FF;
    obj->tx = (*trig_sin)(task->Esusi_sara_angle) * 70.0f + (-10.0f);
    obj->tz = (*trig_cos)(task->Esusi_sara_angle) * 70.0f + 5.0f;

    if (task->Esusi_sara_angle == 0) {
        (*tsk_chg)(susi_sara_slide_out);
    }
}

void susi_sara_slide_out(Task *task, ObjSolid *obj)
{
    obj->tx -= 0.4;

    if (obj->tx < -175.0f) {
        (*tsk_kill_self_and_children)();
    }
}

void susi_sara_after(Task *task, ObjSolid *obj)
{
    (*ene_util_update)(task);
    task->Esusi_sara_move_x = obj->tx - task->Esusi_sara_prev_x;
    task->Esusi_sara_move_z = obj->tz - task->Esusi_sara_prev_z;
    task->Esusi_sara_prev_x = obj->tx;
    task->Esusi_sara_prev_z = obj->tz;
}

void susi_neta_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 = ENE_ATTR_CARRY_PL;
    task->Ecol_entry = 0;
    PRINTF(("susi_neta\n"));

    switch ((*ene_util_rand)(5)) {
        case 0:
            PRINTF(("うなぎ。。\n"));
            (*ene_util_set_model_scaled)(task, 0);
            break;
        case 1:
            PRINTF(("鯛\n"));
            (*ene_util_set_model_scaled)(task, 1);
            break;
        case 2:
            PRINTF(("マ、グ、ロ\n"));
            (*ene_util_set_model_scaled)(task, 2);
            break;
        case 3:
            PRINTF(("いか ....... るが牛乳\n"));
            (*ene_util_set_model_scaled)(task, 3);
            break;
        case 4:
            PRINTF(("ば〜ってら〜♪\n"));
            (*ene_util_set_model_scaled)(task, 4);
            break;
    }

    obj->sx = obj->sy = obj->sz = 0.075f;
    (*tsk_chg)(susi_neta_ride);
}

void susi_neta_ride(Task *task, ObjSolid *obj)
{
    ObjSolid *plate_node;

    if (obj->tx < -115.0f && obj->tz > 0.0f) {
        task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
    }

    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    plate_node = (ObjSolid *)task->Esusi_rider_plate->obj_head;
    obj->tx = plate_node->tx;
    obj->tz = plate_node->tz;
}

void jtoro_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE
                    | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    task->Eflags_08 = ENE_ATTR_NO_DROP;
    task->Etype2 = 311;
    PRINTF(("Set [jtoro]\n"));
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Egravity = 0;
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_hit_cylinder)(task, 45, 140, 0);
    (*ene_util_set_atk_sphere)(task, 400, 70, 0);
    task->Ecol_height = 8;
    task->Ecol_width = 4;
    task->Ecol_depth = 4;
    task->Ecol_offset_y = 0;

    (*ene_util_set_anim)(task, 2, 0.0f, 4);
    obj->sx = obj->sy = obj->sz = 0.125f;
    (*tsk_chg)(jtoro_ride);
}

void jtoro_ride(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_is_pl_within)(task, 70.0f) || task->Esusi_rider_plate->Esusi_sara_route) {
        task->Esusi_rider_plate->Esusi_sara_route = 1;
        obj->ani_tm = 0x80;
        task->Esusi_rider_vel_y = 2.5f;
        (*tsk_chg)(jtoro_jump);
    }
}

void jtoro_jump(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    obj->ty += task->Esusi_rider_vel_y -= 0.3;

    if (obj->ty < 15.0f) {
        obj->ty = 15.0f;
        (*ene_util_set_anim)(task, 0, 0.5f, 1);
        (*tsk_chg)(jtoro_walk);
    }
}

void jtoro_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    (*ene_move_at_angle)(task, obj->ry, 0.5f);

    if (task->Etimer++ < 10) {
        return;
    }

    PRINTF(("jtoro_act3\n"));
    task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
    task->Etimer = 0;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(jtoro_turn_walk);
}

void jtoro_turn_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_turn_to_angle)(task, task->Esusi_rider_angle, 0x40)) {
        (*ene_move_at_angle)(task, obj->ry, 0.5f);

        if (task->Etimer++ < 21) {
            return;
        }

        task->Evx = task->Evy = task->Evz = 0.0f;
        task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
        task->Etimer = 0;
    }
}

void jgyoku_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE
                    | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    task->Eflags_08 = ENE_ATTR_NO_DROP;
    task->Etype2 = 312;
    PRINTF(("Set [jgyoku]\n"));
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Egravity = 0;
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_hit_cylinder)(task, 45, 140, 0);
    (*ene_util_set_atk_sphere)(task, 400, 70, 0);
    task->Ecol_height = 8;
    task->Ecol_width = 4;
    task->Ecol_depth = 4;
    task->Ecol_offset_y = 0;

    (*ene_util_set_anim)(task, 2, 0.0f, 4);
    obj->sx = obj->sy = obj->sz = 0.125f;
    (*tsk_chg)(jgyoku_ride);
}

void jgyoku_ride(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_is_pl_within)(task, 70.0f) || task->Esusi_rider_plate->Esusi_sara_route) {
        task->Esusi_rider_plate->Esusi_sara_route = 1;
        obj->ani_tm = 0x80;
        task->Esusi_rider_vel_y = 2.5f;
        (*tsk_chg)(jgyoku_jump);
    }
}

void jgyoku_jump(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    obj->ty += task->Esusi_rider_vel_y -= 0.3;

    if (obj->ty < 15.0f) {
        obj->ty = 15.0f;
        (*ene_util_set_anim)(task, 0, 0.5f, 1);
        (*tsk_chg)(jgyoku_walk);
    }
}

void jgyoku_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    (*ene_move_at_angle)(task, obj->ry, 0.5f);

    if (task->Etimer++ < 10) {
        return;
    }

    task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
    task->Etimer = 0;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(jgyoku_turn_walk);
}

void jgyoku_turn_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_turn_to_angle)(task, task->Esusi_rider_angle, 0x40)) {
        (*ene_move_at_angle)(task, obj->ry, 0.5f);

        if (task->Etimer++ < 21) {
            return;
        }

        task->Evx = task->Evy = task->Evz = 0.0f;
        task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
        task->Etimer = 0;
    }
}

void jebi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE
                    | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    task->Eflags_08 = ENE_ATTR_NO_DROP;
    task->Etype2 = 313;
    PRINTF(("Set [jebi]\n"));
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;
    task->Egravity = 0;
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_hit_cylinder)(task, 45, 140, 0);
    (*ene_util_set_atk_sphere)(task, 400, 70, 0);
    task->Ecol_height = 8;
    task->Ecol_width = 4;
    task->Ecol_depth = 4;
    task->Ecol_offset_y = 0;

    (*ene_util_set_anim)(task, 2, 0.0f, 4);
    obj->sx = obj->sy = obj->sz = 0.125f;
    (*tsk_chg)(jebi_ride);
}

void jebi_ride(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_is_pl_within)(task, 70.0f) || task->Esusi_rider_plate->Esusi_sara_route) {
        task->Esusi_rider_plate->Esusi_sara_route = 1;
        obj->ani_tm = 0x80;
        task->Esusi_rider_vel_y = 2.5f;
        (*tsk_chg)(jebi_jump);
    }
}

void jebi_jump(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    obj->ty += task->Esusi_rider_vel_y -= 0.3;

    if (obj->ty < 15.0f) {
        obj->ty = 15.0f;
        (*ene_util_set_anim)(task, 0, 0.5f, 1);
        (*tsk_chg)(jebi_walk);
    }
}

void jebi_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;
    (*ene_move_at_angle)(task, obj->ry, 0.5f);

    if (task->Etimer++ < 10) {
        return;
    }

    task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
    task->Etimer = 0;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*tsk_chg)(jebi_turn_walk);
}

void jebi_turn_walk(Task *task, ObjSolid *obj)
{
    if (ESUSI_OFF_BELT(obj)) {
        (*tsk_kill_self_and_children)();
        return;
    }

    obj->tx += task->Esusi_rider_plate->Esusi_sara_move_x;
    obj->tz += task->Esusi_rider_plate->Esusi_sara_move_z;

    if ((*ene_move_turn_to_angle)(task, task->Esusi_rider_angle, 0x40)) {
        (*ene_move_at_angle)(task, obj->ry, 0.5f);

        if (task->Etimer++ < 21) {
            return;
        }

        task->Evx = task->Evy = task->Evz = 0.0f;
        task->Esusi_rider_angle = (obj->ry + 0x200) & 0x3FF;
        task->Etimer = 0;
    }
}

void uso_asiba_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 964;
    PRINTF(("Set [ uso_asiba ]\n"));
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_move_tint_dl)(task, 0, 0xFF, 0xFF, 0xFF) | ANIME_GLIST_COPY);
    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Euso_asiba_state = 0;
    task->Euso_asiba_alpha = 0;
    (*tsk_chg)(uso_asiba_reveal);
}

void uso_asiba_reveal(Task *task, ObjSolid *obj)
{
    if (!task->Euso_asiba_state && g_pl_1->hit_kind == HIT_KIND_PL_CAMERA) {
        task->Euso_asiba_state = 1;
    }

    switch (task->Euso_asiba_state) {
        case 1:
            if (task->Euso_asiba_alpha + 0x10 < 0xFF) {
                task->Euso_asiba_alpha += 0x10;
            } else {
                task->Euso_asiba_alpha = 0xFF;
                task->Euso_asiba_state++;
            }

            (*ene_move_tint_dl)(task, task->Euso_asiba_alpha, 0xFF, 0xFF, 0xFF);
            break;

        case 2:
            if (task->Euso_asiba_alpha - 0x10 > 0) {
                task->Euso_asiba_alpha -= 0x10;
                (*ene_move_tint_dl)(task, task->Euso_asiba_alpha, 0xFF, 0xFF, 0xFF);
            } else {
                task->Euso_asiba_alpha = 0;
                (*ene_move_tint_dl)(task, task->Euso_asiba_alpha, 0xFF, 0xFF, 0xFF);
                task->Euso_asiba_alpha = 0xFF;
                task->Euso_asiba_state++;
            }
            break;

        case 3:
            if (task->Euso_asiba_alpha - 8 > 0) {
                task->Euso_asiba_alpha -= 8;
            } else {
                task->Euso_asiba_alpha = 0;
                task->Euso_asiba_state++;
            }

            (*ene_move_fade_lit_dl)(task, task->Euso_asiba_alpha, 0xFF, 0xFF, 0xFF);
            break;
    }

    PRINTF(("ENV_COL %d\n", task->Euso_asiba_alpha));
}

void appear_asiba_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 819;
    PRINTF(("Set [ appear_asiba ]\n"));
    task->Eappear_asiba_alpha = 0;
    PRINTF(("appear_asiba: vram_set\n"));
    PRINTF(("appear_asiba: ride_kind\n"));

    if (task->Eappear_asiba_kind == 1) {
        (*ene_util_set_model_scaled)(task, 0);
        task->Ecol_entry = 0;
    } else if (task->Eappear_asiba_kind == 2) {
        (*ene_util_set_model_scaled)(task, 2);
        task->Ecol_entry = 2;
    }

    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("appear_asiba: init_glist\n"));
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eappear_asiba_alpha, 0, 0, 0)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    PRINTF(("appear_asiba: tsk_chg\n"));
    (*tsk_chg)(appear_asiba_appear);
}

void appear_asiba_appear(Task *task, ObjSolid *obj)
{
    if (task->Eappear_asiba_state == 0 && g_pl_1->hit_kind == HIT_KIND_PL_CAMERA) {
        task->Eflags_04 |= ENE_FLAG_RIDEABLE;
        task->Eappear_asiba_state = 1;
    }

    if (task->Eappear_asiba_state == 1 && task->Eappear_asiba_alpha < 0x80) {
        if (task->Eappear_asiba_alpha + 8 < 0x80) {
            task->Eappear_asiba_alpha += 8;
            (*ene_util_env_color_dl)(task, task->Eappear_asiba_alpha, 0, 0, 0);
        } else {
            task->Eappear_asiba_alpha = 0xA0;
            (*ene_util_env_color_dl)(task, task->Eappear_asiba_alpha, 0, 0, 0);
        }
    }
}
