/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "enemy/ene_util.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

void ene_util_wave_error(unsigned short kind, unsigned short wave_no)
{
    PRINTF(("ENEMY wave set  error kind %d stage %d wave %d\n", kind, g_sys->stage_no, wave_no));
    PRINTF(("ENEMY wave set  error kind %d stage %d wave %d\n", kind, g_sys->stage_no, wave_no));
    PRINTF(("ENEMY wave set  error kind %d stage %d wave %d\n", kind, g_sys->stage_no, wave_no));
    PRINTF(("ENEMY wave set  error kind %d stage %d wave %d\n", kind, g_sys->stage_no, wave_no));
    PRINTF(("ENEMY wave set  error kind %d stage %d wave %d\n", kind, g_sys->stage_no, wave_no));
    PRINTF(
        ("echo \"stage %d kind %d  wave %d\" | mail usr00751\n", g_sys->stage_no, kind, wave_no));
}

void ene_util_set_anim(Task *task, int index, float scale, int loop)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->ani_tm = scale * 256.0f;
    model->ani_fg = loop;
    model->AModel =
        (unsigned int)g_ene_common_kinds[task->Etype2 - 1]->models[index] + ANIME_KIND_ANIME;

    model->SegWave[0].wave_no = *g_ene_common_kinds[task->Etype2 - 1]->wave_no;
    if (wave_uty_get_addr(model->SegWave[0].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[0].wave_no);
        wave_uty_load(model->SegWave[0].wave_no);
    }

    model->SegWave[1].wave_no = g_ene_common_kinds[task->Etype2 - 1]->wave_no[1];
    if (wave_uty_get_addr(model->SegWave[1].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[1].wave_no);
        wave_uty_load(model->SegWave[1].wave_no);
    }

    model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    if (model->SegWave[0].wave_no == model->SegWave[1].wave_no
        || model->SegWave[0].wave_no == model->SegWave[2].wave_no) {
        model->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(model);

    if (task->Eflags_04 & ENE_FLAG_ANIMATE_BACKWARDS) {
        model->time = anime_get_frame_count(model) - 1.0f;
    } else {
        model->time = 0.0f;
    }
}

ObjSolid *ene_util_add_anim_model(Task *task, int index, float scale, int loop)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model = (ObjSolid *)obj_alloc_back(task, 2, 1);

    if (model != NULL) {
        model->ani_tm = scale * 256.0f;
        model->ani_fg = loop;
        model->AModel =
            (unsigned int)g_ene_common_kinds[task->Etype2 - 1]->models[index] + ANIME_KIND_ANIME;

        model->SegWave[0].wave_no = *g_ene_common_kinds[task->Etype2 - 1]->wave_no;
        if (wave_uty_get_addr(model->SegWave[0].wave_no) == (unsigned int)-1) {
            ene_util_wave_error(task->Etype, model->SegWave[0].wave_no);
            wave_uty_load(model->SegWave[0].wave_no);
        }

        model->SegWave[1].wave_no = g_ene_common_kinds[task->Etype2 - 1]->wave_no[1];
        if (wave_uty_get_addr(model->SegWave[1].wave_no) == (unsigned int)-1) {
            ene_util_wave_error(task->Etype, model->SegWave[1].wave_no);
            wave_uty_load(model->SegWave[1].wave_no);
        }

        model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;

        if (head->SegWave[0].wave_no == head->SegWave[1].wave_no
            || head->SegWave[0].wave_no == head->SegWave[2].wave_no) {
            head->SegWave[0].wave_no = 0;
        }

        model->init_glist = head->init_glist;
        model->tx = head->tx;
        model->ty = head->ty;
        model->tz = head->tz;
        model->rx = head->rx;
        model->ry = head->ry;
        model->rz = head->rz;
        model->sx = head->sx;
        model->sy = head->sy;
        model->sz = head->sz;
        wave_uty_set_solid_segments(model);

        if (task->Eflags_04 & ENE_FLAG_ANIMATE_BACKWARDS) {
            model->time = anime_get_frame_count(model) - 1.0f;
        } else {
            model->time = 0.0f;
        }

        return model;
    }

    return NULL;
}

void ene_util_animate(Task *task)
{
    ObjSolid *model;

    if (!(task->Eflags_04 & ENE_FLAG_ANIMATE)) {
        return;
    }

    if (!(task->Eflags_04 & ENE_FLAG_ANIMATE_BACKWARDS)) {
        model = (ObjSolid *)task->obj_head;

        do {
            if (!(model->ani_fg & ANI_FG_END)) {
                model->time += (float)model->ani_tm * 2 / 256;

                if (!(model->ani_fg & ANI_FG_LOOP)) {
                    if (anime_get_frame_count(model) - 1.0f <= model->time) {
                        model->time = anime_get_frame_count(model) - 1.0f;
                        model->ani_fg |= ANI_FG_END;
                    }
                } else {
                    model->ani_fg &= ~ANI_FG_LOOPED;

                    if (anime_get_frame_count(model) <= model->time) {
                        model->time -= anime_get_frame_count(model);
                        model->ani_fg |= ANI_FG_LOOPED;
                    }
                }
            }

            model = (ObjSolid *)model->header.next;
        } while (model != NULL);
    } else {
        model = (ObjSolid *)task->obj_head;

        do {
            if (!(model->ani_fg & ANI_FG_END)) {
                model->time -= (float)model->ani_tm * 2 / 256;

                if (!(model->ani_fg & ANI_FG_LOOP)) {
                    if (model->time <= 0.0f) {
                        model->time = 0.0f;
                        model->ani_fg |= ANI_FG_END;
                    }
                } else {
                    model->ani_fg &= ~ANI_FG_LOOPED;

                    if (model->time < 0.0f) {
                        model->time += anime_get_frame_count(model);
                        model->ani_fg |= ANI_FG_LOOPED;
                    }
                }
            }

            model = (ObjSolid *)model->header.next;
        } while (model != NULL);
    }
}

void ene_util_set_solid_model(Task *task, ObjSolid *obj, int index)
{
    obj->AModel = ANIME_MODEL(g_ene_common_kinds[task->Etype2 - 1]->models[index]);
    obj->SegWave[0].wave_no = *g_ene_common_kinds[task->Etype2 - 1]->wave_no;
    if (wave_uty_get_addr(obj->SegWave[0].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, obj->SegWave[0].wave_no);
        wave_uty_load(obj->SegWave[0].wave_no);
    }

    obj->SegWave[1].wave_no = g_ene_common_kinds[task->Etype2 - 1]->wave_no[1];
    if (wave_uty_get_addr(obj->SegWave[1].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, obj->SegWave[1].wave_no);
        wave_uty_load(obj->SegWave[1].wave_no);
    }

    obj->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    if (obj->SegWave[0].wave_no == obj->SegWave[1].wave_no
        || obj->SegWave[0].wave_no == obj->SegWave[2].wave_no) {
        obj->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(obj);
}

void ene_util_set_model(Task *task, int index)
{
    ene_util_set_solid_model(task, (ObjSolid *)task->obj_head, index);
}

void ene_util_set_model_scaled(Task *task, int index)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;

    solid->sx = 0.1f;
    solid->sy = 0.1f;
    solid->sz = 0.1f;
    ene_util_set_solid_model(task, solid, index);
}

ObjSolid *ene_util_add_model(Task *task, int index)
{
    ObjSolid *node;

    node = (ObjSolid *)obj_alloc_back(task, 2, 1);
    if (node != NULL) {
        if (node != NULL) {
            node->init_glist =
                (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD);
            node->sx = 0.1f;
            node->sy = 0.1f;
            node->sz = 0.1f;
            ene_util_set_solid_model(task, node, index);

            return node;
        }
    }

    return NULL;
}

void ene_util_set_parts_model(Task *task, int index)
{
    Task *object = task;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx = 0.1f;
    model->sy = 0.1f;
    model->sz = 0.1f;
    model->AModel = ANIME_MODEL(g_ene_common_kinds[object->Eparts_set - 1]->models[index]);

    model->SegWave[0].wave_no = *g_ene_common_kinds[object->Eparts_set - 1]->wave_no;
    if (wave_uty_get_addr(model->SegWave[0].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[0].wave_no);
        wave_uty_load(model->SegWave[0].wave_no);
    }

    model->SegWave[1].wave_no = g_ene_common_kinds[object->Eparts_set - 1]->wave_no[1];
    if (wave_uty_get_addr(model->SegWave[1].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[1].wave_no);
        wave_uty_load(model->SegWave[1].wave_no);
    }

    model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    if (model->SegWave[0].wave_no == model->SegWave[1].wave_no
        || model->SegWave[0].wave_no == model->SegWave[2].wave_no) {
        model->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(model);
}

void ene_util_set_model_of(Task *task, int kind, unsigned char index)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx = 0.1f;
    model->sy = 0.1f;
    model->sz = 0.1f;
    model->AModel = ANIME_MODEL(g_ene_common_kinds[kind - 1]->models[index]);

    model->SegWave[0].wave_no = *g_ene_common_kinds[kind - 1]->wave_no;
    if (wave_uty_get_addr(model->SegWave[0].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[0].wave_no);
        wave_uty_load(model->SegWave[0].wave_no);
    }

    model->SegWave[1].wave_no = g_ene_common_kinds[kind - 1]->wave_no[1];
    if (wave_uty_get_addr(model->SegWave[1].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(task->Etype, model->SegWave[1].wave_no);
        wave_uty_load(model->SegWave[1].wave_no);
    }

    model->SegWave[2].wave_no = WAVE_ITEM_EFFECT;
    if (model->SegWave[0].wave_no == model->SegWave[1].wave_no
        || model->SegWave[0].wave_no == model->SegWave[2].wave_no) {
        model->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(model);
}

void ene_util_update_hidden(Task *task)
{
    ObjSolid *solid;

    if (task->Eflags_04 & ENE_FLAG_VISIBLE) {
        solid = (ObjSolid *)task->obj_head;
        solid->hidden = 0;
    } else {
        solid = (ObjSolid *)task->obj_head;
        solid->hidden = 1;
    }
}

void ene_util_set_defaults(Task *task)
{
    task->atk_radius = 2;
    task->atk_offset_y = 40;
    task->atk_offset_z = 0;
    task->hit_ref = -1;
    task->hit = 0;
    task->hit_kind = HIT_KIND_BODY;
    task->width = 100;
    task->height = 160;
    task->offset_y = 0;
    task->hit_by = 0;
    task->hit_idx = 0;
    task->Ecol_height = 10;
    task->Ecol_width = 5;
    task->Ecol_depth = 5;
    task->Ecol_offset_y = 0;
    task->Ehealth = 1;
}

Task *ene_util_create_child(Task *parent, TaskFunc func, unsigned char category)
{
    ObjSolid *head = (ObjSolid *)parent->obj_head;
    Task *holder;
    Task *task;

    if (head != NULL) {
        holder = ene_util_get_parent(parent, category);
        if (holder != NULL) {
            task = tsk_create_model_last_from(
                holder, func, 0,
                (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), head->tx,
                head->ty, head->tz, head->rx, head->ry, head->rz, 0.1f, 0.1f, 0.1f, 0, 0);
            if (task != NULL) {
                ene_util_child_init(parent, task);
                task->wave.wave_no = 0xFFFE;
                task->wave.data = -1;
                g_ene_mgr.spawn_count++;

                return task;
            }
        }

        return NULL;
    }

    holder = ene_util_get_parent(parent, category);
    if (holder != NULL) {
        task = tsk_create_model_last_from(
            holder, func, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
            0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0);
        if (task != NULL) {
            ene_util_child_init(parent, task);
            task->wave.wave_no = 0xFFFE;
            task->wave.data = -1;
            g_ene_mgr.spawn_count++;

            return task;
        }
    }

    return NULL;
}

Task *apper_set(Task *task, unsigned short model, unsigned char category)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *holder;
    Task *child;
    int index = model;

    PRINTF(("apper_set %x \n", index));

    if (head != NULL) {
        holder = ene_util_get_parent(task, category);
        if (holder != NULL) {
            child = tsk_create_model_wave_last_from(
                holder, g_ene_spawn_funcs[index - 1], 0,
                (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), head->tx,
                head->ty, head->tz, head->rx, head->ry, head->rz, 0.1f, 0.1f, 0.1f, 0, 0,
                g_ene_spawn_waves[index - 1]);
            if (child != NULL) {
                ene_util_child_init(task, child);
                child->Etype2 = model;
                child->Etype = child->Etype2;
                g_ene_mgr.spawn_count++;

                return child;
            }
        }

        return NULL;
    }

    holder = ene_util_get_parent(task, category);
    if (holder != NULL) {
        child = tsk_create_model_wave_last_from(
            holder, g_ene_spawn_funcs[index - 1], 0,
            (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 0.0f, 0.0f,
            0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0, g_ene_spawn_waves[index - 1]);
        if (child != NULL) {
            ene_util_child_init(task, child);
            child->Etype2 = model;
            child->Etype = child->Etype2;
            g_ene_mgr.spawn_count++;

            return child;
        }
    }

    PRINTF(("apper_set no_task\n"));
    return NULL;
}

void ene_util_copy_model(ObjSolid *from, ObjSolid *to)
{
    to->SegWave[0].wave_no = from->SegWave[0].wave_no;
    if (wave_uty_get_addr(to->SegWave[0].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(0, to->SegWave[0].wave_no);
        wave_uty_load(to->SegWave[0].wave_no);
    }

    to->SegWave[1].wave_no = from->SegWave[1].wave_no;
    if (wave_uty_get_addr(to->SegWave[1].wave_no) == (unsigned int)-1) {
        ene_util_wave_error(0, to->SegWave[1].wave_no);
        wave_uty_load(to->SegWave[1].wave_no);
    }

    to->SegWave[2].wave_no = from->SegWave[2].wave_no;

    if (from->SegWave[0].wave_no == from->SegWave[1].wave_no
        || from->SegWave[0].wave_no == from->SegWave[2].wave_no) {
        from->SegWave[0].wave_no = 0;
    }

    wave_uty_set_solid_segments(to);
    to->header.pri = from->header.pri;
    to->tx = from->tx;
    to->ty = from->ty;
    to->tz = from->tz;
    to->rx = from->rx;
    to->ry = from->ry;
    to->rz = from->rz;
    to->sx = from->sx;
    to->sy = from->sy;
    to->sz = from->sz;
    to->time = from->time;
    to->AModel = from->AModel;
    to->init_glist = from->init_glist;
    to->SegWave[6] = from->SegWave[6];
    to->hidden = from->hidden;
    to->cull = from->cull;
    to->cull_size[0] = from->cull_size[0];
    to->cull_size[1] = from->cull_size[1];
    to->blend = from->blend;
    to->sibling = NULL;
    to->child = NULL;
    to->ani_fg = from->ani_fg;
    to->ani_tm = from->ani_tm;
}

Task *ene_util_explosion_create(Task *task, int kind)
{
    Task *piece;
    Task *debris;
    int i;
    Task *main;

    switch (kind) {
        case EXPLOSION_SMOKE:
            piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(piece, (float)ene_util_rand(10) / 10.0 + 0.5);
                return piece;
            }

            return NULL;

        case EXPLOSION_FIRE:
            piece = ene_util_create_child(task, ene_common_flame_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(piece, (float)ene_util_rand(10) / 10.0 + 0.5);
                ene_util_stop(piece);

                for (i = 0; i < 4; i++) {
                    debris = ene_util_debris_create(task);
                    if (debris != NULL) {
                        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    }
                }

                return piece;
            }

            return NULL;

        case EXPLOSION_GROUND:
            main = ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (main != NULL) {
                main->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(main, 1.5f);

                for (i = 0; i < 4; i++) {
                    piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                    if (piece != NULL) {
                        piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                        ene_util_scale_by(piece, (float)ene_util_rand(5) / 10.0 + 0.5);
                        ene_move_set_vel(piece, (float)ene_util_rand(2) / 10.0 + 0.5, 0x3F0,
                                         i * 170);
                    }
                }

                for (i = 0; i < 2; i++) {
                    debris = ene_util_debris_create(task);
                    if (debris != NULL) {
                        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    }
                }

                return main;
            }

            return NULL;

        case EXPLOSION_AIR:
            main = ene_util_create_child(task, ene_common_explosion_air_init, ENE_CATEGORY_EFFECT);
            if (main != NULL) {
                main->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(main, 2.0f);

                piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                if (piece != NULL) {
                    ene_util_scale_by(piece, (float)ene_util_rand(5) / 10.0 + 2.0);
                    piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                }

                for (i = 0; i < 3; i++) {
                    debris = ene_util_debris_create(task);
                    if (debris != NULL) {
                        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    }
                }

                return main;
            }

            return NULL;

        case EXPLOSION_BIG_GROUND:
            main = ene_util_create_child(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
            if (main != NULL) {
                main->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(main, 2.0f);

                piece = ene_util_create_child(task, ene_common_ring_init, ENE_CATEGORY_EFFECT);
                if (piece != NULL) {
                    piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    ene_util_scale_by(piece, 2.0f);
                }

                for (i = 0; i < 6; i++) {
                    piece = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                    if (piece != NULL) {
                        piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                        ene_util_scale_by(piece, (float)ene_util_rand(10) / 10.0 + 0.5);
                        ene_move_set_vel(piece, (float)ene_util_rand(2) / 10.0 + 0.5, 0x10,
                                         i * 170);
                    }
                }

                for (i = 0; i < 2; i++) {
                    debris = ene_util_debris_create(task);
                    if (debris != NULL) {
                        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    }
                }

                return main;
            }

            return NULL;

        case EXPLOSION_BIG_AIR:
            main =
                ene_util_create_child(task, ene_common_big_explosion_air_init, ENE_CATEGORY_EFFECT);
            if (main != NULL) {
                main->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                ene_util_scale_by(main, 2.0f);

                piece = ene_util_create_child(task, ene_common_ring_init, ENE_CATEGORY_EFFECT);
                if (piece != NULL) {
                    piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    ene_util_scale_by(piece, 2.0f);
                    piece->Eeffect_ring_flags = 1;

                    piece = ene_util_create_child(task, ene_common_ring_init, ENE_CATEGORY_EFFECT);
                    if (piece != NULL) {
                        piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                        ene_util_scale_by(piece, 2.0f);
                        piece->Eeffect_ring_flags = 3;
                    }
                }

                for (i = 0; i < 6; i++) {
                    piece =
                        ene_util_create_child(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                    if (piece != NULL) {
                        piece->Eeffect_silent = 1;
                        piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                        ene_util_scale_by(piece, (float)ene_util_rand(5) / 10.0 + 0.5);

                        ene_move_set_vel(piece, (float)ene_util_rand(2) / 10.0 + 1.5,
                                         (float)ene_util_rand(0x3FF), (float)ene_util_rand(0x3FF));
                    }
                }

                for (i = 0; i < 3; i++) {
                    debris = ene_util_debris_create(task);
                    if (debris != NULL) {
                        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                    }
                }

                return main;
            }

            return NULL;
    }
}

Task *ene_util_explode(Task *task)
{
    unsigned int flags = task->Eflags_04;
    Task *hitter = task->hit_by;

    if (flags & ENE_FLAG_BREAK_SMOKE) {
        return ene_util_explosion_create(task, EXPLOSION_SMOKE);
    }
    if ((flags & ENE_FLAG_FLAMMABLE) && hitter != NULL && hitter->hit_kind == HIT_KIND_PL_FIRE) {
        return ene_util_explosion_create(task, EXPLOSION_FIRE);
    }

    if ((flags & ENE_FLAG_BREAK_GROUND)
        || ((flags & ENE_FLAG_BREAK_BY_PLACE) && !(task->Eflags_0c & ENE_STATE_IN_AIR))) {
        return ene_util_explosion_create(task, EXPLOSION_GROUND);
    }

    if ((flags & ENE_FLAG_BREAK_AIR)
        || ((flags & ENE_FLAG_BREAK_BY_PLACE) && (task->Eflags_0c & ENE_STATE_IN_AIR))) {
        return ene_util_explosion_create(task, EXPLOSION_AIR);
    }

    if ((flags & ENE_FLAG_BREAK_BIG_GROUND)
        || ((flags & ENE_FLAG_BREAK_BIG_BY_PLACE) && !(task->Eflags_0c & ENE_STATE_IN_AIR))) {
        return ene_util_explosion_create(task, EXPLOSION_BIG_GROUND);
    }

    if ((flags & ENE_FLAG_BREAK_BIG_AIR)
        || ((flags & ENE_FLAG_BREAK_BIG_BY_PLACE) && (task->Eflags_0c & ENE_STATE_IN_AIR))) {
        return ene_util_explosion_create(task, EXPLOSION_BIG_AIR);
    }

    return ((Task *)0xFFFF);
}

Task *ene_util_sparkle_create(Task *task, int lasting)
{
    if (lasting) {
        return ene_util_create_child(task, ene_common_item_sparkle_init, ENE_CATEGORY_CHILD);
    } else {
        return ene_util_create_child(task, ene_common_sparkle_init, ENE_CATEGORY_EFFECT);
    }
}

Task *ene_util_debris_create(Task *task)
{
    Task *debris = ene_util_create_child(task, ene_common_debris_init, ENE_CATEGORY_EFFECT);
    float speed;
    unsigned short pitch;
    unsigned short angle;
    int rise;
    int step;

    if (debris != NULL) {
        debris->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
        step = ene_util_rand(15);
        rise = ene_util_rand(0x3F);
        angle = ene_util_rand(0x3FF);
        speed = (float)step / 10.0 + 2.0;
        pitch = 0x340 - rise;
        ene_move_set_vel(debris, speed, pitch, angle);
        debris->Etimer = ene_util_rand(7) + 1;

        return debris;
    }

    return NULL;
}

Task *ene_util_ice_piece_create(Task *task)
{
    float speed;
    Task *debris;
    unsigned short pitch;
    unsigned short angle;
    int rise;
    int step;

    debris = ene_util_create_child(task, ene_common_ice_piece_init, ENE_CATEGORY_EFFECT);
    if (debris != NULL) {
        step = ene_util_rand(15);
        rise = ene_util_rand(0x3F);
        angle = ene_util_rand(0x3FF);
        speed = (float)step / 10.0 + 2.0;
        pitch = 0x340 - rise;
        ene_move_set_vel(debris, speed, pitch, angle);
        debris->Etimer = ene_util_rand(7) + 1;

        return debris;
    }

    return NULL;
}

Task *ene_util_freeze(Task *task)
{
    Task *block;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *block_model;
    float scale;

    block = ene_util_create_child(task, ene_common_ice_block_init, ENE_CATEGORY_COL);
    if (block != NULL) {
        block->Eice_block_target = task;
        block_model = (ObjSolid *)block->obj_head;
        scale = model->sx * 2;
        block_model->sx = block_model->sy = block_model->sz = scale;
        block_model->ty += model->sx * 100.0f;

        return block;
    }

    return NULL;
}

Task *ene_util_copy_create(Task *task)
{
    Task *copy = ene_util_create_child(task, ene_common_nop, ENE_CATEGORY_MAIN);

    if (copy != NULL) {
        ObjSolid *model = (ObjSolid *)task->obj_head;
        ObjSolid *copy_model;

        copy->Eflags_04 = task->Eflags_04 & ~ENE_FLAG_MOVE & ~ENE_FLAG_ATK & ~ENE_FLAG_HITTABLE;
        copy_model = (ObjSolid *)copy->obj_head;
        copy->Eid = g_ene_mgr.next_id;
        g_ene_mgr.next_id++;
        ene_util_copy_model(model, copy_model);

        return copy;
    }

    return NULL;
}

int ene_util_dmg(Task *task)
{
    Task *hitter;
    unsigned char damage = 1;
    int health;

    if (task->Eflags_0c & ENE_STATE_ICE_BURST) {
        task->Eflags_0c &= ~ENE_STATE_GOT_HIT;
        health = --task->Ehealth;
        if (health > 240) {
            health = task->Ehealth = 0;
        }
    } else {
        if (!(task->Eflags_04 & ENE_FLAG_HITTABLE) || !(task->Eflags_0c & ENE_STATE_GOT_HIT)) {
            return 0;
        }

        hitter = task->hit_by;
        if (hitter == NULL) {
            return 0;
        }

        task->Eflags_0c &= ~ENE_STATE_GOT_HIT;

        if (task->Eflags_04 & ENE_FLAG_NO_DMG) {
            task->Eflags_0c |= ENE_STATE_HIT;
            return 0;
        }

        if (task->Eflags_0c & ENE_STATE_HIT) {
            return 0;
        }

        if (hitter->hit_kind == HIT_KIND_PL_BLUNT_1 || hitter->hit_kind == HIT_KIND_PL_KOBAN) {
            damage = 1;
        } else if (hitter->hit_kind == HIT_KIND_PL_FIRE) {
            damage = 3;
        } else if (hitter->hit_kind == HIT_KIND_PL_BLUNT_2) {
            damage = 2;
        } else if (hitter->hit_kind == HIT_KIND_PL_BLADE_2) {
            damage = 2;
        } else if (hitter->hit_kind == HIT_KIND_PL_BLUNT_3) {
            damage = 4;
        } else if (hitter->hit_kind == HIT_KIND_PL_BLADE_3) {
            damage = 4;
        } else if (hitter->hit_kind == HIT_KIND_PL_BLUNT_4) {
            damage = 8;
        }

        health = task->Ehealth -= damage;
        if (health > 240) {
            health = task->Ehealth = 0;
        }
    }

    if (health != 0) {
        task->Eflags_0c |= ENE_STATE_HIT;

        if (task->Ehit_exec != NULL) {
            (*tsk_chg)(task->Ehit_exec);
            task->exec[1](task, task->obj_head);
            return 0;
        }

        task->Ehit_timer = 60;
        return 0;
    }

    if (health == 0) {
        g_ene_mgr.dead_count++;
        return ene_EB_clear(task);
    }

    return 0;
}

int ene_EB_clear(Task *task)
{
    Task *hitter;
    Task *half;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *half_model;

    PRINTF(("死亡処理を開始します。体力[%d]\n", task->Ehealth));
    task->Eflags_0c |= ENE_STATE_HIT;

    if (task->Eflags_0c & ENE_STATE_ICE_BURST) {
        if (!(task->Eflags_08 & ENE_ATTR_NO_DROP)) {
            if (ene_util_rand(1000) > 700) {
                ene_util_create_child(task, ene_common_koban_init, ENE_CATEGORY_ITEM);
            } else if (ene_util_rand(1000) > 800) {
                ene_util_create_child(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
            }
        }
    } else {
        hitter = task->hit_by;
        if (hitter == NULL) {
            return 0;
        }

        PRINTF(("normal bakuhatu [%x],[%d]\n", task->Eflags_04, hitter->hit_kind));

        if (!(task->Eflags_08 & ENE_ATTR_NO_DROP)) {
            if (hitter->hit_kind == HIT_KIND_PL_HAMMER) {
                if (ene_util_rand(1000) < 500) {
                    PRINTF(("meat 1\n"));
                    ene_util_create_child(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
                }
            } else if (ene_util_rand(1000) > 700) {
                PRINTF(("meat 2\n"));
                ene_util_create_child(task, ene_common_koban_init, ENE_CATEGORY_ITEM);
            } else if (ene_util_rand(1000) > 800) {
                ene_util_create_child(task, ene_common_bouncing_dango_init, ENE_CATEGORY_ITEM);
            }
        }

        if ((task->Eflags_04 & ENE_FLAG_CUTTABLE)
            && (hitter->hit_kind == HIT_KIND_PL_BLADE_1 || hitter->hit_kind == HIT_KIND_PL_BLADE_2
                || hitter->hit_kind == HIT_KIND_PL_BLADE_3
                || hitter->hit_kind == HIT_KIND_PL_ICE)) {
            PRINTF(("くびちょんぱ処理を開始します。\n"));
            SdSet(0x222);

            half = ene_util_create_child(task, ene_common_cut_top_init, ENE_CATEGORY_EFFECT);
            if (half != NULL) {
                half_model = (ObjSolid *)half->obj_head;
                half_model->sx = model->sx;
                half_model->sy = model->sy;
                half_model->sz = model->sz;
                half->Ecut_top_model = task->Ecut_top_model;
            }

            half = ene_util_create_child(task, ene_common_cut_bottom_init, ENE_CATEGORY_EFFECT);
            if (half != NULL) {
                half_model = (ObjSolid *)half->obj_head;
                half_model->sx = model->sx;
                half_model->sy = model->sy;
                half_model->sz = model->sz;
                half->Ecut_bottom_model = task->Ecut_bottom_model;
            }

            PRINTF(("くびちょんぱ処理を終了します。\n"));
        } else if ((task->Eflags_04 & ENE_FLAG_FLAMMABLE) && hitter->hit_kind == HIT_KIND_PL_FIRE) {
            PRINTF(("プレイヤーの武器は火炎属性を持っています。\n"));
            tsk_chg(ene_common_burn_init);
            return 0;
        } else if (ene_util_explode(task) == ((Task *)0xFFFF)) {
            if (task->Ehit_exec != NULL) {
                PRINTF(("die syori!\n"));
                (*tsk_chg)(task->Ehit_exec);
                task->exec[1](task, task->obj_head);
            }

            PRINTF(("no die syori1!\n"));
            return 0;
        }
    }

    PRINTF((" ene_EB_clear \n"));
    PRINTF(("敵[%d]は完全に沈黙しました。\n", task->Etype2));
    task->Eflags_0c |= ENE_STATE_DEAD;
    return 1;
}

void ene_util_hit_recover(Task *task)
{
    unsigned short angle;
    int pad;
    ObjSolid *model;

    if (task->Ehit_timer != 0) {
        model = (ObjSolid *)task->obj_head;

        if (--task->Ehit_timer) {
            if (task->Eflags_08 & ENE_ATTR_HIT_SQUASH) {
                angle = ((task->Ehit_timer << 10) / 16) & ANGLE_MASK;
                model->sx = 0.1 - trig_sin(angle) * 0.03;
                model->sy = 0.1 - trig_cos(angle) * 0.03;
                model->sz = 0.1 - trig_sin(angle) * 0.03;
            }

            if ((task->Eflags_08 & ENE_ATTR_UNK_8) && (task->Ehit_timer & 1)) {
            }
        } else {
            task->Eflags_0c &= ~ENE_STATE_HIT;
        }
    }
}

void ene_util_save_pos(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (task->Eflags_04 & ENE_FLAG_SOLID_BODY) {
        g_ene_mgr.saved_x = model->tx;
        g_ene_mgr.saved_y = model->ty;
        g_ene_mgr.saved_z = model->tz;
        g_ene_mgr.saved_vel_x = task->Evx;
        g_ene_mgr.saved_vel_y = task->Evy;
        g_ene_mgr.saved_vel_z = task->Evz;
    }
}

void ene_util_stop_at_pl(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float range;
    float dx;
    float dz;

    if (task->Eflags_04 & ENE_FLAG_SOLID_BODY) {
        range = task->Ecol_width + g_pl_1_sld->sx * 50.0f;
        dx = model->tx - g_pl_1_sld->tx;

        dz = model->tz - g_pl_1_sld->tz;
        if (dx * dx + dz * dz <= range * range) {
            model->tx = g_ene_mgr.saved_x;
            model->ty = g_ene_mgr.saved_y;
            model->tz = g_ene_mgr.saved_z;
            task->Evx = g_ene_mgr.saved_vel_x;
            task->Evy = g_ene_mgr.saved_vel_y;
            task->Evz = g_ene_mgr.saved_vel_z;
        }
    }
}

void ene_util_spawn_init(Task *task, EneSpawn *spawn)
{
    ObjSolid *solid;

    g_ene_def = spawn->def;
    g_ene_def = (EneDef *)GetAddress((int)g_ene_def, g_ene_mgr.wave_no);
    task->Etype = g_ene_def->type;
    task->Etype2 = g_ene_def->type;
    task->Ecategory = g_ene_spawn_categories[task->Etype];

    solid = (ObjSolid *)task->obj_head;
    solid->header.pri = 2;
    solid->tx = spawn->x;
    solid->ty = spawn->y;
    solid->tz = spawn->z;
    solid->rx = spawn->rx;
    solid->ry = spawn->ry;
    solid->rz = spawn->rz;

    task->Earg00U = g_ene_def->arg[0];
    task->Earg01U = g_ene_def->arg[1];
    task->Earg02U = g_ene_def->arg[2];
    task->Espawn = NULL;
    task->Egravity = 25;
    task->Emessage = 0;
    task->Erespawn_delay = 20;
    task->Ecol_mask = ENE_COL_GROUND;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    task->status = TASK_STATUS_GAME_UPDATE;

    ene_util_set_defaults(task);
    solid->cull_size[0] = (float)task->Ecol_width / 2;
    solid->cull_size[1] = task->Ecol_height;
    ene_util_set_pl_2(task);
    tsk_chg_before_for(task, ene_util_before);
    tsk_chg_after_for(task, ene_util_after);
}

void ene_util_child_init(Task *parent, Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ecol_height = parent->Ecol_height;
    task->Ecol_width = parent->Ecol_width;
    task->Ecol_depth = parent->Ecol_depth;
    task->Ecol_offset_y = parent->Ecol_offset_y;

    model->cull_size[0] = (float)parent->Ecol_width / 2;
    model->cull_size[1] = parent->Ecol_height;
    model->header.pri = 2;

    task->Etype = parent->Etype;
    task->Etype2 = parent->Etype2;
    task->Ecategory = g_ene_mgr.category;
    task->Espawn = NULL;
    task->Egravity = 25;
    task->Erespawn_delay = 20;
    task->Eid = parent->Eid;
    task->Ecol_mask = parent->Ecol_mask;
    task->hit_ref = parent->hit_ref;
    task->atk_radius = parent->atk_radius;
    task->atk_offset_y = parent->atk_offset_y;
    task->atk_offset_z = parent->atk_offset_z;
    task->hit_kind = HIT_KIND_NONE;
    task->width = parent->width;
    task->height = parent->height;
    task->offset_y = parent->offset_y;
    task->hit_idx = 0;
    task->Ehealth = 1;
    task->Eplayer = parent->Eplayer;

    tsk_chg_before_for(task, ene_util_before);
    tsk_chg_after_for(task, ene_util_after);
}

void ene_util_set_hit_cylinder(Task *task, int width, int height, int offset_y)
{
    task->width = width;
    task->height = height;
    task->offset_y = offset_y;
    task->hit_ref = 0;
}

void ene_util_set_col_size(Task *task, int a, int b, int c, int d)
{
    task->Ecol_height = a;
    task->Ecol_width = b;
    task->Ecol_depth = c;
    task->Ecol_offset_y = d;
}

void ene_util_set_atk_sphere(Task *task, int radius, int offset_y, int offset_z)
{
    task->hit_ref = -1;
    task->atk_radius = radius / 10;
    task->atk_offset_y = offset_y;
    task->atk_offset_z = offset_z;
}

void ene_util_set_hit_model(Task *task, int index)
{
    task->hit_ref = (unsigned int)g_ene_common_kinds[task->Etype2 - 1]->models[index];
}

void ene_util_set_default_flags(Task *task)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_BREAK_GROUND;
}

void ene_util_clear_mgr(void)
{
    g_ene_mgr.main_task = NULL;
    g_ene_mgr.col_root = NULL;
    g_ene_mgr.water_root = NULL;
    g_ene_mgr.target_root = NULL;
    g_ene_mgr.touch_root = NULL;
    g_ene_mgr.enemy_root = NULL;
    g_ene_mgr.ride_root = NULL;
    g_ene_mgr.attack_root = NULL;
    g_ene_mgr.flags = 0;
    g_ene_mgr.next_id = 0;
    g_ene_mgr.search_id = 0;
    g_ene_mgr.unk_10a = 0;
    g_ene_mgr.dead_count = 0;
    g_ene_mgr.last_spawn_count = 0;
    g_ene_mgr.spawn_count = 0;
    g_ene_mgr.lift_lock = 0;
    g_ene_mgr.unk_d1[0] = 0;
    g_ene_mgr.player = NULL;
    g_ene_mgr.buf00.fl = 0.0f;
    g_ene_mgr.buf01.fl = 0.0f;
    g_ene_mgr.buf02.fl = 0.0f;
    g_ene_mgr.buf03.fl = 0.0f;
    g_ene_mgr.buf04.fl = 0.0f;
    g_ene_mgr.buf05.fl = 0.0f;
    g_ene_mgr.buf06.fl = 0.0f;
    g_ene_mgr.buf07.fl = 0.0f;
}

void ene_util_update(Task *task)
{
    if (task->obj_head != NULL) {
        ene_util_update_hidden(task);
        ene_util_animate(task);
        ocs_player_tex_anim_update(task);

        ene_util_save_pos(task);
        ene_move_apply_gravity(task);
        ene_move_apply_vel(task);
        ene_move_stage_collide(task);
        ene_util_carry_pl(task);
        ene_util_stop_at_pl(task);
        ene_move_check_fall_out(task);
        ene_util_shadow_update(task);
        ene_util_dmg(task);
        ene_util_hit_recover(task);
        task->Eflags_0c &= ~ENE_STATE_ICE_BURST;
    }

    ene_util_far_kill(task);
}

void ene_util_after(Task *task, ObjSolid *obj)
{
    Task *respawn;
    int pad[2];
    EneSpawn *spawn;
    int delay;

    ene_util_update(task);
    task->hit_by = 0;
    task->hit = 0;

    if (task->Eflags_0c & ENE_STATE_DEAD) {
        spawn = task->Espawn;
        delay = task->Erespawn_delay;
        tsk_kill_self_and_children();

        if (spawn != NULL) {
            respawn = tsk_create_last_from(g_ene_mgr.main_task, ene_common_respawn_idle, 0);
            if (respawn != NULL) {
                respawn->Ecategory = ENE_CATEGORY_MAIN;
                respawn->Espawn = spawn;
                respawn->Eflags_0c = ENE_STATE_SPAWNED;
                respawn->Erespawn_delay = delay + 5;
                tsk_chg_after_for(respawn, ene_util_after);
            } else {
                PRINTF(("far_kill over_fllow\n"));
                spawn->spawned = 0;
            }
        }
    }
}

void ene_util_update_before(Task *task)
{
    Task *hit;

    g_ene_mgr.spawn_count++;

    if (task->obj_head != NULL) {
        task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] & ~TASK_EXEC_OFF);
        task->exec[2] = (TaskFunc)((unsigned int)task->exec[2] & ~TASK_EXEC_OFF);
        ene_util_carry_save(task);

        if ((g_ene_mgr.flags & ENE_MGR_STOPPED) && !(task->Eflags_08 & ENE_ATTR_KEEP_RUNNING)
            && !(task->Eflags_0c & ENE_STATE_TALKING)) {
            task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | TASK_EXEC_OFF);
            task->exec[2] = (TaskFunc)((unsigned int)task->exec[2] | TASK_EXEC_OFF);
            return;
        }

        if ((task->Eflags_0c & ENE_STATE_FROZEN) || (task->Eflags_04 & ENE_FLAG_SUSPENDED)) {
            task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | TASK_EXEC_OFF);
            task->exec[2] = (TaskFunc)((unsigned int)task->exec[2] | TASK_EXEC_OFF);
            return;
        }
    }

    if (task->Eflags_04 & ENE_FLAG_HITTABLE) {
        task->hit_flags |= HIT_FLAG_HITTABLE;
    } else {
        task->hit_flags &= ~HIT_FLAG_HITTABLE;
    }

    if (task->Eflags_04 & ENE_FLAG_ATK) {
        task->hit_flags |= HIT_FLAG_ATK;
    } else {
        task->hit_flags &= ~HIT_FLAG_ATK;
    }

    hit = task->hit_by;
    if (hit != NULL && hit->hit_kind != HIT_KIND_PL_NONE) {
        task->Eflags_0c |= ENE_STATE_GOT_HIT;

        if (task->Eflags_08 & ENE_ATTR_FREEZE_ALWAYS) {
            if ((task->Eflags_04 & ENE_FLAG_FREEZABLE) && hit->hit_kind == HIT_KIND_PL_ICE) {
                if (ene_util_freeze(task)) {
                    task->Eflags_0c |= ENE_STATE_FROZEN;
                    task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | TASK_EXEC_OFF);
                    task->exec[2] = (TaskFunc)((unsigned int)task->exec[2] | TASK_EXEC_OFF);
                    return;
                }
            }
        } else {
            if ((task->Eflags_04 & ENE_FLAG_FREEZABLE) && hit->hit_kind == HIT_KIND_PL_ICE
                && !(task->Eflags_04 & ENE_FLAG_NO_DMG) && !(task->Eflags_0c & ENE_STATE_HIT)) {
                if (ene_util_freeze(task)) {
                    task->Eflags_0c |= ENE_STATE_FROZEN;
                    task->exec[1] = (TaskFunc)((unsigned int)task->exec[1] | TASK_EXEC_OFF);
                    task->exec[2] = (TaskFunc)((unsigned int)task->exec[2] | TASK_EXEC_OFF);
                    return;
                }
            }
        }
    }

    if (task->hit != NULL) {
        task->Eflags_0c |= ENE_STATE_TOUCHED;
    }
}

void ene_util_before(Task *task, ObjSolid *obj)
{
    ene_util_update_before(task);
}

int ene_util_set_pl(Task *task)
{
    task->Eplayer = g_ene_mgr.player;
}

void ene_util_set_pl_2(Task *task)
{
    task->Eplayer = g_ene_mgr.player;
}

void ene_util_nop(Task *task) {}

void ene_util_nop_2(Task *task) {}

void ene_util_nop_3(Task *task) {}

int ene_util_rand(int range)
{
    float value;

    g_ene_mgr.rand_state =
        (g_sys->controller[0].btn_held_down ^ (g_ene_mgr.rand_state * 23 + 0x929)) % 4535;
    value = g_ene_mgr.rand_state * range * (1.0 / 4536);
    return value;
}

void ene_util_ellipse_init(Task *task, unsigned short speed, unsigned char radius_x,
                           unsigned char radius_z, unsigned short turn, unsigned short angle)
{
    float sin;
    float cos;
    float side_z;
    float side_x;
    float x;
    float z;

    task->Eellipse_angle = angle & ANGLE_MASK;
    task->Eellipse_speed = speed;
    task->Eellipse_radius_x = radius_x;
    task->Eellipse_radius_z = radius_z;
    task->Eellipse_turn = turn;

    sin = trig_cos(task->Eellipse_angle);
    side_x = task->Eellipse_radius_x * sin;
    cos = trig_sin(task->Eellipse_angle);
    side_z = task->Eellipse_radius_z * cos;
    x = side_z * trig_cos(task->Eellipse_turn) - trig_sin(task->Eellipse_turn) * side_x;
    task->Eellipse_x = x;
    z = side_z * trig_sin(task->Eellipse_turn) + trig_cos(task->Eellipse_turn) * side_x;
    task->Eellipse_z = z;
}

void ene_util_ellipse_move(Task *task)
{
    float sin;
    float cos;
    float x;
    float z;
    float side_z;
    float side_x;

    task->Eellipse_angle += task->Eellipse_speed;
    task->Eellipse_angle &= 0x3FF;
    sin = trig_cos(task->Eellipse_angle);
    side_x = task->Eellipse_radius_x * sin;
    cos = trig_sin(task->Eellipse_angle);
    side_z = task->Eellipse_radius_z * cos;
    x = side_z * trig_cos(task->Eellipse_turn) - trig_sin(task->Eellipse_turn) * side_x;
    z = side_z * trig_sin(task->Eellipse_turn) + trig_cos(task->Eellipse_turn) * side_x;

    task->Evx = (x - task->Eellipse_x) / 2;
    task->Evz = (z - task->Eellipse_z) / 2;
    task->Eellipse_x = x;
    task->Eellipse_z = z;
}

void ene_util_ellipse_move_at_speed(Task *task, float speed)
{
    float sin;
    float cos;
    float x;
    float z;
    float side_z;
    float side_x;
    float dist;

    task->Eellipse_angle += task->Eellipse_speed;
    task->Eellipse_angle &= 0x3FF;
    sin = trig_cos(task->Eellipse_angle);
    side_x = task->Eellipse_radius_x * sin;
    cos = trig_sin(task->Eellipse_angle);
    side_z = task->Eellipse_radius_z * cos;
    x = side_z * trig_cos(task->Eellipse_turn) - trig_sin(task->Eellipse_turn) * side_x;
    z = side_z * trig_sin(task->Eellipse_turn) + trig_cos(task->Eellipse_turn) * side_x;
    dist = sqrtf(SQ(x - task->Eellipse_x) + SQ(z - task->Eellipse_z));
    task->Evx = (x - task->Eellipse_x) / dist * speed / 2;
    task->Evz = (z - task->Eellipse_z) / dist * speed / 2;
    task->Eellipse_x = x;
    task->Eellipse_z = z;
}

void ene_util_stop(Task *task)
{
    task->Evx = 0.0f;
    task->Evy = 0.0f;
    task->Evz = 0.0f;
}

int ene_util_turn_to_point(Task *task, float x, float y, float z, int speed)
{
    short angle;
    unsigned short diff;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int dist;

    angle = ene_move_atan2(x - model->tx, z - model->tz);
    diff = angle - (model->ry & ANGLE_MASK);
    diff = (diff + 0x200) & ANGLE_MASK;
    dist = ABS(diff - 0x200);
    if (dist < (speed *= 2)) {
        model->ry = angle & ANGLE_MASK;
        return 0;
    }

    if (diff >= 0x200) {
        model->ry += speed;
        model->ry &= ANGLE_MASK;
        return 1;
    }

    model->ry -= speed;
    model->ry &= ANGLE_MASK;
    return 2;
}

int ene_util_turn_to_pl(Task *task, int speed)
{
    return ene_util_turn_to_point(task, task->Eplayer->tx, task->Eplayer->ty, task->Eplayer->tz,
                                  speed);
}

void ene_util_aim_at_pl(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float x = player->tx;
    float y = player->ty;
    float z = player->tz;
    float dist = sqrtf((x - model->tx) * (x - model->tx) + (y - model->ty) * (y - model->ty)
                       + (z - model->tz) * (z - model->tz));

    if (dist == 0.0f) {
        dist = 1.0f;
    }

    task->Evx = (x - model->tx) / dist * speed;
    task->Evy = (y - model->ty) / dist * speed;
    task->Evz = (z - model->tz) / dist * speed;
}

void ene_util_aim_at_pl_body(Task *task, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float x = player->tx;
    float y = player->ty + 5.0;
    float z = player->tz;
    float dist = sqrtf((x - model->tx) * (x - model->tx) + (y - model->ty) * (y - model->ty)
                       + (z - model->tz) * (z - model->tz));

    if (dist == 0.0f) {
        dist = 1.0f;
    }

    task->Evx = (x - model->tx) / dist * speed;
    task->Evy = (y - model->ty) / dist * speed;
    task->Evz = (z - model->tz) / dist * speed;
}

Task *ene_util_bullet_at_pl(Task *task, unsigned char height, unsigned char radius,
                            unsigned short angle, unsigned char time, TaskFunc func, float speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *player = task->Eplayer;
    float x = player->tx;
    float y = player->ty;
    float z = player->tz;
    float dist = sqrtf((x - model->tx) * (x - model->tx) + (y - model->ty) * (y - model->ty)
                       + (z - model->tz) * (z - model->tz));
    float vel_x;
    float vel_y;
    float vel_z;

    if (dist == 0.0f) {
        dist = 1.0f;
    }

    vel_x = (x - model->tx) / dist * speed;
    vel_y = (y - model->ty) / dist * speed;
    vel_z = (z - model->tz) / dist * speed;
    return ene_util_bullet_create(task, height, radius, angle, time, func, vel_x, vel_y, vel_z);
}

Task *ene_util_bullet_create(Task *task, unsigned char height, unsigned char radius,
                             unsigned short angle, unsigned char time, TaskFunc func, float vel_x,
                             float vel_y, float vel_z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *holder;
    Task *shot;
    float x;
    float y;
    float z;

    x = trig_sin((angle + model->ry) & ANGLE_MASK) * radius + model->tx;
    y = height + model->ty;
    z = trig_cos((angle + model->ry) & ANGLE_MASK) * radius + model->tz;

    holder = ene_util_get_parent(task, ENE_CATEGORY_BULLET);
    if (holder != NULL) {
        shot = tsk_create_model_last_from(
            holder, func, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD),
            x, y, z, model->rx, model->ry, model->rz, 0.1f, 0.1f, 0.1f, 0, 0);
        if (shot != NULL) {
            shot->Estart_flags = task->Eflags_04;
            shot->Ecategory = ENE_CATEGORY_BULLET;
            shot->Eatk_power = 1;

            (*ene_util_set_atk_sphere)(shot, 40, 40, 0);
            shot->Etimer = time / 2;
            shot->Evx = vel_x;
            shot->Evy = vel_y;
            shot->Evz = vel_z;

            tsk_chg_before_for(shot, ene_util_before);
            tsk_chg_after_for(shot, ene_util_after);
            return shot;
        }
    }

    PRINTF(("tama work over\n"));
    return NULL;
}

void ene_util_task_nop(Task *task, ObjSolid *obj) {}

Task *ene_util_get_parent(Task *parent, unsigned char category)
{
    Task *holder;
    Task *task;
    int limit;
    int count = 0;
    unsigned short depth;

    limit = g_ene_mgr.spawn_limit;
    if (limit < g_ene_mgr.last_spawn_count || limit < g_ene_mgr.spawn_count) {
        PRINTF(("total enemy_count over\n"));
        return NULL;
    }

    g_ene_mgr.category = category;

    switch (category) {
        case ENE_CATEGORY_ITEM:
            limit = g_ene_mgr.limits[4];
            holder = g_ene_mgr.touch_root;
            break;
        case ENE_CATEGORY_BULLET:
            limit = g_ene_mgr.limits[1];
            holder = g_ene_mgr.touch_root;
            break;
        case ENE_CATEGORY_EFFECT:
            limit = g_ene_mgr.limits[0];
            holder = g_ene_mgr.main_task;
            break;
        case ENE_CATEGORY_ENEMY:
            limit = g_ene_mgr.limits[2];
            holder = g_ene_mgr.enemy_root;
            break;
        case ENE_CATEGORY_ROCK:
            limit = g_ene_mgr.limits[3];
            holder = g_ene_mgr.enemy_root;
            break;
        case ENE_CATEGORY_RIDE:
            return g_ene_mgr.ride_root;
        case ENE_CATEGORY_BREAKABLE:
            return g_ene_mgr.breakable_root;
        case ENE_CATEGORY_TOUCH:
            return g_ene_mgr.touch_root;
        case ENE_CATEGORY_COL:
            return g_ene_mgr.col_root;
        case ENE_CATEGORY_TARGET:
            return g_ene_mgr.target_root;
        case ENE_CATEGORY_ATTACK:
            return g_ene_mgr.attack_root;
        case ENE_CATEGORY_WATER:
            return g_ene_mgr.water_root;
        case ENE_CATEGORY_MAIN:
            return g_ene_mgr.main_task;
        case ENE_CATEGORY_CHILD:
            return parent;
        default:
            PRINTF(("enemy attribute error!!"));
            return g_ene_mgr.main_task;
    }

    depth = holder->level;
    task = holder->next;
    while (task != NULL && depth < task->level) {
        if (task->Ecategory == category) {
            count++;
        }

        task = task->next;
    }

    if (limit < count) {
        PRINTF(("enemy_count over %d attri %d \n", count, category));
        return NULL;
    }

    return holder;
}

void ene_util_scale_by(Task *task, float factor)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= factor;
    model->sy *= factor;
    model->sz *= factor;
}

void ene_util_scale_add(Task *task, float amount)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx += amount;
    model->sy += amount;
    model->sz += amount;
}

void ene_util_shadow_create(Task *task, int size, int height)
{
    int model;
    ObjSolid *node;

    task->Eshadow_size = size;
    task->Eshadow_height = height;
    task->Eflags_04 |= ENE_FLAG_SHADOW;
    model = task->Etype2;
    task->Etype2 = 1;
    node = ene_util_add_model(task, 0);
    task->Etype2 = model;

    if (node != NULL) {
        node->init_glist =
            (Gfx *)((unsigned int)(*ene_move_obj_decal_dl)(node, 255, 0, 0, 0) | ANIME_GLIST_COPY);
        node->ani_fg = ANI_FG_SHADOW;
    } else {
        task->Eflags_04 &= ~ENE_FLAG_SHADOW;
    }
}

void ene_util_shadow_update(Task *task)
{
    ObjSolid *model;
    ObjSolid *node;
    ColHit ray;

    if (!(task->Eflags_04 & ENE_FLAG_SHADOW)) {
        return;
    }

    model = (ObjSolid *)task->obj_head;
    node = (ObjSolid *)model->header.next;

    if (task->Eflags_08 & ENE_ATTR_SHADOW_ON_FLOOR) {
        if (!(node->ani_fg & ANI_FG_SHADOW)) {
            return;
        }

        if (g_ene_mgr.ground_hit != 0) {
            node->sx = (float)task->Eshadow_size / 100.0;
            node->sz = node->sx;
            node->tx = model->tx;
            node->ty = task->Eshadow_height + model->ty;
            node->tz = model->tz;

            math_tilt_rotation(&node->rx, (Vec3f *)g_ene_mgr.ground_normal, 0, 0, 0);
            node->hidden = 0;
            g_ene_mgr.ground_hit = 0;
        } else {
            node->hidden = 1;
        }

        return;
    }

    for (; node != NULL; node = (ObjSolid *)node->header.next) {
        if (node->ani_fg & ANI_FG_SHADOW) {
            ray = vram_find_ground(model->tx, task->Eshadow_height + (model->ty + 8.0f), model->tz);
            if (ray.result != 0) {
                node->sx = 40.0 / (ABS(ray.ans_y) + 40.0) * ((float)task->Eshadow_size / 100.0);
                node->sz = node->sx;
                (*ene_move_obj_decal_dl)(node, 10200.0 / (ABS(ray.ans_y) + 40.0), 0, 0, 0);

                node->tx = model->tx;
                node->ty = task->Eshadow_height + (model->ty + ray.ans_y + 8.0f);
                node->tz = model->tz;

                math_tilt_rotation(&node->rx, &ray.normal, 0, 0, 0);
                node->hidden = 0;
            } else {
                node->hidden = 1;
            }

            return;
        }
    }
}

void ene_util_shadow_hide(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model;

    for (model = (ObjSolid *)head->header.next; model != NULL;
         model = (ObjSolid *)model->header.next) {
        if (model->ani_fg & ANI_FG_SHADOW) {
            model->hidden = 1;
            return;
        }
    }
}

Gfx *ene_util_env_color_dl(Task *task, int alpha, int r, int g, int b)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Gwords *start = (Gwords *)head->work;
    Gwords *dl = start;
    int size;

    head->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_xlu_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    size = (unsigned int)start - (unsigned int)dl;
    osWritebackDCache(start, size);

    return (Gfx *)start;
}

void ene_util_nop_4(Task *task) {}

void ene_util_face_cam(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->rx = ANGLE_BILLBOARD;
    model->ry = ANGLE_BILLBOARD;
    model->rz = ANGLE_BILLBOARD;
}

int ene_util_far_kill(Task *task)
{
    float range;
    EneSpawn *spawn;

    if (!(task->Eflags_0c & ENE_STATE_SPAWNED)) {
        return;
    }

    spawn = task->Espawn;
    if (spawn == NULL) {
        return;
    }

    if (ABS(spawn->x - g_ene_mgr.player->tx)
            < (range = task->Erespawn_delay / 10.0) * g_ene_mgr.cell_x
        && ABS(spawn->y - g_ene_mgr.player->ty) < range * g_ene_mgr.cell_y
        && ABS(spawn->z - g_ene_mgr.player->tz) < range * g_ene_mgr.cell_z) {
        return 0;
    }

    if (task->Eflags_08 & ENE_ATTR_FAR_SMOKE) {
        (*ene_util_smoke_in_front)(task, 1.0f);
        task->Eflags_08 &= ~ENE_ATTR_FAR_SMOKE;
    }

    PRINTF(("far fg off\n"));
    spawn->spawned = 0;
    task->Espawn = NULL;
    task->Eflags_0c = ENE_STATE_DEAD;

    return 1;
}

void ene_util_nop_5(void) {}

void ene_util_smoke_in_front(Task *task, float scale)
{
    Task *smoke = ene_util_create_child(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    ObjSolid *model;
    Vec3f dir;
    float size;

    if (smoke != NULL) {
        size = ene_util_rand(10);
        ene_util_scale_by(smoke, size / 10.0 + 1.5 * scale);
        model = (ObjSolid *)smoke->obj_head;
        dir.x = g_cam_main_cam[0].eye.x - model->tx;
        dir.y = g_cam_main_cam[0].eye.y - model->ty;
        dir.z = g_cam_main_cam[0].eye.z - model->tz;

        (*math_normalize)(&dir);
        model->tx += dir.x * (task->Ecol_width + 10);
        model->ty += dir.y * (task->Ecol_width + 10);
        model->tz += dir.z * (task->Ecol_width + 10);
    }
}

void ene_util_spawn_smoke(Task *task)
{
    if (task->Espawn != NULL && task->Espawn->spawned) {
        ene_util_smoke_in_front(task, 1.0f);
    }
}

Task *ene_util_find_solid_at(float x, float y, float z)
{
    Task *parent = g_ene_mgr.main_task;
    Task *task;
    ObjSolid *model;
    unsigned short depth;
    float dx;
    float dy;
    float dz;

    if (parent == NULL) {
        return NULL;
    }

    task = parent->next;
    depth = parent->level;
    while (task != NULL && depth < task->level) {
        if (task->Eflags_04 & ENE_FLAG_SOLID_BODY) {
            model = (ObjSolid *)task->obj_head;
            dx = x - model->tx;
            dy = y - model->ty;

            dz = z - model->tz;
            if (dx * dx + dy * dy + dz * dz < task->Ecol_width * task->Ecol_width) {
                return task;
            }
        }

        task = task->next;
    }

    return NULL;
}

void ene_util_set_tex(Task *task, unsigned int texture, int index, int segment)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (segment) {
        case 0:
            model->SegWave[index].data =
                model->SegWave[2].data + texture - WAVE_SEGMENT_INDEX_ADDR(2);
            break;
        case 1:
            model->SegWave[index].data =
                model->SegWave[1].data + texture - WAVE_SEGMENT_INDEX_ADDR(1);
            break;
        case 2:
            model->SegWave[index].data =
                model->SegWave[0].data + texture - WAVE_SEGMENT_INDEX_ADDR(0);
            break;
    }
}

void ene_util_cross(Vec3f *a, Vec3f *b, Vec3f *out)
{
    out->x = a->z * b->y - b->z * a->y;
    out->y = a->x * b->z - b->x * a->z;
    out->z = a->y * b->x - b->y * a->x;
}

void ene_util_mtx_rotate_vec(float m[4][4], float v[3])
{
    float out[3];

    out[0] = m[0][0] * v[0] + m[1][0] * v[1] + m[2][0] * v[2];
    out[1] = m[0][1] * v[0] + m[1][1] * v[1] + m[2][1] * v[2];
    out[2] = m[0][2] * v[0] + m[1][2] * v[1] + m[2][2] * v[2];
    v[0] = out[0];
    v[1] = out[1];
    v[2] = out[2];
}

void ene_util_carry_save(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if ((task->Eflags_08 & ENE_ATTR_CARRY_PL) && model == g_pl_1->Pfloor_solid) {
        g_ene_mgr.ride_x = model->tx;
        g_ene_mgr.ride_y = model->ty;
        g_ene_mgr.ride_z = model->tz;
        g_ene_mgr.ride_rx = model->rx;
        g_ene_mgr.ride_ry = model->ry;
        g_ene_mgr.ride_rz = model->rz;
    }
}

void ene_util_carry_pl(Task *task)
{
    float m[4][4];
    float turned[3];
    float offset[3];
    unsigned short turn_x;
    unsigned short turn_y;
    unsigned short turn_z;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if ((task->Eflags_08 & ENE_ATTR_CARRY_PL) && model == g_pl_1->Pfloor_solid) {
        turn_x = (model->rx - g_ene_mgr.ride_rx) & ANGLE_MASK;
        turn_y = (model->ry - g_ene_mgr.ride_ry) & ANGLE_MASK;
        turn_z = (model->rz - g_ene_mgr.ride_rz) & ANGLE_MASK;
        (*math_mtx_rotate)(m, turn_x, turn_y, turn_z);

        turned[0] = offset[0] = g_pl_1_sld->tx - model->tx;
        turned[1] = offset[1] = g_pl_1_sld->ty - model->ty;
        turned[2] = offset[2] = g_pl_1_sld->tz - model->tz;

        (*ene_util_mtx_rotate_vec)(m, turned);
        g_pl_1->Ppush_x = turned[0] - offset[0] + model->tx - g_ene_mgr.ride_x;
        g_pl_1->Ppush_y = turned[1] - offset[1] + model->ty - g_ene_mgr.ride_y;
        g_pl_1->Ppush_z = turned[2] - offset[2] + model->tz - g_ene_mgr.ride_z;
    }
}

void ene_util_play_sd(Task *task, unsigned short id)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    sd_location_play_solid_yaw_range(id, g_cam_main_cam, model, 400.0f);
}

void ene_util_play_hit_sd(Task *task)
{
    Task *hitter = task->hit_by;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (hitter != NULL) {
        if (hitter->hit_kind == HIT_KIND_PL_BLADE_1 || hitter->hit_kind == HIT_KIND_PL_BLADE_2
            || hitter->hit_kind == HIT_KIND_PL_BLADE_3 || hitter->hit_kind == HIT_KIND_PL_ICE) {
            SdSet2(0x221);
        } else {
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, model, 400.0f);
        }
    }
}

int ene_util_check_cut(Task *task)
{
    Task *hitter = task->hit_by;

    if (hitter == NULL) {
        return 1;
    }

    if (task->Eflags_04 & ENE_FLAG_CUTTABLE) {
        if (hitter->hit_kind == HIT_KIND_PL_BLADE_1 || hitter->hit_kind == HIT_KIND_PL_BLADE_2
            || hitter->hit_kind == HIT_KIND_PL_BLADE_3 || hitter->hit_kind == HIT_KIND_PL_ICE) {
            SdSet2(0x221);
            return 0;
        }
    }

    return 1;
}

Gfx *ene_util_obj_env_color_dl(ObjSolid *obj, int alpha, int r, int g, int b)
{
    Gwords *start = (Gwords *)obj->work;
    Gwords *dl = start;

    obj->header.pri = 7;
    gSPDisplayList(dl++, g_ene_move_env_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return (Gfx *)start;
}

int ene_util_check_ahead(Task *task, int ahead)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dx;
    float dz;

    dx = (task->Ecol_depth + ahead) * (*trig_sin)(model->ry);
    dz = (task->Ecol_depth + ahead) * (*trig_cos)(model->ry);
    if (!(*vram_is_inside)(model->tx + dx, model->ty - 1.0f, model->tz + dz)) {
        return 1;
    }
    if ((*vram_is_inside)(model->tx + dx, model->ty + 1.0f, model->tz + dz)) {
        return 2;
    }

    return 0;
}
