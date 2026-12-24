/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/boss3d_congratulations.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_bg.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/impact_atk.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "data/files/enums.h"
#include "data/gfx/gameover/gameover.h"

// clang-format off

// <<<<< data >>>>>
static Boss3dModelAnim oni_anims[3] = {
    { (unsigned int)g_gameover_anim_C1C + ANIME_KIND_ANIME, 32, FILE_GAMEOVER },
    { (unsigned int)g_gameover_anim_1734 + ANIME_KIND_ANIME, 48, FILE_GAMEOVER },
    { (unsigned int)g_gameover_anim_1AAC + ANIME_KIND_ANIME, 14, FILE_GAMEOVER },
};

static int unused = 0;

// <<<<< bss >>>>>
static unsigned char *buf;
// clang-format on

void boss3d_congratulations_oni_init(Task *task, ObjSolid *obj)
{
    ObjSolid *model;
    Boss3d *work = boss3D_all_work;

    model = okutani_add_solid(task, (unsigned int)g_gameover_anim_C1C + ANIME_KIND_ANIME,
                              g_impact_atk_decal_dl, 0.0f, -160.0f, -600.0f, 0, 0, 0, 0.4f, 0.4f,
                              0.4f, FILE_GAMEOVER, 0);
    model->cull = 0;
    boss3D_all_work->boss_model = model;
    work->status.boss_hp = 0;

    task->hit_flags = HIT_FLAG_HITTABLE;
    task->width = 200;
    task->height = 500;
    task->offset_y = 0;

    boss3d_congratulations_oni_anim(model, 0);
    tsk_chg(boss3d_congratulations_oni_main);
}

void boss3d_congratulations_oni_main(Task *task, ObjSolid *obj)
{
    static float oni_speed = 0.0f;
    Boss3d *work = boss3D_all_work;
    int hit = boss3d_util_get_boss_dmg(task);

    boss3d_util_clear_hit_by(task);

    if (hit) {
        oni_speed += 5.0f;
        work->status.boss_hp++;

        if (oni_speed >= 30.0f) {
            oni_speed = 30.0f;
        }
    }

    obj->ry++;

    if (oni_speed > 0.0f) {
        oni_speed -= 0.2;
    }

    obj->time += obj->Oseg_frames / (40.0 - oni_speed);

    if (obj->time >= obj->Oseg_frames) {
        obj->time -= obj->Oseg_frames;
    }
    if (g_sys->controller[1].btn_held_down & U_JPAD) {
        obj->tz -= 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & D_JPAD) {
        obj->tz += 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & R_JPAD) {
        obj->tx += 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & L_JPAD) {
        obj->tx -= 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & U_CBUTTONS) {
        obj->ty += 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & D_CBUTTONS) {
        obj->ty -= 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & R_CBUTTONS) {
        obj->tx += 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & L_CBUTTONS) {
        obj->tx -= 1.0f;
    }
    if (g_sys->controller[1].btn_held_down & R_TRIG) {
        obj->ry += 8;
    }
    if (g_sys->controller[1].btn_held_down & L_TRIG) {
        obj->ry -= 8;
    }
}

Task *boss3d_congratulations_oni_create(void)
{
    unsigned char *buffer;
    Task *task;

    buf = NULL;
    buffer = amem_alloc(g_sys->memory_blocks, 4);
    if (buffer == NULL) {
        PRINTF(("BOOOOOOOOOOOOOO malloc faild\n"));
        return NULL;
    }

    buf = buffer;
    task = tsk_create_last(boss3d_congratulations_oni_init, 0);
    SdSet2(0x43);
    return task;
}

void boss3d_congratulations_start(void)
{
    Boss3d *work = boss3D_all_work;
    AnimeCam *camera = &boss3D_all_work->view;

    work->demo_lock = 1;
    work->demo_phase = 0;
    work->in_demo = 1;
    work->lights_set = 1;
    work->letterbox_x0 = 10;
    work->letterbox_y0 = 14;
    work->letterbox_x1 = 310;
    work->letterbox_y1 = 224;

    camera->at.x = 0.0f;
    camera->at.y = 0.0f;
    camera->eye.x = 0.0f;
    camera->eye.y = 0.0f;
    camera->eye.z = 0.0f;
    camera->at.z = -100.0f;

    boss3d_bg_create(BOSS3D_BG_STILL);
    SdSet2(0x43);
    tsk_create_last(boss3d_congratulations_init, 0);
}

int boss3d_congratulations_oni_anim(ObjSolid *obj, unsigned char index)
{
    boss3d_util_anim_set(obj, &oni_anims[index]);
    return 1;
}

void boss3d_congratulations_init(Task *task, ObjSolid *obj)
{
    task->BStimer = 1500;
    tsk_chg(boss3d_congratulations_main);
}

void boss3d_congratulations_main(Task *task, ObjSolid *obj)
{
    int pressed = 0;

    if (g_sys->controller[boss3D_all_work->port].btn_pressed
        & (A_BUTTON | B_BUTTON | START_BUTTON)) {
        pressed = 1;
    }

    if (--task->BStimer == 0 || pressed) {
        SdSet2(SD_FADE_OUT_FAST);
        tsk_chg(boss3d_congratulations_leave);
    }
}

void boss3d_congratulations_leave(Task *task, ObjSolid *obj)
{
    if (boss3d_util_letterbox_to(1.0f, 0x77, 0x77)) {
        warp_to_options();
    }
}
