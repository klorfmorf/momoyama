/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/taisanba_objs.h"
#include "math_types.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "boss3d/kashiwagi.h"
#include "boss3d/taisanba.h"
#include "sys/anime.h"
#include "sys/demo.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/warp.h"
#include "sys/window.h"
#include "waves/enums.h"
#include "gfx/boss3d_uni/boss3d_uni.h"
#include "gfx/marble/marble.h"
#include "gfx/taisanba/taisanba.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_taisanba_objs_marble_models[8] = {
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120), ANIME_MODEL(g_marble_dl_2E0),
    ANIME_MODEL(g_marble_dl_40), ANIME_MODEL(g_marble_dl_120),
};

Boss3dShotSpec g_taisanba_objs_marble_specs[8] = {
    { { -2.0f, -2.0f, 3.0f }, 10, { 0, 0 } },
    { { 3.0f, 0.0f, 3.0f }, 10, { 0, 0 } },
    { { 0.0f, 3.0f, 3.0f }, 10, { 0, 0 } },
    { { 2.0f, -2.0f, 3.0f }, 10, { 0, 0 } },
    { { -3.0f, 0.0f, 3.0f }, 10, { 0, 0 } },
    { { 0.0f, -3.0f, 3.0f }, 10, { 0, 0 } },
    { { -2.0f, 2.0f, 3.0f }, 10, { 0, 0 } },
    { { 2.0f, 2.0f, 3.0f }, 10, { 0, 0 } },
};

Vec3f g_taisanba_objs_marble_offsets[8] = {
    { 0.0f, 0.0f, 8.0f },
    { 20.0f, 0.0f, 8.0f },
    { -20.0f, 0.0f, 8.0f },
    { 40.0f, 0.0f, 8.0f },
    { -40.0f, 0.0f, 8.0f },
    { 0.0f, 0.0f, 8.0f },
    { 20.0f, 0.0f, 8.0f },
    { -20.0f, 0.0f, 8.0f },
};

Boss3dModelAnim g_taisanba_objs_defeat_fist_anim = {
    (unsigned int)g_boss3d_uni_anim_B4 + ANIME_KIND_ANIME, 2, WAVE_BOSS3D_UNI,
};
// clang-format on

void taisanba_objs_tai_create(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *tai;
    ObjSolid *tai_model;
    float x;
    float y;
    float z;

    x = model->sx * 0;
    y = model->sy * 375.0f;
    z = model->sz * 200.0f;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = model->tx + x;
    y = model->ty + y;

    z = model->tz + z;
    tai = tsk_create_model_last(taisanba_objs_tai_bounce, ANIME_MODEL(g_taisanba_dl_F9A0),
                                g_impact_atk_fog_dl, x, y, z, model->rx, model->ry, 0, model->sx,
                                model->sy, model->sz, WAVE_TAISANBA, 0);
    if (tai != NULL) {
        impact_atk_effect_fly_create(tai, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK, model->sx * 3.0f, x,
                                     y, z);
        tai_model = (ObjSolid *)tai->obj_head;
        tai_model->header.pri = 5;

        tai->BSvx = 0.0f;
        tai->BSvy = 0;
        tai->BSvz = 3.0f;
        okutani_rotate_xyz(model->rx, model->ry, model->rz, &tai->BSvx, &tai->BSvy, &tai->BSvz);

        tai->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        tai->hit_ref = -1;
        tai->hit_kind = HIT_KIND_IMPACT_KOBAN;
        tai->atk_radius = 60;
        tai->atk_offset_y = 60;
        tai->atk_offset_z = 0;
        tai->width = 50;
        tai->height = 100;
        tai->offset_y = -50;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, tai_model, 1500.0f);
    }
}

void taisanba_objs_tai_bounce(Task *task, ObjSolid *obj)
{
    float height = taisanba_get_water_level();

    if (height < obj->ty) {
        boss3d_util_fall(task, -0.1f);
        boss3d_util_move_xz(task);

        if (obj->ty <= height) {
            task->BSvy = task->BSvy * 2 / 3;
            sd_location_play_solid_range(0x283, &boss3D_all_work->view, obj, 1500.0f);
            taisanba_splash(task, 0.1f, 0.08f, 0.06f);
        }
    } else {
        task->BSvy = -ABS(task->BSvy);
        boss3d_util_move(task);

        if (obj->ty < height - 10.0f) {
            okutani_set_vel_to(4.0f, 0, 0, 20.0f, task);
            tsk_chg(taisanba_objs_tai_swim);
        }
    }
}

void taisanba_objs_tai_swim(Task *task, ObjSolid *obj)
{
    boss3d_util_move_xz(task);

    if (okutani_task_dist(boss3D_all_work->impact_task, task) <= 150.0f) {
        task->BStai_hopped = 0;
        task->BSvx /= 2;
        task->BSvy = 3.0f;
        task->BSvz /= 2;
        tsk_chg(taisanba_objs_tai_hop);
    }
}

void taisanba_objs_tai_hop(Task *task, ObjSolid *obj)
{
    float height;
    Boss3dControls *state = &boss3D_all_work->controls;

    PRINTF(("boss3D_all_work->BOSS_MAIN->AT_KIND = %d\n",
            boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind));
    height = taisanba_get_water_level();

    if (task->BSvy > 0.0f) {
        boss3d_util_fall(task, -0.1f);
    }

    boss3d_util_move_xz(task);

    if (height <= obj->ty) {
        if (task->BStai_hopped == 0) {
            task->BStai_hopped = 1;
            sd_location_play_solid_range(0x286, &boss3D_all_work->view, obj, 1500.0f);
            taisanba_splash(task, 0.1f, 0.08f, 0.06f);
        }
    }

    if (obj->tz > 0.0f) {
        tsk_kill_self_and_children();
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, obj->tx, obj->ty, obj->tz);
        }

        if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task) {
            if (state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
                sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
            }
        } else {
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
        }

        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
    }

    boss3d_util_clear_hit_by(task);
}

void taisanba_objs_marble_create(Task *task, unsigned char variant)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *marble;
    ObjSolid *marble_model;
    float x;
    float y;
    float z;

    x = model->sx * 0;
    y = model->sy * 375.0f;
    z = model->sz * 200.0f;
    okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
    x = model->tx + x;
    y = model->ty + y;

    z = model->tz + z;
    marble = tsk_create_model_last(
        taisanba_objs_marble_launch, g_taisanba_objs_marble_models[variant], g_impact_atk_decal_dl,
        x, y, z, 0x8000, 0x8000, 0x8000, model->sx, model->sy, model->sz, WAVE_MARBLE, 0);
    if (marble != NULL) {
        impact_atk_effect_fly_create(marble, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_DARK, model->sx * 3.0f,
                                     x, y, z);
        marble_model = (ObjSolid *)marble->obj_head;
        marble_model->header.pri = 5;

        marble->BStimer2 = 3;
        marble->BSbuf01U = 0;
        marble->BSmarble_variant = variant;
        marble->BStimer = g_taisanba_objs_marble_specs[variant].timer;
        marble->BSvx = g_taisanba_objs_marble_specs[variant].velocity.x;
        marble->BSvy = g_taisanba_objs_marble_specs[variant].velocity.y;
        marble->BSvz = g_taisanba_objs_marble_specs[variant].velocity.z;
        okutani_rotate_xyz(model->rx, model->ry, model->rz, &marble->BSvx, &marble->BSvy,
                           &marble->BSvz);

        marble->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        marble->hit_ref = -1;
        marble->hit_kind = HIT_KIND_IMPACT_KOBAN;
        marble->atk_radius = 40;
        marble->atk_offset_y = 0;
        marble->atk_offset_z = 0;
        marble->width = 40;
        marble->height = 80;
        marble->offset_y = -40;
        sd_location_play_solid_range(0x22E, &boss3D_all_work->view, marble_model, 1500.0f);
    }
}

void taisanba_objs_marble_launch(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    Boss3dControls *state = &boss3D_all_work->controls;

    boss3d_util_move(task);

    if (task->BStimer-- < 0) {
        x = g_taisanba_objs_marble_offsets[task->BSmarble_variant].x;
        y = g_taisanba_objs_marble_offsets[task->BSmarble_variant].y;
        z = g_taisanba_objs_marble_offsets[task->BSmarble_variant].z;
        okutani_rotate_xyz(0, obj->ry, 0, &x, &y, &z);

        if (okutani_task_dist(boss3D_all_work->impact_task, task) >= 600.0f) {
            okutani_set_vel_to(8.0f, x, y, z, task);
        } else {
            okutani_set_vel_to(4.0f, x, y, z, task);
        }

        task->BStimer = 200;
        impact_atk_effect_fly_create(task, 0.0f, 0, IMPACT_ATK_FLY_SMOKE_GRAY, obj->sx * 2, obj->tx,
                                     obj->ty, obj->tz);
        tsk_chg(taisanba_objs_marble_fly);
        return;
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, obj->tx, obj->ty, obj->tz);
        }

        if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task) {
            if (state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
                sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
            }
        } else {
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
        }

        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
    }
}

void taisanba_objs_marble_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BSvz < 0.0f && --task->BStimer < 0) {
        tsk_kill_self();
        return;
    }

    if (obj->tz > 0.0f) {
        tsk_kill_self();
        return;
    }

    if (boss3d_util_get_hit_2(task) || boss3d_util_get_boss_dmg(task)) {
        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(5);
            boss3d_util_ryo_create(5, obj->tx, obj->ty, obj->tz);
        }

        sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
        boss3d_battle_add_gauge(4);
        impact_atk_explosion_set(task, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f);
    }

    boss3d_util_clear_hit_by(task);
}

int taisanba_objs_whirlpool_create(Task *task, float size)
{
    ObjSolid *task_model = (ObjSolid *)task->obj_head;
    Task *whirlpool;
    ObjSolid *model;
    Gfx *list;

    whirlpool = tsk_create_model_last(taisanba_objs_whirlpool_grow, ANIME_MODEL(g_taisanba_dl_FE90),
                                      g_impact_atk_glow_dl, task_model->tx, task_model->ty,
                                      task_model->tz, 12, 0, 0, 0.0f, 0.6f, 0.0f, WAVE_TAISANBA, 0);
    if (whirlpool != NULL) {
        model = (ObjSolid *)whirlpool->obj_head;
        whirlpool->BSwhirlpool_size = size;
        whirlpool->BSwhirlpool_alpha = 0.0f;
        whirlpool->BSwhirlpool_spin = 20;
        whirlpool->BSwhirlpool_max_alpha = 128.0f;
        whirlpool->BSbuf04I = 12;
        whirlpool->BStimer = 0;
        whirlpool->BStimer2 = 0;

        model->header.pri = 6;
        list = okutani_set_env_color(whirlpool, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF,
                                     whirlpool->BSbuf01I);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        SdSet2(0x130);
    }
}

void taisanba_objs_whirlpool_grow(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind < TAISANBA_ATK_SPIN) {
        obj->hidden = 1;
        SdSet2(0x130 | SD_SE_FADE_OUT);
        tsk_kill_self();
        return;
    }

    obj->ry += task->BSwhirlpool_spin;

    if (obj->sx < task->BSwhirlpool_size) {
        obj->sx += task->BSwhirlpool_size / 50;
        obj->sz += task->BSwhirlpool_size / 50;
    }

    if (task->BSwhirlpool_alpha < task->BSwhirlpool_max_alpha) {
        task->BSwhirlpool_alpha += task->BSwhirlpool_max_alpha / 50;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF,
                                 task->BSwhirlpool_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (--task->BStimer <= 0) {
        task->BStimer = 25;
        taisanba_objs_swirl_create(task, task->BSwhirlpool_size * 3.0f);
    }

    if (--task->BStimer2 <= 0) {
        task->BStimer2 = 30;
        taisanba_objs_swirl_ring_create(task, 0.8f);
    }

    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind > TAISANBA_ATK_SPIN) {
        tsk_chg(taisanba_objs_whirlpool_main);
    }
}

void taisanba_objs_whirlpool_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind < TAISANBA_ATK_SPIN) {
        obj->hidden = 1;
        tsk_kill_self();
        SdSet2(0x130 | SD_SE_FADE_OUT);
        return;
    }

    obj->ry += task->BSwhirlpool_spin;
    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF,
                                 task->BSwhirlpool_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (_nsqrtf(obj->tx * obj->tx + obj->tz * obj->tz) <= 2.5) {
        obj->tx = 0.0f;
        obj->tz = 0.0f;

        if (--task->BStimer <= 0) {
            task->BStimer = 50;
            taisanba_objs_swirl_create(task, task->BSwhirlpool_size * 3.0f);
        }

        if (g_boss3d_bg_fog_near >= 800) {
            g_boss3d_bg_fog_near -= 3;
        }
    } else {
        okutani_set_vel_to(4.0f, 0.0f, 0.0f, 0.0f, task);
        boss3d_util_move_head_xz(task);

        if (--task->BStimer <= 0) {
            task->BStimer = 25;
            taisanba_objs_swirl_create(task, task->BSwhirlpool_size * 3.0f);
        }

        if (--task->BStimer2 <= 0) {
            task->BStimer2 = 30;
            taisanba_objs_swirl_ring_create(task, 0.8f);
        }
    }
}

int taisanba_objs_swirl_create(Task *task, float size)
{
    Task *swirl;
    ObjSolid *parent_model = (ObjSolid *)task->obj_head;
    ObjSolid *model;
    Gfx *list;

    swirl = tsk_create_model_last(taisanba_objs_swirl_main, ANIME_MODEL(g_taisanba_dl_FE90),
                                  g_impact_atk_glow_dl, parent_model->tx, parent_model->ty,
                                  parent_model->tz, 12, okutani_rand(1000), 0, parent_model->sx,
                                  parent_model->sy, parent_model->sz, WAVE_TAISANBA, 0);
    if (swirl != NULL) {
        model = (ObjSolid *)swirl->obj_head;
        swirl->BSswirl_size = size;
        swirl->BStimer = 100;
        swirl->BSswirl_alpha = 128.0f;
        swirl->BSswirl_spin = 20.0f;

        model->header.pri = 6;
        list =
            okutani_set_env_color(swirl, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF, swirl->BSbuf01I);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void taisanba_objs_swirl_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (--task->BStimer == 0) {
        tsk_kill_self_and_children();
        return;
    }

    task->BSswirl_spin -= 0.15;
    obj->ry = obj->ry + task->BSswirl_spin;

    if (obj->sx < task->BSswirl_size) {
        obj->sx += task->BSswirl_size / 100.0f;
        obj->sz += task->BSswirl_size / 100.0f;
    }

    task->BSswirl_alpha -= 0.96;
    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF, task->BSswirl_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

int taisanba_objs_swirl_ring_create(Task *task, float size)
{
    Task *swirl;
    ObjSolid *parent_model = (ObjSolid *)task->obj_head;
    ObjSolid *model;
    Gfx *list;

    swirl = tsk_create_model_last(taisanba_objs_swirl_ring_main, ANIME_MODEL(g_boss3d_uni_dl_BAB0),
                                  g_impact_atk_glow_dl, parent_model->tx, parent_model->ty,
                                  parent_model->tz, 0, 0, 0, 0.0f, parent_model->sy * 2, 0.0f,
                                  WAVE_BOSS3D_UNI, 0);
    if (swirl != NULL) {
        model = (ObjSolid *)swirl->obj_head;
        swirl->BSswirl_size = size;
        swirl->BStimer = 60;
        swirl->BSswirl_alpha = 128.0f;
        swirl->BSswirl_spin = 20.0f;

        model->header.pri = 6;
        list =
            okutani_set_env_color(swirl, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF, swirl->BSbuf01I);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void taisanba_objs_swirl_ring_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if (--task->BStimer == 0) {
        tsk_kill_self_and_children();
        return;
    }

    task->BSswirl_spin -= 0.25;
    obj->ry = obj->ry + task->BSswirl_spin;

    if (obj->sx < task->BSswirl_size) {
        obj->sx += task->BSswirl_size / 60.0;
        obj->sz += task->BSswirl_size / 60.0;
    }

    task->BSswirl_alpha -= 128.0 / 60;
    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xFF, task->BSswirl_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

Task *taisanba_objs_eye_create(Task *task)
{
    Task *header;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *eye;
    ObjSolid *model;
    float x;
    float y;
    float z;

    x = head->sx * 0;
    y = head->sy * 430.0f;
    z = head->sz * 160.0f;
    okutani_rotate_xyz(head->rx, head->ry, head->rz, &x, &y, &z);
    x += head->tx;
    y += head->ty;
    z += head->tz;

    eye = tsk_create_model_last(taisanba_objs_eye_shoot, ANIME_MODEL(g_taisanba_dl_F5A0),
                                g_impact_atk_decal_dl, x, y, z, head->rx, head->ry, head->rz,
                                head->sx, head->sy, head->sz, WAVE_TAISANBA, 0);
    if (eye != NULL) {
        header = eye;
        model = (ObjSolid *)header->obj_head;
        eye->BSeye_trips = 0;
        model->header.pri = 5;

        if (model->tx < 0.0f) {
            header->hit_kind = HIT_KIND_IMPACT_PUNCH;
        } else {
            header->hit_kind = HIT_KIND_IMPACT_KICK;
        }

        eye->BSpart_id = 0x5B;
        header->hit_flags = HIT_FLAG_ATK;
        header->hit_ref = -1;
        header->atk_radius = 60;
        header->atk_offset_y = 0;
        header->atk_offset_z = 0;
    }
}

void taisanba_objs_eye_shoot(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind != TAISANBA_ATK_EYE) {
        tsk_kill_self_and_children();
    } else {
        task->BStimer = 16;
        okutani_set_vel_to(6.0f, 0.0f, 0.0f, 0.0f, task);
        tsk_chg(taisanba_objs_eye_fly);
        SdSet2(0x22E);
    }
}

void taisanba_objs_eye_fly(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind != TAISANBA_ATK_EYE) {
        tsk_kill_self_and_children();
        return;
    }

    boss3d_util_move(task);

    if (--task->BStimer == 0) {
        task->BSvx *= -1.0f;
        task->BSvy *= -1.0f;
        task->BSvz *= -1.0f;
    }

    if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task
        && state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
        task->hit_flags = 0;
        SdSet2(0x24A);
    }

    boss3d_util_clear_hit_2(task);

    if (task->BStimer == -16) {
        task->BStimer = 10;
        tsk_chg(taisanba_objs_eye_return);
    }
}

void taisanba_objs_eye_return(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind != TAISANBA_ATK_EYE) {
        tsk_kill_self_and_children();
    } else if (--task->BStimer == 0) {
        if (++task->BSeye_trips != 2) {
            boss3d_util_clear_hit_2(task);
            tsk_chg(taisanba_objs_eye_shoot);
        } else {
            task->BStimer = 20;
            tsk_chg(taisanba_objs_eye_end);
        }
    }
}

void taisanba_objs_eye_end(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->BOSS_MAIN->BStaisanba_atk_kind != TAISANBA_ATK_EYE) {
        tsk_kill_self_and_children();
    } else if (--task->BStimer == 0) {
        task->BSpart_id = 0;
        tsk_kill_self_and_children();
    }
}

void taisanba_objs_intro_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    Boss3dStage *stage = &boss3D_all_work->stage;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 119;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 119;

    camera->at.x = -30.0f;
    camera->at.y = -10.0f;
    camera->at.z = -400.0f;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = -200.0f;

    stage->y = 390.0f;
    SdSet2(0x60);
    (tsk_create_last(taisanba_objs_intro_init, 0))->BSbuf00I = 0;
}

void taisanba_objs_intro_init(Task *task, ObjSolid *obj)
{
    Boss3dStage *stage = &boss3D_all_work->stage;

    stage->y = 390.0f;

    if (++task->BSintro_frames == 2) {
        tsk_chg(taisanba_objs_intro_main);
    }
}

void taisanba_objs_intro_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if ((warp_is_same_stage() && g_sys->stage_group == STAGE_GROUP_BOSS3D)
        || g_sys->demo_mode == DEMO_MODE_STAFF_ROLL) {
        SdSet2(0x28);
        tsk_chg(taisanba_objs_intro_skip);
    } else {
        camera->at.x += 0.5;

        if (boss3d_util_letterbox_to(1.0f, 54, 184)) {
            if (--task->BStimer == 0) {
                tsk_chg(taisanba_objs_intro_pan);
            }
        } else {
            task->BStimer = 40;
        }
    }
}

void taisanba_objs_intro_pan(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    camera->at.x += 0.5;

    if (camera->at.x == 135.0) {
        SdSet2(0x27F);
    }
    if (camera->at.x >= 150.0f) {
        boss3D_all_work->demo_phase = 1;
    }

    if (camera->at.x >= boss_model->tx) {
#ifdef EUROPE
        task->BStimer = 110;
#else
        task->BStimer = 200;
#endif
        tsk_chg(taisanba_objs_intro_follow);
    }
}

void taisanba_objs_intro_follow(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    camera->at.x = model->tx;
    if (camera->at.x <= -300.0f) {
        camera->at.x = -300.0f;

        if (--task->BStimer == 0) {
            boss3D_all_work->demo_phase = 2;
            tsk_chg(taisanba_objs_intro_cut);
        }
    }
}

void taisanba_objs_intro_cut(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    AnimeCamera *camera = &boss3D_all_work->view;

    state->y = 0.0f;
    camera->at.x = 0.0f;
    camera->eye.x = 0.0f;
    camera->at.y = -10.0f;
    camera->at.z = -472.0f;
    camera->eye.y = -18.0f;
    camera->eye.z = -400.0f;

    tsk_chg(taisanba_objs_intro_dolly);
    SdSet2(0x27);
}

void taisanba_objs_intro_dolly(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    camera->eye.x += 0.3;

    if (camera->eye.x >= 30.0) {
        boss3D_all_work->demo_phase = 3;
        tsk_chg(taisanba_objs_intro_tilt);
    }
}

void taisanba_objs_intro_tilt(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    unsigned char done = 0;

    if (boss3D_all_work->demo_phase == 4) {
        camera->eye.y += 0.2;

        if (camera->eye.y >= 0.0) {
            camera->eye.y = 0.0f;
            done = 1;
        }

        camera->at.y += 0.8;

        if (camera->at.y >= 30.0) {
            camera->at.y = 30.0f;
            done++;
        }
    }

    if (done == 2) {
        tsk_chg(taisanba_objs_intro_turn);
    }
}

void taisanba_objs_intro_turn(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    camera->eye.x -= 0.6;

    if (camera->eye.x <= -80.0f) {
        camera->eye.x = -80.0f;
        boss3D_all_work->demo_phase = 5;
        task->BStimer = 160;
        task->BStimer2 = 50;
        tsk_chg(taisanba_objs_intro_end);
    }
}

void taisanba_objs_intro_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (--task->BStimer < 80 && task->BStimer2 != 0) {
        task->BStimer2--;
        boss3d_battle_fill_set(0xFF, 0xFF, 0xFF, task->BStimer2 * 3, 4);
    }

    if (task->BStimer <= 0) {
        boss3d_util_cam_at_to(0.5f, 0.0f, 0.0f, camera->at.z);

        if (boss3d_util_cam_eye_to(5.0f, 0.0f, 0.0f, 0.0f)
            && boss3d_util_letterbox_to(2.0f, 14, 224)) {
            boss3D_all_work->demo_phase = 0;
            boss3D_all_work->in_demo = 0;
            boss3D_all_work->lights_set = 0;
            g_taisanba_work->bubbles_off = 0;
            tsk_chg_for(boss3D_all_work->BOSS_MAIN, taisanba_fight_start);
            tsk_kill_self_and_children();
        }
    }
}

void taisanba_objs_intro_skip(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    ObjSolid *boss_model;
    AnimeCamera *camera = &boss3D_all_work->view;

    state->y = 0.0f;
    camera->eye.z = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.x = 0.0f;
    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->at.z = -100.0f;

    boss3D_all_work->letterbox_x0 = 10;
    boss3D_all_work->letterbox_x1 = 310;
    boss3D_all_work->letterbox_y0 = 14;
    boss3D_all_work->letterbox_y1 = 224;

    scenario_stop();
    window_clear_all();
    boss3D_all_work->demo_phase = 0;
    boss3D_all_work->in_demo = 0;
    boss3D_all_work->lights_set = 0;

    g_taisanba_work->bubbles_off = 0;
    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    tsk_chg_for(boss3D_all_work->BOSS_MAIN, taisanba_fight_start);

    boss_model->rx = 0;
    boss_model->ry = 0;
    boss_model->rz = 0;
    boss_model->ty = -88.0f;
    boss_model->tx = 0.0f;
    boss_model->tz = -500.0f;
    tsk_kill_self_and_children();
}

void taisanba_objs_defeat_demo_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 54;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 184;

    camera->at.x = boss_model->tx;
    camera->at.y = boss_model->ty + 70.0f;
    camera->at.z = boss_model->tz;
    camera->fovy = 0x1380;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;

    tsk_kill_with_children(boss3D_all_work->bubble_task);
    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(taisanba_objs_defeat_cam_init, 0);

    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, taisanba_defeat_start);
    SdSet2(SD_FADE_OUT);
}

void taisanba_objs_defeat_cam_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    camera->at.x = boss_model->tx;
    camera->at.y = boss_model->ty + 70.0f;
    camera->at.z = boss_model->tz;

    if (boss3D_all_work->demo_phase != 0) {
        camera->at.x = 0.0f;
        camera->at.y = -42.0f;
        camera->at.z = -500.0f;
        camera->eye.x = 75.0f;
        camera->eye.y = -70.0f;
        camera->eye.z = -370.0f;

        SdSet2(0x4D);
        tsk_chg(taisanba_objs_defeat_cam_start);
    }
}

void taisanba_objs_defeat_cam_start(Task *task, ObjSolid *obj)
{
    int angle = 0xAB;
    AnimeCamera *camera = &boss3D_all_work->view;
    float x;
    float z;

    task->BSdefeat_cam_angle = angle;
    task->BSdefeat_smoke_frame = 0;
    task->BSdefeat_cam_radius = 150.0f;

    okutani_polar_to_xy(150.0f, angle, &x, &z);
    camera->eye.x = x;
    camera->eye.z = -500.0f + z;

#ifdef EUROPE
    task->BStimer = 50;
#else
    task->BStimer = 100;
#endif
    task->BSboss_toss_count = 0;
    task->BSboss_dodge_count = 0;
    tsk_chg(taisanba_objs_defeat_cam_turn);
}

void taisanba_objs_defeat_cam_turn(Task *header, ObjSolid *nodes)
{
    Task *task = header;
    AnimeCamera *camera = &boss3D_all_work->view;
    float x;
    float z;

    if (--task->BStimer <= 0) {
        if (++task->BSdefeat_cam_angle < 0x156) {
            task->BSdefeat_cam_radius += 0.0f;
        }

        okutani_polar_to_xy(task->BSdefeat_cam_radius, task->BSdefeat_cam_angle, &x, &z);
        camera->eye.x = x;
        camera->eye.z = -500.0f + z;

        if (task->BSdefeat_cam_angle == 0x155) {
#ifdef EUROPE
            task->BStimer = 20;
#else
            task->BStimer = 40;
#endif
            task->BSdefeat_cam_eye_z = camera->eye.z;
            task->BSdefeat_cam_at_x = camera->at.x;
            PRINTF(("bcw[MAIN_CAMERA_NO].posz = D->BSbuf00_fl = %f \n", camera->eye.z));
            PRINTF(("bcw[MAIN_CAMERA_NO].intx = D->BSbuf01_fl = %f \n", camera->at.x));
            tsk_chg(taisanba_objs_defeat_cam_back);
        }
    }

    kashiwagi_defeat_smoke(task);
}

void taisanba_objs_defeat_cam_back(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    kashiwagi_defeat_smoke(task);

    if (--task->BStimer <= 0) {
        task->BSdefeat_cam_eye_z += 70.0 / 80;

        if (-300.0f <= task->BSdefeat_cam_eye_z) {
            task->BSdefeat_cam_eye_z = -300.0f;
        }

        camera->eye.z = task->BSdefeat_cam_eye_z;
        task->BSdefeat_cam_at_x += 50.0 / 80;

        if (50.0f <= task->BSdefeat_cam_at_x) {
            task->BSdefeat_cam_at_x = 50.0f;
        }

        camera->at.x = task->BSdefeat_cam_at_x;
    }

    if (task->BStimer == -85) {
        taisanba_objs_defeat_fist_create(boss3D_all_work->BOSS_MAIN);
        tsk_chg(taisanba_objs_defeat_cam_crash);
    }
}

void taisanba_objs_defeat_cam_crash(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    kashiwagi_defeat_smoke(task);

    if (boss3D_all_work->demo_phase == 3) {
        SdSet2(0x10A);
        vpak_set_duration(0, 1000);
        vpak_action(0, VPAK_START, -1);
        g_taisanba_work->bubbles_off = 1;
        task->BSdefeat_cam_effect =
            impact_atk_swell_create(3, boss_model->tx, -90.0f, boss_model->tz + 75.0f)->obj_head;
        task->BSdefeat_cam_white = 0.0f;
        tsk_chg(taisanba_objs_defeat_cam_flash);
    }
}

void taisanba_objs_defeat_cam_flash(Task *task, ObjSolid *obj)
{
    ObjSolid *effect = (ObjSolid *)task->BSdefeat_cam_effect;

    task->BSdefeat_cam_white += 4.0f;
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }
    if (effect->sx >= 1.0) {
        tsk_chg(taisanba_objs_defeat_cam_white);
    }
}

void taisanba_objs_defeat_cam_white(Task *task, ObjSolid *obj)
{
    task->BSdefeat_cam_white += 4.0f;
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }
    if (task->BSdefeat_cam_white > 550.0f) {
        tsk_chg(taisanba_objs_defeat_cam_end);
    }
}

void taisanba_objs_defeat_cam_end(Task *task, ObjSolid *obj)
{
    boss3d_battle_fill_set(0, 0, 0, 0, 10);
    SdSet2(0x4C);
    boss3d_battle_win_demo_start();
    tsk_kill_self_and_children();
}

void taisanba_objs_defeat_fist_create(Task *task)
{
    Task *header;
    Task *end;

    end = tsk_create_model_last(taisanba_objs_defeat_fist_dive,
                                (unsigned int)g_boss3d_uni_anim_B4 + ANIME_KIND_ANIME,
                                g_impact_atk_fist_dl, 0.0f, -50.0f, -280.0f, 0, 0x200, 0, 0.27f,
                                0.27f, 0.2f, WAVE_BOSS3D_UNI, 0);
    if (end != NULL) {
        header = end;
        boss3d_util_task_anim_set(header, &g_taisanba_objs_defeat_fist_anim);
        end->BSdefeat_fist_z = 340.0f;
    }
}

void taisanba_objs_defeat_fist_dive(Task *task, ObjSolid *obj)
{
    obj->tz -= 1.0f;

    if (obj->tz < -300.0f) {
        obj->tz = -300.0f;
    }

    if (boss3d_util_anim_play(obj, 20.0f) == 0.0f && obj->tz <= -300.0f) {
        SdSet2(0x245);
        impact_atk_hit_mark_create(task, obj->tx, obj->ty, -480.0f, 0.25f);
        boss3D_all_work->demo_phase = 2;
        task->BStimer = 40;
        tsk_chg(taisanba_objs_defeat_fist_sink);
    }

    task->BSdefeat_fist_z += 6.5;
    impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_BUBBLE_2, 1.0f, 0.8f, obj->tx,
                                     obj->ty, -task->BSdefeat_fist_z, 20.0f, 20.0f, 20.0f);
}

void taisanba_objs_defeat_fist_sink(Task *task, ObjSolid *obj)
{
    if (--task->BStimer < 0) {
        boss3d_util_anim_play(obj, -100.0f);
        task->BSdefeat_fist_z -= 1.1;

        if ((boss3D_all_work->frame & 0xF) == 0) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_BUBBLE_2, 0.5f, 0.2f, obj->tx,
                                             obj->ty, task->BSdefeat_fist_z, 20.0f, 20.0f, 40.0f);
        }
    } else if ((boss3D_all_work->frame & 7) == 0) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_BUBBLE_2, 1.0f, 0.8f, obj->tx,
                                         obj->ty, -470.0f, 20.0f, 20.0f, 20.0f);
    }
}

void taisanba_objs_victory_demo_start(void)
{
    Boss3d *work = boss3D_all_work;

    boss3D_all_work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 0;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 14;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 224;

    SdSet2(0x113);
    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(taisanba_objs_victory_cam_main, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, taisanba_victory_start);
}

void taisanba_objs_victory_cam_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    int settled;

    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;
    settled = boss3d_util_cam_at_to(1.0f, 0.0f, 0.0f, camera->at.z);

    if (camera->fovy < 0x1380) {
        camera->fovy += 10;

        if (camera->fovy >= 0x1380) {
            camera->fovy = 0x1380;
        }
    }

    if (camera->fovy > 0x1380) {
        camera->fovy -= 10;

        if (camera->fovy <= 0x1380) {
            camera->fovy = 0x1380;
        }
    }

    if (settled && camera->fovy == 0x1380) {
        boss3D_all_work->demo_phase = 1;
        task->BStimer = 300;
        task->BSvictory_cam_alpha = 0.0f;
        tsk_chg(taisanba_objs_victory_cam_wait);
    }
}

void taisanba_objs_victory_cam_wait(Task *task, ObjSolid *obj)
{
    if (task->BStimer == 0) {
        SdSet2(0x108);
        SdSet2(SD_FADE_OUT_FAST);
        boss3D_all_work->demo_phase = 2;
    }

    if (--task->BStimer < 0) {
        task->BSvictory_cam_alpha += 2.0f;
        boss3d_battle_fill_set(
            0xFF, 0xFF, 0xFF,
            (task->BSvictory_cam_alpha >= 255.0f) ? 255.0f : task->BSvictory_cam_alpha, 11);

        if (task->BSvictory_cam_alpha > 350.0f) {
            tsk_chg(taisanba_objs_victory_cam_end);
        }
    }
}

void taisanba_objs_victory_cam_end(Task *task, ObjSolid *obj)
{
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF, 0xFF, 11);

    if (boss3d_util_letterbox_to(2.0f, 0x8B, 0x63)) {
        vpak_set_duration(0, 1);
        vpak_action(0, VPAK_STOP, 0);
        SdSet2(SD_ALL_OFF);

        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            boss3d_util_add_bonus();
            warp_retry_or_game_over();
        } else {
            warp_to_options();
        }

        tsk_chg(taisanba_objs_nop);
    }
}

void taisanba_objs_nop(Task *task, ObjSolid *obj) {}

Task *taisanba_objs_bubble_create(Task *task)
{
    float x = 0.0f;
    float y = -20.0f;
    float z = -60.0f;
    float vel_x;
    float scale;

    okutani_rotate_xyz(0, okutani_rand(0x100) - 0x80, 0, &x, &y, &z);
    scale = (okutani_rand(20) + 10.0) / 100.0;
    vel_x = okutani_rand_bool() ? 0.1 : -0.1;
    return impact_atk_bubble_create(task, scale, x, y, z, vel_x, 0.0f, 0.0f);
}

void taisanba_objs_bubbles_for(int frames)
{
    Task *task = boss3D_all_work->bubble_task;

    if (task != NULL) {
        task->BStimer2 = frames;
    }
}

void taisanba_objs_bubbles_main(Task *task, ObjSolid *obj)
{
    Task *bubble;

    if (taisanba_is_underwater()) {
        if (--task->BStimer < 0) {
            task->BStimer = 20;
            taisanba_objs_bubble_create(task);
        }

        if (task->BStimer2 != 0) {
            task->BStimer2--;
            bubble = taisanba_objs_bubble_create(task);

            g_taisanba_work->bubble_wait--;
            if (g_taisanba_work->bubble_wait < 0 && bubble != NULL
                && g_taisanba_work->bubbles_off == 0) {
                taisanba_bubble_sd(bubble);
                g_taisanba_work->bubble_wait = okutani_rand(400) / 100 + 2;
            }
        }
    }
}
