/*
 * Author: unknown
 */

#include "showtitle/showtitle.h"
#include "douchu/stage_setup.h"
#include "showtitle/showtitle_stamp.h"
#include "sys/anime.h"
#include "sys/fade.h"
#include "sys/gfx_data.h"
#include "sys/sd_main.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Lights2 g_showtitle_lights = gdSPDefLights2(5, 5, 5, 100, 100, 0, -32, -64, -32, 50, 50, 0, 50, 100, -112);

Vp g_showtitle_viewport = { { { 640, 480, 511, 0 }, { 640, 480, 511, 0 } } };

AnimeCamera g_showtitle_cam = {
    { 0.0f, -5.0f, 100.0f }, { 0.0f, -5.0f, 0.0f }, 0, 0x840, 15.0f, 6000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, NULL, 3, 0, 0, 320, 240, -160.0f, -120.0f, 160.0f, 120.0f,
};

AnimeCamera g_showtitle_cam_2 = {
    { 260.0f, 0.0f, 250.0f }, { 0.0f, 180.0f, 0.0f }, 0, 0xB00, 35.0f, 3000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, NULL, 3, 0, 0, 320, 240, -160.0f, -120.0f, 160.0f, 120.0f,
};

AnimeLight g_showtitle_light = { { 0, -1, 1 }, { 0xFF, 0xFF, 0xFF } };

AnimeLight g_showtitle_light_2 = { { 1, -1, 0 }, { 0xFF, 0xFF, 0xFF } };

Gfx g_showtitle_dl[] = {
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

unsigned short g_showtitle_waves[] = { WAVE_LOGO, WAVE_SHOWTITLE_TEX, 0 };
// clang-format on

void showtitle_init(Task *task, ObjSolid *obj)
{
    osViBlack(0);
    string_clear_all();
    string_clear_all();
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    anime_set_default_ambient(255, 255, 255);
    wave_uty_init();
    wave_uty_load_list(g_showtitle_waves);

    tsk_create_model_last(showtitle_cam, (unsigned int)&g_showtitle_cam + ANIME_KIND_CAMERA,
                          g_gfx_data_stage_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    tsk_create_model_last(showtitle_cam_2, (unsigned int)&g_showtitle_cam_2 + ANIME_KIND_CAMERA,
                          NULL, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    tsk_create_model_last(showtitle_light, (unsigned int)&g_showtitle_light + ANIME_KIND_LIGHT,
                          g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                          0, 0);
    tsk_create_model_last(showtitle_light_2, (unsigned int)&g_showtitle_light_2 + ANIME_KIND_LIGHT,
                          g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f,
                          0, 0);

    SdSet2(SD_ALL_OFF);
    string_set_text(1, "START", 128, 176);
    g_sys_real.title_menu_choice = 0;
    stage_setup_load_stage(task, 0x133);
    fade_create_black(task);
    g_sys->mode_frame_count = 0;
    tsk_chg(showtitle_main);
}

void showtitle_main(Task *task, ObjSolid *obj)
{
    if ((g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed)
        & (B_BUTTON | U_JPAD | D_JPAD | L_JPAD | R_JPAD)) {
        g_sys->mode_frame_count = 0;
    }

    fade_in(task);

    if ((g_sys->controller[0].btn_pressed | g_sys->controller[1].btn_pressed)
        & (A_BUTTON | START_BUTTON)) {
        tsk_chg(showtitle_end);
        g_sys->mode_frame_count = 0;
    }

    if (g_sys->mode_frame_count > 256) {
        g_sys->stepw_end = 1;
    }

    g_sys->mode_frame_count++;
}

void showtitle_end(Task *task, ObjSolid *obj)
{
    if (g_sys->mode_frame_count & 1) {
        string_clear(g_sys_real.title_menu_choice + 1);
    } else {
        switch (g_sys_real.title_menu_choice) {
            case 0:
                string_set_text(1, "START", 128, 176);
                break;
            case 1:
                string_set_text(2, "3DBOSS", 128, 192);
                break;
        }
    }

    if (g_sys->mode_frame_count == 16) {
        switch (g_sys_real.title_menu_choice) {
            case 0:
                g_stats.pl_count = 1;
                g_sys_real.stepw_end = 2;
                break;
            case 1:
                g_stats.pl_count = 1;
                g_sys_real.stepw_end = 3;
                break;
        }
    }

    g_sys->mode_frame_count++;
}

void showtitle_cam(Task *task, ObjSolid *obj)
{
    obj->header.pri = 6;
}

void showtitle_cam_2(Task *task, ObjSolid *obj)
{
    obj->header.pri = 1;
}

void showtitle_pri_7(Task *task, ObjSolid *obj)
{
    obj->header.pri = 7;
}

void showtitle_light(Task *task, ObjSolid *obj)
{
    obj->header.pri = 0;
}

void showtitle_light_2(Task *task, ObjSolid *obj)
{
    obj->header.pri = 0;
}

void showtitle_blink_version(void)
{
    if (g_sys->mode_frame_count & 4) {
        string_clear(0);
    } else {
        string_set_text(0, "GAME SHOW VERSION", 88, 72);
    }
}
