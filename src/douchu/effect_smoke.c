/*
 * Author: Koichi Yagi (likely)
 */

#include "douchu/effect_smoke.h"
#include "math_types.h"
#include "douchu/atk_effect.h"
#include "douchu/atk_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_move.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/tsk.h"
#include "files/enums.h"
#include "gfx/effect_uni/effect_uni.h"
#include "gfx/item_effect/item_effect.h"

// clang-format off

// <<<<< data >>>>>
float g_effect_smoke_ring_dirs[][2] = {
    { 0.866025403f, 0.5f }, { 0.0f, 1.0f }, { -0.866025403f, 0.5f }, { -0.866025403f, -0.5f }, { 0.0f, -1.0f },
    { 0.866025403f, -0.5f }, { 1.8 * 0.866025403, 0.9f }, { 0.0f, 1.8f }, { -1.8 * 0.866025403, 0.9f }, { -1.8 * 0.866025403, -0.9f },
    { 0.0f, -1.8f }, { 1.8 * 0.866025403, -0.9f },
};
// clang-format on

Task *effect_smoke_puff_make(Task *parent, unsigned char common_model, float x, float y, float z,
                             float scale, float growth, int life, float life_div)
{
    Task *task;
    ObjSolid *solid;
    unsigned int model;
    Gfx *dl;

    task = tsk_create_last_from(parent, effect_smoke_puff_main, 0);
    if (task == NULL) {
        PRINTF((" KEMURIKUN MAKE FAIL 0\n"));
        return NULL;
    }

    solid = obj_alloc_back(task, 2, 1);
    if (solid == NULL) {
        PRINTF((" KEMURIKUN MAKE FAIL 1 \n"));
        task->PAquit = 1;
        return NULL;
    }

    Adm_atk_init(task, parent, 0);
    task->PAspawn_timer = 1;
    Adm_atk_init(task, parent, 0);

    task->PAvel.x = 0.0f;
    task->PAvel.y = 0.0f;
    task->PAvel.z = 0.0f;
    task->PAsmoke_step = life / life_div;
    task->PAsmoke_life = life;
    task->PAsmoke_growth = growth;
    dl = (Gfx *)solid->work;

    if (common_model == 0) {
        model = ANIME_MODEL(g_item_effect_smoke_dl);
    } else {
        model = ANIME_MODEL(g_effect_uni_smoke_dl);
    }

    tsk_set_solid(solid, model, (Gfx *)((unsigned int)dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
                  scale, scale, scale, x, y, z, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD,
                  0, FILE_EFFECT_UNI, FILE_ITEM_EFFECT);
    solid->header.pri = 10;
    pl_act_build_tint_dl(0, dl, g_atk_main_xlu_env_dl, 0, 0, 0, 0xE0, 0xD0, 0xB0,
                         task->PAsmoke_life);

    task->PAsmoke_frames = g_atk_effect_smoke_anim;
    task->PAsmoke_idx = 0;
    task->PAsmoke_timer = -1;
    atk_main_frames_step(solid, 10, g_atk_effect_smoke_anim, &task->PAsmoke_idx,
                         &task->PAsmoke_timer);

    return task;
}

void effect_smoke_puff_main(Task *task, ObjSolid *obj)
{
    PlAnim *seq = (PlAnim *)&task->PAsmoke_frames;

    task->PAsmoke_life -= task->PAsmoke_step;

    if (task->PAsmoke_life <= 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    effect_smoke_puff_move(task, obj);
    atk_main_frames_step(obj, 10, seq->frames, &seq->index, &seq->timer);
    pl_act_build_tint_dl(0, (Gfx *)obj->work, g_atk_main_xlu_env_dl, 0, 0, 0, 0xE0, 0xD0, 0xB0,
                         (unsigned char)task->PAsmoke_life);
    obj->sx += task->PAsmoke_growth;

    if (obj->sx < 0.0f) {
        obj->sx = 0.0f;
    }

    obj->sy += task->PAsmoke_growth;

    if (obj->sy < 0.0f) {
        obj->sy = 0.0f;
    }

    obj->sz += task->PAsmoke_growth;

    if (obj->sz < 0.0f) {
        obj->sz = 0.0f;
    }
}

void effect_smoke_run_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_water_hit == 0) {
        effect = tsk_create_last_from(parent, g_atk_main_funcs[kind], 0);
        if (effect != NULL) {
            Adm_atk_init(effect, parent, kind);
            effect->PArun_side = 0;
            effect->PArun_frames = 0;
        } else {
            PRINTF((" PUPUPU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_run_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (task->PArun_frames < 20) {
                task->PArun_frames++;

                if (task->PArun_side >= 0) {
                    task->PArun_side = -25;
                } else {
                    task->PArun_side = 25;
                }

                effect = effect_smoke_puff_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.05 / 0.1f,
                                                model->sx * 0.002 / 0.1f, 130, 4.0f);
                if (effect != NULL) {
                    atk_effect_place_offset(model, (ObjSolid *)effect->obj_head, task->PArun_side,
                                            0.0f, -45.0f);
                }
            }

            if (player->Pstate != PL_STATE_RUN || g_pl_move_water_hit != 0) {
                task->PAstate++;
            }
            break;

        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_skid_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_water_hit == 0) {
        effect = tsk_create_last_from(parent, g_atk_main_funcs[kind], 0);
        if (effect != NULL) {
            Adm_atk_init(effect, parent, kind);
            effect->PArun_side = 0;
            effect->PArun_frames = 0;
        } else {
            PRINTF((" QYUQYU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_skid_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (task->PArun_frames < 5) {
                task->PArun_frames++;

                if (task->PArun_side >= 0) {
                    task->PArun_side = -30;
                } else {
                    task->PArun_side = 30;
                }

                effect = effect_smoke_puff_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.03 / 0.1f,
                                                model->sx * 0.004 / 0.1f, 200, 7.0f);
                if (effect != NULL) {
                    atk_effect_place_offset(model, (ObjSolid *)effect->obj_head, task->PArun_side,
                                            0.0f, 20.0f);
                }
            }

            if (player->Pstate != PL_STATE_STOP_START || g_pl_move_water_hit != 0) {
                task->PAstate++;
            }
            break;

        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_slide_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_water_hit == 0) {
        effect = tsk_create_last_from(parent, g_atk_main_funcs[kind], 0);
        if (effect != NULL) {
            Adm_atk_init(effect, parent, kind);
            effect->PAspawn_timer = 1;
        } else {
            PRINTF((" QYUQYU SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_slide_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;

    switch (task->PAstate) {
        case 0:
            if (--task->PAspawn_timer == 0) {
                task->PAspawn_timer = 2;
                effect = effect_smoke_puff_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.08 / 0.1f,
                                                model->sx * 0.0 / 0.1f, 150, 6.0f);
                if (effect != NULL) {
                    atk_effect_place_offset(model, (ObjSolid *)effect->obj_head, 0.0f, 0.0f, 0.0f);
                }
            }

            if (player->Pstate != PL_STATE_SLIDE || g_pl_move_water_hit != 0) {
                task->PAstate++;
            }
            break;

        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_land_soft_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_water_hit == 0) {
        effect = tsk_create_last_from(parent, g_atk_main_funcs[kind], 0);
        if (effect != NULL) {
            Adm_atk_init(effect, parent, kind);
        } else {
            PRINTF((" SUTA SUTA SSS! SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_land_soft_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;
    ObjSolid *solid;
    int i;

    switch (task->PAstate) {
        case 0:
            for (i = 0; i < 6; i++) {
                effect = effect_smoke_puff_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.02 / 0.1f,
                                                model->sx * 0.002 / 0.1f, 150, 8.0f);
                if (effect != NULL) {
                    solid = (ObjSolid *)effect->obj_head;
                    atk_effect_place_offset(model, solid, 0.0f, 0.0f, 0.0f);
                    effect_smoke_puff_set_vel(
                        effect, g_effect_smoke_ring_dirs[i][0] * model->sx / 0.1f, 0.0f,
                        g_effect_smoke_ring_dirs[i][1] * model->sx / 0.1f);
                }
            }

            task->PAstate++;
            break;

        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SUTA S SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_land_hard_init(Task *parent, unsigned char kind)
{
    Task *effect;

    if (atk_main_count(parent, kind) == 0 && g_pl_move_water_hit == 0) {
        effect = tsk_create_last_from(parent, g_atk_main_funcs[kind], 0);
        if (effect != NULL) {
            Adm_atk_init(effect, parent, kind);
        } else {
            PRINTF((" SUTA SUTA LLL! SMOKE MAKE FAIL00\n"));
        }
    }
}

void effect_smoke_land_hard_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)player->obj_head;
    Task *effect;
    ObjSolid *solid;
    int i;

    switch (task->PAstate) {
        case 0:
            for (i = 6; i < 12; i++) {
                effect = effect_smoke_puff_make(task, 0, 0.0f, 0.0f, 0.0f, model->sx * 0.04 / 0.1f,
                                                model->sx * 0.004 / 0.1f, 150, 16.0f);
                if (effect != NULL) {
                    solid = (ObjSolid *)effect->obj_head;
                    atk_effect_place_offset(model, solid, 0.0f, 0.0f, 0.0f);
                    effect_smoke_puff_set_vel(
                        effect, g_effect_smoke_ring_dirs[i][0] * model->sx / 0.1f, 0.0f,
                        g_effect_smoke_ring_dirs[i][1] * model->sx / 0.1f);
                }
            }

            task->PAstate++;
            break;

        case 1:
            if (effect_smoke_count_subtasks(task) == 0) {
                PRINTF(("RUN SUTA L SMOKE TSK DEAD\n"));
                task->PAquit = 1;
            }
            break;
    }
}

void effect_smoke_puff_move(Task *task, ObjSolid *obj)
{
    obj->tx += task->PAvel.x;
    obj->ty += task->PAvel.y;
    obj->tz += task->PAvel.z;
}

void effect_smoke_puff_set_vel(Task *task, float x, float y, float z)
{
    task->PAvel.x = x;
    task->PAvel.y = y;
    task->PAvel.z = z;
}

int effect_smoke_count_subtasks(Task *task)
{
    int count = 0;
    Task *next = task->next;

    while (next != NULL) {
        if (task->level >= next->level) {
            break;
        }

        next = next->next;
        count++;
    }

    return count;
}
