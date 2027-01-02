/*
 * Author: unknown
 */

#include "enemy_tlb/ripple_sample.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "sys/ripple.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/item_effect/item_effect.h"
#include "gfx/water_tex/water_tex.h"

// clang-format off

// <<<<< data >>>>>
int g_ripple_sample_unused = 0;

int g_ripple_sample_probe_size = 15;

unsigned char g_ripple_sample_unused_colors[] = { 100, 30, 100, 255, 255, 255 };
// clang-format on

void ripple_sample_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 200;
    surface->depth = 200;
    surface->flags = RIPPLE_TEXTURED | RIPPLE_MIRROR_S | 0x8 | 0x20;
    surface->texture = ripple_sample_get_texture();
    surface->damping = 0.1f;
    surface->time_step = 0.03f;
    surface->exec = NULL;
    surface->update = NULL;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;
    (*tsk_chg)(ripple_start);
}

void Eripple_sample2_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = task->Eripple_surface;

    PRINTF(("Eripple_sample2_init start\n"));
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2 + 1)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2 + 1)] = 200.0f;
    (*tsk_chg)(ripple_main);
    PRINTF(("Eripple_sample2_init end\n"));
}

void ripple_sample_probe_pl(Task *task)
{
    int x;
    int y;
    ColHit ray;

    ray.x = g_pl_1_sld->tx;
    ray.y = g_pl_1_sld->ty;
    ray.z = g_pl_1_sld->tz;
    (*ripple_check_height)(&ray, task);
}

void ripple_sample_probe_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = g_ripple_sample_probe_size;
    surface->rows = g_ripple_sample_probe_size;
    surface->width = 2000;
    surface->depth = 2000;
    surface->flags = RIPPLE_SMOOTH | RIPPLE_TEXTURED | RIPPLE_MIRROR_S | 0x8 | 0x20;
    surface->texture = ripple_sample_get_texture();
    surface->damping = 0.01f;
    surface->time_step = 0.01f;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;

    surface->exec = Eripple_sample2_init;
    surface->update = ripple_sample_probe_pl;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_wave_main(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    int x;
    int y;
    float wave;

    for (y = 0; y < surface->rows + 2; y++) {
        for (x = 0; x < surface->cols + 2; x++) {
            surface->heights[RIPPLE_CELL(surface, x, y)] = 0.0f;
        }
    }

    for (y = 2; y < surface->rows; y++) {
        for (x = 2; x < surface->cols; x++) {
            wave = (*trig_sin)((int)((g_sys->game_loops_count * 0.4 * 2
                                      + (surface->cols - x + 1) * 5 + (surface->rows - y + 1) * 5)
                                     * 9.0 * 2)
                               & 0x3FF);
            surface->heights[RIPPLE_CELL(surface, x, y)] =
                ((*trig_sin)((int)((g_sys->game_loops_count * 0.4 * 2 + (surface->cols - x + 1) * 8
                                    + (surface->rows - y + 1) * 8)
                                   * 14.0 * 2)
                             & 0x3FF)
                 + wave)
                * 40.0f / 2;
        }
    }
}

void ripple_sample_wave_init(Task *task, ObjSolid *obj)
{
    Task *header = task;
    unsigned short *texture;
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 12500;
    surface->depth = 12500;
    surface->flags = RIPPLE_SMOOTH | RIPPLE_TEXTURED | RIPPLE_XLU | RIPPLE_NO_SIMULATE
                   | RIPPLE_DOUBLE_BUF | RIPPLE_COPY_GLIST | RIPPLE_SCROLL;

    texture = (unsigned short *)(*GetAddress)((int)g_water_tex_1, WAVE_WATER_TEX);
    surface->texture = texture;
    surface->r = 0x20;
    surface->g = 0x20;
    surface->b = 0xC0;
    surface->a = 0xD0;
    surface->tex_scale_s = 2.0f;
    surface->tex_scale_t = 2.0f;
    surface->env_tex = ripple_sample_get_texture();
    surface->env_tex2 = NULL;
    surface->damping = 0.02f;
    surface->time_step = 0.02f;

    model = (ObjSolid *)header->obj_head;
    model->header.pri = 5;
    model->sx = model->sy = model->sz = 0.16f;

    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etimer = 0;
    surface->exec = Eripple_sample2_init;
    surface->update = ripple_sample_wave_main;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_raise_probe(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    ColHit ray;

    if (task->Etimer == 0) {
        surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2)] = 400.0f;
        surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2 + 1)] = 400.0f;
        surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2)] = 400.0f;
        surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2 + 1)] =
            400.0f;
    }

    task->Etimer = (task->Etimer + 1) & 0xFF;
    ray.x = g_pl_1_sld->tx;
    ray.y = g_pl_1_sld->ty;
    ray.z = g_pl_1_sld->tz;
    (*ripple_check_height)(&ray, task);
}

void ripple_sample_hilite_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 1000;
    surface->depth = 1000;
    surface->flags = RIPPLE_SMOOTH | RIPPLE_XLU | RIPPLE_HILITE;
    surface->r = 0;
    surface->g = 0;
    surface->b = 0x60;
    surface->a = 0xC0;
    surface->env_tex = ripple_sample_get_texture();
    surface->env_tex2 = NULL;
    surface->damping = 0.02f;
    surface->time_step = 0.04f;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;
    model->rx = 0;

    task->Etimer = 0;
    surface->exec = Eripple_sample2_init;
    surface->update = ripple_sample_raise_probe;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_sway_main(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    int x;
    int y;
    ColHit ray;

    for (y = 0; y < surface->rows + 2; y++) {
        for (x = 0; x < surface->cols + 2; x++) {
            surface->heights[RIPPLE_CELL(surface, x, y)] =
                (*trig_sin)(((g_sys->game_loops_count + (surface->cols - x) * 4 + 4) << 5) & 0x3FF)
                * x * 4.0f;
        }
    }

    ray.x = g_pl_1_sld->tx;
    ray.y = g_pl_1_sld->ty;
    ray.z = g_pl_1_sld->tz;
    (*ripple_check_height)(&ray, task);
}

void ripple_sample_sway_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 6;
    surface->rows = 6;
    surface->width = 110;
    surface->depth = 110;
    surface->flags = RIPPLE_SMOOTH | RIPPLE_TEXTURED | RIPPLE_NO_SIMULATE;
    surface->texture = ripple_sample_get_texture();
    surface->tex_scale_s = 5.0f;
    surface->damping = 0.02f;
    surface->time_step = 0.04f;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;
    model->rx = 0;

    task->Etimer = 0;
    surface->exec = NULL;
    surface->update = ripple_sample_sway_main;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_plain_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 1000;
    surface->depth = 1000;
    surface->flags = 0;
    surface->r = 0;
    surface->g = 0;
    surface->b = 0x60;
    surface->a = 0xC0;
    surface->damping = 0.01f;
    surface->time_step = 0.02f;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;

    surface->exec = Eripple_sample2_init;
    surface->update = ripple_sample_probe_pl;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_init_step(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = task->Eripple_surface;

    PRINTF(("Eripple_sample2_init start\n"));
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2, surface->rows / 2 + 1)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2)] = 200.0f;
    surface->heights[RIPPLE_CELL(surface, surface->cols / 2 + 1, surface->rows / 2 + 1)] = 200.0f;

    (*tsk_chg)(ripple_main);
    PRINTF(("Eripple_sample2_init end\n"));
    (*ripple_update_normals)(task);
}

void ripple_sample_small_init(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = (*ripple_create_surface)();
    ObjSolid *model;

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        (*tsk_kill_self)();
        return;
    }

    task->Eripple_surface = surface;
    surface->cols = 5;
    surface->rows = 4;
    surface->width = 4000;
    surface->depth = 3000;
    surface->flags = 0;
    surface->r = 0;
    surface->g = 0;
    surface->b = 0x60;
    surface->a = 0xC0;
    surface->damping = 0.01f;
    surface->time_step = 0.02f;

    model = (ObjSolid *)task->obj_head;
    model->tx = 0.0f;
    model->ty = 10.0f;
    model->tz = 0.0f;

    surface->exec = ripple_sample_init_step;
    surface->update = ripple_sample_probe_pl;
    (*tsk_chg)(ripple_start);
}

void ripple_sample_uni_ride(Task *task, ObjSolid *obj)
{
    ColHit ray;

    ray.x = obj->tx;
    ray.z = obj->tz;
    (*ripple_check_height)(&ray, task);
    obj->ty = ray.ans_y;
}

void ripple_sample_uni_init(Task *task, ObjSolid *obj)
{
    Task *object = task;

    obj->rx = obj->ry = obj->rz = 0;
    obj->tx = obj->ty = obj->tz = 0.0f;
    task->Euni_grid = NULL;
    task->Euni_unk_04 = 0;
    task->Euni_unk_08 = 0;
    task->Espawn = NULL;
    task->Egravity = 25;
    task->Emessage = 0;
    task->Erespawn_delay = 20;
    task->Ecol_mask = ENE_COL_GROUND;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    task->status = TASK_STATUS_GAME_UPDATE;

    object->atk_radius = 20;
    object->atk_offset_y = 40;
    object->atk_offset_z = 0;
    object->hit_ref = -1;
    object->hit = NULL;
    object->hit_kind = HIT_KIND_BODY;
    object->width = 100;
    object->height = 160;
    object->offset_y = 0;
    object->hit_by = NULL;
    object->hit_idx = 0;
    object->Ecol_height = 10;
    object->Ecol_width = 5;
    object->Ecol_depth = 5;
    object->Ecol_offset_y = 0;

    obj->cull_size[0] = (float)task->Ecol_width / 2;
    obj->cull_size[1] = task->Ecol_height;
    task->Ehealth = 1;
    (*ene_util_set_pl_2)(task);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 251;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*tsk_chg)(ripple_sample_uni_ride);
}

unsigned short *ripple_sample_get_texture(void)
{
    unsigned int texture = (*GetAddress)((int)g_item_effect_tex_explosion_5, WAVE_ITEM_EFFECT);

    if (texture == (unsigned int)-1) {
        PRINTF(("**** Ene_uni1 wave is not decoded ****\n"));
        return NULL;
    }

    return (unsigned short *)texture;
}
