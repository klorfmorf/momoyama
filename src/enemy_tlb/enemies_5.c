/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/enemies_5.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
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
#include "waves/enums.h"
#include "gfx/takosanba/takosanba.h"
#include "gfx/tatunootosigo/tatunootosigo.h"

// clang-format off

// <<<<< data >>>>>
EneRange g_enemies_5_unichikkun_ranges[ENE_RANGE_COUNT] = {
    { unichikkun_near, 100 },
    { unichikkun_mid, 150 },
    { unichikkun_far, 200 },
    { unichikkun_far, 1 },
};

EneRange g_enemies_5_tatunootosigo_ranges[ENE_RANGE_COUNT] = {
    { tatunootosigo_aim, 60 },
    { tatunootosigo_aim, 60 },
    { tatunootosigo_far_step, 120 },
    { tatunootosigo_far_step, 2 },
};

EneRange g_enemies_5_takosanba_ranges[ENE_RANGE_COUNT] = {
    { takosanba_near, 100 },
    { takosanba_stop, 200 },
    { takosanba_far, 300 },
    { takosanba_far, 2 },
};
// clang-format on

void unichikkun_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    task->Ehealth = 16;
    task->Ehit_exec = unichikkun_hit;

    (*ene_util_set_hit_cylinder)(task, 50, 100, 0);
    (*ene_util_set_atk_sphere)(task, 400, 40, 0);
    (*ene_util_set_pl)(task);
    (*ene_util_shadow_create)(task, 5, 0);
    PRINTF(("うにチックンをセットします。\n "));
    (*ene_move_range_init)(task, g_enemies_5_unichikkun_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void unichikkun_near(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(unichikkun_shrink);
}

void unichikkun_shrink(Task *task, ObjSolid *obj)
{
    obj->sx /= 1.005;
    obj->sy /= 1.005;
    obj->sz /= 1.005;

    if (obj->sx > 0.1) {
        return;
    }

    (*tsk_chg)(unichikkun_grow);
}

void unichikkun_grow(Task *task, ObjSolid *obj)
{
    obj->sx *= 1.005;
    obj->sy *= 1.005;
    obj->sz *= 1.005;
    (*ene_util_turn_to_pl)(task, 8);

    if (obj->sx <= 0.1 * 1.5) {
        return;
    }

    task->Etimer = 90;
    (*tsk_chg)(unichikkun_hold);
}

void unichikkun_hold(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(unichikkun_shrink_back);
}

void unichikkun_shrink_back(Task *task, ObjSolid *obj)
{
    obj->sx /= 1.005;
    obj->sy /= 1.005;
    obj->sz /= 1.005;
    (*ene_util_turn_to_pl)(task, 8);

    if (obj->sx > 0.1) {
        return;
    }

    task->Etimer = 90;
    (*tsk_chg)(unichikkun_hide);
}

void unichikkun_hide(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 1);
}

void unichikkun_mid(Task *task, ObjSolid *obj)
{
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(unichikkun_mid_wait);
}

void unichikkun_mid_wait(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void unichikkun_far(Task *task, ObjSolid *obj)
{
    obj->sx = obj->sy = obj->sz = 0.1f;
    (*tsk_chg)(unichikkun_turn);
}

void unichikkun_turn(Task *task, ObjSolid *obj)
{
    obj->ry += 2;
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void unichikkun_hit(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_GRAVITY;
    task->Eunichikkun_floor_y = obj->ty;
    task->Ehealth = 16;
    task->Evy = 3.0f;
    (*tsk_chg)(unichikkun_jump);
}

void unichikkun_jump(Task *task, ObjSolid *obj)
{
    if (task->Eunichikkun_floor_y < obj->ty) {
        return;
    }

    obj->ty = task->Eunichikkun_floor_y;
    task->Eflags_04 &= ~ENE_FLAG_GRAVITY;
    task->Eflags_0c &= ~ENE_STATE_HIT;
    task->Evy = 0.0f;
    (*tsk_chg)(unichikkun_hit_shrink);
}

void unichikkun_hit_shrink(Task *task, ObjSolid *obj)
{
    obj->sx /= 1.005;
    obj->sy /= 1.005;
    obj->sz /= 1.005;

    if (obj->sx > 0.1) {
        return;
    }

    task->Etimer = 60;
    (*tsk_chg)(unichikkun_rest);
}

void unichikkun_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 1);
}

void unichikkun_ocs_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);

    (*ene_util_set_atk_sphere)(task, 40, 40, 0);
    (*ene_util_shadow_create)(task, 5, 0);
    (*ene_ctrl_set)(task, task->Ebuf00H[1]);

    PRINTF(("うにチックンをセットします。\n "));
    (*tsk_chg)(unichikkun_ocs_control);
}

void unichikkun_ocs_control(Task *task, ObjSolid *obj)
{
    (*enemy_control)(task);
}

void tatunootosigo_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE | ENE_FLAG_STAGE_PUSH;
    task->Ebuf06U = task->Ebuf00U;
    (*ene_util_set_pl)(task);
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALL_FRONT | ENE_COL_CEILING;

    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_util_set_hit_cylinder)(task, 80, 180, 0);
    (*ene_util_set_atk_sphere)(task, 60, 60, 0);
    (*ene_util_set_col_size)(task, 16, 8, 8, 0);
    (*ene_util_shadow_create)(task, 10, 0);
    (*ene_util_set_tex)(task, (unsigned int)g_tatunootosigo_tex_1, 3, 2);
    PRINTF(("たつのおとしごをセットします。\n "));
    (*ene_move_range_init)(task, g_enemies_5_tatunootosigo_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void tatunootosigo_aim(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if ((*ene_util_turn_to_pl)(task, 16) == 0) {
        (*ene_util_set_anim)(task, 1, 0.25f, 0);
        task->Etimer = 20;
        (*tsk_chg)(tatunootosigo_shoot);
    }
}

void tatunootosigo_shoot(Task *task, ObjSolid *obj)
{
    Task *fire;

    if (task->Etimer--) {
        return;
    }

    fire = (*ene_move_bullet_create)(task, tatunootosigo_bullet_init, ENE_CATEGORY_BULLET, 0.0f,
                                     12.0f, 12.0f, 0);
    if (fire != NULL) {
        (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
        fire->wave.wave_no = WAVE_ENEMIES_5_TLB;
        fire->wave.data = (*wave_uty_get_addr)(WAVE_ENEMIES_5_TLB);
    }

    (*tsk_chg)(tatunootosigo_wait_anim);
}

void tatunootosigo_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        task->Etimer = 60;
        (*tsk_chg)(tatunootosigo_rest);
    }
}

void tatunootosigo_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 1);
}

void tatunootosigo_far_step(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_util_ellipse_init)(task, task->Ebuf06B[0], task->Ebuf06B[1], task->Ebuf06B[2],
                             task->Ebuf06B[3] * 4, obj->ry);
    (*tsk_chg)(tatunootosigo_move);
}

void tatunootosigo_move(Task *task, ObjSolid *obj)
{
    (*ene_util_ellipse_move)(task);
    (*ene_move_hover)(task, 0.2f, 16.0f);
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 1, 0);
}

void tatunootosigo_bullet_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.3f;
    (*ene_move_to_point)(task, task->Eplayer->tx, task->Eplayer->ty + 10.0f, task->Eplayer->tz,
                         1.0f);
    task->Evx = (*trig_sin)(obj->ry) * 1.0;
    task->Evz = (*trig_cos)(obj->ry) * 1.0;
    (*ene_util_face_cam)(task);
    task->Etimer = 120;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);
    (*tsk_chg)(tatunootosigo_bullet_fly);
}

void tatunootosigo_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
        }

        (*tsk_kill_self_and_children)();
    }
}

void takosanba_init(Task *task, ObjSolid *obj)
{
    (*ene_util_spawn_smoke)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_BIG_BY_PLACE | ENE_FLAG_FLAMMABLE | ENE_FLAG_CUTTABLE
                    | ENE_FLAG_FREEZABLE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Ecut_top_model = 3;
    task->Ecut_bottom_model = 4;

#ifdef JAPAN_0
    task->Ehealth = 3;
#else
    task->Ehealth = 1;
#endif

    obj->sx = obj->sy = obj->sz = 0.2f;
    (*ene_util_set_pl)(task);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*ene_util_set_atk_sphere)(task, 400, 10, 0);
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_takosanba_tex_1, 3, 2);
    (*ene_move_ground_set)(task);
    (*ene_util_shadow_create)(task, 5, 0);
    PRINTF(("たこさんばをセットします。\n"));
    (*ene_move_range_init)(task, g_enemies_5_takosanba_ranges, 0);
    (*ene_move_range_check)(task, 0, 1);
}

void takosanba_near(Task *task, ObjSolid *obj)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
    (*tsk_chg)(takosanba_wait_anim);
}

void takosanba_wait_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
        (*tsk_chg)(takosanba_retreat);
    }
}

void takosanba_retreat(Task *task, ObjSolid *obj)
{
    (*ene_move_chase_pl_xz)(task, 1.0f);
    task->Evx = -task->Evx;
    task->Evz = -task->Evz;
    obj->ry = (*ene_move_atan2)(task->Evx, task->Evz);
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void takosanba_stop(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*tsk_chg)(takosanba_emerge);
}

void takosanba_emerge(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 0);
    (*ene_util_set_hit_cylinder)(task, 40, 80, 0);
    task->Etimer = 20;
    (*tsk_chg)(takosanba_shoot);
}

void takosanba_shoot(Task *task, ObjSolid *obj)
{
    Task *fire;

    (*ene_util_turn_to_pl)(task, 16);

    if (task->Etimer--) {
        return;
    }

    fire = (*ene_move_bullet_create)(task, takosanba_bullet_init, ENE_CATEGORY_BULLET, 0.0f, 5.0f,
                                     5.0f, 0);
    if (fire != NULL) {
        (*sd_location_play_solid_yaw_range)(0x259, g_cam_main_cam, obj, 400.0f);
        fire->wave.wave_no = WAVE_ENEMIES_5_TLB;
        fire->wave.data = (*wave_uty_get_addr)(WAVE_ENEMIES_5_TLB);
    }

    task->Etimer = 60;
    (*tsk_chg)(takosanba_wait);
}

void takosanba_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(takosanba_sink);
}

void takosanba_sink(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
        (*ene_util_set_pl)(task);
        (*ene_move_range_check)(task, 0, 1);
    }
}

void takosanba_far(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evz = 0.0f;
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*tsk_chg)(takosanba_next);
}

void takosanba_next(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_move_range_check)(task, 0, 0);
}

void takosanba_bullet_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY;
    (*ene_util_set_model_scaled)(task, 7);
    obj->sx = obj->sy = obj->sz = 0.2f;

    task->Evx = (*trig_sin)(obj->ry) * 2.0;
    task->Evy = 1.0f;
    task->Evz = (*trig_cos)(obj->ry) * 2.0;

    (*ene_util_face_cam)(task);
    task->Etimer = 180;
    (*ene_util_set_atk_sphere)(task, 20, 0, 0);
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_shadow_create)(task, 3, 0);
    task->Egravity = 3;
    PRINTF(("えせ仁王ファイアー射出しました。\n"));
    (*tsk_chg)(takosanba_bullet_fly);
}

void takosanba_bullet_fly(Task *task, ObjSolid *obj)
{
    Task *child;

    if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz)
        || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
        child = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (child != NULL) {
            (*ene_util_scale_by)(child, (float)(*ene_util_rand)(10) / 10.0 + 1.0);
            child->Eflags_08 = ENE_ATTR_SMOKE_BLACK;
        }

        (*tsk_kill_self_and_children)();
    }
}

void flamejet_flame_init(Task *task, ObjSolid *obj)
{
    Task *object = task;
    Task *base = object;
    unsigned short angle;
    short speed;

    base->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG | ENE_FLAG_RIDE_COLLIDE;
    base->Etype2 = 126;
    task->Eflamejet_flame_alpha = 120;
    base->Eatk_power = 1;
    base->hit_kind = HIT_KIND_SHOT;
    (*ene_util_set_model_scaled)(base, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_set_atk_sphere)(base, 600, 50, 0);
    (*ene_util_face_cam)(base);

    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(base, task->Eflamejet_flame_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    obj->header.pri = 10;
    obj->sx = obj->sy = obj->sz = 0.002f;

    angle = (*ene_util_rand)(0x400);
    speed = (*ene_util_rand)(10);
    object->Evx = (*trig_sin)(angle)*speed / 100.0;
    object->Evz = (*trig_cos)(angle)*speed / 100.0;
    object->Evy = 0.0f;
    object->Etimer = 15;
    (*tsk_chg)(flamejet_flame_main);
}

void flamejet_flame_main(Task *task, ObjSolid *obj)
{
    int alpha = --task->Eflamejet_flame_alpha;

    if (alpha < 10) {
        alpha = task->Eflamejet_flame_alpha = 10;
    }

    (*ene_util_env_color_dl)(task, alpha, 0, 0, 0);

    if (task->Eflame_kind & 0x10) {
        obj->sx += 0.0054;
        obj->sy += 0.006;
        obj->sz += 0.0054;
    }

    if (task->Eflame_kind & 0x20) {
        obj->sx += 0.0048;
        obj->sy += 0.009;
        obj->sz += 0.0048;
    }

    if (task->Eflame_kind & 0x40) {
        obj->sx += 0.006;
        obj->sy += 0.0075;
        obj->sz += 0.006;
    }

    task->Evy = obj->sy * 8.0;

    if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz) || (task->Eflags_0c & ENE_STATE_TOUCHED)
        || task->Eflamejet_flame_alpha == 10) {
        (*tsk_kill_self_and_children)();
    }
}

void flamejet_main(Task *task, ObjSolid *obj)
{
    FlamejetWork *L = FLAMEJET_WORK(task);
    Task *flame;

    switch (L->state) {
        case 0:
            PRINTF(("火炎噴射口をセットします \n"));
            L->state = 1;
            break;

        case 1:
            break;

        case 2:
            if (g_sys->game_loops_count % 7 == 0) {
                (*sd_location_play_solid_on_screen)(0x204, g_cam_main_cam, obj, 400.0f);
            }

            if (L->timer % 15 == 1) {
                flame = (*ene_move_bullet_create)(task, flamejet_flame_init, ENE_CATEGORY_BULLET,
                                                  0.0f, 1.0f, 0.0f, 0);
                if (flame != NULL) {
                    flame->wave.wave_no = WAVE_ENEMIES_5_TLB;
                    flame->wave.data = (*wave_uty_get_addr)(WAVE_ENEMIES_5_TLB);
                    flame->Eflame_jet = task;
                    flame->Eflame_kind = 0x10;
                }
            }

            if (L->timer % 15 == 6) {
                flame = (*ene_move_bullet_create)(task, flamejet_flame_init, ENE_CATEGORY_BULLET,
                                                  0.0f, 1.0f, 0.0f, 0);
                if (flame != NULL) {
                    flame->wave.wave_no = WAVE_ENEMIES_5_TLB;
                    flame->wave.data = (*wave_uty_get_addr)(WAVE_ENEMIES_5_TLB);
                    flame->Eflame_jet = task;
                    flame->Eflame_kind = 0x20;
                }
            }

            if (L->timer % 15 == 11) {
                flame = (*ene_move_bullet_create)(task, flamejet_flame_init, ENE_CATEGORY_BULLET,
                                                  0.0f, 1.0f, 0.0f, 0);
                if (flame != NULL) {
                    flame->wave.wave_no = WAVE_ENEMIES_5_TLB;
                    flame->wave.data = (*wave_uty_get_addr)(WAVE_ENEMIES_5_TLB);
                    flame->Eflame_jet = task;
                    flame->Eflame_kind = 0x40;
                }
            }
            break;
    }

    if ((*_nsqrtf)(SQ(g_pl_1_sld->tx - obj->tx) + SQ(g_pl_1_sld->ty - obj->ty)
                   + SQ(g_pl_1_sld->tz - obj->tz))
        < 50.0f) {
        L->state = 2;
    } else {
        L->state = 1;
    }

    L->timer++;
}
