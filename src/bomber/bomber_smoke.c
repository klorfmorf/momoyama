/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_smoke.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/ksmoke/ksmoke.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_bomber_smoke_imgs[] = {
    (unsigned int)g_ksmoke_tex_16,
    (unsigned int)g_ksmoke_tex_1,
    (unsigned int)g_ksmoke_tex_2,
    (unsigned int)g_ksmoke_tex_3,
    (unsigned int)g_ksmoke_tex_4,
    (unsigned int)g_ksmoke_tex_5,
    (unsigned int)g_ksmoke_tex_6,
    (unsigned int)g_ksmoke_tex_7,
    (unsigned int)g_ksmoke_tex_8,
    (unsigned int)g_ksmoke_tex_9,
    (unsigned int)g_ksmoke_tex_10,
    (unsigned int)g_ksmoke_tex_11,
    (unsigned int)g_ksmoke_tex_12,
    (unsigned int)g_ksmoke_tex_13,
    (unsigned int)g_ksmoke_tex_14,
    (unsigned int)g_ksmoke_tex_15,
};

TaskFunc g_bomber_smoke_put_steps[] = {
    bomber_smoke_put_fixed,
    bomber_smoke_put_follow,
};

TaskFunc g_bomber_smoke_move_steps[] = {
    bomber_smoke_stay,
    bomber_smoke_follow,
};
// clang-format on

void bomber_smoke_init(Task *task, ObjSolid *obj)
{
    BOMBER_EFFECT_WORK(task)->unk_0c = 0;
    tsk_chg_run(bomber_smoke_main);
}

void bomber_smoke_main(Task *task, ObjSolid *obj)
{
    ObjSolid *puff = (ObjSolid *)task->obj_head;

    while (puff != NULL) {
        if (bomber_util_seg_anim_step(puff, g_bomber_smoke_imgs, 0, NULL, 8)) {
            bomber_util_free_dl(task, puff);
            puff = (ObjSolid *)obj_alloc_free_from(task, &puff->header, 1);
        } else {
            puff = (ObjSolid *)puff->header.next;
        }
    }

    puff = (ObjSolid *)task->obj_head;
    g_bomber_smoke_move_steps[BOMBER_EFFECT_WORK(task)->move](task, puff);

    if (task->obj_head == NULL && !(BOMBER_EFFECT_WORK(task)->held & 1)) {
        tsk_kill_self_and_children();
    }
}

void bomber_smoke_stay(Task *task, ObjSolid *obj)
{
    while (obj != NULL) {
        BOMBER_WORK(task)->x = BOMBER_PUFF_SOLID_WORK(obj)->x;
        BOMBER_WORK(task)->y = BOMBER_PUFF_SOLID_WORK(obj)->y;
        BOMBER_WORK(task)->z = BOMBER_PUFF_SOLID_WORK(obj)->z;

        if (bomber_util_is_out(task)) {
            bomber_util_free_dl(task, obj);
            obj = (ObjSolid *)obj_alloc_free_from(task, &obj->header, 1);
        } else {
            bomber_util_set_water_pri(task, obj);
            obj = (ObjSolid *)obj->header.next;
        }
    }
}

void bomber_smoke_put_fixed(Task *task, ObjSolid *obj)
{
    float tenths;

    tenths = BOMBER_EFFECT_WORK(task)->x;
    BOMBER_PUFF_SOLID_WORK(obj)->x = tenths;
    obj->tx = tenths * 0.1;
    tenths = BOMBER_EFFECT_WORK(task)->y;
    BOMBER_PUFF_SOLID_WORK(obj)->y = tenths;
    obj->ty = tenths * 0.1;
    tenths = BOMBER_EFFECT_WORK(task)->z;
    BOMBER_PUFF_SOLID_WORK(obj)->z = tenths;
    obj->tz = tenths * 0.1;
}

void bomber_smoke_follow(Task *task, ObjSolid *obj)
{
    Task *owner = BOMBER_EFFECT_WORK(task)->owner;
    ObjSolid *model;
    float z;
    float y;
    float x;

    if (BOMBER_EFFECT_WORK(task)->owner_id == BOMBER_WORK(owner)->hit.id
        && (model = (ObjSolid *)owner->obj_head) != NULL) {
        BOMBER_EFFECT_WORK(task)->x = BOMBER_WORK(owner)->x;
        BOMBER_EFFECT_WORK(task)->y = BOMBER_WORK(owner)->y;
        BOMBER_EFFECT_WORK(task)->z = BOMBER_WORK(owner)->z;
        BOMBER_EFFECT_WORK(task)->owner_rx = model->rx;
        BOMBER_EFFECT_WORK(task)->owner_ry = model->ry;
        BOMBER_EFFECT_WORK(task)->owner_rz = model->rz;
    }

    while (obj != NULL) {
        x = BOMBER_PUFF_SOLID_WORK(obj)->x;
        y = BOMBER_PUFF_SOLID_WORK(obj)->y;
        z = BOMBER_PUFF_SOLID_WORK(obj)->z;
        solid_atari_rotate(BOMBER_EFFECT_WORK(task)->owner_rx, BOMBER_EFFECT_WORK(task)->owner_ry,
                           BOMBER_EFFECT_WORK(task)->owner_rz, &x, &y, &z);
        x += BOMBER_EFFECT_WORK(task)->x;
        BOMBER_WORK(task)->x = x;
        y += BOMBER_EFFECT_WORK(task)->y;
        BOMBER_WORK(task)->y = y;
        z += BOMBER_EFFECT_WORK(task)->z;
        BOMBER_WORK(task)->z = z;

        if (bomber_util_is_out(task)) {
            bomber_util_free_dl(task, obj);
            obj = (ObjSolid *)obj_alloc_free_from(task, &obj->header, 1);
        } else {
            obj->tx = x * 0.1;
            obj->ty = y * 0.1;
            obj->tz = z * 0.1;
            bomber_util_set_water_pri(task, obj);
            obj = (ObjSolid *)obj->header.next;
        }
    }
}

void bomber_smoke_put_follow(Task *task, ObjSolid *obj)
{
    Task *owner = BOMBER_EFFECT_WORK(task)->owner;
    ObjSolid *model;

    BOMBER_EFFECT_WORK(task)->x = BOMBER_WORK(owner)->x;
    BOMBER_EFFECT_WORK(task)->y = BOMBER_WORK(owner)->y;
    BOMBER_EFFECT_WORK(task)->z = BOMBER_WORK(owner)->z;

    model = (ObjSolid *)owner->obj_head;
    BOMBER_EFFECT_WORK(task)->owner_rx = model->rx;
    BOMBER_EFFECT_WORK(task)->owner_ry = model->ry;
    BOMBER_EFFECT_WORK(task)->owner_rz = model->rz;

    BOMBER_PUFF_SOLID_WORK(obj)->x = BOMBER_EFFECT_WORK(task)->offset_x;
    BOMBER_PUFF_SOLID_WORK(obj)->y = BOMBER_EFFECT_WORK(task)->offset_y;
    BOMBER_PUFF_SOLID_WORK(obj)->z = BOMBER_EFFECT_WORK(task)->offset_z;
}

Task *bomber_smoke_create(Task *task, unsigned char step, float size, unsigned char period,
                          unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                          float x, float y, float z, float offset_x, float offset_y, float offset_z)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *puffs;
    Gfx *dl;
    ObjSolid *puff;
    float scale;

    size /= 100.0;
    scale = size * 0.1;
    puffs = tsk_create_model_last_from(game->effects, bomber_smoke_init,
                                       ANIME_MODEL(g_ksmoke_dl_40), NULL, 0.0f, 0.0f, 0.0f, 0x8000,
                                       0x8000, 0x8000, scale, scale, scale, WAVE_KSMOKE, 0);
    if (puffs != NULL) {
        BOMBER_WORK(puffs)->game = game;
        dl = bomber_util_alloc_dl(puffs);
        if (dl == NULL) {
            tsk_kill_with_children(puffs);
            return NULL;
        }

        BOMBER_EFFECT_WORK(puffs)->held = 0;
        BOMBER_EFFECT_WORK(puffs)->owner = task;
        BOMBER_EFFECT_WORK(puffs)->owner_id = BOMBER_WORK(task)->hit.id;
        BOMBER_EFFECT_WORK(puffs)->move = step;
        BOMBER_EFFECT_WORK(puffs)->x = x;
        BOMBER_EFFECT_WORK(puffs)->y = y;
        BOMBER_EFFECT_WORK(puffs)->z = z;
        BOMBER_EFFECT_WORK(puffs)->offset_x = offset_x;
        BOMBER_EFFECT_WORK(puffs)->offset_y = offset_y;
        BOMBER_EFFECT_WORK(puffs)->offset_z = offset_z;

        puff = (ObjSolid *)puffs->obj_head;
        puff->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        gSPDisplayList(dl++, g_bomber_dl_smoke);
        gDPSetEnvColor(dl++, r, g, b, a);
        gSPEndDisplayList(dl);

        bomber_util_seg_anim_start(puff, g_bomber_smoke_imgs, 0, 0x10, period, NULL, WAVE_KSMOKE,
                                   8);
        g_bomber_smoke_put_steps[step](puffs, puff);
    }

    return puffs;
}

Task *bomber_smoke_attach(Task *task, Task *puffs, unsigned char step)
{
    if (puffs == NULL) {
        BomberGame *game = BOMBER_WORK(task)->game;

        puffs = tsk_create_last_from(game->effects, bomber_smoke_init, 0);
        if (puffs != NULL) {
            BOMBER_EFFECT_WORK(puffs)->owner = task;
            BOMBER_WORK(puffs)->game = game;
        }
    }

    if (puffs != NULL) {
        BOMBER_EFFECT_WORK(puffs)->owner = task;
        BOMBER_EFFECT_WORK(puffs)->held = 0;
        BOMBER_EFFECT_WORK(puffs)->owner_id = BOMBER_WORK(task)->hit.id;
        BOMBER_EFFECT_WORK(puffs)->move = step;
    }

    return puffs;
}

int bomber_smoke_add(Task *puffs, float size, unsigned char period, unsigned char r,
                     unsigned char g, unsigned char b, unsigned char a, float x, float y, float z,
                     float offset_x, float offset_y, float offset_z)
{
    ObjSolid *puff;
    Gfx *dl;
    unsigned char type;

    if (puffs == NULL) {
        return 0;
    }

    puff = (ObjSolid *)obj_alloc_back(puffs, 2, 1);
    if (puff != NULL) {
        dl = bomber_util_alloc_dl(puffs);
        if (dl == NULL) {
            obj_alloc_free_from(puffs, &puff->header, 1);
            return 0;
        }

        BOMBER_EFFECT_WORK(puffs)->x = x;
        BOMBER_EFFECT_WORK(puffs)->y = y;
        BOMBER_EFFECT_WORK(puffs)->z = z;
        BOMBER_EFFECT_WORK(puffs)->offset_x = offset_x;
        BOMBER_EFFECT_WORK(puffs)->offset_y = offset_y;
        BOMBER_EFFECT_WORK(puffs)->offset_z = offset_z;

        puff->AModel = ANIME_MODEL(g_ksmoke_dl_40);
        puff->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        gSPDisplayList(dl++, g_bomber_dl_smoke);
        gDPSetEnvColor(dl++, r, g, b, a);
        gSPEndDisplayList(dl);

        size /= 100.0;
        puff->sz = puff->sy = puff->sx = size * 0.1;
        puff->rx = ANGLE_BILLBOARD;
        puff->ry = ANGLE_BILLBOARD;
        puff->rz = ANGLE_BILLBOARD;
        puff->SegWave[0].wave_no = WAVE_KSMOKE;

        wave_uty_set_solid_segments(puff);
        bomber_util_seg_anim_start(puff, g_bomber_smoke_imgs, 0, 0x10, period, NULL, WAVE_KSMOKE,
                                   8);
        type = BOMBER_EFFECT_WORK(puffs)->move;
        g_bomber_smoke_put_steps[type](puffs, puff);
    }
}

Task *bomber_smoke_hold(Task *task, Task *effect, unsigned char step)
{
    effect = bomber_smoke_attach(task, effect, step);
    if (effect != NULL) {
        BOMBER_EFFECT_WORK(effect)->held |= 1;
    }

    return effect;
}

void bomber_smoke_release(Task *task)
{
    if (task != NULL) {
        BOMBER_EFFECT_WORK(task)->held &= ~1;
    }
}
