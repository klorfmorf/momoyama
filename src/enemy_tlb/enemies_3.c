/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/enemies_3.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_enemies_3_kadomatu_ranges[ENE_RANGE_COUNT] = {
    { kadomatu_near, 200 },
    { kadomatu_mid, 300 },
    { kadomatu_far, 500 },
    { kadomatu_far, 1 },
};

EneRange g_enemies_3_syouyu_uo_ranges[ENE_RANGE_COUNT] = {
    { syouyu_uo_move_start, 120 },
    { syouyu_uo_move_start, 120 },
    { syouyu_uo_move_start, 120 },
    { syouyu_uo_move_start, 2 },
};

EneRange g_enemies_3_kabukimono_ranges[ENE_RANGE_COUNT] = {
    { kabukimono_near, 90 },
    { kabukimono_stop, 200 },
    { kabukimono_far_step, 300 },
    { kabukimono_far_step, 2 },
};

EneRange g_enemies_3_musical_ranges[ENE_RANGE_COUNT] = {
    { musical_near, 100 },
    { musical_mid, 150 },
    { musical_far, 200 },
    { musical_far, 2 },
};

EneRange g_enemies_3_kitune_omen_ranges[ENE_RANGE_COUNT] = {
    { kitune_omen_near, 100 },
    { kitune_omen_stop, 200 },
    { kitune_omen_stop, 200 },
    { kitune_omen_stop, 1 },
};
// clang-format on

void kadomatu_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    PRINTF(("門松をセットします。\n "));
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ebuf06U = task->Ebuf00U;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_move_ground_set)(task);
    (*ene_util_set_hit_cylinder)(task, 60, 120, 0);
    (*ene_util_set_atk_sphere)(task, 30, 15, 0);
    (*ene_move_range_init)(task, g_enemies_3_kadomatu_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void kadomatu_near(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 4)) {
        return;
    }

    if ((*ene_move_is_off_screen)(task)) {
        (*ene_move_range_check)(task, 0, 1);
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 0.25f, 0);
    task->Etimer = 40;
    (*tsk_chg)(kadomatu_shoot_1);
}

void kadomatu_shoot_1(Task *task, ObjSolid *obj)
{
    Task *bullet;

    (*ene_util_turn_to_pl)(task, 2);

    if (task->Etimer-- < 25) {
        bullet = (*ene_move_bullet_create)(task, kadomatu_bullet_init, ENE_CATEGORY_BULLET, 3.0f,
                                           10.0f, 8.0f, 0);
        if (bullet != NULL) {
            (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
            bullet->file.file_id = FILE_ENEMIES_3_TLB;
            bullet->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }

        (*tsk_chg)(kadomatu_shoot_2);
    }
}

void kadomatu_shoot_2(Task *task, ObjSolid *obj)
{
    Task *bullet;

    (*ene_util_turn_to_pl)(task, 2);

    if (task->Etimer-- < 19) {
        bullet = (*ene_move_bullet_create)(task, kadomatu_bullet_init, ENE_CATEGORY_BULLET, -3.0f,
                                           10.0f, 8.0f, 0);
        if (bullet != NULL) {
            (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
            bullet->file.file_id = FILE_ENEMIES_3_TLB;
            bullet->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }

        (*tsk_chg)(kadomatu_shoot_3);
    }
}

void kadomatu_shoot_3(Task *task, ObjSolid *obj)
{
    Task *bullet;

    (*ene_util_turn_to_pl)(task, 4);

    if (task->Etimer-- < 11) {
        bullet = (*ene_move_bullet_create)(task, kadomatu_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                           14.0f, 8.0f, 0);
        if (bullet != NULL) {
            (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
            bullet->file.file_id = FILE_ENEMIES_3_TLB;
            bullet->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }

        (*tsk_chg)(kadomatu_wait);
    }
}

void kadomatu_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    (*tsk_chg)(kadomatu_end_shoot);
}

void kadomatu_end_shoot(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 0.25f, 0);
    (*tsk_chg)(kadomatu_wait_anim);
}

void kadomatu_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*tsk_chg)(kadomatu_rest);
    }
}

void kadomatu_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void kadomatu_mid(Task *task, ObjSolid *obj)
{
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    (*ene_util_set_anim)(task, 0, 0.25f, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*tsk_chg)(kadomatu_next);
}

void enemies_3_nop(void) {}

void kadomatu_far(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 0.25f, 0);
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    (*tsk_chg)(kadomatu_next);
}

void kadomatu_next(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void kadomatu_bullet_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty + 10.0f, task->Eplayer->tz,
                         1.5f);
    task->Evx = (*trig_sin)(obj->ry) * 1.5;
    task->Evz = (*trig_cos)(obj->ry) * 1.5;
    (*ene_util_face_cam)(task);
    task->Etimer = 60;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);
    (*tsk_chg)(kadomatu_bullet_fly);
}

void kadomatu_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.1);
        }

        (*tsk_kill_self_and_children)();
    }
}

void syouyu_uo_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    PRINTF(("しょうゆ魚をセットします。\n "));
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 60, 0, 0, 0) | ANIME_GLIST_COPY);

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Ebuf06U = task->Ebuf00U;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_hit_cylinder)(task, 30, 60, 0);
    (*ene_util_set_atk_sphere)(task, 20, 20, 0);
    (*ene_util_shadow_create)(task, 5, 0);

    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_move_range_init)(task, g_enemies_3_syouyu_uo_ranges, 0);
    (*ene_move_range_check)(task, 1, 1);
}

void enemies_3_nop_2(void) {}

void syouyu_uo_shoot(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer--) {
        return;
    }

    child = (*ene_move_bullet_create)(task, syouyu_uo_bullet_init, ENE_CATEGORY_BULLET, 0.0f, 0.0f,
                                      20.0f, 0);
    if (child != NULL) {
        child->file.file_id = FILE_ENEMIES_3_TLB;
        child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
    }

    (*tsk_chg)(syouyu_uo_wait_anim);
}

void syouyu_uo_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 60;
        (*tsk_chg)(syouyu_uo_rest);
    }
}

void syouyu_uo_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 1);
}

void syouyu_uo_move_start(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(syouyu_uo_move);
}

void syouyu_uo_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    (*ene_move_hover)(task, 1.0f, 16.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void syouyu_uo_bullet_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.05f;
    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz, 0.5f);
    task->Evx = (*trig_sin)(obj->ry) * 0.5;
    task->Evz = (*trig_cos)(obj->ry) * 0.5;
    (*ene_util_face_cam)(task);
    task->Etimer = 120;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);
    (*tsk_chg)(syouyu_uo_bullet_fly);
}

void syouyu_uo_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.2);
        }

        (*tsk_kill_self_and_children)();
    }
}

void hadou_ninja_init(Task *task, ObjSolid *obj)
{
    PRINTF(("波動忍者をセットします。\n "));
}

void hadou_ninja_reload(Task *task, ObjSolid *obj)
{
    task->Etimer = 140;
    (*tsk_chg)(hadou_ninja_wait);
}

void hadou_ninja_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 20;
    (*tsk_chg)(hadou_ninja_shoot);
}

void hadou_ninja_shoot(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer--) {
        return;
    }

    child = (*ene_move_bullet_create)(task, hadou_ninja_ball_init, ENE_CATEGORY_BULLET, 0.0f, 15.0f,
                                      10.0f, 0);
    if (child != NULL) {
        child->file.file_id = FILE_ENEMIES_3_TLB;
        child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
    }

    (*tsk_chg)(hadou_ninja_wait_anim);
}

void hadou_ninja_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->time < 15.0f) {
        return;
    }

    task->Eflags_04 &= ~ENE_FLAG_ANIMATE;
    task->Etimer = 30;
    (*tsk_chg)(hadou_ninja_rest);
}

void hadou_ninja_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE;
    (*tsk_chg)(hadou_ninja_reload);
}

void hadou_ninja_hit(Task *task, ObjSolid *obj)
{
    obj->sx = 0.3f;
    obj->sy = 0.3f;
    obj->sz = 0.3f;
    task->Etimer = 30;
    (*tsk_chg)(hadou_ninja_blink);
}

void hadou_ninja_blink(Task *task, ObjSolid *obj)
{
    if (task->Etimer % 4 < 2) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    } else {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
    }

    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_VISIBLE;
    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*tsk_chg)(hadou_ninja_reload);
}

void enemies_3_nop_3(void) {}

void hadou_ninja_ball_init(Task *task, ObjSolid *obj)
{
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 150, 0, 0, 0) | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;

    obj->sx = 0.1f;
    obj->sy = 0.1f;
    obj->sz = 0.1f;

    task->hit_kind = HIT_KIND_SHOT;
    task->Evx = (*trig_sin)(obj->ry) * 5.0;
    task->Evz = (*trig_cos)(obj->ry) * 5.0;
    task->Etimer = 150;

    (*ene_util_set_atk_sphere)(task, 80, 0, 0);
    (*tsk_chg)(hadou_ninja_ball_grow);
}

void hadou_ninja_ball_grow(Task *task, ObjSolid *obj)
{
    obj->sx += 0.01;
    obj->sy += 0.01;
    obj->sz += 0.01;
    obj->ty += 0.1;

    if (obj->ty >= 30.0f) {
        obj->ty = 30.0f;
    }
    if (obj->sx >= 0.1 * 6) {
        (*tsk_chg)(hadou_ninja_ball_hold);
    }
}

void hadou_ninja_ball_hold(Task *task, ObjSolid *obj)
{
    obj->sx = 0.6f;
    obj->sy = 0.6f;
    obj->sz = 0.6f;

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(hadou_ninja_ball_shrink);
}

void hadou_ninja_ball_shrink(Task *task, ObjSolid *obj)
{
    obj->sx /= 1.1;
    obj->sy /= 1.1;
    obj->sz /= 1.1;

    if (obj->sx >= 0.001) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void enemies_3_nop_4(void) {}

void enemies_3_stretch_vanish(Task *task, ObjSolid *obj)
{
    obj->sy += 0.01;

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void tenjou_ninja_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    PRINTF(("天井忍者をセットします。\n "));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE
                    | ENE_FLAG_CUTTABLE | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE;
    task->Ecut_top_model = 5;
    task->Ecut_bottom_model = 6;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 0);
    (*ene_util_set_hit_cylinder)(task, 60, 150, 0);
    (*ene_util_set_atk_sphere)(task, 60, 60, 0);
    (*tsk_chg)(tenjou_ninja_wait_near);
}

void tenjou_ninja_wait_near(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if ((*ene_move_is_pl_within_xz)(task, 100.0f)) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                        | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        (*tsk_chg)(tenjou_ninja_ready);
    }
}

void tenjou_ninja_ready(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 16);

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_util_set_anim)(task, 1, 0.5f, 0);
        task->Etimer = 5;
        (*tsk_chg)(tenjou_ninja_throw_1);
    }
}

void tenjou_ninja_throw_1(Task *task, ObjSolid *obj)
{
    Task *child;

    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    child = (*ene_move_bullet_create)(task, syuriken_init, ENE_CATEGORY_ENEMY, 0.0f, 5.0f, 2.0f, 0);
    if (child != NULL) {
        child->file.file_id = FILE_ENEMIES_3_TLB;
        child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        (*sd_location_play_solid_yaw_range)(0x268, g_cam_main_cam, obj, 400.0f);
    }

    (*tsk_chg)(tenjou_ninja_wait_anim_1);
}

void tenjou_ninja_wait_anim_1(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(tenjou_ninja_windup_2);
    }
}

void tenjou_ninja_windup_2(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    task->Etimer = 5;
    (*tsk_chg)(tenjou_ninja_throw_2);
}

void tenjou_ninja_throw_2(Task *task, ObjSolid *obj)
{
    Task *child;

    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    child = (*ene_move_bullet_create)(task, syuriken_init, ENE_CATEGORY_ENEMY, 0.0f, 5.0f, 2.0f, 0);
    if (child != NULL) {
        child->file.file_id = FILE_ENEMIES_3_TLB;
        child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        (*sd_location_play_solid_yaw_range)(0x268, g_cam_main_cam, obj, 400.0f);
    }

    (*tsk_chg)(tenjou_ninja_wait_anim_2);
}

void tenjou_ninja_wait_anim_2(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(tenjou_ninja_windup_3);
    }
}

void tenjou_ninja_windup_3(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    task->Etimer = 5;
    (*tsk_chg)(tenjou_ninja_throw_3);
}

void tenjou_ninja_throw_3(Task *task, ObjSolid *obj)
{
    Task *child;

    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    child = (*ene_move_bullet_create)(task, syuriken_init, ENE_CATEGORY_ENEMY, 0.0f, 5.0f, 2.0f, 0);
    if (child != NULL) {
        child->file.file_id = FILE_ENEMIES_3_TLB;
        child->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        (*sd_location_play_solid_yaw_range)(0x268, g_cam_main_cam, obj, 400.0f);
    }

    (*tsk_chg)(tenjou_ninja_wait_anim_3);
}

void tenjou_ninja_wait_anim_3(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 40;
        (*tsk_chg)(tenjou_ninja_rest);
    }
}

void tenjou_ninja_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(tenjou_ninja_ready);
}

void syuriken_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    task->Etype2 = 321;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 4);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_util_set_hit_cylinder)(task, 70, 30, 0);
    (*ene_move_to_point)(task, task->Eplayer->tx - 5.0f + (float)(*ene_util_rand)(100) / 10.0,
                         task->Eplayer->ty + 10.0f - 5.0f + (float)(*ene_util_rand)(100) / 10.0,
                         task->Eplayer->tz - 5.0f + (float)(*ene_util_rand)(100) / 10.0, 4.0f);

    task->Evx = (*trig_sin)(obj->ry) * 4.0;
    task->Evz = (*trig_cos)(obj->ry) * 4.0;
    task->Etimer = 120;
    task->hit_kind = HIT_KIND_SHOT;

    (*ene_util_shadow_create)(task, 8, 0);
    (*tsk_chg)(syuriken_fly);
}

void syuriken_fly(Task *task, ObjSolid *obj)
{
    float ahead_x;
    float ahead_z;
    float x;
    float y;
    float z;
    unsigned short yaw;

    obj->ry = (obj->ry + 0x80) & 0x3FF;
    yaw = (*ene_move_atan2)(task->Evx, task->Evz);
    ahead_x = (*trig_sin)(yaw) * 12.0f;
    ahead_z = (*trig_cos)(yaw) * 12.0f;
    x = obj->tx + ahead_x;
    y = obj->ty;
    z = obj->tz + ahead_z;
    (*ene_util_set_atk_sphere)(task, 30, 0, 0);

    if (task->Eflags_0c & ENE_STATE_HIT) {
        (*sd_location_play_solid_yaw_range)(0x23B, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(syuriken_bounce);
    } else if ((*vram_is_inside)(x, y, z)) {
        (*sd_location_play_solid_yaw_range)(0x269, g_cam_main_cam, obj, 400.0f);
        task->Etimer = 60;
        (*tsk_chg)(syuriken_stuck);
    } else if (task->Etimer-- == 0 || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        (*tsk_kill_self_and_children)();
    }
}

void syuriken_stuck(Task *task, ObjSolid *obj)
{
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    task->hit_kind = HIT_KIND_NONE;
    task->Evx = task->Evy = task->Evz = 0.0f;
    obj->ry = 0x80;

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void syuriken_bounce(Task *task, ObjSolid *obj)
{
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    task->Evx = -task->Evx;
    task->Evy = -1.5f;
    task->Evz = -task->Evz;

    obj->rx = 0x90;
    (*sd_location_play_solid_yaw_range)(0x269, g_cam_main_cam, obj, 400.0f);
    task->Etimer = 120;
    (*tsk_chg)(syuriken_fall);
}

void syuriken_fall(Task *task, ObjSolid *obj)
{
    float ahead_x;
    float ahead_z;
    float x;
    float y;
    float z;
    unsigned short yaw;

    obj->ry = (obj->ry + 0x80) & 0x3FF;
    yaw = (*ene_move_atan2)(task->Evx, task->Evz);
    ahead_x = (*trig_sin)(yaw) * 12.0f;
    ahead_z = (*trig_cos)(yaw) * 12.0f;
    x = obj->tx + ahead_x;
    y = obj->ty;

    z = obj->tz + ahead_z;
    if ((*vram_is_inside)(x, y, z)) {
        task->Etimer = 60;
        obj->ty += 5.0f;
        (*sd_location_play_solid_yaw_range)(0x269, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(syuriken_land);
    } else if (task->Etimer-- == 0 || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        (*tsk_kill_self_and_children)();
    }
}

void syuriken_land(Task *task, ObjSolid *obj)
{
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    task->hit_kind = HIT_KIND_NONE;
    task->Evx = task->Evy = task->Evz = 0.0f;
    obj->ry = 0x80;
    obj->rx = 0x80;

    if (task->Etimer--) {
        return;
    }

    (*tsk_kill_self_and_children)();
}

void tatami_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_AIR | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_HITTABLE;
    PRINTF(("たたみをセットします。D[%x]\n", task));
    (*ene_util_set_model_of)(task, 400, 0);
    obj->sx = obj->sy = obj->sz = 1.0f;

    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*ene_util_set_atk_sphere)(task, 14, 0, 0);
    (*ene_util_set_col_size)(task, 20, 10, 10, 0);

    task->hit_kind = HIT_KIND_NONE;
    task->Etimer = task->Etatami_delay * 64 + 1;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    (*tsk_chg)(tatami_wait_trigger);
}

void tatami_wait_trigger(Task *task, ObjSolid *obj)
{
    if (task->Etatami_trigger != 0 && (*ene_move_is_pl_within)(task, 150.0f)) {
        TATAMI_STARTED = 1.0f;
    }
    if (TATAMI_STARTED == 0.0f) {
        return;
    }

    if (task->Etimer-- == 0) {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
        task->hit_kind = HIT_KIND_BODY;
        task->Etimer = 15;
        task->Evy = 1.6f;

        (*sd_location_play_solid_yaw_range)(0x247, g_cam_main_cam, obj, 1000.0f);
        (*ene_util_set_hit_cylinder)(task, 23, 29, 0);
        (*ene_util_set_atk_sphere)(task, 14, 0, 0);
        (*ene_util_shadow_create)(task, 20, 0);
        (*tsk_chg)(tatami_flip_up);
    }
}

void tatami_flip_up(Task *task, ObjSolid *obj)
{
    obj->rx = (obj->rx - 4) & 0x3FF;
    obj->ry += 16;
    obj->rz += 1;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    task->Evy = 0.0f;
    (*tsk_chg)(tatami_tumble);
}

void tatami_tumble(Task *task, ObjSolid *obj)
{
    obj->ry += 0x30;
    obj->rx = (obj->rx - 8) & 0x3FF;
    obj->rz += 1;

    if (obj->rx < 0x300) {
        obj->rx = 0x300;
    }
    if (obj->rz > 0x40) {
        obj->rz = 0x40;
    }
    if (task->Etimer--) {
        return;
    }

    (*sd_location_play_solid_yaw_range)(0x247, g_cam_main_cam, obj, 1000.0f);
    (*ene_util_aim_at_pl_body)(task, 3.0f);
    task->Etimer = 120;
    (*tsk_chg)(tatami_fly);
}

void tatami_fly(Task *task, ObjSolid *obj)
{
    float behind_x;
    float behind_z;
    Task *puff;

    obj->ry += 0x40;
    obj->rz += 0x40;

    if (obj->ty < -53.0f) {
        task->Evy = 0.0f;
    }

    behind_x = (*trig_sin)(obj->ry) * -20.0f + obj->tx;
    behind_z = (*trig_cos)(obj->ry) * 20.0f + obj->tz;
    if ((*vram_is_inside)(behind_x, obj->ty + 10.0f, behind_z) || task->Etimer-- == 0) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void kabukimono_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;
    task->Ebuf06U = task->Ebuf00U;

    g_ene_mgr.limits[1] = 20;
    g_ene_mgr.limits[0] = 20;
    PRINTF(("カブキものをセットします。\n "));
    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);

    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_WALL_LEFT | ENE_COL_WALL_RIGHT;
    (*ene_move_ground_set)(task);
    (*ene_util_set_hit_cylinder)(task, 60, 180, 0);

#ifndef JAPAN_0
    (*ene_util_set_atk_sphere)(task, 30, 15, 0);
#endif

    (*ene_util_shadow_create)(task, 10, 0);

    (*ene_move_range_init)(task, g_enemies_3_kabukimono_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void kabukimono_near(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*ene_util_set_anim)(task, 1, 0.5f, 0);
        task->Etimer = 15;
        (*tsk_chg)(kabukimono_windup);
    }
}

void kabukimono_windup(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 4);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 60;

    if (g_ene_mgr.plate_hit_sd_alt++ & 1) {
        (*sd_location_play_solid_on_screen)(0x25E, g_cam_main_cam, obj, 400.0f);
    } else {
        (*sd_location_play_solid_on_screen)(0x25F, g_cam_main_cam, obj, 400.0f);
    }

    (*tsk_chg)(kabukimono_blow);
}

void kabukimono_blow(Task *task, ObjSolid *obj)
{
    Task *flame;

    if ((*ene_util_rand)(40) < 25) {
        obj->ry = (obj->ry + 8) & 0x3FF;
    } else {
        obj->ry = (obj->ry - 16) & 0x3FF;
    }

    obj->ry += 1;

    if (task->Etimer % 3 == 0) {
        flame = (*ene_move_bullet_create)(task, kabukimono_flame_init, ENE_CATEGORY_BULLET, 0.0f,
                                          3.0f, 3.0f, obj->ry);
        if (flame != NULL) {
            flame->file.file_id = FILE_ENEMIES_3_TLB;
            flame->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(kabukimono_wait_anim);
}

void kabukimono_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(kabukimono_close);
    }
}

void kabukimono_close(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    (*tsk_chg)(kabukimono_wait_close);
}

void kabukimono_wait_close(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 20;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*tsk_chg)(kabukimono_rest);
    }
}

void kabukimono_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void kabukimono_stop(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*tsk_chg)(kabukimono_wait_turn);
}

void kabukimono_wait_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 4)) {
        (*tsk_chg)(kabukimono_chase);
    }
}

void kabukimono_chase(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_move_chase_pl_xz)(task, 0.8f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_move_range_check)(task, 0, 0);
}

void kabukimono_far_step(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 0.25f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(kabukimono_circle);
}

void kabukimono_circle(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_util_ellipse_move_at_speed)(task, 1.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_move_range_check)(task, 0, 0);
}

void kabukimono_flame_init(Task *task, ObjSolid *obj)
{
    task->Eflame_alpha = 180;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eflame_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;

    (*ene_util_set_atk_sphere)(task, 300, 50, 0);
    (*ene_util_set_pl)(task);
    (*ene_util_set_model_scaled)(task, 6);

    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_face_cam)(task);
    task->Etimer = 60;
    task->hit_kind = HIT_KIND_SHOT;

    obj->sx = 0.01f;
    obj->sy = 0.01f;
    obj->sz = 0.01f;

    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty + 5.0f, task->Eplayer->tz,
                         0.8f);
    task->Evx = (*trig_sin)(task->Eheading) * 0.8;
    task->Evz = (*trig_cos)(task->Eheading) * 0.8;
    (*tsk_chg)(kabukimono_flame_fly);
}

void kabukimono_flame_fly(Task *task, ObjSolid *obj)
{
    obj->sx += 0.002;
    obj->sy += 0.002;
    obj->sz += 0.002;
    task->Eflame_alpha -= 3;
    (*ene_util_env_color_dl)(task, task->Eflame_alpha, 0, 0, 0);

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED) || task->Eflame_alpha < 10) {
        (*tsk_kill_self_and_children)();
    }
}

void kabukimono_2_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    PRINTF(("カブキものをセットします。\n "));
    task->Ecut_top_model = 2;
    task->Ecut_bottom_model = 3;
    task->Ebuf06U = task->Ebuf00U;

    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;

    (*ene_move_ground_set)(task);
    (*ene_util_set_hit_cylinder)(task, 60, 180, 0);
    (*ene_util_shadow_create)(task, 10, 0);
    (*tsk_chg)(kabukimono_2_patrol);
}

void kabukimono_2_patrol(Task *task, ObjSolid *obj)
{
    if ((*ene_move_is_pl_within)(task, 200.0f) && (task->Eflags_0c & ENE_STATE_CAN_TALK)) {
        task->Ebuf04FL = obj->ry;
        (*tsk_chg)(kabukimono_2_near);
    }

    (*enemy_control)(task);
}

void kabukimono_2_near(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        (*ene_util_set_anim)(task, 1, 0.5f, 0);
        task->Etimer = 15;
        (*tsk_chg)(kabukimono_2_windup);
    }
}

void kabukimono_2_windup(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 4);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    (*tsk_chg)(kabukimono_2_blow);
}

void kabukimono_2_blow(Task *task, ObjSolid *obj)
{
    Task *flame;

    if ((*ene_util_rand)(40) < 25) {
        obj->ry = (obj->ry + 8) & 0x3FF;
    } else {
        obj->ry = (obj->ry - 16) & 0x3FF;
    }

    obj->ry += 1;

    if (task->Etimer % 3 == 0) {
        flame = (*ene_move_bullet_create)(task, kabukimono_flame_init, ENE_CATEGORY_BULLET, 0.0f,
                                          3.0f, 3.0f, obj->ry);
        if (flame != NULL) {
            flame->file.file_id = FILE_ENEMIES_3_TLB;
            flame->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(kabukimono_2_wait_anim);
}

void kabukimono_2_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(kabukimono_2_close);
    }
}

void kabukimono_2_close(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 1, 0.5f, 0);
    (*tsk_chg)(kabukimono_2_wait_close);
}

void kabukimono_2_wait_close(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 20;
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
        (*tsk_chg)(kabukimono_2_rest);
    }
}

void kabukimono_2_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if ((*ene_move_is_pl_within)(task, 200.0f)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(kabukimono_2_near);
    } else {
        (*tsk_chg)(kabukimono_2_turn_back);
    }
}

void kabukimono_2_turn_back(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, task->Ebuf04FL, 16)) {
        (*ene_util_set_pl)(task);
        (*tsk_chg)(kabukimono_2_patrol);
    }
}

void musical_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    PRINTF(("ミュージカルをセットします。\n "));
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ebuf06U = task->Ebuf00U;

    (*ene_util_spawn_smoke)(task);
    (*ene_util_set_pl)(task);
    (*ene_util_set_anim)(task, 0, 0.1f, 1);

    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    task->Ecut_top_model = 1;
    task->Ecut_bottom_model = 2;
    task->Ebuf03FL = task->Ebuf04FL = 0.0f;

    (*ene_util_set_hit_cylinder)(task, 120, 180, 0);
    (*ene_util_set_atk_sphere)(task, 100, 100, 0);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 15, 0);
    (*ene_move_range_init)(task, g_enemies_3_musical_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void musical_near(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*tsk_chg)(musical_throw_roses);
}

void musical_throw_roses(Task *task, ObjSolid *obj)
{
    int i = 0;
    Task *piece;

    (*sd_location_play_solid_on_screen)(0x20A, g_cam_main_cam, obj, 400.0f);
    (*sd_location_play_solid_on_screen)(0x20E, g_cam_main_cam, obj, 400.0f);

    do {
        piece = (*ene_move_bullet_create)(task, rose_init, ENE_CATEGORY_BULLET, 0.0f, 12.0f, 0.0f,
                                          (i * 204) & 0x3FF);
        if (piece != NULL) {
            piece->file.file_id = FILE_ENEMIES_3_TLB;
            piece->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }

        i++;
    } while (i < 5);

    task->Etimer = 180;
    (*tsk_chg)(musical_rest);
}

void musical_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void musical_mid(Task *task, ObjSolid *obj)
{
    task->Etimer = 10;
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*tsk_chg)(musical_chase);
}

void musical_chase(Task *task, ObjSolid *obj)
{
    (*ene_move_chase_pl_xz)(task, 0.5f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);

    if (task->Etimer--) {
        return;
    }

    (*ene_util_turn_to_pl)(task, 2);
    task->Etimer = 10;
    (*tsk_chg)(musical_chase_end);
}

void musical_chase_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 1);
}

void musical_far(Task *task, ObjSolid *obj)
{
    task->Etimer = 60;
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*tsk_chg)(musical_jump);
}

void musical_jump(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_bounce)(task, 3.0f);
    (*tsk_chg)(musical_land);
}

void musical_land(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*ene_util_set_pl)(task);
        (*ene_move_range_check)(task, 0, 1);
    }
}

void rose_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 318;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->hit_kind = HIT_KIND_SHOT;
    task->Evy = 5.0f;
    task->Etimer = 130;
    task->Egravity = 50;

    (*ene_util_set_pl)(task);
    (*ene_util_set_model_scaled)(task, 4);
    obj->sx = obj->sy = obj->sz = 0.2f;
    (*ene_util_set_hit_cylinder)(task, 30, 30, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
    (*ene_util_set_atk_sphere)(task, 20, 20, 0);
#else
    (*ene_util_set_atk_sphere)(task, 250, 0, 0);
#endif

    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_move_at_angle)(task, task->Eheading, 2.0f);
    (*ene_util_face_cam)(task);
    (*tsk_chg)(rose_fly);
}

void rose_fly(Task *task, ObjSolid *obj)
{
    Task *puff;

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
        (*ene_util_set_pl)(task);
        task->hit_kind = HIT_KIND_SHOT;
        task->Etimer = 120;
        task->Erose_wags = 0;

#if defined(JAPAN_0) || defined(JAPAN_1)
        task->Erose_offset_x = (unsigned short)((*ene_util_rand)(100) / 20.0);
        task->Erose_offset_y = (unsigned short)((*ene_util_rand)(100) / 20.0);
        task->Erose_offset_z = (unsigned short)((*ene_util_rand)(100) / 20.0);
#else
        task->Erose_offset_x = (unsigned short)((*ene_util_rand)(60) / 20.0);
        task->Erose_offset_y = (unsigned short)((*ene_util_rand)(60) / 20.0);
        task->Erose_offset_z = (unsigned short)((*ene_util_rand)(60) / 20.0);
#endif

        (*ene_util_shadow_create)(task, 0, 0);
        (*tsk_chg)(rose_cling);

#ifndef JAPAN_0
        task->Etimer = 240;
#endif

        return;
    }

    if (task->Evy != 0.0f && (*ene_move_bounce_off_walls)(task, 15.0f, 10.0f, 4.0f, 1)) {
        return;
    }

    if (task->Evy < 0.5) {
        task->Evx /= 1.1;
        task->Evz /= 1.1;
    }

    if (task->Etimer-- < 40) {
        if (task->Etimer % 4 < 2) {
            task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        } else {
            task->Eflags_04 |= ENE_FLAG_VISIBLE;
        }

        if (task->Etimer == 0) {
            task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
            puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (puff != NULL) {
                (*ene_util_scale_by)(puff, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                (*tsk_kill_self_and_children)();
            }
        }
    }
}

void rose_cling(Task *task, ObjSolid *obj)
{
    obj->tx = task->Eplayer->tx - 2.5 + task->Erose_offset_x;
    obj->ty = task->Eplayer->ty + 5.0f + task->Erose_offset_y;
    obj->tz = task->Eplayer->tz - 2.5 + task->Erose_offset_z;

#ifndef JAPAN_0
    if (task->Etimer-- == 0) {
        PRINTF(("薔薇タイムアウト\n"));
        (*tsk_chg)(rose_let_go);
        return;
    }
#endif

    if ((*pl_interact_is_ebi_magic_on)(g_pl_1)) {
        (*tsk_chg)(rose_let_go);
        return;
    }

    if (g_stats.health == 0) {
        if ((g_sys->controller[1].btn_held_down & Z_TRIG)
            && (g_sys->controller[1].btn_held_down & R_TRIG)
            && (g_sys->controller[1].btn_held_down & L_TRIG)) {
            obj->ty = task->Eplayer->ty;
            obj->sx += 0.01;
            obj->sy += 0.01;
            obj->sz += 0.01;
        } else {
            obj->ty = task->Eplayer->ty;
            obj->sx += 0.001;
            obj->sy += 0.001;
            obj->sz += 0.001;
        }

        return;
    }

    if (g_sys->controller[0].stick_raw_x > 60
        && (g_sys->controller[0].stick_raw_y > -30 || g_sys->controller[0].stick_raw_y < 30)) {
        task->Erose_right = 1;
        task->Erose_right_done = 1;
    }

    if (task->Erose_right_done && g_sys->controller[0].stick_raw_x < -60
        && (g_sys->controller[0].stick_raw_y > -30 || g_sys->controller[0].stick_raw_y < 30)) {
        task->Erose_left = 1;
        task->Erose_left_done = 1;
    }

    if (task->Erose_left_done) {
        task->Etimer = 0;
        task->Erose_wags++;
        if (task->Erose_wags == 2) {
            (*tsk_chg)(rose_let_go);
        }

        task->Ebuf04FL = 0.0f;
    }
}

void rose_let_go(Task *task, ObjSolid *obj)
{
    Task *child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);

    if (child != NULL) {
        (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        (*tsk_kill_self_and_children)();
    }
}

void kitune_omen_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE
                    | ENE_FLAG_NO_DMG;
    PRINTF(("きつねのお面をセットします。\n "));
    task->Eflags_08 |= ENE_ATTR_FREEZE_ALWAYS;

    (*ene_util_set_pl)(task);
    (*ene_util_set_model_scaled)(task, 0);
    (*ene_util_set_hit_cylinder)(task, 10, 10, 0);
    (*ene_util_set_atk_sphere)(task, 50, 0, 0);

    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT;
    g_ene_mgr.limits[1] = 20;
    g_ene_mgr.limits[0] = 20;
    (*ene_util_shadow_create)(task, 10, 0);
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*ene_move_range_init)(task, g_enemies_3_kitune_omen_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void kitune_omen_near(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;

    if (!(*ene_util_turn_to_pl)(task, 16)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
        task->Etimer = 15;
        (*tsk_chg)(kitune_omen_windup);
    }
}

void kitune_omen_windup(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 0x10);

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 60;

    if (g_ene_mgr.plate_hit_sd_alt++ & 1) {
        (*sd_location_play_solid_on_screen)(0x25E, g_cam_main_cam, obj, 400.0f);
    } else {
        (*sd_location_play_solid_on_screen)(0x25F, g_cam_main_cam, obj, 400.0f);
    }

    (*tsk_chg)(kitune_omen_blow);
}

void kitune_omen_blow(Task *task, ObjSolid *obj)
{
    Task *flame;

    if (task->Etimer % 10 == 0) {
        flame = (*ene_move_bullet_create)(task, kitune_omen_flame_init, ENE_CATEGORY_BULLET, 0.0f,
                                          5.0f, 5.0f, obj->ry);
        if (flame != NULL) {
            flame->file.file_id = FILE_ENEMIES_3_TLB;
            flame->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }
    }

    if (task->Etimer % 10 == 4) {
        flame = (*ene_move_bullet_create)(task, kitune_omen_flame_init, ENE_CATEGORY_BULLET, 0.0f,
                                          5.0f, 5.0f, obj->ry);
        if (flame != NULL) {
            flame->file.file_id = FILE_ENEMIES_3_TLB;
            flame->file.data = (*wave_uty_get_addr)(FILE_ENEMIES_3_TLB);
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(kitune_omen_wait_anim);
}

void kitune_omen_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 30;
        (*tsk_chg)(kitune_omen_rest);
    }
}

void kitune_omen_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_move_range_check)(task, 0, 1);
}

void kitune_omen_stop(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*tsk_chg)(kitune_omen_wait_turn);
}

void kitune_omen_wait_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 4)) {
        (*ene_move_range_check)(task, 0, 0);
    }
}

void kitune_omen_flame_init(Task *task, ObjSolid *obj)
{
    task->Eflame_alpha = 180;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eflame_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;

    (*ene_util_set_atk_sphere)(task, 600, 50, 0);
    (*ene_util_set_pl)(task);
    (*ene_util_set_model_scaled)(task, 6);

    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_face_cam)(task);
    task->Etimer = 60;
    task->hit_kind = HIT_KIND_SHOT;

    obj->sx = 0.01f;
    obj->sy = 0.01f;
    obj->sz = 0.01f;

    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty + 5.0f, task->Eplayer->tz,
                         0.8f);
    task->Evx = (*trig_sin)(task->Eheading) * 0.8;
    task->Evz = (*trig_cos)(task->Eheading) * 0.8;
    (*tsk_chg)(kitune_omen_flame_fly);
}

void kitune_omen_flame_fly(Task *task, ObjSolid *obj)
{
    obj->sx += 0.002;
    obj->sy += 0.002;
    obj->sz += 0.002;
    task->Eflame_alpha -= 3;
    (*ene_util_env_color_dl)(task, task->Eflame_alpha, 0, 0, 0);

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED) || task->Eflame_alpha < 10) {
        (*tsk_kill_self_and_children)();
    }
}
