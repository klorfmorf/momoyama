/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_spray.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/spray/spray.h"

// clang-format off

// <<<<< data >>>>>
TaskFunc g_bomber_spray_put_steps[] = {
    bomber_spray_put,
    bomber_spray_put,
};

TaskFunc g_bomber_spray_cull_steps[] = {
    bomber_spray_cull,
    bomber_spray_cull,
};

TaskFunc g_bomber_spray_fade_steps[] = {
    bomber_spray_fade,
    bomber_spray_fade,
};
// clang-format on

void bomber_spray_init(Task *task, ObjSolid *obj)
{
    tsk_chg_run(bomber_spray_main);
}

void bomber_spray_main(Task *task, ObjSolid *obj)
{
    ObjSolid *spot = (ObjSolid *)task->obj_head;
    BomberGame *game;
    Vec3f dir;

    while (spot != NULL) {
        if (14.0f <= (spot->time = BOMBER_SPRAY_SOLID_WORK(spot)->grow + spot->time)) {
            bomber_util_free_dl(task, spot);
            spot = (ObjSolid *)obj_alloc_free_from(task, &spot->header, 1);
        } else {
            spot = (ObjSolid *)spot->header.next;
        }
    }

    spot = (ObjSolid *)task->obj_head;
    g_bomber_spray_cull_steps[BOMBER_EFFECT_WORK(task)->move](task, spot);
    spot = (ObjSolid *)task->obj_head;
    g_bomber_spray_fade_steps[BOMBER_EFFECT_WORK(task)->mode](task, spot);
    spot = (ObjSolid *)task->obj_head;
    game = BOMBER_WORK(task)->game;

    while (spot != NULL) {
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;

        math_normalize(&dir);
        math_tilt_rotation(&spot->rx, &dir, 0,
                           math_angle_to_point(spot, &dir, game->camera.eye.x, game->camera.eye.y,
                                               game->camera.eye.z),
                           0);
        spot = (ObjSolid *)spot->header.next;
    }

    if (task->obj_head == NULL && !(BOMBER_EFFECT_WORK(task)->held & 1)) {
        tsk_kill_self_and_children();
    }
}

void bomber_spray_cull(Task *task, ObjSolid *obj)
{
    while (obj != NULL) {
        BOMBER_WORK(task)->x = BOMBER_SPRAY_SOLID_WORK(obj)->x;
        BOMBER_WORK(task)->y = BOMBER_SPRAY_SOLID_WORK(obj)->y;
        BOMBER_WORK(task)->z = BOMBER_SPRAY_SOLID_WORK(obj)->z;

        if (bomber_util_is_out(task)) {
            bomber_util_free_dl(task, obj);
            obj = (ObjSolid *)obj_alloc_free_from(task, &obj->header, 1);
        } else {
            obj = (ObjSolid *)obj->header.next;
        }
    }
}

void bomber_spray_put(Task *task, ObjSolid *obj)
{
    obj->tx = (BOMBER_SPRAY_SOLID_WORK(obj)->x = BOMBER_EFFECT_WORK(task)->x) * 0.1;
    obj->ty = (BOMBER_SPRAY_SOLID_WORK(obj)->y = BOMBER_EFFECT_WORK(task)->y) * 0.1;
    obj->tz = (BOMBER_SPRAY_SOLID_WORK(obj)->z = BOMBER_EFFECT_WORK(task)->z) * 0.1;
}

void bomber_spray_fade(Task *effect, ObjSolid *obj)
{
    float t;
    unsigned char prim_fade;
    unsigned char env_fade;
    Gfx *dl;

    while (obj != NULL) {
        t = obj->time - 7.0f;
        if (t >= 0.0f) {
            t /= 7.0f;
            prim_fade = 256 - BOMBER_SPRAY_SOLID_WORK(obj)->prim_a;
            prim_fade *= t;
            env_fade = 256 - BOMBER_SPRAY_SOLID_WORK(obj)->env_a;
            env_fade *= t;
            dl = (Gfx *)((unsigned int)obj->init_glist & ANIME_ADDR_MASK);
            gSPDisplayList(dl++, g_bomber_dl_effect);
            gDPSetColor(dl++, G_SETPRIMCOLOR,
                        (_SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->prim_a + prim_fade, 0, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->prim_r, 24, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->prim_g, 16, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->prim_b, 8, 8)));
            gDPSetColor(dl++, G_SETENVCOLOR,
                        (_SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->env_a + env_fade, 0, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->env_r, 24, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->env_g, 16, 8)
                         | _SHIFTL(BOMBER_SPRAY_SOLID_WORK(obj)->env_b, 8, 8)));
            gSPEndDisplayList(dl);
        }

        obj = (ObjSolid *)obj->header.next;
    }
}

Task *bomber_spray_create(Task *task, unsigned char mode, float size, float grow,
                          unsigned char prim_r, unsigned char prim_g, unsigned char prim_b,
                          unsigned char prim_a, unsigned char env_r, unsigned char env_g,
                          unsigned char env_b, unsigned char env_a, float x, float y, float z,
                          float offset_x, float offset_y, float offset_z)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *effect;
    Gfx *dl;
    ObjSolid *spot;
    float scale;

    size /= 255.0;
    scale = size * 0.1;
    effect = tsk_create_model_last_from(
        game->effects, bomber_spray_init, (unsigned int)g_spray_anim_58 + ANIME_KIND_ANIME, NULL,
        0.0f, 0.0f, 0.0f, 0, 0, 0, scale, scale, scale, FILE_SPRAY, 0);
    if (effect != NULL) {
        BOMBER_WORK(effect)->game = game;
        dl = bomber_util_alloc_dl(effect);
        if (dl == NULL) {
            tsk_kill_with_children(effect);
            return NULL;
        }

        BOMBER_EFFECT_WORK(effect)->held = 0;
        BOMBER_EFFECT_WORK(effect)->owner = task;
        BOMBER_EFFECT_WORK(effect)->owner_id = BOMBER_WORK(task)->hit.id;
        BOMBER_EFFECT_WORK(effect)->move = 0;
        BOMBER_EFFECT_WORK(effect)->mode = mode;
        BOMBER_EFFECT_WORK(effect)->x = x;
        BOMBER_EFFECT_WORK(effect)->y = y;
        BOMBER_EFFECT_WORK(effect)->z = z;
        BOMBER_EFFECT_WORK(effect)->offset_x = offset_x;
        BOMBER_EFFECT_WORK(effect)->offset_y = offset_y;
        BOMBER_EFFECT_WORK(effect)->offset_z = offset_z;

        spot = (ObjSolid *)effect->obj_head;
        spot->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        gSPDisplayList(dl++, g_bomber_dl_effect);
        gDPSetPrimColor(dl++, 0, 0, prim_r, prim_g, prim_b, prim_a);
        gDPSetEnvColor(dl++, env_r, env_g, env_b, env_a);
        gSPEndDisplayList(dl);

        spot->time = 0.0f;
        BOMBER_SPRAY_SOLID_WORK(spot)->grow = grow;
        spot->header.pri = 10;

        BOMBER_SPRAY_SOLID_WORK(spot)->prim_r = prim_r;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_g = prim_g;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_b = prim_b;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_r = env_r;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_g = env_g;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_b = env_b;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_a = prim_a;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_a = env_a;
        g_bomber_spray_put_steps[0](effect, spot);
    }

    return effect;
}

Task *bomber_spray_attach(Task *task, Task *effect, unsigned char mode)
{
    BomberGame *game;

    if (effect == NULL) {
        game = BOMBER_WORK(task)->game;
        effect = tsk_create_last_from(game->effects, bomber_spray_init, 0);
        if (effect != NULL) {
            BOMBER_EFFECT_WORK(effect)->owner = task;
            BOMBER_WORK(effect)->game = game;
        }
    }

    if (effect != NULL) {
        BOMBER_EFFECT_WORK(effect)->owner = task;
        BOMBER_EFFECT_WORK(effect)->held = 0;
        BOMBER_EFFECT_WORK(effect)->owner_id = BOMBER_WORK(task)->hit.id;
        BOMBER_EFFECT_WORK(effect)->move = 0;
        BOMBER_EFFECT_WORK(effect)->mode = mode;
    }

    return effect;
}

Task *bomber_spray_add(Task *effect, float size, float grow, unsigned char prim_r,
                       unsigned char prim_g, unsigned char prim_b, unsigned char prim_a,
                       unsigned char env_r, unsigned char env_g, unsigned char env_b,
                       unsigned char env_a, float x, float y, float z, float offset_x,
                       float offset_y, float offset_z)
{
    ObjSolid *spot;
    Gfx *dl;
    unsigned char type;

    if (effect == NULL) {
        return NULL;
    }

    spot = (ObjSolid *)obj_alloc_back(effect, 2, 1);
    if (spot != NULL) {
        dl = bomber_util_alloc_dl(effect);
        if (dl == NULL) {
            obj_alloc_free_from(effect, &spot->header, 1);
            return NULL;
        }

        BOMBER_EFFECT_WORK(effect)->x = x;
        BOMBER_EFFECT_WORK(effect)->y = y;
        BOMBER_EFFECT_WORK(effect)->z = z;
        BOMBER_EFFECT_WORK(effect)->offset_x = offset_x;
        BOMBER_EFFECT_WORK(effect)->offset_y = offset_y;
        BOMBER_EFFECT_WORK(effect)->offset_z = offset_z;

        spot->AModel = (unsigned int)g_spray_anim_58 + ANIME_KIND_ANIME;
        spot->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        gSPDisplayList(dl++, g_bomber_dl_effect);
        gDPSetPrimColor(dl++, 0, 0, prim_r, prim_g, prim_b, prim_a);
        gDPSetEnvColor(dl++, env_r, env_g, env_b, env_a);
        gSPEndDisplayList(dl);

        size /= 255.0;
        spot->sz = spot->sy = spot->sx = size * 0.1;
        spot->time = 0.0f;
        spot->rx = ANGLE_BILLBOARD;
        spot->ry = ANGLE_BILLBOARD;
        spot->rz = ANGLE_BILLBOARD;
        spot->SegWave[0].file_id = FILE_SPRAY;

        wave_uty_set_solid_segments(spot);
        BOMBER_SPRAY_SOLID_WORK(spot)->grow = grow;
        spot->header.pri = 10;

        BOMBER_SPRAY_SOLID_WORK(spot)->prim_r = prim_r;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_g = prim_g;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_b = prim_b;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_r = env_r;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_g = env_g;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_b = env_b;
        BOMBER_SPRAY_SOLID_WORK(spot)->prim_a = prim_a;
        BOMBER_SPRAY_SOLID_WORK(spot)->env_a = env_a;

        type = BOMBER_EFFECT_WORK(effect)->move;
        g_bomber_spray_put_steps[type](effect, spot);
    }
}

Task *bomber_spray_hold(Task *task, Task *effect, unsigned char mode)
{
    effect = bomber_spray_attach(task, effect, mode);
    if (effect != NULL) {
        BOMBER_EFFECT_WORK(effect)->held |= 1;
    }

    return effect;
}

void bomber_spray_release(Task *task)
{
    if (task != NULL) {
        BOMBER_EFFECT_WORK(task)->held &= ~1;
    }
}
