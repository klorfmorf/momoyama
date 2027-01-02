/*
 * Author: Noriyuki Gonda (likely)
 */

#include "sys/fade.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/sprite.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
unsigned short g_fade_tex[64] = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

ObjSpritePart g_fade_parts = { SPRITE_PART_END | SPRITE_PART_TEX | 1, 8, 8, 0, 0, 0, 0 };

ObjSpriteTex g_fade_textures[2] = {
    { 8, 8, 16, 0, 0, g_fade_tex, 0, 0 },
    { 8, 8, 16, 0, 0, g_fade_tex, 0, 0 },
};

// clang-format on

int fade_in(void *task)
{
    return fade_in_by(task, 0x10);
}

int fade_in_by(Task *task, unsigned char step)
{
    ObjSprite *fade;

    if (g_sys->fade == NULL) {
        return;
    }

    osViBlack(0);

    fade = g_sys->fade;
    if (step < fade->a) {
        fade->a -= step;
        return 1;
    }

    fade->a = 0;

    obj_alloc_free_from(task, &g_sys->fade->header, 1);

    return 0;
}

int fade_out(void *task)
{
    return fade_out_by(task, 0x10);
}

int fade_out_by(Task *task, unsigned char step)
{
    if (g_sys->fade != NULL) {
        if (g_sys->fade->a != 0xFF) {
            if (g_sys->fade->a < 0xFF - step) {
                g_sys->fade->a += step;
            } else {
                g_sys->fade->a = 0xFF;
                osViBlack(1);
            }

            return 1;
        }

        osViBlack(1);
        return 0;
    }
}

void fade_create_black(void *task)
{
    fade_create(task);
    g_sys->fade->a = 0xFF;
}

void fade_create_clear(void *task)
{
    fade_create(task);
    g_sys->fade->a = 0;
}

void fade_create(Task *task)
{
    ObjSprite *fade;

    if (g_sys->fade != NULL) {
        obj_alloc_free_from(task, &g_sys->fade->header, 1);
    }

    if (obj_alloc_back(task, OBJ_KIND_2D, 1) == NULL) {
        tsk_kill(task);
        return;
    }

    g_sys->fade = (ObjSprite *)task->obj_tail;
    fade = (ObjSprite *)task->obj_tail;
    g_sys->sprite_tex_table = g_fade_textures;
    sprite_set_parts(fade, &g_fade_parts);

    fade->header.kind = OBJ_KIND_2D;
    fade->flags.scaled = 1;
    fade->flags.mode = 3;
    fade->header.pri = 11;
    fade->x = 0;
    fade->y = 0;
    fade->header.s_pri = 0xFF;
    fade->r = 0;
    fade->g = 0;
    fade->b = 0;
    fade->a = 0x80;
    fade->pal_slot = 0;
    fade->flags.tex_width_shift = 6;
    fade->flags.tex_height_shift = 5;
    fade->scale_x = 40.0f;
    fade->scale_y = 30.0f;
}

void fade_create_color(Task *task)
{
    ObjSprite *fade;

    if (g_sys_real.color_fade != NULL) {
        obj_alloc_free_from(task, &g_sys_real.color_fade->header, 1);
    }

    if (obj_alloc_back(task, OBJ_KIND_2D, 1) == NULL) {
        tsk_kill(task);
        return;
    }

    g_sys_real.color_fade = (ObjSprite *)task->obj_tail;
    fade = (ObjSprite *)task->obj_tail;
    g_sys->sprite_tex_table = g_fade_textures;
    sprite_set_parts(fade, &g_fade_parts);

    fade->header.kind = OBJ_KIND_2D;
    fade->flags.scaled = 1;
    fade->flags.mode = 3;
    fade->header.pri = 11;
    fade->x = 0;
    fade->y = 0;
    fade->header.s_pri = 0xEF;
    fade->r = 0;
    fade->g = 0;
    fade->b = 0;
    fade->a = 0x80;
    fade->pal_slot = 0;
    fade->flags.tex_width_shift = 6;
    fade->flags.tex_height_shift = 5;
    fade->scale_x = 40.0f;
    fade->scale_y = 30.0f;
}

Task *fade_start_color(Task *task, int r, int g, int b, int frames)
{
    if (frames >= 0) {
        return fade_start_color_timed(task, r, g, b, frames, -1, 0);
    } else {
        return fade_start_color_timed(task, r, g, b, 0, 0, -frames);
    }
}

void fade_check_color(void *task)
{
    fade_is_color_active(task);
}

Task *fade_start_color_timed(Task *parent, int r, int g, int b, int rise_frames, int hold_frames,
                             int fall_frames)
{
    Task *task = (*tsk_create_last_from)(parent, fade_color_main, 0);
    FadeWork *L;

    if (task == NULL) {
        return NULL;
    }

    (*fade_create_color)(task);
    g_sys_real.color_fade->r = r;
    g_sys_real.color_fade->g = g;
    g_sys_real.color_fade->b = b;
    g_sys_real.color_fade->a = 0xFF;

    L = FADE_WORK(task);
    L->rise_frames = rise_frames;
    L->hold_frames = hold_frames;
    L->fall_frames = fall_frames;

    if (rise_frames != 0) {
        L->dalpha = 256.0f / rise_frames;
    } else {
        L->dalpha = 256.0f;
    }

    PRINTF(("L->dalpha: %.1f\n", L->dalpha));
    L->active = 1;
    return task;
}

int fade_is_color_active(Task *task)
{
    FadeWork *L = FADE_WORK(task);

    return L->active;
}

void fade_color_main(Task *task, Obj *obj)
{
    FadeWork *L = FADE_WORK(task);

    switch (L->step) {
        case 0:
            L->alpha += L->dalpha;
            PRINTF(("INC: %.1f (%.1f)\n", L->alpha, L->dalpha));

            if (L->alpha >= 255.0f) {
                L->alpha = 255.0f;
                L->hold_timer = L->hold_frames;
                L->step++;
            } else {
                break;
            }

        case 1:
            L->alpha = 255.0f;
            PRINTF(("HOLD\n"));

            if (L->hold_timer-- == 0) {
                L->step++;

                if (L->fall_frames != 0) {
                    L->dalpha = 256.0f / L->fall_frames;
                } else {
                    L->dalpha = 256.0f;
                }
            } else {
                break;
            }

        case 2:
            L->alpha -= L->dalpha;
            PRINTF(("DEC: %.1f\n", L->alpha));

            if (L->alpha <= 0.0f) {
                L->alpha = 0.0f;
                L->step++;
            } else {
                break;
            }

        case 3:
            L->active = 0;
            break;
    }

    g_sys->color_fade->a = L->alpha;
}
