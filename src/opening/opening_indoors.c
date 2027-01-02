/*
 * Author: Masahiro Yamamoto
 */

#include "opening/opening_indoors.h"
#include "math_types.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/okutani.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "files/enums.h"
#include "gfx/opening_danshin_ranko/opening_danshin_ranko.h"
#include "gfx/opening_lord_princess/opening_lord_princess.h"

void opening_indoors_dancin_main(Task *dancin, ObjSolid *obj)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(dancin);
    float end;

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->act == OPENING_ACT_KEEP) {
            opening_indoors_dancin_set_anim(dancin, OPENING_DANCIN_KEEP);
        } else if (L->act == OPENING_ACT_ONCE) {
            opening_indoors_dancin_set_anim(dancin, OPENING_INDOORS_IDLE);
        } else if (L->act == OPENING_ACT_LOOP) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    } else if (obj->time < 0.0f) {
        if (L->act == OPENING_ACT_LOOP) {
            obj->time = end;
        } else {
            obj->time = 0.0f;
        }
    }
}

void opening_indoors_dancin_set_anim(Task *dancin, int anim)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(dancin);
    ObjSolid *model = (ObjSolid *)dancin->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            model->time = 0.0f;
            L->act = OPENING_ACT_LOOP;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_danshin_1_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_DANCIN_GESTURE:
            L->act = OPENING_ACT_ONCE;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_danshin_2_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_DANCIN_KEEP:
            L->act = OPENING_ACT_ONCE;
            L->anim_speed = 0.2f;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_dancin_face(Task *dancin, float x, float z)
{
    ObjSolid *model = (ObjSolid *)dancin->obj_head;

    model->ry = (trig_atan2(x - model->tx, z - model->tz) + 0x240) & ANGLE_MASK;
}

Task *opening_indoors_dancin_create(Task *task, float x, float y, float z)
{
    Task *dancin = tsk_create_last_from(task, opening_indoors_dancin_main, 0);

    if (dancin == NULL) {
        return NULL;
    }

    okutani_add_solid(dancin,
                      (unsigned int)g_opening_danshin_ranko_danshin_1_anim + ANIME_KIND_ANIME,
                      g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                      FILE_OPENING_DANSHIN_RANKO, 0);
    return dancin;
}

void opening_indoors_lily_main(Task *lily, ObjSolid *obj)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(lily);
    float end;

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->act == OPENING_ACT_ONCE) {
            L->act = OPENING_ACT_LOOP;
            L->anim_speed = 0.1f;
            obj->AModel = (unsigned int)g_opening_danshin_ranko_ranko_3_anim + ANIME_KIND_ANIME;
            obj->time = 0.0f;
        } else if (L->act == OPENING_ACT_LOOP) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }
}

void opening_indoors_lily_set_anim(Task *lily, int anim)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(lily);
    ObjSolid *model = (ObjSolid *)lily->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            L->act = OPENING_ACT_LOOP;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_ranko_1_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_LILY_LAUGH:
            L->act = OPENING_ACT_ONCE;
            L->anim_speed = 0.3f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_ranko_2_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_LILY_LAUGH_LOOP:
            L->act = OPENING_ACT_LOOP;
            L->anim_speed = 0.3f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_ranko_3_anim + ANIME_KIND_ANIME;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_lily_face(Task *lily, float x, float z)
{
    ObjSolid *model = (ObjSolid *)lily->obj_head;

    model->ry = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;
}

Task *opening_indoors_lily_create(Task *task, float x, float y, float z)
{
    Task *lily = tsk_create_last_from(task, opening_indoors_lily_main, 0);

    if (lily == NULL) {
        return NULL;
    }

    okutani_add_solid(lily, (unsigned int)g_opening_danshin_ranko_ranko_1_anim + ANIME_KIND_ANIME,
                      g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                      FILE_OPENING_DANSHIN_RANKO, 0);
    return lily;
}

void opening_indoors_baron_main(Task *baron, ObjSolid *obj)
{
    OpeningIndoorsBaronWork *L = OPENING_INDOORS_BARON_WORK(baron);
    float end;

    if (L->turn_frames != 0) {
        L->angle = (L->angle + L->turn_step) & ANGLE_MASK;
        L->turn_frames--;
    }

    obj->ry = L->angle;
    obj->time += L->anim_speed;

    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }
}

void opening_indoors_baron_set_anim(Task *baron, int anim)
{
    OpeningIndoorsBaronWork *L = OPENING_INDOORS_BARON_WORK(baron);
    ObjSolid *model = (ObjSolid *)baron->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_baron_1_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_BARON_REPORT:
            L->loop = 0;
            L->anim_speed = 0.08f;
            model->AModel = (unsigned int)g_opening_danshin_ranko_baron_2_anim + ANIME_KIND_ANIME;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_baron_set_frames(Task *baron, float frames)
{
    OpeningIndoorsBaronWork *L = OPENING_INDOORS_BARON_WORK(baron);

    L->frames = frames;
}

void opening_indoors_baron_turn_to(Task *baron, float x, float z)
{
    OpeningIndoorsBaronWork *L = OPENING_INDOORS_BARON_WORK(baron);
    ObjSolid *model = (ObjSolid *)baron->obj_head;
    unsigned short heading = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;

    L->turn_frames = L->frames + 0.5;
    L->turn_step = (heading - L->angle) / L->turn_frames;
}

Task *opening_indoors_baron_create(Task *task, float x, float y, float z)
{
    Task *baron = tsk_create_last_from(task, opening_indoors_baron_main, 0);

    if (baron == NULL) {
        return NULL;
    }

    okutani_add_solid(baron, (unsigned int)g_opening_danshin_ranko_baron_1_anim + ANIME_KIND_ANIME,
                      g_gfx_data_lit_tex_edge_dl, x, y, z, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                      FILE_OPENING_DANSHIN_RANKO, 0);
    return baron;
}

void opening_indoors_princess_main(Task *princess, ObjSolid *obj)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(princess);
    float end;

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }
}

void opening_indoors_princess_set_anim(Task *princess, int anim)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(princess);
    ObjSolid *model = (ObjSolid *)princess->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel =
                (unsigned int)g_opening_lord_princess_princess_1_anim + ANIME_KIND_ANIME;
            break;

        case OPENING_PRINCESS_TURN_TO_BEAM:
            L->loop = 0;
            L->anim_speed = 0.2f;
            model->AModel =
                (unsigned int)g_opening_lord_princess_princess_2_anim + ANIME_KIND_ANIME;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_princess_face(Task *princess, float x, float z)
{
    ObjSolid *model = (ObjSolid *)princess->obj_head;

    model->ry = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;
}

Task *opening_indoors_princess_create(Task *task, float x, float y, float z)
{
    Task *princess = tsk_create_last_from(task, opening_indoors_princess_main, 0);

    if (princess == NULL) {
        return NULL;
    }

    okutani_add_solid(princess,
                      (unsigned int)g_opening_lord_princess_princess_1_anim + ANIME_KIND_ANIME,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, FILE_OPENING_LORD_PRINCESS, 0);
    return princess;
}

void opening_indoors_lord_main(Task *lord, ObjSolid *obj)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(lord);
    float end;

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }
}

void opening_indoors_lord_set_anim(Task *lord, int anim)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(lord);
    ObjSolid *model = (ObjSolid *)lord->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            L->loop = 1;
            L->anim_speed = 0.2f;
            model->AModel = (unsigned int)g_opening_lord_princess_lord_anim + ANIME_KIND_ANIME;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_lord_face(Task *lord, float x, float z)
{
    ObjSolid *model = (ObjSolid *)lord->obj_head;

    model->ry = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;
}

Task *opening_indoors_lord_create(Task *task, float x, float y, float z)
{
    Task *lord = tsk_create_last_from(task, opening_indoors_lord_main, 0);

    if (lord == NULL) {
        return NULL;
    }

    okutani_add_solid(lord, (unsigned int)g_opening_lord_princess_lord_anim + ANIME_KIND_ANIME,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, FILE_OPENING_LORD_PRINCESS, 0);
    return lord;
}

void opening_indoors_kurobei_main(Task *kurobei, ObjSolid *obj)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(kurobei);
    float end;

    obj->time += L->anim_speed;
    end = anime_get_frame_count(obj) - 1.0f;
    if (end < obj->time) {
        if (L->loop == 1) {
            obj->time = 0.0f;
        } else {
            obj->time = end;
        }
    }
}

void opening_indoors_kurobei_set_anim(Task *kurobei, int anim)
{
    OpeningIndoorsWork *L = OPENING_INDOORS_WORK(kurobei);
    ObjSolid *model = (ObjSolid *)kurobei->obj_head;

    switch (anim) {
        case OPENING_INDOORS_IDLE:
            L->loop = 1;
            L->anim_speed = 0.1f;
            model->AModel = (unsigned int)g_opening_lord_princess_kurobei_anim + ANIME_KIND_ANIME;
            break;
    }

    model->time = 0.0f;
}

void opening_indoors_kurobei_face(Task *kurobei, float x, float z)
{
    ObjSolid *model = (ObjSolid *)kurobei->obj_head;

    model->ry = trig_atan2(x - model->tx, z - model->tz) & ANGLE_MASK;
}

Task *opening_indoors_kurobei_create(Task *task, float x, float y, float z)
{
    Task *kurobei = tsk_create_last_from(task, opening_indoors_kurobei_main, 0);

    if (kurobei == NULL) {
        return NULL;
    }

    okutani_add_solid(kurobei,
                      (unsigned int)g_opening_lord_princess_kurobei_anim + ANIME_KIND_ANIME,
                      (Gfx *)((unsigned int)g_gfx_data_lit_opa_dl | ANIME_GLIST_RELOAD), x, y, z, 0,
                      0, 0, 0.1f, 0.1f, 0.1f, FILE_OPENING_LORD_PRINCESS, 0);
    return kurobei;
}
