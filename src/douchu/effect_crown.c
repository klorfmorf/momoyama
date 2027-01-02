/*
 * Author: Masahiro Yamamoto (possible)
 */

#include "douchu/effect_crown.h"
#include "math_types.h"
#include "douchu/atk_effect.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_move.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/effect_uni/effect_uni.h"
#include "gfx/item_effect/item_effect.h"

extern Task *g_pl[2];
extern ObjSolid *g_pl_sld;
extern ObjSolid *g_cam_obj;

// clang-format off

// <<<<< data >>>>>
PlAnimFrame g_effect_crown_anim[] = {
    { (unsigned int) g_item_effect_tex_ripple_1, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_4, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { 0xFF, 0 },
    { (unsigned int) g_item_effect_tex_ripple_1, 3 },
    { (unsigned int) g_item_effect_tex_ripple_2, 3 },
    { (unsigned int) g_item_effect_tex_ripple_3, 3 },
    { (unsigned int) g_item_effect_tex_ripple_4, 3 },
    { (unsigned int) g_item_effect_tex_ripple_5, 3 },
    { 0, 0 },
    { (unsigned int) g_item_effect_tex_ripple_5, 3 },
    { 0xFF, 0 },
};

PlEffTemplate g_effect_crown_setup_follow = { effect_crown_follow, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };

PlEffTemplate g_effect_crown_setup_splash = { effect_crown_splash_main, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };

PlEffTemplate g_effect_crown_setup_null = { effect_crown_null_main, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x80 };
// clang-format on

void effect_crown_init(Task *task, unsigned char kind)
{
    PlEffTemplate *tmpl;
    Task *effect;
    ObjSolid *solid;

    switch (kind) {
        case ATK_KIND_WATER_CROWN:
            tmpl = &g_effect_crown_setup_follow;
            break;
        case ATK_KIND_WATER_CROWN_SPLASH:
            tmpl = &g_effect_crown_setup_splash;
            break;
        case ATK_KIND_WATER_CROWN_NULL:
            tmpl = &g_effect_crown_setup_null;
            break;
        default:
            return;
    }

    if (atk_main_count(task, kind) != 0) {
        return;
    }

    effect = tsk_create_model_last_from(
        task, tmpl->exec, ANIME_MODEL(g_item_effect_ripple_dl), 0, g_pl_sld->tx,
        g_pl_sld->ty + g_pl[0]->Pcontrol->water_height
            + (g_pl[0]->Pcontrol->body_height - 0x28) * g_pl_sld->sy,
        g_pl_sld->tz, 0, 0, 0, g_pl_sld->sx, g_pl_sld->sy, g_pl_sld->sz, 0, WAVE_EFFECT_UNI);
    if (effect == NULL || (solid = (ObjSolid *)effect->obj_head) == NULL) {
        PRINTF(("Error: not enough task work or solid work in effect_crown_init \n"));
        return;
    }

    Adm_atk_init(effect, task, kind);
    pl_act_build_tint_dl(0, (Gfx *)&effect->PAwater_crown_list, g_gfx_data_xlu_decal_dl,
                         tmpl->prim_r, tmpl->prim_g, tmpl->prim_b, tmpl->env_r, tmpl->env_g,
                         tmpl->env_b, tmpl->env_a);
    solid->init_glist = (Gfx *)((unsigned int)&effect->PAwater_crown_list | ANIME_GLIST_COPY);
    solid->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    wave_uty_set_solid_segments(solid);
    atk_main_frames_start(solid, 0xA, g_effect_crown_anim);
    solid->header.pri = 7;
    solid->cull = 0;
}

void effect_crown_follow(Task *task, ObjSolid *obj)
{
    PlCtrl *control = g_pl[0]->Pcontrol;
    int pad;
    unsigned short rot[3];
    Vec3f vec;
    float scale;
    float abs_y;
    float zero = 0.0f;

    obj->tx = g_pl_sld->tx;
    obj->tz = g_pl_sld->tz;

    if (control->water_height < zero) {
        abs_y = -control->water_height;
    } else {
        abs_y = control->water_height;
    }

    scale = (12.0f - abs_y) * (g_pl_sld->sx * 0.1);
    if (scale < zero) {
        scale = zero;
    }
    if (g_pl_sld->sx < scale) {
        scale = g_pl_sld->sx;
    }

    obj->ty = (control->body_height - 0x28) * g_pl_sld->sy + (g_pl_sld->ty + control->water_height);

    if (pl_interact_is_in_mermaid_state(g_pl[0]) != 0) {
        if (zero == obj->sx * scale && scale != obj->sx) {
            SdSet(0x287);
        }
    }

    obj->sz = scale;
    obj->sx = scale;
    rot[0] = 0;
    rot[1] = 0;
    rot[2] = 0;

    vec.x = control->water_normal[0];
    vec.y = control->water_normal[1];
    vec.z = control->water_normal[2];

    math_tilt_rotation(rot, &vec, 0, 0, 0);
    obj->rx = rot[0];
    obj->ry = rot[1];
    obj->rz = rot[2];

    if (control->water_hit == 0) {
        task->PAquit = 1;
        obj->hidden = 1;
    } else {
        atk_main_frames_step_model(obj, 0xA);
    }
}

void effect_crown_splash_init(Task *task, unsigned char kind)
{
    PlCtrl *control = g_pl[0]->Pcontrol;
    Task *effect;
    ObjSolid *solid;
    Vec3f vec;
    unsigned short rot[3];
    float y;
    PlEffAnim *anim;
    unsigned int model;

    if (atk_main_count(task, kind) != 0) {
        return;
    }

    y = (control->body_height - 0x28) * g_pl_sld->sy
      + (g_pl_sld->ty + g_pl_move_head_move.y + control->water_height);
    if (y > g_pl_sld->sy * 300.0f + g_pl_sld->ty || y < g_pl_sld->ty - g_pl_sld->sy * 100.0f) {
        return;
    }

    rot[0] = rot[1] = rot[2] = 0;
    vec.x = control->water_normal[0];
    vec.y = control->water_normal[1];
    vec.z = control->water_normal[2];
    math_tilt_rotation(rot, &vec, 0, 0, 0);

    effect = tsk_create_model_last_from(
        task, effect_crown_splash_main, ANIME_MODEL(g_effect_uni_water_crown_dl), 0,
        (float)g_pl_move_head_move.x + g_pl_sld->tx, y, (float)g_pl_move_head_move.z + g_pl_sld->tz,
        rot[0], rot[1], rot[2], g_pl_sld->sx, g_pl_sld->sy, g_pl_sld->sz, 0, WAVE_EFFECT_UNI);
    if (effect == NULL) {
        return;
    }

    solid = (ObjSolid *)effect->obj_head;
    if (solid == NULL) {
        return;
    }

    Adm_atk_init(effect, task, kind);
    pl_act_build_tint_dl(0, (Gfx *)&effect->PAwater_crown_list, g_atk_main_xlu_env_dl, 0, 0, 0,
                         0xFF, 0xFF, 0xFF, 0x80);
    solid->init_glist = (Gfx *)((unsigned int)&effect->PAwater_crown_list | ANIME_GLIST_COPY);
    solid->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    wave_uty_set_solid_segments(solid);
    solid->header.pri = 7;
    solid->cull = 0;
    model = g_cam_obj->AModel & ANIME_REF_MASK;

    if (g_sys_real.wait_frames == 0) {
        if (ABS(g_pl[0]->Pvertical_speed) < 7.0f) {
            sd_location_play_pos_yaw_range_2(0x287, (AnimeCamera *)model, solid->tx, solid->ty,
                                             solid->tz, 600.0f);
        } else {
            sd_location_play_pos_yaw_range_2(0x284, (AnimeCamera *)model, solid->tx, solid->ty,
                                             solid->tz, 600.0f);
        }
    } else {
        PRINTF(
            ("フェードがかかっているので、効果音をならしません a=%02X\n", g_sys_real.wait_frames));
    }

    solid->sx = solid->sz = (ABS(g_pl[0]->Pvertical_speed) * 0.5 / 6.0 + 0.5) * g_pl_sld->sx;
    anim = (PlEffAnim *)&effect->PAwater_crown_anim;
    anim->speed = ABS(g_pl[0]->Pvertical_speed) * 0.03 / 5.0;
    anim->state = 0;
    anim->counter = 0;
}

void effect_crown_splash_main(Task *task, ObjSolid *obj)
{
    PlEffAnim *anim = (PlEffAnim *)&task->PAwater_crown_anim;

    switch (anim->state) {
        case 0:
            anim->state = 1;
            break;

        case 1:
            obj->sx += 0.005f;
            obj->sz += 0.005f;

            if (anim->counter < 4.5) {
                obj->sy += anim->speed;
            }
            if (anim->counter > 4.5) {
                obj->sy -= 0.02;
            }

            if (obj->sy <= 0.0) {
                obj->sy = 0.0f;
                anim->state = 2;
            }
            break;

        case 2:
            if (g_pl_move_water_hit == 0) {
                task->PAquit = 1;
                return;
            }
            break;
    }

    anim->counter++;
}

void effect_crown_null_init(Task *task, unsigned char kind) {}

void effect_crown_null_main(Task *task, ObjSolid *obj) {}
