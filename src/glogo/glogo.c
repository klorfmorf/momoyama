/*
 * Author: Noriyuki Gonda (possible)
 */

#include "glogo/glogo.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/gbg.h"
#include "sys/gfx_data.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/glogo/glogo.h"

// clang-format off

// <<<<< bss >>>>>
unsigned char g_glogo_unused[16];
// clang-format on

void glogo_main(Task *task, ObjSolid *obj)
{
    GlogoWork *L = GLOGO_WORK(task);

    switch (L->state) {
        case 0:
            L->model_task = glogo_model_new(task);
            SdSet(0x22);
            dracam_set_pos(L->camera_task, 0.0f, 0.0f, 148.3f);
            dracam_set_ipos(L->camera_task, 0.0f, 0.0f, 0.0f);
            dracam_set_steps(L->camera_task, 96.0f);
            dracam_move_pos(L->camera_task, 18.0f, 0.0f, 23.8f);
            dracam_move_ipos(L->camera_task, 22.0f, 0.0f, 0.0f);

            L->timer = 0;
            L->state++;
            break;

        case 1:
            if (L->timer < 126.0 || glogo_model_is_playing(L->model_task)) {
                break;
            }

            L->back_task = glogo_tex_new(task);
            glogo_tex_set_image(L->back_task, g_glogo_tex_1, 320, 240);
            glogo_tex_set_blend(L->back_task, 3, 255);
            SdSet(0x101);
            L->timer = 0;
            L->state++;
            break;

        case 2:
            if (L->timer >= 30) {
                L->front_task = glogo_tex_new(task);
                glogo_tex_set_image(L->front_task, g_glogo_tex_2, 180, 32);
                glogo_tex_set_pos(L->front_task, 70, 192);
                L->state++;
            }
            break;

        case 3:
            L->alpha += 4;

            if (L->alpha >= 256) {
                glogo_tex_set_blend(L->front_task, 3, 255);
                L->timer = 0;
                L->state++;
            } else {
                glogo_tex_set_blend(L->front_task, 3, L->alpha);
            }
            break;

        case 4:
            if (L->timer >= 105) {
                g_sys_real.stepw_end = 1;
                L->state++;
            }
            break;

        case 5:
            L->running = 0;
            break;
    }

    L->timer++;
}

Task *glogo_new(void)
{
    Task *task;
    GlogoWork *L;
    AnimeCamera *camera;

    if (wave_uty_get_addr(WAVE_GLOGO) == -1) {
        wave_uty_load(WAVE_GLOGO);
    }

    tsk_init(glogo_main);
    task = g_tsk_list.head;
    if (task == NULL) {
        return NULL;
    }

    L = GLOGO_WORK(task);
    g_sys->retraces_per_game_step = 1;
    L->state = 0;
    L->alpha = 0;
    L->running = 1;

    L->camera_task = dracam_create(task, 0);
    dracam_set_view(L->camera_task, 0xF00);
    camera = dracam_get_cam(L->camera_task);
    camera->scissor0 = 0;
    camera->scissor1 = 0;
    camera->scissor2 = 320;
    camera->scissor3 = 240;
    camera->far = 1000.0f;

    L->light_task = dralig_create(task, 0);
    dralig_set_dir(L->light_task, 100.0f, 100.0f, 100.0f);
    dralig_set_color(L->light_task, 255, 255, 255);
    dralig_set_ambient(L->light_task, 255, 255, 255);
    PRINTF(("glogo_new success\n"));

    return task;
}

int glogo_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("glogo_delete success\n"));
    return 0;
}

int glogo_is_running(Task *task)
{
    GlogoWork *L = GLOGO_WORK(task);

    return L->running;
}

void glogo_model_main(Task *task, ObjSolid *obj)
{
    GlogoModelWork *L = GLOGO_MODEL_WORK(task);
    float end;

    if (obj->blend < 0.1) {
        end = anime_get_frame_count(obj) - 1.0f;
        obj->time += L->speed;

        if (end < obj->time) {
            if (L->loop) {
                obj->time = 0.0f;
            } else {
                obj->time = end;
            }
        }
    }

    obj->ry = L->rot_y;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *glogo_model_new(Task *task)
{
    Task *model_task;
    GlogoModelWork *L;
    unsigned int model;
    ObjSolid *obj;

    model_task = tsk_create_last_from(task, glogo_model_main, 0);
    if (model_task == NULL) {
        return NULL;
    }

    L = GLOGO_MODEL_WORK(model_task);
    model = (unsigned int)g_glogo_anim_A28 + ANIME_KIND_ANIME;
    obj = okutani_add_solid(model_task, model, g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0,
                            0, 0.1f, 0.1f, 0.1f, WAVE_GLOGO, 0);

    L->loop = 0;
    L->z = 0.0f;
    L->y = 0.0f;
    L->x = 0.0f;
    L->speed = 0.25f;

    obj->sx = 0.2f;
    obj->sy = 0.2f;
    obj->sz = 0.2f;
    obj->AModel = model;

    return model_task;
}

void glogo_nop(void) {}

void glogo_nop_2(void) {}

int glogo_model_is_playing(Task *task)
{
    ObjSolid *obj = (ObjSolid *)task->obj_head;

    return (obj->time < anime_get_frame_count(obj) - 1.0f) ? 1 : 0;
}

void glogo_tex_main(Task *task, ObjSolid *obj) {}

Task *glogo_tex_new(Task *task)
{
    Task *image_task;
    ObjGbg *image;
    unsigned int texels;
    GlogoTexWork *L;

    image_task = tsk_create_last_from(task, glogo_tex_main, 0);
    if (image_task == NULL) {
        PRINTF(("Error: in glogo_tex_new\n"));
        return NULL;
    }

    L = GLOGO_TEX_WORK(image_task);
    image = obj_alloc_back(image_task, OBJ_KIND_GBG, 1);
    L->image = image;

    if (image == NULL) {
        return NULL;
    }

    L->image->flags = GBG_CLIP | GBG_RAW_DATA | GBG_XLU | GBG_8B | GBG_IA;
    L->image->u = 0.0f;
    L->image->v = 0.0f;
    L->image->wave_no = WAVE_GLOGO;

    texels = GetAddress((int)g_glogo_tex_1, WAVE_GLOGO);

    L->image->tex_data = (unsigned char *)texels;
    L->image->pal_data = NULL;
    L->image->header.pri = 9;
    L->image->tex_width = 320;
    L->image->tex_height = 240;
    L->image->w = 319.0f;
    L->image->h = 239.0f;
    L->image->x = 0.0f;
    L->image->y = 0.0f;
    L->image->alpha = 0;
    L->image->min_x = 0;
    L->image->min_y = 0;
    L->image->max_x = 319;
    L->image->max_y = 239;

    PRINTF(("glogo_tex_new (%08x)\n", image_task));
    return image_task;
}

void glogo_tex_delete(void)
{
    PRINTF(("glogo_tex_delete (%08x)\n"));
}

void glogo_tex_set_image(Task *task, unsigned char *image, int width, int height)
{
    GlogoTexWork *L = GLOGO_TEX_WORK(task);

    L->image->tex_data = (unsigned char *)GetAddress((int)image, WAVE_GLOGO);
    L->image->tex_width = width;
    L->image->w = (short)width;
    L->image->tex_height = height;
    L->image->h = (short)height;
}

void glogo_tex_set_blend(Task *task, int flags, int alpha)
{
    GlogoTexWork *L = GLOGO_TEX_WORK(task);

    if (flags & 1) {
        L->image->flags |= GBG_CUTOUT;
    } else {
        L->image->flags &= ~GBG_CUTOUT;
    }

    if (flags & 2) {
        L->image->flags |= GBG_XLU;
    } else {
        L->image->flags &= ~GBG_XLU;
    }

    L->image->alpha = alpha;
}

void glogo_tex_set_pos(Task *task, int x, int y)
{
    GlogoTexWork *L = GLOGO_TEX_WORK(task);

    L->image->x = x;
    L->image->y = y;
}

void glogo_nop_3(void) {}
