/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/momo_objs.h"
#include "boss3d/balberra.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "boss3d/kashiwagi.h"
#include "boss3d/momo.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/warp.h"
#include "sys/window.h"
#include "waves/enums.h"
#include "gfx/impact/impact.h"
#include "gfx/kirakira/kirakira.h"
#include "gfx/momo/momo.h"
#include "gfx/momo_ef/momo_ef.h"

// clang-format off

// <<<<< data >>>>>
MomoObjsGlowStyle g_momo_objs_glow_styles[2] = {
    { 10.0f, 6.0f, { 255, 255, 255 }, { 128, 128, 255 }, 192, { 0 } },
    { 4.0f, 3.0f, { 255, 255, 255 }, { 128, 128, 255 }, 192, { 0 } },
};

MomoObjsGlowStyle g_momo_objs_spark_styles[2] = {
    { 15.0f, 0.1f, { 128, 255, 128 }, { 255, 255, 255 }, 192, { 0 } },
    { 3.0f, 2.0f, { 160, 160, 255 }, { 255, 255, 255 }, 224, { 0 } },
};

MomoObjsSmallPeachStart g_momo_objs_small_peach_starts[6] = {
    { { 0.0f, 9.24f, 3.83f }, 30.0f },
    { { 0.0f, 7.07f, 7.07f }, 30.0f },
    { { 0.0f, 3.83f, 9.24f }, 30.0f },
    { { 0.0f, -3.83f, 9.24f }, 30.0f },
    { { 0.0f, -7.07f, 7.07f }, 30.0f },
    { { 0.0f, -9.24f, 3.83f }, 30.0f },
};

Boss3dModelAnim g_momo_objs_impact_anim = { (unsigned int)g_impact_anim_42A0 + ANIME_KIND_ANIME, 11, WAVE_IMPACT };

Boss3dModelAnim g_momo_objs_impact_turn_anim = {
    (unsigned int)g_impact_anim_48F0 + ANIME_KIND_ANIME, 14, WAVE_IMPACT,
};
// clang-format on

Task *momo_objs_engine_glow_create(Task *task, float x, float y, float z, unsigned char kind)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *glow;
    ObjSolid *model;
    float offset_x = head->sx * x;
    float offset_y = head->sy * y;
    float offset_z = head->sz * z;
    Gfx *list;

    glow = tsk_create_model_last_from(
        task, momo_objs_engine_glow_main, ANIME_MODEL(g_momo_dl_19430), g_impact_atk_aura_dl, 0.0f,
        0.0f, 0.0f, 0x8000, 0x8000, 0x8000, 0.0f, 0.0f, 0.0f, WAVE_MOMO, 0);
    if (glow != NULL) {
        glow->BStimer = 0;
        glow->BSglow_owner = task;
        glow->BSglow_head = head;
        glow->BSglow_kind = kind;
        glow->BSglow_x = offset_x;
        glow->BSglow_y = offset_y;
        glow->BSglow_z = offset_z;

        model = (ObjSolid *)glow->obj_head;
        glow->BSglow_alpha = g_momo_objs_glow_styles[kind].alpha;
        glow->BSglow_size = g_momo_objs_glow_styles[kind].size;
        glow->BSglow_base = g_momo_objs_glow_styles[kind].growth;

        list = okutani_set_prim_env_color(
            glow, g_impact_atk_aura_dl, g_momo_objs_glow_styles[kind].prim[0],
            g_momo_objs_glow_styles[kind].prim[1], g_momo_objs_glow_styles[kind].prim[2], 0xFF,
            g_momo_objs_glow_styles[kind].env[0], g_momo_objs_glow_styles[kind].env[1],
            g_momo_objs_glow_styles[kind].env[2], glow->BSglow_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->tx = glow->BSglow_x;
        model->ty = glow->BSglow_y;
        model->tz = glow->BSglow_z;
        okutani_rotate_xyz(head->rx, head->ry, head->rz, &model->tx, &model->ty, &model->tz);

        model->tx += head->tx;
        model->ty += head->ty;
        model->tz += head->tz;
        model->sx = glow->BSglow_size;
        model->sy = glow->BSglow_size;
        model->sz = glow->BSglow_size;
        model->header.pri = 6;
    }

    return glow;
}

void momo_objs_engine_glow_main(Task *task, ObjSolid *obj)
{
    float step;
    ObjSolid *head;
    float grow;

    if (task->BSglow_owner == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    head = (ObjSolid *)task->BSglow_owner->obj_head;
    if (head == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    task->BStimer++;
    step = ABS_DIFF(task->BSglow_size, task->BSglow_base) / 7.0f;
    grow = (task->BStimer & 7) * step;
    obj->sx = task->BSglow_base + grow;
    obj->sy = task->BSglow_base + grow;
    obj->sz = task->BSglow_base + grow;
    obj->tx = task->BSglow_x;
    obj->ty = task->BSglow_y;
    obj->tz = task->BSglow_z;
    okutani_rotate_xyz(head->rx, head->ry, head->rz, &obj->tx, &obj->ty, &obj->tz);

    obj->tx += head->tx;
    obj->ty += head->ty;
    obj->tz += head->tz;
}

int momo_objs_charged_fire_create(Task *task, float x, float y, float z, unsigned char kind)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *glow;
    ObjSolid *model;
    float offset_x = head->sx * x;
    float offset_y = head->sy * y;
    float offset_z = head->sz * z;
    Gfx *list;

    glow = tsk_create_model_last_from(
        task, momo_objs_charged_fire_charge, ANIME_MODEL(g_momo_dl_19430), g_impact_atk_aura_dl,
        0.0f, 0.0f, 0.0f, 0x8000, 0x8000, 0x8000, 0.0f, 0.0f, 0.0f, WAVE_MOMO, 0);
    if (glow != NULL) {
        glow->BStimer = 0;
        glow->BSglow_owner = task;
        glow->BSglow_head = head;
        glow->BSglow_kind = kind;
        glow->BSglow_x = offset_x;
        glow->BSglow_y = offset_y;
        glow->BSglow_z = offset_z;

        model = (ObjSolid *)glow->obj_head;
        glow->BSglow_alpha = g_momo_objs_spark_styles[kind].alpha;
        glow->BScharged_fire_max = g_momo_objs_spark_styles[kind].size;
        glow->BScharged_fire_grow = g_momo_objs_spark_styles[kind].growth;

        list = okutani_set_prim_env_color(
            glow, g_impact_atk_aura_dl, g_momo_objs_spark_styles[kind].prim[0],
            g_momo_objs_spark_styles[kind].prim[1], g_momo_objs_spark_styles[kind].prim[2], 0xFF,
            g_momo_objs_spark_styles[kind].env[0], g_momo_objs_spark_styles[kind].env[1],
            g_momo_objs_spark_styles[kind].env[2], glow->BSglow_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->tx = glow->BSglow_x;
        model->ty = glow->BSglow_y;
        model->tz = glow->BSglow_z;
        okutani_rotate_xyz(head->rx, head->ry, head->rz, &model->tx, &model->ty, &model->tz);

        model->tx += head->tx;
        model->ty += head->ty;
        model->tz += head->tz;
        model->header.pri = 6;
    }
}

void momo_objs_charged_fire_charge(Task *task, ObjSolid *obj)
{
    Task *owner = task->BSglow_owner;
    ObjSolid *head = (ObjSolid *)owner->obj_head;
    unsigned int fire = boss_03_all_work->boss_03_MOMO_TAME_FIRE;
    float x;
    float y;
    float z;
    ObjSolid *model = obj;

    task->BStimer++;
    model->sx += task->BScharged_fire_grow;
    model->sy += task->BScharged_fire_grow;
    model->sz += task->BScharged_fire_grow;

    if (task->BScharged_fire_max <= model->sx) {
        sd_location_play_solid(0x236, &boss3D_all_work->view, model);
        okutani_set_vel(8.0f, head->rx, head->ry, task);
        okutani_set_prim_env_color(task, g_impact_atk_aura_dl, 0x40, 0xFF, 0x40, 0xFF, 0xFF, 0xFF,
                                   0xFF, 0xFF);

        task->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        task->hit_ref = -1;
        task->hit_kind = HIT_KIND_IMPACT_NGA_HOU;
        task->atk_radius = 3;
        task->atk_offset_y = 0;
        task->atk_offset_z = 0;
        task->width = 3;
        task->height = 6;
        task->offset_y = -3;
        tsk_chg(momo_objs_charged_fire_fly);
    }

    if (head == NULL || boss_03_all_work->boss_03_MOMO_TAME_FIRE == 0) {
        tsk_kill_self_and_children();
        return;
    }

    PRINTF(("boss_03_all_work->boss_03_MOMO_TAME_FIRE = %08x\n", fire));
    model->tx = task->BSglow_x;
    model->ty = task->BSglow_y;
    model->tz = task->BSglow_z;
    okutani_rotate_xyz(head->rx, head->ry, head->rz, &model->tx, &model->ty, &model->tz);

    model->tx += head->tx;
    model->ty += head->ty;
    model->tz += head->tz;

    if ((task->BStimer & 3) == 0) {
        x = head->tx;
        y = model->ty;
        z = head->tz;
        okutani_calc_vel_to(150.0f, model->tx, model->ty, model->tz, &x, &y, &z);
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SPARK_GATHER, 3.0f, 1.0f,
                                         model->tx + x, model->ty + y, model->tz + z, 200.0f,
                                         200.0f, 10.0f);
    }
}

void momo_objs_charged_fire_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (obj->tz >= 0.0f) {
        tsk_kill_self_and_children();
    }

    if (boss3d_util_get_hit_2(task) != NULL || boss3d_util_get_boss_dmg(task) != 0) {
        sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
        boss3d_battle_add_gauge(10);
        momo_objs_spark_create(task, 3.0f);
        momo_objs_spark_create(task, 3.0f);
        momo_objs_spark_create(task, 3.0f);
        momo_objs_spark_create(task, 3.0f);
        tsk_chg(momo_objs_charged_fire_burst);
    }
}

void momo_objs_charged_fire_burst(Task *task, ObjSolid *obj)
{
    Gfx *list;

    if ((++task->BStimer & 3) == 0) {
        momo_objs_spark_create(task, 3.0f);
    }

    task->BSglow_alpha -= 10;

    if (task->BSglow_alpha == 0) {
        task->BSglow_alpha = 0;
    }

    list = okutani_set_prim_env_color(
        task, g_impact_atk_aura_dl, g_momo_objs_spark_styles[0].prim[0],
        g_momo_objs_spark_styles[0].prim[1], g_momo_objs_spark_styles[0].prim[2], 0xFF,
        g_momo_objs_spark_styles[0].env[0], g_momo_objs_spark_styles[0].env[1],
        g_momo_objs_spark_styles[0].env[2], task->BSglow_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    obj->sx -= task->BScharged_fire_grow * 5.0f;
    obj->sy -= task->BScharged_fire_grow * 5.0f;
    obj->sz -= task->BScharged_fire_grow * 5.0f;

    if (obj->sx <= 0.0f) {
        tsk_kill_self();
    }
}

int momo_objs_spark_gather_create(Task *task, float scale, float x, float y, float z)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *spark;
    ObjSolid *model;
    Gfx *list;

    spark = tsk_create_model_last_from(task, momo_objs_spark_main, ANIME_MODEL(g_kirakira_dl_170),
                                       g_impact_atk_aura_dl, x, y, z, 0x8000, 0x8000, 0x8000, scale,
                                       scale, scale, WAVE_KIRAKIRA, 0);
    if (spark != NULL) {
        spark->BStimer = 20;
        spark->BSspark_owner = task;
        spark->BSspark_head = head;

        model = (ObjSolid *)spark->obj_head;
        list = okutani_set_prim_env_color(
            spark, g_impact_atk_aura_dl, g_momo_objs_spark_styles[1].prim[0],
            g_momo_objs_spark_styles[1].prim[1], g_momo_objs_spark_styles[1].prim[2], 0xFF,
            g_momo_objs_spark_styles[1].env[0], g_momo_objs_spark_styles[1].env[1],
            g_momo_objs_spark_styles[1].env[2], g_momo_objs_spark_styles[1].alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->header.pri = 6;
        okutani_set_vel_to(okutani_task_dist(task, spark) / 20.0f, head->tx, head->ty, head->tz,
                           spark);
    }
}

int momo_objs_spark_create(Task *task, float scale)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *spark;
    ObjSolid *model;
    Gfx *list;

    spark = tsk_create_model_last_from(task, momo_objs_spark_main, ANIME_MODEL(g_momo_dl_19430),
                                       g_impact_atk_aura_dl, head->tx, head->ty, head->tz, 0x8000,
                                       0x8000, 0x8000, scale, scale, scale, WAVE_MOMO, 0);
    if (spark != NULL) {
        spark->BStimer = 20;
        model = (ObjSolid *)spark->obj_head;
        list = okutani_set_prim_env_color(
            spark, g_impact_atk_aura_dl, g_momo_objs_spark_styles[0].prim[0],
            g_momo_objs_spark_styles[0].prim[1], g_momo_objs_spark_styles[0].prim[2], 0xFF,
            g_momo_objs_spark_styles[0].env[0], g_momo_objs_spark_styles[0].env[1],
            g_momo_objs_spark_styles[0].env[2], 0xFF);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->header.pri = 6;
        okutani_polar_to_xy(10.0f, okutani_rand(0x400), &spark->BSvx, &spark->BSvy);
    }
}

void momo_objs_spark_main(Task *task, ObjSolid *obj)
{
    if (boss3d_util_knock_back_main(task)) {
        tsk_kill_self_and_children();
    }
}

Task *momo_objs_small_peach_create(Task *task, float x, float y, float z, unsigned char index)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *piece;
    ObjSolid *model;

    piece = tsk_create_model_last_from(
        task, momo_objs_small_peach_fly, ANIME_MODEL(g_momo_dl_19010), g_impact_atk_fog_dl, 0.0f,
        0.0f, 0.0f, 0, 0, 0, head->sx / 3, head->sy / 3, head->sz / 3, WAVE_MOMO, 0);
    if (piece != NULL) {
        model = (ObjSolid *)piece->obj_head;
        piece->BStimer = g_momo_objs_small_peach_starts[index].timer;
        piece->BStimer2 = 100;
        piece->BSsmall_peach_number = index + 1;
        piece->BSsmall_peach_wait = 10;
        piece->BSvx = g_momo_objs_small_peach_starts[index].velocity.x;
        piece->BSvy = g_momo_objs_small_peach_starts[index].velocity.y;
        piece->BSvz = g_momo_objs_small_peach_starts[index].velocity.z;
        okutani_rotate_xyz(head->rx, head->ry, head->rz, &piece->BSvx, &piece->BSvy, &piece->BSvz);

        piece->hit_flags = HIT_FLAG_HITTABLE;
        piece->width = 120;
        piece->height = 220;
        piece->offset_y = 0;

        model->tx = head->sx * x;
        model->ty = head->sy * y;
        model->tz = head->sz * z;
        okutani_rotate_xyz(head->rx, head->ry, head->rz, &model->tx, &model->ty, &model->tz);

        model->tx += head->tx;
        model->ty += head->ty;
        model->tz += head->tz;
        model->header.pri = 5;
        momo_objs_engine_glow_create(piece, 0.0f, 100.0f, -100.0f, 1);
    }

    return piece;
}

void momo_objs_small_peach_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (--task->BStimer == 0) {
        okutani_rand(100);
        task->BStimer = 100;
        tsk_chg(momo_objs_small_peach_wander);
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_wander(Task *task, ObjSolid *obj)
{
    boss3d_util_wander_x(task, -150.0f, 150.0f, 0.2f, 2.0f);
    boss3d_util_wander_y(task, -40.0f, 10.0f, 0.2f, 2.0f);
    boss3d_util_wander_z(task, -210.0f, -180.0f, 0.1f, 4.0f);
    okutani_turn_solid_to(task->BSvx, task->BSvy, task->BSvz, obj);

    if (--task->BStimer < 0 && -200.0f < obj->tz) {
        tsk_chg(momo_objs_small_peach_shoot);
    }

    if (boss_03_all_work->small_peach_mode == 2) {
        tsk_chg(momo_objs_small_peach_gather);
        task->BSsmall_peach_wait = task->BSsmall_peach_number * 30;
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_shoot(Task *task, ObjSolid *obj)
{
    if (boss3d_util_turn_to_center(task, obj->sy * 100.0f, 10)) {
        MARBLE_set_sub(task, okutani_rand(40) / 10 + 18);
        task->BStimer = okutani_rand(100) + 80;
        task->BStimer2 = 150;
        tsk_chg(momo_objs_small_peach_wait);
    }

    if (boss_03_all_work->small_peach_mode == 2) {
        tsk_chg(momo_objs_small_peach_gather);
        task->BSsmall_peach_wait = task->BSsmall_peach_number * 30;
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_wait(Task *task, ObjSolid *obj)
{
    if (--task->BStimer == 0) {
        task->BStimer = okutani_rand(40) + 80;
        tsk_chg(momo_objs_small_peach_wander);
    }

    if (boss_03_all_work->small_peach_mode == 2) {
        tsk_chg(momo_objs_small_peach_gather);
        task->BSsmall_peach_wait = task->BSsmall_peach_number * 30;
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_gather(Task *task, ObjSolid *obj)
{
    boss3d_util_wander_x(task, -400.0f, 400.0f, 0.2f, 4.0f);
    boss3d_util_wander_y(task, -100.0f, 100.0f, 0.2f, 4.0f);
    boss3d_util_wander_z(task, -800.0f, -500.0f, 0.1f, 2.0f);
    okutani_turn_solid_to(task->BSvx, task->BSvy, task->BSvz, obj);

    if (--task->BSsmall_peach_wait == 0) {
        tsk_chg(momo_objs_small_peach_orbit_start);
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_orbit_start(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    task->BSsmall_peach_radius =
        okutani_dist(boss_model->tx, 0.0f, boss_model->tz, obj->tx, 0.0f, obj->tz);
    task->BSsmall_peach_angle = okutani_angle_to(obj->tx, obj->tz, boss_model->tx, boss_model->tz);
    tsk_chg(momo_objs_small_peach_orbit);
}

void momo_objs_small_peach_orbit(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    boss3d_util_turn_rx(task, 0, 2);
    boss3d_util_turn_ry(task, 0, 2);

    if (boss_03_all_work->small_peach_mode == 1) {
        task->BSsmall_peach_angle = (task->BSsmall_peach_angle + 10) & 0x3FF;
    } else {
        task->BSsmall_peach_angle = (task->BSsmall_peach_angle + 3) & 0x3FF;
    }

    if (task->BSsmall_peach_radius > 550.0f * boss_model->sx) {
        task->BSsmall_peach_radius -= 2.0;
    }
    if (task->BSsmall_peach_radius < 540.0f * boss_model->sx) {
        task->BSsmall_peach_radius += 2.0;
    }

    okutani_polar_to_xy(task->BSsmall_peach_radius, task->BSsmall_peach_angle, &obj->tx, &obj->tz);
    obj->tx += boss_model->tx;
    obj->tz += boss_model->tz;
    boss3d_util_wander_y(task, boss_model->ty + 100.0f * boss_model->sy,
                         boss_model->ty + 350.0f * boss_model->sy, 0.1f, 3.0f);

    if (boss_03_all_work->small_peach_mode == 1 && task->BSsmall_peach_angle >= 0x80
        && task->BSsmall_peach_angle <= 0x180) {
        task->BStimer = okutani_rand(100) + 80;
        tsk_chg(momo_objs_small_peach_wander);
    }

    momo_objs_small_peach_hit(task);
}

void momo_objs_small_peach_hit(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (boss_03_all_work->small_peach_mode == 0) {
        boss_03_all_work->small_peach_count--;
        impact_atk_explosion_set(task, model->sx * 3.0f, model->tx, model->ty, model->tz, 0.0f,
                                 0.0f, 0.0f);
        tsk_kill_own_children();
        return;
    }

    if (task->hit_by != NULL) {
        boss_03_all_work->small_peach_count--;

        if (boss3d_util_get_hit_kind(task) >= HIT_KIND_IMPACT_PUNCH) {
            boss3d_util_add_money(20);
            boss3d_util_ryo_create(20, model->tx, model->ty, model->tz);
        }

        tsk_kill_own_children();
        sd_location_play_solid_range(0x106, &boss3D_all_work->view, model, 1500.0f);
        boss3d_battle_add_gauge(10);
        impact_atk_smoke_set(task, model->sx * 5.0f, model->tx, model->ty, model->tz, 0.0f, 0.0f,
                             0.0f, 0xFF, 0xFF, 0xFF);
    }
}

void momo_objs_small_peach_scatter(Task *task)
{
    task->BSsmall_peach_x = okutani_rand(800) - 400;
    task->BSsmall_peach_y = okutani_rand(400) - 200;
    task->BSsmall_peach_z = okutani_rand(100) - 550;
    okutani_set_vel_to(15.0f, task->BSsmall_peach_x, task->BSsmall_peach_y, task->BSsmall_peach_z,
                       task);
}

int momo_objs_eye_glow_create(Task *task, float x, float y, float z, int unused)
{
    Task *glow = (Task *)tsk_create_model_last_from(
        task, momo_objs_eye_glow_main, ANIME_MODEL(g_kirakira_dl_170), g_impact_atk_aura_dl, x, y,
        z, 0x8000, 0x8000, 0x8000, 0.0f, 0.0f, 0.0f, WAVE_KIRAKIRA, 0);
    Gfx *list;
    ObjSolid *model;

    if (glow != NULL) {
        model = (ObjSolid *)glow->obj_head;
        glow->BStimer = 0;
        glow->BSeye_glow_alpha = 0xC0;
        list = okutani_set_prim_env_color(glow, g_impact_atk_aura_dl, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                          0xFF, 0x80, glow->BSeye_glow_alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->header.pri = 6;
    }
}

void momo_objs_eye_glow_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    obj->sx += 0.06;
    obj->sy += 0.015;
    task->BSeye_glow_alpha -= 4;

    if (task->BSeye_glow_alpha == 0) {
        tsk_kill_self_and_children();
    }

    list = okutani_set_prim_env_color(task, g_impact_atk_aura_dl, 0xFF, 0xFF, 0x80, 0xFF, 0xFF,
                                      0xFF, 0xFF, task->BSeye_glow_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

void momo_objs_trail_rec(Task *task, ObjSolid *obj)
{
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;
    unsigned char index = boss_03_all_work->trail_idx;

    boss_03_all_work->trail[index].pos.x = model->tx;
    boss_03_all_work->trail[index].pos.y = model->ty;
    boss_03_all_work->trail[index].pos.z = model->tz;
    boss_03_all_work->trail[index].rx = model->rx;
    boss_03_all_work->trail[index].ry = model->ry;
    boss_03_all_work->trail[index].rz = model->rz;
    boss_03_all_work->trail[index].anim = model->AModel;
    boss_03_all_work->trail[index].time = model->time;
    boss_03_all_work->trail_idx = (index + 1) & 0x3F;
}

int momo_objs_afterimage_create(Task *task, unsigned char delay, unsigned char alpha)
{
    Task *image;
    ObjSolid *model;
    ObjSolid *head;
    Gfx *list;

    head = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    image = tsk_create_model_last_from(task, momo_objs_afterimage_main, 0, NULL, 0.0f, 0.0f, 0.0f,
                                       0, 0, 0, head->sx, head->sy, head->sz, WAVE_MOMO, 0);
    if (image != NULL) {
        model = (ObjSolid *)image->obj_head;
        image->BSafterimage_delay = delay;
        list = okutani_set_env_color(image, g_impact_atk_afterimage_dl, 0x20, 0x20, 0x20, alpha);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        model->header.pri = 6;
    }
}

void momo_objs_afterimage_main(Task *task, ObjSolid *obj)
{
    int still = 0;
    unsigned char index;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    index = (boss_03_all_work->trail_idx - task->BSafterimage_delay) & 0x3F;
    obj->tx = boss_03_all_work->trail[index].pos.x;
    obj->ty = boss_03_all_work->trail[index].pos.y;

    obj->tz = boss_03_all_work->trail[index].pos.z;
    if (boss_model->tx == obj->tx && boss_model->ty == obj->ty && boss_model->tz == obj->tz) {
        still = 1;
    }

    obj->rx = boss_03_all_work->trail[index].rx;
    obj->ry = boss_03_all_work->trail[index].ry;
    obj->rz = boss_03_all_work->trail[index].rz;
    obj->sx = boss_model->sx;
    obj->sy = boss_model->sy;
    obj->sz = boss_model->sz;

    if (boss_03_all_work->trail_on == 0 || still) {
        obj->AModel = 0;
        obj->hidden = 1;
        obj->time = 0.0f;
    } else {
        obj->AModel = boss_03_all_work->trail[index].anim;
        obj->time = boss_03_all_work->trail[index].time;
        obj->hidden = 0;
    }
}

int momo_objs_shield_create(void)
{
    Task *part;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *head = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    ObjSolid *model;

    part = tsk_create_model_last_from(boss, momo_objs_shield_main, ANIME_MODEL(g_momo_dl_199E0),
                                      g_impact_atk_shield_dl, 0.0f, 0.0f, 100.0f, 0, 0, 0, head->sx,
                                      head->sy, head->sz, WAVE_MOMO, 0);
    if (part != NULL) {
        balberra_part_attach(part, boss, -156.0f, 81.0f, 255.0f);
        balberra_part_place(part);
        part->BStimer = 2;
        part->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        part->hit_ref = -1;
        part->hit_kind = HIT_KIND_IMPACT_NGA_HOU;
        part->atk_radius = 300;
        part->atk_offset_y = 0;
        part->atk_offset_z = 0;
        part->width = 300;
        part->height = 600;
        part->offset_y = -300;
        part->BSguard_flags = BOSS3D_GUARD_KOBAN_BOUNCE | BOSS3D_GUARD_PIPE_HOOK
                            | BOSS3D_GUARD_KOBAN | BOSS3D_GUARD_PIPE_HEAD | BOSS3D_GUARD_KOBAN_BURST
                            | BOSS3D_GUARD_PUNCH_THROUGH | BOSS3D_GUARD_HIT_SE;

        boss3d_util_clear_hit_2(part);
        boss3d_util_clear_hit_by(part);
        model = (ObjSolid *)part->obj_head;
        model->header.pri = 6;
    }
}

void momo_objs_shield_main(Task *task, ObjSolid *obj)
{
    Task *hitter;
    Boss3dControls *state = &boss3D_all_work->controls;

    PRINTF(("SHILD HIT HIT HIT HIT\n"));

    if (boss_03_all_work->shield == 1) {
        if (task->BStimer == 0) {
            task->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
            obj->AModel = ANIME_MODEL(g_momo_dl_199E0);
            obj->hidden = 0;
        } else {
            task->hit_flags = HIT_FLAG_HITTABLE;
            obj->AModel = ANIME_MODEL(g_momo_dl_199E0);
            obj->hidden = 0;
        }
    } else if (boss_03_all_work->shield == 2) {
        task->BStimer = 0;
        task->hit_flags = HIT_FLAG_HITTABLE;
        obj->AModel = ANIME_MODEL(g_momo_dl_199E0);
        obj->hidden = 0;
    } else {
        task->BStimer = 0;
        task->hit_flags = 0;
        obj->AModel = 0;
        obj->hidden = 1;
        boss3d_util_clear_hit_2(task);
        boss3d_util_clear_hit_by(task);
    }

    if (boss_03_all_work->shield) {
        hitter = task->hit_by;
        if (hitter != NULL && hitter->hit_kind >= HIT_KIND_IMPACT_PUNCH
            && hitter->hit_kind != HIT_KIND_IMPACT_PIPE_HEAD) {
            boss_03_all_work->shield = 0xFF;
            task->hit_flags = 0;
            task->BStimer = 28;
            task->BSshield_spin = 0;

            tsk_chg(momo_objs_shield_break);
            boss3d_util_clear_hit_2(task);
            boss3d_util_clear_hit_by(task);
            return;
        }

        if (task->BStimer != 0) {
            task->BStimer--;
        } else if (boss3d_util_get_hit_2(task) == boss3D_all_work->impact_task) {
            if (state->busy[IMPACT_BUSY_NGA_HOU] == 0 && boss3D_all_work->no_damage == 0) {
                SdSet2(0x24A);
            }

            task->BStimer = 50;
            task->hit_flags = 0;
        }
    }

    boss3d_util_clear_hit_2(task);
    boss3d_util_clear_hit_by(task);
    boss_03_all_work->shield = 0;
    balberra_part_place(task);
}

void momo_objs_shield_break(Task *task, ObjSolid *obj)
{
    if (--task->BStimer != 0) {
        okutani_rotate_xyz(0, 0x3F0, 0, &task->BSpart_x, &task->BSpart_y, &task->BSpart_z);
        balberra_part_attach(task, boss3D_all_work->BOSS_MAIN, task->BSpart_x, task->BSpart_y,
                             task->BSpart_z);
        balberra_part_place(task);
        task->BSshield_spin = (task->BSshield_spin + 0x3F0) & 0x3FF;
        obj->ry += task->BSshield_spin;
    } else {
        balberra_part_attach(task, boss3D_all_work->BOSS_MAIN, -156.0f, 81.0f, 255.0f);
        balberra_part_place(task);
        obj->AModel = 0;
        obj->hidden = 1;
        tsk_chg(momo_objs_shield_main);
    }
}

#if defined(JAPAN_0) || defined(JAPAN_1)
#define BODY_ANIM g_momo_anim_A6E4
#else
#define BODY_ANIM g_momo_anim_E9C
#endif

int momo_objs_body_create(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *body = tsk_create_model_last_from(
        task, momo_objs_body_idle, (unsigned int)BODY_ANIM + ANIME_KIND_ANIME,
        g_impact_atk_decal_dl, head->tx, head->ty, head->tz, head->rx, head->ry, head->rz, head->sx,
        head->sy, head->sz, WAVE_MOMO, 0);
    ObjSolid *model;

    if (body != NULL) {
        model = (ObjSolid *)body->obj_head;
        model->header.pri = 5;
        body->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        body->hit_ref = -1;
        body->hit_kind = HIT_KIND_IMPACT_KOBAN;
        body->atk_radius = 40;
        body->atk_offset_y = 60;
        body->atk_offset_z = 0;
        body->width = 40;
        body->height = 80;
        body->offset_y = -40;
        SdSet2(0x22E);
    }
}

void momo_objs_body_idle(Task *task, ObjSolid *obj) {}

int momo_objs_halo_create(Task *task)
{
    Task *halo;
    ObjSolid *model;

    halo = tsk_create_model_last_from(task, momo_objs_halo_main, ANIME_MODEL(g_momo_ef_dl_8B0),
                                      g_impact_atk_aura_dl, 0.0f, 0.0f, -1010.0f, 0x8000, 0x8000,
                                      0x8000, 50.0f, 30.0f, 1.0f, WAVE_MOMO_EF, 0);
    if (halo != NULL) {
        model = (ObjSolid *)halo->obj_head;
        model->header.pri = 6;
        halo->BShalo_alpha = 0;
        halo->BShalo_throb = 0;
        model->init_glist =
            (Gfx *)((unsigned int)okutani_set_prim_env_color(halo, g_impact_atk_aura_dl, 0, 0, 0x4C,
                                                             0xFF, 0xFF, 0xFF, 0xFF, 0)
                    | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void momo_objs_halo_main(Task *task, ObjSolid *obj)
{
    Gfx *list;
    float throb;

    if (boss_03_all_work->dark_alpha) {
        if (++task->BShalo_alpha >= 200) {
            task->BShalo_alpha = 200;
        }
    } else if (task->BShalo_alpha != 0) {
        if ((task->BShalo_alpha -= 2) < 0) {
            task->BShalo_alpha = 0;
        }
    }

    if (boss3D_all_work->result == 1) {
        task->BShalo_alpha = 0;
    }

    if (task->BShalo_alpha != 0) {
        list = okutani_set_prim_env_color(task, g_impact_atk_aura_dl, 0xFF, 0xFF, 0xB2, 0xFF, 0xFF,
                                          0xFF, 0xFF, task->BShalo_alpha);
        obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        task->BShalo_throb = (task->BShalo_throb + 3) & 0x3FF;
        throb = trig_cos(task->BShalo_throb) * 3.0f;
        obj->sx = throb + 50.0;
        obj->sy = 30.0 - throb;
    }
}

int momo_objs_aura_create(Task *task, unsigned short angle)
{
    Gfx *list;
    ObjSolid *model;
    float x;
    float z;
    Task *glow;

    okutani_polar_to_xy(400.0f, angle, &x, &z);
    glow = tsk_create_model_last_from(task, momo_objs_aura_main, ANIME_MODEL(g_kirakira_dl_170),
                                      g_impact_atk_aura_dl, x, z, 1000.0f, 0x8000, 0x8000, 0x8000,
                                      0.0f, 0.0f, 0.0f, WAVE_KIRAKIRA, 0);
    if (glow != NULL) {
        glow->BShalo_alpha = 0;
        model = (ObjSolid *)glow->obj_head;
        glow->BShalo_angle = angle;
        glow->BShalo_throb = 0;

        model->header.pri = 6;
        model->sx = 30.0f;
        model->sy = 30.0f;
        model->sz = 1.0f;

        list = okutani_set_prim_env_color(glow, g_impact_atk_aura_dl, 0xFF, 0xFF, 0xB2, 0xFF, 0xFF,
                                          0xFF, 0xFF, 0);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void momo_objs_aura_main(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    Gfx *list;
    float throb;

    if (boss_03_all_work->dark_alpha) {
        if (++task->BShalo_alpha >= 255) {
            task->BShalo_alpha = 255;
        }
    } else if (task->BShalo_alpha != 0) {
        if ((task->BShalo_alpha -= 2) < 0) {
            task->BShalo_alpha = 0;
        }
    }

    if (boss3D_all_work->result == 1) {
        task->BShalo_alpha = 0;
    }

    if (task->BShalo_alpha != 0) {
        task->BShalo_angle = (task->BShalo_angle + 2) & 0x3FF;
        okutani_polar_to_xy(100.0f, task->BShalo_angle, &x, &y);
        obj->tx = x;
        obj->ty = -10.0f + y;
        obj->tz = -1000.0f;

        list = okutani_set_prim_env_color(task, g_impact_atk_aura_dl, 0xFF, 0xFF, 0xB2, 0xFF, 0xFF,
                                          0xFF, 0xFF, task->BShalo_alpha);
        obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        task->BShalo_throb = (task->BShalo_throb + 16) & 0x3FF;
        throb = trig_cos(task->BShalo_throb) * 10.0;
        obj->sx = throb + 30.0;
        obj->sy = 30.0 - throb;
    }
}

int momo_objs_meteor_create(Task *task, float radius, float scale)
{
    Task *bomb;
    ObjSolid *model;
    unsigned short angle;
    float x;
    float y;
    float z;
    unsigned int id;
    Gfx *list;
    float vel_x;
    float vel_y;
    float vel_z;

    angle = okutani_rand(0x400);
    okutani_polar_to_xy(radius, angle, &x, &y);

    z = -1200.0f;
    bomb = tsk_create_model_last_from(task, momo_objs_meteor_fly, 0, NULL, x, y, z, 0, 0, 0, scale,
                                      scale, scale, 0, 0);
    if (bomb != NULL) {
        id = ANIME_MODEL(g_momo_ef_dl_5C0);
        list = g_impact_atk_metal_dl;
        model = okutani_add_solid(bomb, id, list, x, y, z, 0, 0, 0, scale, scale, scale,
                                  WAVE_MOMO_EF, 0);
        if (model == NULL) {
            tsk_kill_with_children(bomb);
            return 0;
        }

        vel_x = 0.0f;
        vel_y = 0.0f;
        vel_z = -2100.0f;
        okutani_calc_vel_to(8.0f, x, y, z, &vel_x, &vel_y, &vel_z);

        bomb->BSvx = vel_x * 6.0f;
        bomb->BSvy = vel_y;
        bomb->BSvz = vel_z;
        bomb->BSmeteor_hp = 50;
        bomb->hit_flags = HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
        bomb->hit_ref = -1;
        bomb->hit_kind = HIT_KIND_BOSS_BOMB;
        bomb->atk_radius = 15;
        bomb->atk_offset_y = 0;
        bomb->atk_offset_z = 0;

        boss3d_util_clear_hit_2(bomb);
        bomb->width = 0x11;
        bomb->height = 0x22;
        bomb->offset_y = -0x11;
        bomb->offset_z = 0;
        bomb->BSguard_flags =
            BOSS3D_GUARD_PIPE_HOOK | BOSS3D_GUARD_KOBAN_BURST | BOSS3D_GUARD_PUNCH_THROUGH;
        boss3d_util_clear_hit_by(bomb);
    }
}

void momo_objs_meteor_fly(Task *task, ObjSolid *obj)
{
    if (task->BStimer < 20) {
        boss3d_util_move(task);
    }

    if (obj->tz >= -850.0f) {
        okutani_set_vel_to(8.0f, 0.0f, 0.0f, 80.0f, task);
        tsk_chg(momo_objs_meteor_float);
    }

    momo_objs_meteor_hit(task);
    momo_objs_meteor_spin(task);
}

void momo_objs_meteor_float(Task *task, ObjSolid *obj)
{
    float speed;
    float x;
    float y;
    float z;

    speed = okutani_dist(task->BSvx, task->BSvy, task->BSvz, 0.0f, 0.0f, 0.0f);
    if (speed < 6.0) {
        x = obj->tx;
        y = obj->ty;
        z = obj->tz;
        okutani_calc_vel_to(0.1f, 0.0f, 0.0f, 80.0f, &x, &y, &z);
        task->BSvx += x;
        task->BSvy += y;
        task->BSvz += z;
    }

    if (task->BStimer < 20) {
        boss3d_util_move(task);
    }

    if (obj->tz >= 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    momo_objs_meteor_hit(task);
    momo_objs_meteor_spin(task);
}

void momo_objs_meteor_burst(Task *task, ObjSolid *obj)
{
    if (++task->BStimer == 1) {
        momo_objs_rock_create(boss3D_all_work->BOSS_MAIN, 1.0f, obj->tx, obj->ty, obj->tz,
                              task->BSvx * 2 + 6.0, task->BSvy * 2 + 4.0, task->BSvz * 2);
    }

    if (task->BStimer == 8) {
        momo_objs_rock_create(boss3D_all_work->BOSS_MAIN, 1.0f, obj->tx, obj->ty, obj->tz,
                              task->BSvx * 2 + 3.0, task->BSvy * 2 + 3.0, task->BSvz * 2 - 3.0);
    }

    if (task->BStimer == 16) {
        momo_objs_rock_create(boss3D_all_work->BOSS_MAIN, 1.0f, obj->tx, obj->ty, obj->tz,
                              task->BSvx * 2 - 3.0, task->BSvy * 2 - 3.0, task->BSvz * 2 - 3.0);
    }

    if (task->BStimer == 24) {
        momo_objs_rock_create(boss3D_all_work->BOSS_MAIN, 1.0f, obj->tx, obj->ty, obj->tz,
                              task->BSvx * 2 - 6.0, task->BSvy * 2 - 4.0, task->BSvz * 2);
        tsk_kill_self_and_children();
    }
}

void momo_objs_meteor_spin(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *shell = (ObjSolid *)head->header.next;

    shell->tx = head->tx;
    shell->ty = head->ty;
    shell->tz = head->tz;
    shell->sx = head->sx;
    shell->sy = head->sy;
    shell->sz = head->sz;
    shell->rx += task->BSvx * 4.0f;
    shell->ry += task->BSvy * 4.0f;
}

void momo_objs_meteor_hit(Task *task)
{
    int damage;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *shell = (ObjSolid *)head->header.next;

    PRINTF(("BIBIBIBIB OWARI MOMO\n"));

    if ((damage = boss3d_util_get_boss_dmg(task)) != 0) {
        if (boss3d_util_get_hit_kind(task) == HIT_KIND_IMPACT_RUSH) {
            damage = 100;
        }

        if ((task->BSmeteor_hp -= damage) <= 0) {
            task->hit_flags = 0;
            task->BStimer = 0;
            head->hidden = 1;
            shell->hidden = 1;
            impact_atk_explosion_create(boss3D_all_work->BOSS_MAIN, 3.0f, head->tx, head->ty,
                                        head->tz, 0.0f, 0.0f, 0.0f);
            tsk_chg_for(task, momo_objs_meteor_burst);
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, head, 1500.0f);

            return;
        }

        if (boss3d_util_get_hit_kind(task) == HIT_KIND_IMPACT_PUNCH) {
            sd_location_play_solid(0x231, &boss3D_all_work->view, head);
        }

        boss3d_util_clear_hit_by(task);
        task->BStimer = 40;
    }

    if (boss3D_all_work->result == 1) {
        tsk_kill_self_and_children();
        return;
    }

    if (task->BStimer != 0) {
        if (task->BStimer & 2) {
            shell->init_glist = g_impact_atk_metal_dl;
        } else {
            shell->init_glist = g_impact_atk_shine_dl;
        }

        task->BStimer--;
    } else {
        shell->init_glist = g_impact_atk_metal_dl;
    }
}

void momo_objs_rock_create(Task *parent, float scale, float x, float y, float z, float vel_x,
                           float vel_y, float vel_z)
{
    Task *task = (Task *)tsk_create_model_last_from(
        parent, momo_objs_rock_main, ANIME_MODEL(g_momo_ef_dl_5C0), g_impact_atk_decal_dl, x, y, z,
        0x8000, 0x8000, 0x8000, scale, scale, scale, WAVE_MOMO_EF, 0);

    if (task != NULL) {
        task->BSvx = vel_x;
        task->BSvy = vel_y;
        task->BSvz = vel_z;
    }
}

void momo_objs_rock_main(Task *task, ObjSolid *obj)
{
    if (task->BSvz >= 14.0) {
        task->BSvz = 14.0f;
    } else {
        task->BSvz += 0.1;
    }

    boss3d_util_move_z(task);
    boss3d_util_stop_x(task, 0.1f);
    boss3d_util_stop_y(task, 0.1f);

    if (obj->tz >= -100.0f) {
        tsk_kill_self_and_children();
    } else if (boss3D_all_work->result == 1) {
        tsk_kill_self_and_children();
    }
}

void ZUKA_DEMO_set(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;

    PRINTF(("ZUKA_DEMO_set  START\n"));

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 119;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 119;

    camera->at.x = 0.0f;
    camera->at.y = -10.0f;
    camera->at.z = -500.0f;
    camera->eye.x = 30.0f;
    camera->eye.y = -30.0f;
    camera->eye.z = -550.0f;

    SdSet2(0x150);
    tsk_create_last(momo_objs_balberra_intro_init, 0);
    PRINTF(("ZUKA_DEMO_set  END\n"));
}

void momo_objs_balberra_intro_init(Task *task, ObjSolid *obj)
{
    tsk_chg(momo_objs_balberra_intro_main);
    tsk_create_last(momo_objs_impact_init, 0);
}

void momo_objs_balberra_intro_main(Task *task, ObjSolid *obj)
{
    if (warp_is_same_stage() && g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        tsk_chg(momo_objs_balberra_intro_skip);
    } else if (boss3d_util_letterbox_to(1.0f, 54, 184)) {
        if (--task->BStimer == 0) {
            tsk_chg(momo_objs_balberra_intro_dolly);
        }
    } else {
        task->BStimer = 80;
    }
}

void momo_objs_balberra_intro_dolly(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (camera->eye.z < -500.0f) {
        camera->eye.z += 0.5;
    } else {
        boss3D_all_work->demo_phase = 1;
        camera->eye.z += 0.3;
    }

    if (camera->eye.z > -300.0f) {
        camera->eye.z = -300.0f;
        tsk_chg(momo_objs_balberra_intro_wait);
    }
}

void momo_objs_balberra_intro_wait(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 2 && boss3d_util_cam_eye_to(1.0f, 0.0f, 0.0f, 0.0f)) {
        boss3d_bg_flash(255, 255, 255, 255);
        task->BStimer = 100;
        tsk_chg(momo_objs_balberra_intro_flash);
    }
}

void momo_objs_balberra_intro_flash(Task *task, ObjSolid *obj)
{
    if (--task->BStimer == 0) {
        tsk_chg(momo_objs_balberra_intro_end);
    }
}

void momo_objs_balberra_intro_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (--task->BStimer <= 0) {
        boss3d_util_cam_at_to(0.5f, 0.0f, 0.0f, camera->at.z);

        if (boss3d_util_cam_eye_to(3.0f, 0.0f, 0.0f, 0.0f)
            && boss3d_util_letterbox_to(2.0f, 14, 224)) {
            boss3D_all_work->demo_phase = 0;
            boss3D_all_work->in_demo = 0;
            boss3D_all_work->lights_set = 0;
            balberra_to_main(boss3D_all_work->BOSS_MAIN);
            tsk_kill_self_and_children();
        }
    }
}

void momo_objs_balberra_intro_skip(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *boss_model;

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

    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    balberra_to_main(boss3D_all_work->BOSS_MAIN);
    boss_model->rx = 0;
    boss_model->ry = 0;
    boss_model->rz = 0;
    boss_model->ty = -100.0f;
    boss_model->tx = 0.0f;
    boss_model->tz = -1000.0f;
    tsk_kill_self_and_children();
}

void momo_objs_balberra_defeat_demo_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 54;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 184;

    camera->fovy = 0x1380;
    camera->at.y = 300.0f;
    camera->at.z = -1000.0f;
    camera->eye.x = 500.0f;
    camera->at.x = 0.0f;
    camera->eye.z = 0.0f;
    camera->eye.y = -100.0f;

    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(momo_objs_balberra_defeat_pan, 0);
    boss3D_all_work->demo_task = NULL;
    SdSet2(SD_FADE_OUT_SLOW);
}

void momo_objs_balberra_defeat_pan(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;

#ifdef EUROPE
    if (boss3d_util_cam_eye_to(1.8f, -250.0f, -100.0f, 0.0f)) {
#else
    if (boss3d_util_cam_eye_to(1.5f, -250.0f, -100.0f, 0.0f)) {
#endif
        SdSet2(0x17B);
        boss3d_bg_flash(0xFF, 0xFF, 0xFF, 0xFF);
        tsk_chg_for(state->floors[0], balberra_right_half_fall);
        tsk_chg_for(state->floors[1], balberra_left_half_fall);
        task->BStimer = 0;
        task->BSbalberra_defeat_white = 0;
        tsk_chg(momo_objs_balberra_defeat_main);
    }
}

void momo_objs_balberra_defeat_main(Task *task, ObjSolid *obj)
{
    if (++task->BStimer == 16) {
        boss3D_all_work->demo_phase = 1;
    }
    if (task->BStimer == 21) {
        boss3D_all_work->demo_phase = 3;
    }

    if (task->BStimer >= 64) {
        task->BSbalberra_defeat_white += 4;
        boss3d_battle_fill_set(
            0xFF, 0xFF, 0xFF,
            task->BSbalberra_defeat_white >= 255 ? 255 : task->BSbalberra_defeat_white, 10);
    }

    if (task->BSbalberra_defeat_white > 550) {
        vpak_set_duration(0, 1);
        vpak_action(0, VPAK_STOP, 0);

        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            boss3D_all_work->demo_phase = 5;
        } else {
            boss3D_all_work->demo_phase = 6;
        }

        tsk_kill_self_and_children();
        boss3D_all_work->demo_task =
            tsk_create_last_from(boss3D_all_work->system_task, boss3d_battle_nop, 0);
    }
}

void momo_objs_balberra_victory_demo_start(void)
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
    tsk_create_last(momo_objs_balberra_victory_cam_main, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, balberra_victory);
}

void momo_objs_balberra_victory_cam_main(Task *task, ObjSolid *obj)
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
        tsk_chg(momo_objs_balberra_victory_cam_wait);
    }
}

void momo_objs_balberra_victory_cam_wait(Task *task, ObjSolid *obj)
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
            tsk_chg(momo_objs_balberra_victory_cam_end);
        }
    }
}

void momo_objs_balberra_victory_cam_end(Task *task, ObjSolid *obj)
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

        tsk_chg(momo_objs_nop);
    }
}

void momo_objs_nop(Task *task, ObjSolid *obj) {}

void momo_objs_intro_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;

    PRINTF(("ZUKA OUT DEMO START\n"));
    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 119;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 119;

    camera->fovy = 0x1380;
    camera->at.z = -500.0f;
    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->eye.x = 0.0f;
    camera->eye.y = 23.0f;
    camera->eye.z = -450.0f;
    tsk_create_last(momo_objs_intro_main, 0);
}

void momo_objs_intro_start_after_balberra(void)
{
    Boss3d *all = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *model;
    Task *parent;
    Task *owner;
    Boss3dStatus *status = &boss3D_all_work->status;

    model = (ObjSolid *)all->stage_task->obj_head;
    model = (ObjSolid *)model->header.next;
    model->init_glist = g_impact_atk_fog_space_glass_dl;

    all->demo_lock = 1;
    all->demo_phase = 0;
    all->in_demo = 1;
    all->lights_set = 0;
    all->letterbox_x0 = 10;
    all->letterbox_y0 = 54;
    all->letterbox_x1 = 310;
    all->letterbox_y1 = 184;

    camera->fovy = 0x1380;
    camera->at.z = -500.0f;
    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->eye.x = 0.0f;
    camera->eye.y = 23.0f;
    camera->eye.z = -450.0f;

    parent = all->stage_task;
    tsk_create_last_from(parent, momo_objs_intro_wait, 0);
    boss3d_util_add_oil(200);
    boss3d_util_add_money(100);
    owner = all->scene_task;
    tsk_chg_for(owner, boss3d_battle_cockpit_enter);
    status->impact_model->tz = 7.0f;
    boss3D_all_work->result = 0;
    g_sys->stage_nai_no++;
    g_sys->stage_no++;
}

void momo_objs_intro_main(Task *task, ObjSolid *obj)
{
    if (warp_is_same_stage() && g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        SdSet2(0x38);
        tsk_chg(momo_objs_intro_skip);
    } else if (boss3d_util_letterbox_to(1.0f, 54, 184)) {
        tsk_chg(momo_objs_intro_wait);
    }
}

void momo_objs_intro_wait(Task *task, ObjSolid *obj)
{
    if (boss3D_all_work->demo_phase == 1) {
        tsk_chg(momo_objs_intro_end);
    }
}

void momo_objs_intro_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;

    if (--task->BStimer <= 0) {
        boss3d_util_cam_at_to(0.5f, 0.0f, 0.0f, camera->at.z);

        if (boss3d_util_cam_eye_to(3.0f, 0.0f, 0.0f, 0.0f)
            && boss3d_util_letterbox_to(2.0f, 14, 224)) {
            boss3D_all_work->demo_phase = 0;
            boss3D_all_work->in_demo = 0;
            boss3D_all_work->lights_set = 0;
            tsk_chg_for(boss3D_all_work->BOSS_MAIN, momo_fight_start);
            tsk_kill_self_and_children();
        }
    }
}

void momo_objs_intro_skip(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    ObjSolid *boss_model;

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

    boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;
    tsk_chg_for(boss3D_all_work->BOSS_MAIN, momo_fight_start);
    boss_model->rx = 0;
    boss_model->ry = 0;
    boss_model->rz = 0;
    boss_model->ty = -100.0f;
    boss_model->tx = 0.0f;
    boss_model->tz = -500.0f;
    tsk_kill_self_and_children();
}

void momo_objs_defeat_demo_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = work->BOSS_MAIN;
    ObjSolid *model = (ObjSolid *)boss->obj_head;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 0;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 54;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 184;

    camera->at.x = model->tx;
    camera->at.y = model->ty + 70.0f;
    camera->at.z = model->tz;
    camera->fovy = 0x1380;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;

    tsk_kill_with_children(boss3D_all_work->demo_task);
    tsk_create_last(momo_objs_defeat_cam_init, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, momo_defeat_start);
    SdSet2(SD_FADE_OUT);
}

void momo_objs_defeat_cam_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    camera->at.x = boss_model->tx;
    camera->at.y = boss_model->ty + 70.0f;
    camera->at.z = boss_model->tz;

    if (boss3D_all_work->demo_phase != 0) {
        camera->at.x = 0.0f;
        camera->at.y = -10.0f;
        camera->at.z = -500.0f;
        camera->eye.x = 75.0f;
        camera->eye.y = -70.0f;
        camera->eye.z = -370.0f;

        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            SdSet2(0x16C);
        } else {
            SdSet2(0x4D);
        }

        tsk_chg(momo_objs_defeat_cam_start);
    }
}

void momo_objs_defeat_cam_start(Task *task, ObjSolid *obj)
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
    tsk_chg(momo_objs_defeat_cam_turn);
}

void momo_objs_defeat_cam_turn(Task *task, ObjSolid *obj)
{
    int angle;
    AnimeCamera *camera = &boss3D_all_work->view;
    float x;
    float z;

    if (--task->BStimer <= 0) {
        if (++task->BSdefeat_cam_angle < 0x156) {
            task->BSdefeat_cam_radius += 0.0f;
        }

        angle = task->BSdefeat_cam_angle;
        okutani_polar_to_xy(task->BSdefeat_cam_radius, angle, &x, &z);
        camera->eye.x = x;
        camera->eye.z = -500.0f + z;

        if (task->BSdefeat_cam_angle == 0x155) {
            task->BStimer = 10;
            task->BSdefeat_cam_eye_z = camera->eye.z;
            task->BSdefeat_cam_at_x = camera->at.x;
            task->BSdefeat_cam_eye_y = camera->eye.y;
            tsk_chg(momo_objs_defeat_cam_talk);

            if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
                scTalkStart(SC_IMPACT_531);
                vpak_action(0, VPAK_STOP, 0);
            } else {
                task->BStimer2 = 100;
            }
        }
    }

    kashiwagi_defeat_smoke(task);
}

void momo_objs_defeat_cam_talk(Task *task, ObjSolid *obj)
{
    AnimeCamera *camera = &boss3D_all_work->view;
    unsigned char ready = 0;

    kashiwagi_defeat_smoke(task);

    if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
        if (!scenario_is_running()) {
            ready = 1;
        }
    } else if (--task->BStimer2 <= 0) {
        ready = 1;
    }

    if (ready) {
        if (--task->BStimer <= 0) {
            task->BSdefeat_cam_eye_z += 120.0 / 80;

            if (task->BSdefeat_cam_eye_z >= -250.0f) {
                task->BSdefeat_cam_eye_z = -250.0f;
            }

            camera->eye.z = task->BSdefeat_cam_eye_z;
            task->BSdefeat_cam_at_x += 85.0 / 80;

            if (task->BSdefeat_cam_at_x >= 85.0f) {
                task->BSdefeat_cam_at_x = 85.0f;
            }

            camera->at.x = task->BSdefeat_cam_at_x;
            task->BSdefeat_cam_eye_y += 60.0 / 80;

            if (task->BSdefeat_cam_eye_y >= -10.0f) {
                task->BSdefeat_cam_eye_y = -10.0f;
            }

            camera->eye.y = task->BSdefeat_cam_eye_y;
        }

        if (task->BStimer == -0x55) {
            impact_atk_nga_hou_create(1.6f, 0, 3000);
            tsk_chg(momo_objs_defeat_cam_crash);
        }
    }
}

void momo_objs_defeat_cam_crash(Task *task, ObjSolid *obj)
{
    ObjSolid *boss_model = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    kashiwagi_defeat_smoke(task);

    if (boss3D_all_work->demo_phase == 3) {
        SdSet2(0x10A);
        vpak_set_duration(0, 100);
        vpak_action(0, VPAK_START, -1);
        task->BSdefeat_cam_effect =
            impact_atk_swell_create(3, boss_model->tx, -10.0f, boss_model->tz + 20.0f)->obj_head;
        task->BSdefeat_cam_white = 0.0f;
        tsk_chg(momo_objs_defeat_cam_flash);
    }
}

void momo_objs_defeat_cam_flash(Task *task, ObjSolid *obj)
{
    ObjSolid *effect = (ObjSolid *)task->BSdefeat_cam_effect;

    task->BSdefeat_cam_white += 4.0f;
    kashiwagi_defeat_smoke(task);
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }
    if (effect->sx >= 2.0) {
        tsk_chg(momo_objs_defeat_cam_end);
    }
}

void momo_objs_defeat_cam_end(Task *task, ObjSolid *obj)
{
    task->BSdefeat_cam_white += 4.0f;
    kashiwagi_defeat_smoke(task);
    boss3d_battle_fill_set(0xFF, 0xFF, 0xFF,
                           task->BSdefeat_cam_white >= 255.0f ? 255.0f : task->BSdefeat_cam_white,
                           10);

    if (task->BSdefeat_cam_white == 240.0f) {
        SdSet2(0x181);
    }

    if (task->BSdefeat_cam_white > 550.0f) {
        if (g_sys->stage_group == STAGE_GROUP_BOSS3D) {
            if (boss3d_util_letterbox_to(1.0f, 38, 190)) {
                g_sys->disable_graphics_tasks = 1;
                warp_to_ending();
                vpak_action(0, VPAK_STOP, 0);
                tsk_kill_self_and_children();
            }
        } else {
            boss3d_battle_win_demo_start();
            SdSet2(0x4C);
            tsk_kill_self_and_children();
        }
    }
}

void momo_objs_nop_2(Task *task, ObjSolid *obj) {}

void momo_objs_victory_demo_start(void)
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
    tsk_create_last(momo_objs_victory_cam_main, 0);
    boss3D_all_work->demo_task = NULL;
    tsk_chg_for(work->BOSS_MAIN, momo_victory_start);
}

void momo_objs_victory_cam_main(Task *task, ObjSolid *obj)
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
        tsk_chg(momo_objs_victory_cam_wait);
    }
}

void momo_objs_victory_cam_wait(Task *task, ObjSolid *obj)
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
            tsk_chg(momo_objs_victory_cam_end);
        }
    }
}

void momo_objs_victory_cam_end(Task *task, ObjSolid *obj)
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

        tsk_chg(momo_objs_nop_3);
    }
}

void momo_objs_nop_3(Task *task, ObjSolid *obj) {}

void momo_objs_impact_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model = okutani_add_solid(task, (unsigned int)g_impact_anim_42A0 + ANIME_KIND_ANIME,
                                        g_impact_atk_decal_dl, 0.0f, -71.0f, -460.0f, 0, 0x200, 0,
                                        0.3f, 0.3f, 0.3f, WAVE_IMPACT, 0);

    if (model != NULL) {
        model->header.pri = 5;
        tsk_chg(momo_objs_impact_rise);
        task->BSvy = 0.2f;
        task->BSvz = -0.5f;
        boss3d_util_anim_set(model, &g_momo_objs_impact_anim);
    }
}

void momo_objs_impact_rise(Task *task, ObjSolid *obj)
{
    boss3d_util_move_y_to(task, -55.0f);
    boss3d_util_move_z_to(task, -500.0f);
    boss3d_util_anim_loop(obj, 60.0f);

    if (boss3D_all_work->demo_phase == 2) {
        tsk_chg(momo_objs_impact_turn);
    }
}

void momo_objs_impact_turn(Task *task, ObjSolid *obj)
{
    boss3d_util_anim_loop(obj, 60.0f);
    obj->ry += 8;

    if (obj->ry == 0x400) {
        task->BSimpact_leave_sd = 0;
        task->BSvx = 0.0f;
        task->BSvy = 0.0f;
        task->BSvz = 0.0f;
        boss3d_util_anim_set(obj, &g_momo_objs_impact_turn_anim);
        tsk_chg(momo_objs_impact_leave);
    }
}

void momo_objs_impact_leave(Task *task, ObjSolid *obj)
{
    if (boss3d_util_anim_play(obj, 60.0f) == 0.0f) {
        if (!task->BSimpact_leave_sd) {
            SdSet2(0x14E);
            task->BSimpact_leave_sd = 1;
        }

        task->BSvy += 0.018;

        if (task->BSvy >= 2.0) {
            task->BSvy = 2.0f;
        }

        task->BSvz += 0.3;

        if (task->BSvz >= 10.0) {
            task->BSvz = 10.0f;
        }

        boss3d_util_move(task);

        if (obj->tz > 0.0f) {
            tsk_kill_self_and_children();
        }
    }
}

void momo_objs_reset(void)
{
    boss_03_all_work->stunned = 0;
    boss_03_all_work->halves_open = 0;
    boss_03_all_work->halves_closed = 3;
    boss_03_all_work->main_guns_fire = 0;
    boss_03_all_work->main_guns_broken = 0;
    boss_03_all_work->left_launcher_open = 0;
    boss_03_all_work->left_launcher_broken = 0;
    boss_03_all_work->right_launcher_open = 0;
    boss_03_all_work->right_launcher_broken = 0;
    boss_03_all_work->bottom_launcher_open = 0;
    boss_03_all_work->bottom_launcher_broken = 0;
    boss_03_all_work->boss_03_MOMO_TAME_FIRE = 0;
    boss_03_all_work->wave_cannon_broken = 0;
    boss_03_all_work->small_peach_mode = 0;
    boss_03_all_work->small_peach_count = 0;
    boss_03_all_work->trail_on = 0;
    boss_03_all_work->shield = 0;
    boss_03_all_work->dark_alpha = 0;
}
