/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d.h"
#include "boss3d/impact_atk.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/boss3d_uni/boss3d_uni.h"
#include "gfx/haikei_congratulations/haikei_congratulations.h"
#include "gfx/haikei_sky/haikei_sky.h"
#include "gfx/haikei_space/haikei_space.h"
#include "gfx/haikei_sunset/haikei_sunset.h"

// clang-format off

// <<<<< data >>>>>
Boss3dBgCubeModel g_boss3d_bg_cube_models[1] = { { 0, 0, 2.0f } };

Boss3dBgImg g_boss3d_bg_imgs[5] = {
    { 0, 0, 0, { 0, 0 } },
    { (int)g_haikei_congratulations_tex_1, 0, WAVE_HAIKEI_CONGRATULATIONS, { 0, 0 } },
    { (int)g_haikei_sunset_tex_1, (int)(g_haikei_sunset_tex_1 + 640 * 240), WAVE_HAIKEI_SUNSET, { 0, 0 } },
    { (int)g_haikei_sky_tex_1, (int)(g_haikei_sky_tex_1 + 640 * 240), WAVE_HAIKEI_SKY, { 0, 0 } },
    { (int)g_haikei_space_tex_1, (int)(g_haikei_space_tex_1 + 640 * 240), WAVE_HAIKEI_SPACE, { 0, 0 } },
};

Gfx g_boss3d_bg_cube_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
Boss3dBgCube *cube_all_work;
Task         *g_boss3d_bg_task;
Task         *g_boss3d_bg_flash_task;
int           g_boss3d_bg_fog_near;
// clang-format on

void boss3d_bg_cube_init(Task *task, ObjSolid *obj)
{
    Boss3dBgCubeColor *tint;
    ObjSolid *tint_model;
    ObjSolid *model;
    unsigned char kind;
    Boss3dBgCubeColor color = { 255, 255, 255, 0 };

    if (cube_all_work == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    tint = &cube_all_work->tint;
    *tint = color;
    tint_model = okutani_add_solid(task, (unsigned int)tint + ANIME_KIND_AMBIENT, NULL, 0.0f, 0.0f,
                                   0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    tint_model->header.pri = 1;
    kind = cube_all_work->kind;
    model = okutani_add_solid(task, g_boss3d_bg_cube_models[kind].model, g_boss3d_bg_cube_dl, 0.0f,
                              0.0f, 0.0f, 0, 0, 0, 0.3f, 0.3f, 0.3f,
                              g_boss3d_bg_cube_models[kind].wave_no, 0);
    cube_all_work->kind_changed = 0;
    cube_all_work->model = model;
    model->header.pri = 2;
    model->cull = 0;
    PRINTF(("cube_all_work->model = %08x\n", cube_all_work->model));
    task->BScube_parallax = g_boss3d_bg_cube_models[kind].parallax;
    tsk_chg(boss3d_bg_cube_main);
}

void boss3d_bg_cube_main(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *model = cube_all_work->model;
    short rot_y = work->status.cam_yaw / task->BScube_parallax;
    short rot_x;
    unsigned char kind;

    if (rot_y < 0) {
        rot_y += 0x400;
    }

    rot_x = work->status.cam_pitch / task->BScube_parallax;
    if (rot_x < 0) {
        rot_x += 0x400;
    }

    model->ry = rot_y;
    model->rx = rot_x;

    if (cube_all_work->kind_changed) {
        kind = cube_all_work->kind;
        model->AModel = g_boss3d_bg_cube_models[kind].model;
        model->SegWave[0].wave_no = g_boss3d_bg_cube_models[kind].wave_no;
        task->BScube_parallax = g_boss3d_bg_cube_models[kind].parallax;
        wave_uty_set_solid_segments(model);
        cube_all_work->kind_changed = 0;
    }
}

Task *boss3d_bg_cube_create(unsigned char kind)
{
    Task *task;
    Boss3dBgCube *work;

    cube_all_work = NULL;
    cube_all_work = amem_alloc(g_sys->memory_blocks, sizeof(Boss3dBgCube));
    work = cube_all_work;
    if (work == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    cube_all_work->task = task = tsk_create_last(boss3d_bg_cube_init, 0);
    cube_all_work->kind = kind;
    cube_all_work->kind_changed = 0;
    return task;
}

void boss3d_bg_cube_set_kind(unsigned char kind)
{
    if (cube_all_work != NULL) {
        cube_all_work->kind = kind;
        cube_all_work->kind_changed = 1;
    }
}

void boss3d_bg_cube_set_color(unsigned char r, unsigned char g, unsigned char b)
{
    Boss3dBgCubeColor *color;

    if (cube_all_work != NULL) {
        color = &cube_all_work->tint;
        color->r = r;
        color->g = g;
        color->b = b;
        color->is_set = 1;
    }
}

Task *boss3d_bg_create(unsigned char mode)
{
    Task *backdrop = tsk_create_last(boss3d_bg_init, 0);
    Task *tint;

    if (backdrop != NULL) {
        g_boss3d_bg_task = backdrop;
        backdrop->BSbg_mode = mode;
        backdrop->BSbg_scroll = 0.0f;
        backdrop->BSbg_scroll2 = 0.0f;
    }

    tint = tsk_create_last(boss3d_bg_flash_init, 0);
    if (tint != NULL) {
        g_boss3d_bg_flash_task = tint;
    }

    return backdrop;
}

void boss3d_bg_init(Task *task, ObjSolid *obj)
{
    ObjGbg *image = (ObjGbg *)obj_alloc_back(task, 5, 1);
    unsigned short wave_no;
    int texels;
    int palette;

    if (image != NULL) {
        texels = g_boss3d_bg_imgs[task->BSbg_mode].texels;
        palette = g_boss3d_bg_imgs[task->BSbg_mode].palette;
        wave_no = g_boss3d_bg_imgs[task->BSbg_mode].wave_no;
        image->header.pri = 2;
        image->wave_no = wave_no;

        if (task->BSbg_mode == BOSS3D_BG_STILL) {
            image->flags = 0x2000 | 0x2;
        } else {
            image->flags = 0x2000 | 0x8 | 0x1;
        }

        if (task->BSbg_mode == BOSS3D_BG_STILL) {
            image->tex_width = 320;
            image->tex_height = 240;
        } else {
            image->tex_width = 640;
            image->tex_height = 240;
        }

        image->u = 0.0f;
        image->v = 0.0f;
        image->x = 0.0f;
        image->y = 0.0f;
        image->w = 319.0f;
        image->h = 239.0f;
        image->min_x = 0;
        image->max_x = 0;
        image->min_y = 319;
        image->max_y = 239;
        image->tex_data = (unsigned char *)GetAddress(texels, wave_no);
        image->pal_data = (unsigned char *)GetAddress(palette, wave_no);
        tsk_chg(boss3d_bg_start);
    }
}

void boss3d_bg_start(Task *task, ObjSolid *obj)
{
    switch (task->BSbg_mode) {
        case BOSS3D_BG_NONE:
            tsk_kill_self_and_children();
            break;
        case BOSS3D_BG_STILL:
            tsk_chg(boss3d_bg_still_main);
            break;
        case BOSS3D_BG_SUNSET:
            tsk_chg(boss3d_bg_sunset_main);
            break;
        case BOSS3D_BG_SKY:
            g_boss3d_bg_fog_near = 0x3C0;
            tsk_chg(boss3d_bg_sky_main);
            break;
        case BOSS3D_BG_SPACE:
            tsk_chg(boss3d_bg_space_main);
            break;
    }
}

void boss3d_bg_still_main(Task *task, ObjSolid *obj)
{
    ObjGbg *image = (ObjGbg *)obj;

    image->v = 0.0f;
    image->u = 0.0f;
}

void boss3d_bg_sunset_main(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    float top;
    float left;
    AnimeCamera *camera;
    ObjGbg *image = (ObjGbg *)obj;

    camera = &boss3D_all_work->view;
    x = camera->eye.x;
    y = camera->eye.y;
    z = camera->eye.z;
    okutani_calc_vel_to(230.0f, camera->at.x, camera->at.y, camera->at.z, &x, &y, &z);

    if (boss3D_all_work->demo_lock == 0) {
        // clang-format off
        if (y <= -80.0f) { y = -80.0f; } if (80.0f <= y) { y = 80.0f; }
        // clang-format on

        top = 40.0f - y;
        image->v = top;

        if (x <= -230.0f) {
            x = -230.0f;
        }
        if (230.0f <= x) {
            x = 230.0f;
        }

        left = 160.0f + x;
        image->u = left;
    } else {
        // clang-format off
        if (y <= -40.0f) { y = -40.0f; } if (40.0f <= y) { y = 40.0f; }
        // clang-format on

        top = 40.0f - y;
        image->v = top;

        if (x <= -160.0f) {
            x = -160.0f;
        }
        if (160.0f <= x) {
            x = 160.0f;
        }

        left = 160.0f + x;
        image->u = left;
    }
}

void boss3d_bg_sky_main(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    float screen_x;
    float screen_y;
    float depth;
    Gfx *gfx;
    AnimeCamera *camera = &boss3D_all_work->view;
    Boss3d *work = boss3D_all_work;
    Boss3dStage *stage = &boss3D_all_work->stage;
    ObjSolid *model = (ObjSolid *)boss3D_all_work->stage_task->obj_head->next;
    ObjGbg *image;
    Gfx *list;

    x = camera->eye.x;
    y = camera->eye.y;
    z = camera->eye.z;
    okutani_calc_vel_to(230.0f, camera->at.x, camera->at.y, camera->at.z, &x, &y, &z);

    if (stage->y < 20.0f) {
        depth = math_project_to_screen(camera, 0.0f, stage->y - 30.0f - 30.0f, -1300.0f, &screen_x,
                                       &screen_y);
        if (depth >= 0.0f) {
            boss3D_all_work->letterbox_y1_limit = screen_y;
        } else {
            boss3D_all_work->letterbox_y1_limit = 0;
        }
    } else if (stage->y < 40.0f) {
        depth =
            math_project_to_screen(camera, 0.0f, stage->y - 30.0f, -1300.0f, &screen_x, &screen_y);
        if (depth >= 0.0f) {
            boss3D_all_work->letterbox_y1_limit = screen_y;
        } else {
            boss3D_all_work->letterbox_y1_limit = 0;
        }
    } else {
        boss3D_all_work->letterbox_y1_limit = 0;
    }

    if (stage->y < 20.0f) {
        model->init_glist = g_impact_atk_fog_sky_dl;
        work->status.light_color[0] = 0xFF;
        work->status.light_color[1] = 0xFF;
        work->status.light_color[2] = 0xFF;
        g_boss3d_bg_fog_near = 0x3C0;
    } else {
        if (g_boss3d_bg_fog_near < 0x3C0) {
            g_boss3d_bg_fog_near++;
        }

        list = gfx = (Gfx *)(Gwords *)&task->BSbg_glist;
        gSPDisplayList(gfx++, g_impact_atk_fog_sky_dark_dl);
        gSPFogPosition(gfx++, g_boss3d_bg_fog_near, 1000);
        gSPEndDisplayList(gfx++);

        osWritebackDCache(list, (unsigned int)gfx - (unsigned int)list);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        work->status.light_color[0] = 0x60;
        work->status.light_color[1] = 0x60;
        work->status.light_color[2] = 0xA0;
    }

    image = (ObjGbg *)obj;

    if (boss3D_all_work->demo_lock == 0) {
        // clang-format off
        if (y <= -80.0f) { y = -80.0f; } if (80.0f <= y) { y = 80.0f; }
        // clang-format on
        image->v = 60.0f - y;

        if (x <= -230.0f) {
            x = -230.0f;
        }
        if (230.0f <= x) {
            x = 230.0f;
        }

        image->u = 160.0f + x;
    } else {
        // clang-format off
        if (y <= -40.0f) { y = -40.0f; } if (40.0f <= y) { y = 40.0f; }
        // clang-format on
        image->v = 60.0f - y;

        if (x <= -160.0f) {
            x = -160.0f;
        }
        if (160.0f <= x) {
            x = 160.0f;
        }

        image->u = 160.0f + x;
    }
}

void boss3d_bg_space_main(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;
    float top;
    Task *backdrop = task;
    AnimeCamera *camera;
    ObjGbg *image = (ObjGbg *)obj;

    camera = &boss3D_all_work->view;
    x = camera->eye.x;
    y = camera->eye.y;
    z = camera->eye.z;
    okutani_calc_vel_to(230.0f, camera->at.x, camera->at.y, camera->at.z, &x, &y, &z);
    backdrop->BSbg_scroll += 0.4;

    if (boss3D_all_work->demo_lock == 0) {
        if (y <= -80.0) {
            y = -80.0f;
        }
        if (80.0 <= y) {
            y = 80.0f;
        }

        top = -y + 40.0;
        image->v = top;
        image->u = backdrop->BSbg_scroll + (160.0 + x);
    } else {
        if (y <= -40.0) {
            y = -40.0f;
        }
        if (40.0 <= y) {
            y = 40.0f;
        }

        top = -y + 40.0;
        image->v = top;
        image->u = backdrop->BSbg_scroll + (160.0 + x);
    }
}

void boss3d_bg_flash_init(Task *task, ObjSolid *obj)
{
    Gfx *list;
    ObjSolid *model = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_99F0),
                                        g_impact_atk_flash_dl, 0.0f, 0.0f, -800.0f, 0x8000, 0x8000,
                                        0x8000, 1.2f, 1.2f, 1.2f, WAVE_BOSS3D_UNI, 0);

    task->BSflash_is_new = 0;
    task->BSflash_r = 0;
    task->BSflash_g = 0;
    task->BSflash_b = 0;
    task->BSflash_a = 0;

    list = okutani_set_env_color(task, g_impact_atk_flash_dl, 0, 0, 0, 0);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    model->header.pri = 3;
    tsk_chg(boss3d_bg_flash_main);
}

void boss3d_bg_flash_main(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    AnimeCamera *camera = &boss3D_all_work->view;

    if (task->BSflash_is_new) {
        task->BSflash_is_new = 0;
    } else {
        int *alpha = &task->BSflash_a;

        if (*alpha != 0) {
            task->BSflash_a = *alpha - 8;
            if (task->BSflash_a <= 0) {
                task->BSflash_r = 0;
                task->BSflash_g = 0;
                task->BSflash_b = 0;
                task->BSflash_a = 0;
            }
        }
    }

    model->tx = camera->eye.x;
    model->ty = camera->eye.y;
    model->tz = camera->eye.z;
    okutani_calc_vel_to(240.0f, camera->at.x, camera->at.y, camera->at.z, &model->tx, &model->ty,
                        &model->tz);

    model->tx += camera->eye.x;
    model->ty += camera->eye.y;
    model->tz += camera->eye.z;
    model->init_glist = BOSS3D_COLORED_GLIST(task, g_impact_atk_flash_dl, task->BSflash_r,
                                             task->BSflash_g, task->BSflash_b, task->BSflash_a);
}

void boss3d_bg_flash(unsigned short r, unsigned short g, unsigned short b, unsigned short a)
{
    g_boss3d_bg_flash_task->BSflash_r = r;
    g_boss3d_bg_flash_task->BSflash_g = g;
    g_boss3d_bg_flash_task->BSflash_b = b;
    g_boss3d_bg_flash_task->BSflash_a = a;
    g_boss3d_bg_flash_task->BSflash_is_new = 1;
}
