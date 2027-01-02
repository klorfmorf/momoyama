/*
 * Author: Kenya Maeda (likely)
 */

#include "enemy_tlb/enemies_2.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/water.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_enemies_2_wagashi_ranges[ENE_RANGE_COUNT] = {
    { wagashi_wait_start, 35 },
    { wagashi_turn_start, 140 },
    { wagashi_spin_start, 250 },
    { wagashi_turn_back_start, 0 },
};

EneRange g_enemies_2_hannya_ranges[ENE_RANGE_COUNT] = {
    { hannya_near_init, 60 },
    { hannya_mid_init, 150 },
    { hannya_far_init, 200 },
    { hannya_home_start, 0 },
};
// clang-format on

void burikin_init(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray = (*water_find_surface)(obj->tx, obj->ty, obj->tz);
    if (ray.result) {
        obj->ty += ray.ans_y;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_WALLS;
    (*ene_util_spawn_smoke)(task);
    (*sd_location_play_solid_yaw_range)(0x21A, g_cam_main_cam, obj, 400.0f);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    obj->sx = obj->sy = obj->sz = 0.1f;

    task->width = 40;
    task->height = 30;
    task->offset_y = 0;
    task->hit_ref = -1;
    task->atk_radius = 25;
    task->atk_offset_y = 10;
    task->atk_offset_z = 0;
    task->Ecol_height = 6;
    task->Ecol_width = 4;
    task->Ecol_depth = 4;
    task->Ecol_offset_y = -3;
    task->Espot_x = obj->tx;
    task->Espot_z = obj->tz;
    PRINTF(("ぶりきん発生位置 %f, %f\n", task->Espot_x, task->Espot_z));
    (*tsk_chg)(burikin_wait_pl);
}

void burikin_wait_pl(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray = (*water_find_surface)(obj->tx, obj->ty - 5.0f, obj->tz);
    if (ray.result) {
        obj->ty += ray.ans_y;
    }

    if ((*ene_move_is_pl_within)(task, 200.0f)) {
        task->Espot_speed = 1.0f;
        (*tsk_chg)(burikin_swim);
    }
}

void burikin_swim(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray = (*water_find_surface)(obj->tx, obj->ty - 5.0f, obj->tz);
    if (ray.result) {
        obj->ty += ray.ans_y;
    }

    if (task->Espot_speed - 0.03 > 0.2) {
        task->Espot_speed -= 0.03;
    } else {
        task->Espot_speed = 0.8f;
    }

    (*ene_util_turn_to_pl)(task, 2);
    (*ene_move_at_angle)(task, obj->ry, task->Espot_speed);

    if ((*sqrtf)(SQ(obj->tx - task->Espot_x) + SQ(obj->tz - task->Espot_z)) > 250.0f) {
        (*tsk_chg)(burikin_return);
    }
}

void burikin_return(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray = (*water_find_surface)(obj->tx, obj->ty - 5.0f, obj->tz);
    if (ray.result) {
        obj->ty += ray.ans_y;
    }

    if ((*ene_util_turn_to_point)(task, task->Espot_x, 0.0f, task->Espot_z, 6)) {
        (*ene_move_at_angle)(task, obj->ry, task->Espot_speed);
    } else if (!(*ene_move_to_point_xz)(task, task->Espot_x, task->Espot_z, 1.2f)) {
        (*tsk_chg)(burikin_wait_pl);
    }
}

void turu_bomber_init(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    task->Eflags_08 = ENE_ATTR_NO_LOCK_ON;
#endif

    if ((*ene_move_is_pl_within)(task, 300.0f)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_AIR
                        | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE | ENE_FLAG_HITTABLE;
        task->Eflags_08 = ENE_ATTR_FAR_SMOKE;
        task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
        task->Ecut_top_model = 5;
        task->Ecut_bottom_model = 6;

        (*ene_util_spawn_smoke)(task);
        task->width = 70;
        task->height = 250;
        task->offset_y = -125;
        task->hit_ref = -1;
        task->atk_radius = 50;
        task->atk_offset_y = 0;
        task->atk_offset_z = -25;

        (*ene_util_shadow_create)(task, 10, 0);
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        task->Eturu_bomber_speed = 1.2f;
        (*ene_move_to_point_xz)(task, task->Eplayer->tx, task->Eplayer->tz,
                                task->Eturu_bomber_speed);
        (*enemies_2_face_direction)(task, task->Evx, task->Evy, task->Evz);

        task->Eturu_bomber_spark = (*ene_util_create_child)(task, chirobi_init, ENE_CATEGORY_CHILD);
        if (task->Eturu_bomber_spark != NULL) {
            task->Eturu_bomber_spark->file.file_id = FILE_ENEMIES_2_TLB;
            task->Eturu_bomber_spark->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            task->Eturu_bomber_spark->Echirobi_owner = task;
            task->Eturu_bomber_spark->Echirobi_mode = 1;

#ifndef JAPAN_0
            task->Eturu_bomber_spark->Eflags_08 = ENE_ATTR_NO_LOCK_ON;
#endif
        }

        (*tsk_chg)(turu_bomber_chase);
    }
}

void turu_bomber_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_to_point_xz)(task, task->Eplayer->tx, task->Eplayer->tz, task->Eturu_bomber_speed);
    (*enemies_2_face_direction)(task, task->Evx, task->Evy, task->Evz);
    PRINTF(("座標: %f, %f, %f,  距離: %x\n", obj->tx, obj->ty, obj->tz,
            (*sqrtf)(SQ(task->Eplayer->tx - obj->tx) + SQ(task->Eplayer->tz - obj->tz))));

    if ((*sqrtf)(SQ(task->Eplayer->tx - obj->tx) + SQ(task->Eplayer->tz - obj->tz)) < 150.0f) {
        (*ene_util_set_anim)(task, 2, 0.5f, 1);
        task->Etimer = 40;
        (*tsk_chg)(turu_bomber_drop);
    }
}

void turu_bomber_drop(Task *task, ObjSolid *obj)
{
    ObjSolid *bomb_model;
    float offset[3];

    task->Evy -= 0.01;

    if (task->Evy < -0.3) {
        task->Evy = -0.3f;
    }

    PRINTF(("bomber: vx %f, vy %f, vz %f\n", task->Evx, task->Evy, task->Evz));
    (*enemies_2_face_direction)(task, task->Evx, task->Evy, task->Evz);

    if (task->Etimer--) {
        return;
    }
    if (task->Eturu_bomber_spark != NULL) {
        (*tsk_kill_with_children)(&(*(task->Eturu_bomber_spark)));
    }

    (*ene_util_set_anim)(task, 3, 0.25f, 4);
    offset[0] = 0.0f;
    offset[1] = -15.0f;
    offset[2] = 0.0f;
    PRINTF(("bomber: tx %f, ty %f, tz %f\n", offset[0], offset[1], offset[2]));
    PRINTF(("rx %x, ry %x, rz %x\n", obj->rx, obj->ry, obj->rz));
    (*solid_atari_rotate)(obj->rx, obj->ry, obj->rz, &offset[0], &offset[1], &offset[2]);

    task->Eturu_bomber_bomb =
        (*ene_util_create_child)(task, turu_bomber_bomb_init, ENE_CATEGORY_BULLET);
    if (task->Eturu_bomber_bomb != NULL) {
        task->Eturu_bomber_bomb->file.file_id = FILE_ENEMIES_2_TLB;
        task->Eturu_bomber_bomb->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        task->Eturu_bomber_bomb->Evy = task->Evy;
        task->Eturu_bomber_bomb->Evx = task->Evx;
        task->Eturu_bomber_bomb->Evz = task->Evz;
        PRINTF(("bomber_exe: vx %f, vy %f, vz %f\n", task->Eturu_bomber_bomb->Evx,
                task->Eturu_bomber_bomb->Evy, task->Eturu_bomber_bomb->Evz));
        bomb_model = (ObjSolid *)task->Eturu_bomber_bomb->obj_head;
        bomb_model->tx = obj->tx + offset[0];
        bomb_model->ty = obj->ty + offset[1];
        bomb_model->tz = obj->tz + offset[2];
        PRINTF(("bomber: tx %f, ty %f, tz %f\n", bomb_model->tx, bomb_model->ty, bomb_model->tz));
        (*enemies_2_face_direction)(&(*(task->Eturu_bomber_bomb)), task->Evx, 0.0f, task->Evz);
    }

    (*tsk_chg)(turu_bomber_rise);
}

void turu_bomber_rise(Task *task, ObjSolid *obj)
{
    task->Evy += 0.03;
    (*enemies_2_face_direction)(task, task->Evx, task->Evy, task->Evz);

    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 1, 1.0f, 1);
        task->Etimer = 300;
        (*tsk_chg)(turu_bomber_leave);
    }
}

void turu_bomber_leave(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_smoke_in_front)(task, 2.0f);
    task->Eflags_0c |= ENE_STATE_DEAD;
}

void turu_bomber_bomb_init(Task *task, ObjSolid *obj)
{
    ObjSolid *spark_model;

    task->Etype2 = 327;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND;
    task->Egravity = 15;

    (*ene_util_set_anim)(task, 4, 1.0f, 2);
    (*ene_util_shadow_create)(task, 4, 0);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_util_set_atk_sphere)(task, 200, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;

    task->Eturu_bomber_bomb_spark =
        (*ene_util_create_child)(task, chirobi_init, ENE_CATEGORY_CHILD);
    if (task->Eturu_bomber_bomb_spark != NULL) {
        task->Eturu_bomber_bomb_spark->file.file_id = FILE_ENEMIES_2_TLB;
        task->Eturu_bomber_bomb_spark->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        task->Eturu_bomber_bomb_spark->Echirobi_owner = task;
        task->Eturu_bomber_bomb_spark->Echirobi_mode = 2;

        spark_model = (ObjSolid *)task->Eturu_bomber_bomb_spark->obj_head;
        spark_model->tx = obj->tx;
        spark_model->ty = obj->ty + 2.5;
        spark_model->tz = obj->tz;
    }

    (*tsk_chg)(turu_bomber_bomb_main);
}

void turu_bomber_bomb_main(Task *task, ObjSolid *obj)
{
    Task *piece;
    ObjSolid *piece_model;

    task->Evx *= 0.95;
    task->Evz *= 0.95;
    PRINTF(("D->Eboss_flag %x\n", task->Eflags_0c));

    if ((task->Eflags_0c & ENE_STATE_ON_FLOOR) || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        (*sd_location_play_solid_on_screen)(0x106, g_cam_main_cam, obj, 400.0f);
        piece = (*ene_util_create_child)(task, turu_bomber_explosion_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            piece->file.file_id = FILE_ENEMIES_2_TLB;
            piece->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            piece->Ebuf06U |= 0x1;
            piece_model = (ObjSolid *)piece->obj_head;
            piece_model->sx = 0.15f;
            piece_model->sy = 0.15f;
            piece_model->sz = 0.15f;
        }

        piece = (*ene_util_create_child)(task, turu_bomber_explosion_init, ENE_CATEGORY_BULLET);
        if (piece != NULL) {
            piece->file.file_id = FILE_ENEMIES_2_TLB;
            piece->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            piece->Ebuf06U |= 0x4;
            piece_model = (ObjSolid *)piece->obj_head;
            piece_model->sx = 0.15f;
            piece_model->sy = 0.15f;
            piece_model->sz = 0.15f;
        }

        if (task->Eflags_0c & ENE_STATE_TOUCHED) {
            piece = (*ene_util_create_child)(task, turu_bomber_explosion_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->file.file_id = FILE_ENEMIES_2_TLB;
                piece->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
                piece->Ebuf06U |= 0x2;
                piece_model = (ObjSolid *)piece->obj_head;
                piece_model->sx = 0.15f;
                piece_model->sy = 0.15f;
                piece_model->sz = 0.15f;
            }

            piece = (*ene_util_create_child)(task, turu_bomber_explosion_init, ENE_CATEGORY_BULLET);
            if (piece != NULL) {
                piece->file.file_id = FILE_ENEMIES_2_TLB;
                piece->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
                piece->Ebuf06U |= 0x8;
                piece_model = (ObjSolid *)piece->obj_head;
                piece_model->sx = 0.15f;
                piece_model->sy = 0.15f;
                piece_model->sz = 0.15f;
            }
        }

        if (task->Eturu_bomber_bomb_spark != NULL) {
            (*tsk_kill_with_children)(&(*(task->Eturu_bomber_bomb_spark)));
        }

        (*tsk_kill_self_and_children)();
    }
}

void turu_bomber_explosion_init(Task *task, ObjSolid *obj)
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
        task->Etimer = 80;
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

    (*tsk_chg)(turu_bomber_explosion_main);
}

void turu_bomber_explosion_main(Task *task, ObjSolid *obj)
{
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

void chirobi_init(Task *task, ObjSolid *obj)
{
    Gfx *gfx;
    ObjSolid *owner_model;
    float offset[3];

    gfx = (*ene_util_env_color_dl)(task, 0xFF, 0, 0, 0);
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE;
    (*ene_util_set_model)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    obj->sx = obj->sy = obj->sz = 0.01f;
    (*ene_util_face_cam)(task);

    if (task->Echirobi_mode == 1) {
        offset[0] = 0.0f;
        offset[1] = -15.0f;
        offset[2] = -4.0f;

        owner_model = (ObjSolid *)task->Echirobi_owner->obj_head;
        (*solid_atari_rotate)(owner_model->rx, owner_model->ry, owner_model->rz, &offset[0],
                              &offset[1], &offset[2]);
        obj->tx = owner_model->tx + offset[0];
        obj->ty = owner_model->ty + offset[1];
        obj->tz = owner_model->tz + offset[2];
        PRINTF(("chirobi: tx %f, ty %f, tz %f\n", obj->tx, obj->ty, obj->tz));
        (*tsk_chg)(chirobi_carried);
    } else if (task->Echirobi_mode == 2) {
        owner_model = (ObjSolid *)task->Echirobi_owner->obj_head;
        obj->tx = owner_model->tx;
        obj->ty = owner_model->ty + 2.5;
        obj->tz = owner_model->tz;
        PRINTF(("CHIRO_OYA: %d\n", task->Echirobi_mode));
        (*tsk_chg)(chirobi_dropped);
    } else {
        PRINTF(("chirobi error\n"));
    }
}

void chirobi_carried(Task *task, ObjSolid *obj)
{
    ObjSolid *owner_model;
    float offset[3];

    offset[0] = 0.0f;
    offset[1] = -15.0f;
    offset[2] = -4.0f;

    owner_model = (ObjSolid *)task->Echirobi_owner->obj_head;
    (*solid_atari_rotate)(owner_model->rx, owner_model->ry, owner_model->rz, &offset[0], &offset[1],
                          &offset[2]);
    obj->tx = owner_model->tx + offset[0];
    obj->ty = owner_model->ty + offset[1];
    obj->tz = owner_model->tz + offset[2];

    if (g_ene_mgr.frame & 1) {
        (*ene_util_env_color_dl)(task, 0xFF, 0, 0, 0);
    } else {
        (*ene_util_env_color_dl)(task, 0x40, 0, 0, 0);
    }
}

void chirobi_dropped(Task *task, ObjSolid *obj)
{
    ObjSolid *owner_model = (ObjSolid *)task->Echirobi_owner->obj_head;

    obj->tx = owner_model->tx;
    obj->ty = owner_model->ty + 2.5;
    obj->tz = owner_model->tz;

    if (g_ene_mgr.frame & 1) {
        (*ene_util_env_color_dl)(task, 0xFF, 0, 0, 0);
    } else {
        (*ene_util_env_color_dl)(task, 0x40, 0, 0, 0);
    }
}

void hanafuda_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_FREEZABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->width = 75;
    task->height = 180;
    task->offset_y = 0;
    task->hit_ref = -1;
    task->atk_radius = 60;
    task->atk_offset_y = 80;
    task->atk_offset_z = 0;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 9, 0);
    (*ene_util_set_anim)(task, 0, 0.5f, 1);

    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("Set [hanafuda]\n"));
    (*tsk_chg)(hanafuda_wait_pl);
}

void hanafuda_wait_pl(Task *task, ObjSolid *obj)
{
    float dz;
    float dx;

    if (!(*ene_util_turn_to_pl)(task, 32)) {
        dz = obj->tz - task->Eplayer->tz;
        dx = obj->tx - task->Eplayer->tx;
        if ((*sqrtf)(dz * dz + dx * dx) < 90.0f) {
            task->Espot_x = obj->tx;
            task->Espot_z = obj->tz;
            task->Etimer = 40;
            (*tsk_chg)(hanafuda_move);
        }
    }
}

void hanafuda_move(Task *task, ObjSolid *obj)
{
    (*ene_move_at_angle)(task, obj->ry, 0.8f);

    if (task->Etimer-- == 0) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(hanafuda_turn_back);
    }
}

void hanafuda_turn_back(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_point)(task, task->Espot_x, obj->ty, task->Espot_z, 32)) {
        (*tsk_chg)(hanafuda_return);
    }
}

void hanafuda_return(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point_xz)(task, task->Espot_x, task->Espot_z, 1.0f)) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(hanafuda_wait_pl);
    }
}

void yoroi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Ecut_top_model = 6;
    task->Ecut_bottom_model = 7;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ehit_exec = yoroi_on_hit;
    task->Ehealth = 2;
    task->width = 100;
    task->height = 340;
    task->offset_y = 0;
    task->hit_ref = 0;
    task->Ecol_height = 34;
    task->Ecol_width = 10;
    task->Ecol_depth = 10;
    task->Ecol_offset_y = 0;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 8, 0);
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ene_util_set_hit_model)(task, 1);

    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Ehome_x = obj->tx;
    task->Ehome_z = obj->tz;
    task->Eyoroi_heading = obj->ry;

    PRINTF(("Set [yoroi]\n"));
    (*tsk_chg)(yoroi_watch);
}

void yoroi_watch(Task *task, ObjSolid *obj)
{
    int dir = enemies_2_get_yaw_to_point(task, task->Eplayer->tx, task->Eplayer->tz);

    if (dir <= 0x100 || dir >= 0x300) {
        if ((*ene_move_is_pl_within)(task, 80.0f)) {
            (*ene_util_set_anim)(task, 2, 1.0f, 4);
            (*ene_util_set_hit_model)(task, 3);
            (*tsk_chg)(yoroi_lunge);
        }

        if ((*ene_move_is_pl_within)(task, 120.0f)) {
            (*ene_util_turn_to_pl)(task, 16);
            return;
        }
    }

    (*ene_move_turn_to_angle)(task, task->Eyoroi_heading, 2);
}

void yoroi_lunge(Task *task, ObjSolid *obj)
{
    if (obj->time == 10.0) {
        (*sd_location_play_solid_yaw_range)(0x25D, g_cam_main_cam, obj, 400.0f);
    }

    if (obj->time < 19.0f) {
        (*ene_util_turn_to_pl)(task, 16);
    } else if (obj->time >= 19.0f && obj->time < 20.0f) {
        (*ene_util_turn_to_pl)(task, 16);

        if (obj->ani_tm > 16) {
            obj->ani_tm /= 2;
        }

        PRINTF(("time %f, ani_tm 0x%x\n", obj->time, obj->ani_tm));
    } else if (obj->time >= 20.0f && obj->time < 26.0f) {
        obj->ani_tm = 0x80;
        obj->ry += 2;
        (*ene_move_at_angle)(task, obj->ry, 1.5f);
    } else if (obj->time >= 26.0f && obj->time < 27.0f) {
        obj->ry += 2;

        if (obj->ani_tm > 1) {
            obj->ani_tm /= 2;
        }

        PRINTF(("time %f, ani_tm 0x%x\n", obj->time, obj->ani_tm));
    } else if (obj->time >= 27.0f) {
        obj->ani_tm = 0x40;
        task->Evx *= 0.5;
        task->Evz *= 0.5;
        PRINTF(("vx %f, vz %f\n", task->Evx, task->Evz));
    }

    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*ene_util_set_hit_model)(task, 1);
        task->Eyoroi_x = obj->tx - task->Ehome_x + obj->tx;
        task->Eyoroi_z = obj->tz - task->Ehome_z + obj->tz;
        (*tsk_chg)(yoroi_return);
    }
}

void yoroi_return(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_point)(task, task->Eyoroi_x, 0.0f, task->Eyoroi_z, 4)) {
        if (!(*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 0.4f)) {
            (*tsk_chg)(yoroi_watch);
        }
    }
}

void yoroi_on_hit(Task *task, ObjSolid *obj)
{
    Task *hitter = task->hit_by;

    if (hitter != NULL) {
        if (hitter->hit_kind == HIT_KIND_PL_HAMMER) {
            task->Eyoroi_hit_by_hammer = 1;
        } else {
            task->Eyoroi_hit_by_hammer = 0;
        }
    }

    (*tsk_chg)(jyoroi_dmg1);
}

void jyoroi_dmg1(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    task->Etimer = 30;
    (*ene_util_set_anim)(task, 4, 1.0f, 4);

#ifndef JAPAN_0
    (*ene_util_set_hit_model)(task, 5);
#endif

    (*sd_location_play_solid_yaw_range)(0x25C, g_cam_main_cam, obj, 400.0f);
    (*ene_util_play_hit_sd)(task);
    PRINTF(("jyoroi_dmg1: D->Evx %f, D-Evz %f\n", task->Evx, task->Evz));
    (*tsk_chg)(jyoroi_dmg2);
}

void jyoroi_dmg2(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    Task *item;
#endif

    PRINTF(("jyoroi_dmg2: D->Evx %f, D->Evz %f\n", task->Evx, task->Evz));

    if (ABS(task->Evx) > 0.01) {
        task->Evx *= 0.8;
    } else {
        task->Evx = 0;
    }

    if (ABS(task->Evz) > 0.01) {
        task->Evz *= 0.8;
    } else {
        task->Evz = 0;
    }

    if (obj->ani_tm < 0x100) {
        obj->ani_tm *= 2;
    }

    if (obj->ani_fg & ANI_FG_END) {
        if (!task->Ehealth) {
            (*ene_util_explosion_create)(task, EXPLOSION_BIG_GROUND);

            if (task->Eyoroi_hit_by_hammer) {
                if ((*ene_util_rand)(100) < 50) {
#ifdef JAPAN_0
                    (*ene_util_create_child)(task, ene_common_bouncing_dango_init,
                                             ENE_CATEGORY_ITEM);
#else
                    item = (*ene_util_create_child)(task, ene_common_bouncing_dango_init,
                                                    ENE_CATEGORY_ITEM);
                    if (item != NULL) {
                        item->file.file_id = FILE_ENEMIES_2_TLB;
                        item->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
                    }
#endif
                }
            } else if ((*ene_util_rand)(1000) > 700) {
#ifdef JAPAN_0
                (*ene_util_create_child)(task, ene_common_koban_init, ENE_CATEGORY_ITEM);
#else
                item = (*ene_util_create_child)(task, ene_common_koban_init, ENE_CATEGORY_ITEM);
                if (item != NULL) {
                    item->file.file_id = FILE_ENEMIES_2_TLB;
                    item->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
                }
#endif
            } else if ((*ene_util_rand)(1000) > 800) {
#ifdef JAPAN_0
                (*ene_util_create_child)(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
#else
                item = (*ene_util_create_child)(task, ene_common_bouncing_dango_init,
                                                ENE_CATEGORY_ITEM);
                if (item != NULL) {
                    item->file.file_id = FILE_ENEMIES_2_TLB;
                    item->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
                }
#endif
            }

            task->Eflags_0c |= ENE_STATE_DEAD;
            PRINTF(("ヨロイ武者、御臨終。。。\n"));
        }

        if (task->Etimer--) {
            return;
        }

        (*ene_move_bounce)(task, 1.0f);
        (*tsk_chg)(yoroi_jump);
    }
}

void yoroi_jump(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 1.0f);
        (*tsk_chg)(yoroi_jump_land);
    }
}

void yoroi_jump_land(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_move_bounce)(task, 2.0f);
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_util_set_anim)(task, 4, 0.25f, 4);

#ifndef JAPAN_0
        (*ene_util_set_hit_model)(task, 5);
#endif

        (*tsk_chg)(yoroi_recover);
    }
}

void yoroi_recover(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR) && (obj->ani_fg & ANI_FG_END)) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
        (*ene_util_set_anim)(task, 0, 0.25f, 1);
        (*ene_util_set_hit_model)(task, 1);
        task->Eyoroi_x = obj->tx - task->Ehome_x + obj->tx;
        task->Eyoroi_z = obj->tz - task->Ehome_z + obj->tz;
        (*tsk_chg)(yoroi_return);
    }
}

void wagashi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 8;
    task->Ecut_bottom_model = 9;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS | ENE_COL_CEILING;
    task->Ehit_exec = wagashi_on_hit;
    task->Egravity = 25;
    task->Ehealth = 3;

    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_move_tint_dl)(task, 0, 0, 0, 0) | ANIME_GLIST_COPY);
    task->width = 90;
    task->height = 200;
    task->offset_y = 0;
    task->hit_ref = 0;
    task->Ecol_height = 15;
    task->Ecol_width = 9;
    task->Ecol_depth = 9;
    task->Ecol_offset_y = 0;

    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 20, 0);
    obj->sx = obj->sy = obj->sz = 0.15f;

    (*ene_move_range_init)(task, g_enemies_2_wagashi_ranges, 0);
    PRINTF(("Set [wagashi]\n"));
    (*ene_move_range_check)(task, 0, 1);
}

void wagashi_wait_start(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if (task->Ewagashi_fast) {
        (*ene_util_set_anim)(task, 2, 0.5f, 4);
    } else {
        (*ene_util_set_anim)(task, 2, 0.25f, 4);
    }

    (*ene_util_set_hit_model)(task, 3);
    obj->time = task->Ewagashi_frame;
    PRINTF(("MOTION: %f", obj->time));

    if (g_ene_mgr.frame & 1) {
        task->Ewagashi_waits = (*ene_util_rand)(10) + 1;
    } else {
        task->Ewagashi_waits = 0;
    }

    PRINTF(("間 %d\n", task->Ewagashi_waits));
    task->Etimer = 0;
    (*tsk_chg)(wagashi_wait);
}

void wagashi_wait(Task *task, ObjSolid *obj)
{
    if (obj->time < 8.0f) {
        return;
    }

    if (obj->time >= 8.0f && obj->time < 9.0f) {
        if (obj->ani_tm > 1) {
            obj->ani_tm *= 0.75;
        }
    } else {
        obj->ani_tm = 0x80;
        obj->ani_fg = ANI_FG_END;

        if (task->Etimer++ < task->Ewagashi_waits) {
            return;
        }
        if ((*ene_util_turn_to_pl)(task, 16)) {
            return;
        }

        obj->ani_fg = ANI_FG_LOOPED;
        task->Ewagashi_saved_anim_speed = obj->ani_tm;
        (*sd_location_play_solid_yaw_range)(0x214, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(wagashi_wait_end);
    }
}

void wagashi_wait_end(Task *task, ObjSolid *obj)
{
    if (obj->time >= 15.0f && obj->time < 16.0f && obj->ani_tm > 1) {
        obj->ani_tm *= 0.5;
    }
    if (obj->time >= 16.0f) {
        obj->ani_tm = task->Ewagashi_saved_anim_speed;
    }

    if (obj->time >= 17.0f) {
        task->Ewagashi_frame = obj->time - 15.0f;
        (*ene_move_range_check)(task, 0, 1);
    }
}

void wagashi_turn_start(Task *task, ObjSolid *obj)
{
    if (task->Ewagashi_fast) {
        (*ene_util_set_anim)(task, 0, 1.5f, 1);
    } else {
        (*ene_util_set_anim)(task, 0, 1.0f, 1);
    }

    (*ene_util_set_hit_model)(task, 1);
    (*tsk_chg)(wagashi_turn);
}

void wagashi_turn(Task *task, ObjSolid *obj)
{
    if (task->Ewagashi_fast) {
        if ((*ene_util_turn_to_pl)(task, 32)) {
            return;
        }

        task->Etimer = 30;
    } else {
        if ((*ene_util_turn_to_pl)(task, 16)) {
            return;
        }

        task->Etimer = 60;
    }

    (*tsk_chg)(wagashi_walk);
}

void wagashi_walk(Task *task, ObjSolid *obj)
{
    if (task->Ewagashi_fast) {
        (*ene_move_at_angle)(task, obj->ry, 1.35f);
    } else {
        (*ene_move_at_angle)(task, obj->ry, 0.9f);
    }

    if (task->Etimer-- == 0) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*tsk_chg)(wagashi_turn);
    }

    (*ene_move_range_check)(task, 0, 0);
}

void wagashi_spin_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    (*ene_util_set_hit_model)(task, 1);
    task->Ewagashi_spins = 10;
    (*tsk_chg)(wagashi_spin);
}

void wagashi_spin(Task *task, ObjSolid *obj)
{
    obj->ry += 0x10;

    if (--task->Ewagashi_spins == 0) {
        task->Etimer = 100;
        (*tsk_chg)(wagashi_spin_walk);
    }
}

void wagashi_spin_walk(Task *task, ObjSolid *obj)
{
    (*ene_move_at_angle)(task, obj->ry, 0.45f);

    if (task->Etimer-- == 0) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*ene_util_set_hit_model)(task, 3);
        (*sd_location_play_solid_yaw_range)(0x214, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(wagashi_anim_end);
    }
}

void wagashi_anim_end(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void wagashi_turn_back_start(Task *task, ObjSolid *obj)
{
    task->Etimer = 32;
    task->Evx = task->Evy = task->Evz = 0.0f;
    task->Eyoroi_x = obj->tx - task->Ehome_x + obj->tx;
    task->Eyoroi_z = obj->tz - task->Ehome_z + obj->tz;
    (*ene_util_set_anim)(task, 6, 1.0f, 1);
    (*ene_util_set_hit_model)(task, 7);
    (*tsk_chg)(wagashi_turn_back);
}

void wagashi_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_point)(task, task->Eyoroi_x, 0.0f, task->Eyoroi_z, 8)) {
        return;
    }
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 2.0f, 1);
    (*ene_util_set_hit_model)(task, 1);
    (*tsk_chg)(wagashi_go_home);
}

void wagashi_go_home(Task *task, ObjSolid *obj)
{
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f) == 0) {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*ene_move_range_check)(task, 0, 1);
    }
}

void wagashi_on_hit(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(wagashi_hit_jump);
}

void wagashi_hit_jump(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evz = 0.0f;
    task->Evy = 3.5f;

    (*ene_util_set_anim)(task, 6, 0.5f, 2);
    (*ene_util_set_hit_model)(task, 7);
    (*ene_move_face_pl)(task);
    (*ene_util_play_hit_sd)(task);
    (*tsk_chg)(wagashi_tip_over);
}

void wagashi_tip_over(Task *task, ObjSolid *obj)
{
    PRINTF(("Ehfg %x\n", task->Eflags_0c));
    PRINTF(("DEEP 0x%x\n", task->Ecol_depth));

    if (obj->rx != 0x300) {
        obj->rx = (obj->rx - 32) & 0x3FF;
    } else {
        task->Ecol_offset_y = -task->Ecol_depth;
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*sd_location_play_solid_yaw_range)(0x262, g_cam_main_cam, obj, 400.0f);
        task->Etimer = 50;
        obj->ani_fg = ANI_FG_LOOP;
        (*tsk_chg)(wagashi_down);
    }
}

void wagashi_down(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_face_pl)(task);
    task->Egravity = 20;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Evy = 2.5f;
    (*tsk_chg)(wagashi_get_up);
}

void wagashi_get_up(Task *task, ObjSolid *obj)
{
    Task *smoke;

    if (obj->rx != 0x40) {
        obj->rx += 32;
    } else {
        task->Ecol_offset_y = 0;
    }

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        obj->rx = 0;
        (*ene_util_set_anim)(task, 4, 1.0f / 3, 4);
        (*ene_util_set_hit_model)(task, 5);
        task->Espot_alpha = 0.0f;

        smoke = (*ene_util_create_child)(task, wagashi_smoke_init, ENE_CATEGORY_EFFECT);
        if (smoke != NULL) {
            smoke->file.file_id = FILE_ENEMIES_2_TLB;
            smoke->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        }

        (*sd_location_play_solid_yaw_range)(0x2A3, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(wagashi_fade_in);
    }
}

void wagashi_fade_in(Task *task, ObjSolid *obj)
{
    PRINTF(("sld->time %f\n", obj->time));
    task->Espot_alpha += 4.0f;
    task->Espot_fading_in = 1;
    (*ene_move_tint_dl)(task, task->Espot_alpha, 255, 0, 0);

    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
        (*ene_util_set_anim)(task, 0, 1.5f, 2);
        (*ene_util_set_hit_model)(task, 1);
        (*tsk_chg)(wagashi_target_pl);
    }
}

void wagashi_target_pl(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 16)) {
        obj->ani_fg = ANI_FG_LOOP;
        task->Espot_x = task->Eplayer->tx;
        task->Espot_z = task->Eplayer->tz;
        (*tsk_chg)(wagashi_walk_to_spot);
    }
}

void wagashi_walk_to_spot(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point_xz)(task, task->Espot_x, task->Espot_z, 1.35f)) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void wagashi_smoke_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 100, 255, 255, 255)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE;
    (*ene_util_set_model)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);

    obj->ry = ANGLE_BILLBOARD;
    obj->ty += 25.0f;
    obj->sy = obj->sx = 0.04f;

    task->Esmoke_alpha = 100;
    (*tsk_chg)(enemies_2_smoke_main);
}

void enemies_2_nop(void) {}

void kani_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Ecut_top_model = 6;
    task->Ecut_bottom_model = 7;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Ehit_exec = kani_on_hit;
    task->Ehealth = 3;
    task->width = 200;
    task->height = 300;
    task->offset_y = 0;
    task->hit_ref = 0;
    task->Ecol_height = 5;
    task->Ecol_width = 40;
    task->Ecol_depth = 40;
    task->Ecol_offset_y = 0;

    (*ene_util_shadow_create)(task, 25, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_set_anim)(task, 0, 0.125f, 1);
    (*ene_util_set_hit_model)(task, 1);

    task->Ekani_home_x = obj->tx;
    task->Ekani_home_z = obj->tz;
    PRINTF(("Set [kani]\n"));
    (*tsk_chg)(jkani_act1);
}

void jkani_act1(Task *task, ObjSolid *obj)
{
    unsigned short dir;
    int dist;

    PRINTF(("time %f, AModel %x\n", obj->time, obj->AModel));
    PRINTF(("jkani_act1\n"));
    (*kani_emit_smoke)(task);
    (*ene_util_turn_to_pl)(task, 1);
    (*ene_move_at_angle)(task, obj->ry, 0.3f);

    if (task->Ekani_range != 0) {
        dist = (*sqrtf)(SQ(task->Ekani_home_x - (obj->tx + task->Evx))
                        + SQ(task->Ekani_home_z - (obj->tz + task->Evz)));
        PRINTF(("累計行動(予定)距離／行動限界 = %d/%d\n", dist, task->Ekani_range));

        if (dist >= task->Ekani_range) {
            task->Evx = task->Evy = task->Evz = 0.0f;
        }
    }

    if ((*ene_move_is_pl_within)(task, 60.0f)) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        dir = (*enemies_2_get_yaw_to_point)(task, task->Eplayer->tx, task->Eplayer->tz);
        if ((dir <= 0x100 || dir >= 0x300) && (dir <= 0x60 || dir >= 0x3A0)) {
            (*ene_util_set_anim)(task, 2, 0.25f, 1);
            (*ene_util_set_hit_model)(task, 3);
            (*tsk_chg)(jkani_atk1);
        }
    }
}

void jkani_atk1(Task *task, ObjSolid *obj)
{
    unsigned short dir;

    PRINTF(("time %f, AModel %x\n", obj->time, obj->AModel));
    PRINTF(("jkani_atk1\n"));
    PRINTF(("ani_fg %x\n", obj->ani_fg));
    (*kani_emit_smoke)(task);

    if (obj->time == 2.5) {
        (*sd_location_play_solid_yaw_range)(0x22C, g_cam_main_cam, obj, 400.0f);
    }
    if (obj->time == 17.5) {
        task->Etimer = 0;
    }
    if (obj->time == 18.0) {
        (*sd_location_play_solid_yaw_range)(0x21C, g_cam_main_cam, obj, 400.0f);
    }

    if (obj->time == 18.5) {
        if (task->Etimer++ < 15) {
            obj->ani_tm = 0;
        } else {
            obj->ani_tm = 0x40;
        }
    }

    if (obj->ani_fg & ANI_FG_LOOPED) {
        dir = (*enemies_2_get_yaw_to_point)(task, task->Eplayer->tx, task->Eplayer->tz);
        PRINTF(("pl_dir %x\n", dir));
        PRINTF(("loop B\n"));

        if (!(*ene_move_is_pl_within)(task, 60.0f) || (dir > 0x60 && dir < 0x3A0)) {
            (*ene_util_set_anim)(task, 0, 0.125f, 1);
            (*ene_util_set_hit_model)(task, 1);
            (*tsk_chg)(jkani_act1);
        }
    }
}

void kani_on_hit(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(kani_damage);
}

void kani_damage(Task *task, ObjSolid *obj)
{
    (*kani_emit_smoke)(task);
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    task->Evx = task->Evy = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 4, 0.5f, 4);
    (*ene_util_set_hit_model)(task, 5);
    (*ene_util_play_hit_sd)(task);
    (*tsk_chg)(kani_defeat);
}

void kani_defeat(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    Task *item;
#endif

    PRINTF(("time %f, AModel %x\n", obj->time, obj->AModel));
    (*kani_emit_smoke)(task);

    if (obj->time == 8.0f) {
        (*sd_location_play_solid_yaw_range)(0x23A, g_cam_main_cam, obj, 400.0f);
    }

    if (obj->ani_fg & ANI_FG_END) {
        if (!task->Ehealth) {
            (*ene_util_explosion_create)(task, EXPLOSION_BIG_GROUND);

#ifdef JAPAN_0
            (*ene_util_create_child)(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
#else
            item =
                (*ene_util_create_child)(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
            if (item != NULL) {
                item->file.file_id = FILE_ENEMIES_2_TLB;
                item->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            }
#endif

            task->Eflags_0c |= ENE_STATE_DEAD;
            PRINTF(("カニスキー、御臨終。。。\n"));
        }

        task->Etimer = 30;
        (*tsk_chg)(kani_recover_wait);
    }
}

void kani_recover_wait(Task *task, ObjSolid *obj)
{
    (*kani_emit_smoke)(task);

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 4, 0.125f, 4);
    (*ene_util_set_hit_model)(task, 5);
    (*tsk_chg)(kani_recover);
}

void kani_recover(Task *task, ObjSolid *obj)
{
    (*kani_emit_smoke)(task);

    if (obj->ani_fg & ANI_FG_END) {
        task->Eflags_0c &= ~ENE_STATE_HIT;
        (*ene_util_set_anim)(task, 0, 0.125f, 1);
        (*ene_util_set_hit_model)(task, 1);
        (*tsk_chg)(jkani_act1);
    }
}

void kani_smoke_init(Task *task, ObjSolid *obj)
{
    if (task->Eflags_08 & ENE_ATTR_SMOKE_BLACK) {
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 100, 32, 32, 32)
                                  | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    } else {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 100, 0xFF, 0xFF, 0xFF)
                    | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE;
    (*ene_util_set_model)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 2.0f, 1);

    obj->sy = obj->sx = 0.04f;
    obj->ty += 20.0f;
    obj->tz += (*ene_util_rand)(2) * 16 - 16;
    obj->tx += (*ene_util_rand)(2) * 16 - 16;
    obj->ry = ANGLE_BILLBOARD;

    task->Esmoke_alpha = 100;
    (*tsk_chg)(enemies_2_smoke_main);
}

void enemies_2_smoke_main(Task *task, ObjSolid *obj)
{
    obj->sx += 0.002;
    obj->sy = obj->sx;
    obj->ty += 0.3;

    if (task->Eflags_08 & ENE_ATTR_SMOKE_BLACK) {
        (*ene_util_env_color_dl)(task, task->Esmoke_alpha, 32, 32, 32);
    } else {
        (*ene_util_env_color_dl)(task, task->Esmoke_alpha, 255, 255, 255);
    }

    task->Esmoke_alpha -= 2;

    if (task->Esmoke_alpha == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void kani_emit_smoke(Task *task)
{
    Task *child;

    if ((*ene_util_rand)(20) == 0) {
        child = (*ene_util_create_child)(task, kani_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            child->file.file_id = FILE_ENEMIES_2_TLB;
            child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            child->Eflags_08 = task->Eflags_08;
        }
    }
}

void hannya_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 4;
    task->Ecut_bottom_model = 5;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_util_set_hit_cylinder)(task, 95, 220, 0);
    (*ene_util_set_atk_sphere)(task, 70, 90, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 11, 0);

    obj->sx = obj->sy = obj->sz = 0.1f;
    PRINTF(("Set [hannya]\n"));

    if (task->Ehannya_sides == 0) {
        (*ene_util_set_anim)(task, 1, 0.25f, 4);
        (*tsk_chg)(hannya_turn);
    } else {
        (*ene_util_set_anim)(task, 0, 0.5f, 4);
        task->Ehannya_heading = obj->ry;
        (*tsk_chg)(hannya_patrol_walk);
    }
}

void hannya_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 16)) {
        (*tsk_chg)(hannya_throw);
    }
}

void hannya_throw(Task *task, ObjSolid *obj)
{
    Task *child;

    if (obj->ani_fg & ANI_FG_END) {
        child = (*ene_move_bullet_create)(task, hannya_hammer_init, ENE_CATEGORY_BULLET, 0.0f,
                                          12.0f, 10.0f, 0);
        if (child != NULL) {
            child->file.file_id = FILE_ENEMIES_2_TLB;
            child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        }

        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*sd_location_play_solid_yaw_range)(0x20B, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(hannya_throw_end);
    }
}

void hannya_throw_end(Task *task, ObjSolid *obj)
{
    if (obj->time >= 4.0f && obj->time < 5.0f) {
        if (obj->ani_tm / 2 > 0) {
            obj->ani_tm = obj->ani_tm / 2;
        } else {
            obj->ani_tm = 0x40;
        }
    }

    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 3, 0.25f, 4);
        (*tsk_chg)(hannya_reload);
    }
}

void hannya_reload(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 1, 0.25f, 4);
        (*tsk_chg)(hannya_turn);
    }
}

void hannya_patrol_walk(Task *task, ObjSolid *obj)
{
    (*ene_move_at_angle)(task, task->Ehannya_heading, 0.8f);

    if (obj->ani_fg & ANI_FG_END) {
        task->Evx = task->Evy = task->Evz = 0.0f;
        (*ene_util_set_anim)(task, 1, 0.25f, 2);
        (*tsk_chg)(hannya_patrol_turn);
    }
}

void hannya_patrol_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 16)) {
        obj->ani_fg = ANI_FG_LOOPED;
        (*tsk_chg)(hannya_patrol_throw);
    }
}

void hannya_patrol_throw(Task *task, ObjSolid *obj)
{
    Task *child;

    if (obj->ani_fg & ANI_FG_END) {
        child = (*ene_move_bullet_create)(task, hannya_hammer_init, ENE_CATEGORY_BULLET, 0.0f,
                                          12.0f, 10.0f, 0);
        if (child != NULL) {
            child->file.file_id = FILE_ENEMIES_2_TLB;
            child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
            task->Ehannya_legs++;
        }

        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*sd_location_play_solid_yaw_range)(0x20B, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(hannya_patrol_throw_end);
    }
}

void hannya_patrol_throw_end(Task *task, ObjSolid *obj)
{
    if (obj->time >= 4.0f && obj->time < 5.0f) {
        if (obj->ani_tm / 2 > 0) {
            obj->ani_tm = obj->ani_tm / 2;
        } else {
            obj->ani_tm = 0x40;
        }
    } else if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 3, 0.25f, 4);
        (*tsk_chg)(hannya_patrol_next);
    }
}

void hannya_patrol_next(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        if (task->Ehannya_legs == task->Ehannya_sides) {
            task->Ehannya_legs = 0;
            task->Ehannya_heading = (task->Ehannya_heading + 0x200) & 0x3FF;
        }

        (*tsk_chg)(hannya_patrol_face);
    }
}

void hannya_patrol_face(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, task->Ehannya_heading, 32)) {
        (*ene_util_set_anim)(task, 0, 0.5f, 4);
        (*tsk_chg)(hannya_patrol_walk);
    }
}

void hannya_near_init(Task *task, ObjSolid *obj)
{
    task->Ehannya_stepped = 0;
    (*ene_util_set_anim)(task, 1, 0.25f, 2);
    (*tsk_chg)(hannya_near_turn);
}

void hannya_near_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 16)) {
        obj->ani_fg = ANI_FG_LOOPED;
        (*tsk_chg)(hannya_near_throw);
    }
}

void hannya_near_throw(Task *task, ObjSolid *obj)
{
    Task *child;

    if (obj->ani_fg & ANI_FG_END) {
        child = (*ene_move_bullet_create)(task, hannya_hammer_init, ENE_CATEGORY_BULLET, 0.0f,
                                          12.0f, 10.0f, 0);
        if (child != NULL) {
            child->file.file_id = FILE_ENEMIES_2_TLB;
            child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        }

        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*tsk_chg)(hannya_near_throw_end);
    }
}

void hannya_near_throw_end(Task *task, ObjSolid *obj)
{
    if (obj->time >= 4.0f && obj->time < 5.0f) {
        if (obj->ani_tm / 2 > 0) {
            obj->ani_tm = obj->ani_tm / 2;
        } else {
            obj->ani_tm = 0x40;
        }
    }

    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 3, 0.25f, 4);
        (*tsk_chg)(hannya_near_resume);
    }
}

void hannya_near_resume(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void hannya_mid_init(Task *task, ObjSolid *obj)
{
    task->Ehannya_stepped = 0;
    (*ene_util_set_anim)(task, 0, 0.5f, 2);
    (*tsk_chg)(hannya_mid_turn);
}

void hannya_mid_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 16)) {
        obj->ani_fg = ANI_FG_LOOP;
        (*tsk_chg)(hannya_mid_walk);
    }
}

void hannya_mid_walk(Task *task, ObjSolid *obj)
{
    (*ene_move_at_angle)(task, obj->ry, 0.8f);
    (*ene_util_turn_to_pl)(task, 16);

    if ((int)obj->time == 9) {
        if (task->Ehannya_stepped == 1) {
            task->Evx = task->Evy = task->Evz = 0.0f;
            (*ene_util_set_anim)(task, 1, 0.25f, 4);
            (*tsk_chg)(hannya_mid_throw);
        }

        task->Ehannya_stepped = 1;
    }

    if ((int)obj->time == 19) {
        if (task->Ehannya_stepped == 1) {
            task->Evx = task->Evy = task->Evz = 0.0f;
            (*ene_util_set_anim)(task, 1, 0.25f, 4);
            (*tsk_chg)(hannya_mid_throw);
        }

        task->Ehannya_stepped = 1;
    }
}

void hannya_mid_throw(Task *task, ObjSolid *obj)
{
    Task *child;

    if (obj->ani_fg & ANI_FG_END) {
        child = (*ene_move_bullet_create)(task, hannya_hammer_init, ENE_CATEGORY_BULLET, 0.0f,
                                          12.0f, 10.0f, 0);
        if (child != NULL) {
            child->file.file_id = FILE_ENEMIES_2_TLB;
            child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
        }

        (*ene_util_set_anim)(task, 2, 0.25f, 4);
        (*tsk_chg)(hannya_mid_throw_end);
    }
}

void hannya_mid_throw_end(Task *task, ObjSolid *obj)
{
    if (obj->time >= 4.0f && obj->time < 5.0f) {
        if (obj->ani_tm / 2 > 0) {
            obj->ani_tm = obj->ani_tm / 2;
        } else {
            obj->ani_tm = 0x40;
        }
    }

    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 3, 0.25f, 4);
        (*tsk_chg)(hannya_mid_resume);
    }
}

void hannya_mid_resume(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void hannya_far_init(Task *task, ObjSolid *obj)
{
    task->Ehannya_stepped = 0;
    (*ene_util_set_anim)(task, 1, 0.25f, 2);
    (*tsk_chg)(hannya_far_turn);
}

void hannya_far_turn(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 16);
    (*ene_move_range_check)(task, 0, 1);
}

void hannya_home_start(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*tsk_chg)(hannya_turn_home);
}

void hannya_turn_home(Task *task, ObjSolid *obj)
{
    if ((*ene_util_turn_to_point)(task, task->Ehome_x, obj->ty, task->Ehome_z, 16) == 0) {
        (*tsk_chg)(hannya_go_home);
    }

    (*ene_move_at_angle)(task, obj->ry, 1.6f);
}

void hannya_go_home(Task *task, ObjSolid *obj)
{
    if ((*ene_move_to_point_xz)(task, task->Ehome_x, task->Ehome_z, 2.0f) == 0) {
        (*ene_move_range_check)(task, 0, 1);
    }
}

void hannya_hammer_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Etype2 = 319;
    task->Ecol_mask = ENE_COL_EDGE_FRONT | ENE_COL_EDGE_BACK | ENE_COL_WALL_FRONT
                    | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    task->Egravity = 15;

    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Evy = 2.5f;
    task->Evx = (*trig_sin)(obj->ry) * 1.5;
    task->Evz = (*trig_cos)(obj->ry) * 1.5;

    (*ene_util_set_atk_sphere)(task, 200, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg)(hannya_hammer_main);
}

void hannya_hammer_main(Task *task, ObjSolid *obj)
{
    Task *puff;

    obj->rx = (obj->rx + 0x100) & 0x3FF;

    if (task->Eflags_0c & ENE_STATE_ON_FLOOR) {
        if (g_ene_mgr.hannya_hit_sd_alt++ & 1) {
            (*sd_location_play_solid_yaw_range)(0x266, g_cam_main_cam, obj, 400.0f);
        } else {
            (*sd_location_play_solid_yaw_range)(0x267, g_cam_main_cam, obj, 400.0f);
        }

        task->Ehannya_hammer_bounces++;
        task->Evy = 2.5f;
    } else if ((task->Ehannya_hammer_bounces == 3 && task->Evy < 0.0f)
               || (task->Eflags_0c & ENE_STATE_AT_WALL) || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
#ifndef JAPAN_0
            puff->file.file_id = FILE_ENEMIES_2_TLB;
            puff->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_2_TLB);
#endif

            (*ene_util_scale_by)(puff, 0.5f);
        }

        (*tsk_kill_self_and_children)();
    }
}

unsigned short enemies_2_get_yaw_to_point(Task *task, float x, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    short yaw = (*ene_move_atan2)(x - model->tx, z - model->tz);

    return (yaw - model->ry) & 0x3FF;
}

void enemies_2_face_direction(Task *task, float x, float y, float z)
{
    Vec3f dir;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    dir.x = x;
    dir.y = y;
    dir.z = z;
    (*math_normalize)(&dir);
    (*math_tilt_rotation)(
        &model->rx, &dir.x, 0,
        (*math_angle_to_point)(model, &dir, model->tx, model->ty - 100.0f, model->tz), 0);
}
