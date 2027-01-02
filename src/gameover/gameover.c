/*
 * Author: Tomoharu Okutani (likely)
 */

#include "gameover/gameover.h"
#include "math_types.h"
#include "sys/obj.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/gameover/gameover.h"

// clang-format off

// <<<<< data >>>>>
AnimeCamera g_gameover_cam_start = {
    { 0.0f, -30.0f, 40.0f }, { 0.0f, 8.0f, -110.0f }, 0, 0xF00, 10.0f, 5000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, NULL, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
};

AnimeAmbient g_gameover_a_light = { { 64, 64, 64 }, 1 };

AnimeAmbient g_gameover_a_light_2 = { { 32, 32, 32 }, 1 };

AnimeLight g_gameover_d_lights[5] = {
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 100, -100, 100 }, { 0xFF, 0xFF, 0xFF } },
    { { 0, 2, 0 }, { 0xFF, 0xFF, 0xFF } },
    { { 0, -100, 10 }, { 0xFF, 0xFF, 0xFF } },
    { { 0, 1, 0 }, { 0xFF, 0xFF, 0xFF } },
};

Gfx g_gameover_bar_dl[] = {
    gsSPEndDisplayList(),
};

Gfx g_gameover_model_dl[] = {
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList(),
};

Gfx g_gameover_spotlight_dl[] = {
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, 1, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, 1),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
};

Gfx g_gameover_mirror_ball_dl[] = {
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList(),
};

Gfx g_gameover_arrow_dl[] = {
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsSPEndDisplayList(),
};

unsigned short g_gameover_waves[4] = { WAVE_GAMEOVER, 0, WAVE_ASCII, 0 };

// <<<<< bss >>>>>
GameOverWork    g_gameover_work;
GameOverDynamic g_gameover_dynamic;
AnimeCamera      g_gameover_cam;
int             g_gameover_img_1;
int             g_gameover_img_2;
int             g_gameover_img_3;
int             g_gameover_img_4;
int             g_gameover_img_5;
int             g_gameover_img_6;
int             g_gameover_img_7;
int             g_gameover_img_8;
int             g_gameover_sp_screen;
int             g_gameover_choice_sprite;
int             g_gameover_choice_sprite2;
Task           *g_gameover_red_oni_task;
Task           *g_gameover_blue_oni_task;

// clang-format on

void GAMEOVER_INIT_tsk(Task *task, ObjSolid *obj)
{
    PRINTF(("GAMEOVER_INIT_tsk\n"));
    g_gameover_work.phase = 1;
    g_gameover_work.unk_02 = 0;
    g_gameover_work.option = GAMEOVER_TRY_AGAIN;
    g_gameover_work.state = 0;
    g_gameover_work.nearer = 0;
    g_gameover_work.spin_speed = 4.0f;
    g_gameover_work.turn_speed = 4.0f;

    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    wave_uty_init();
    SdSet2(SD_ALL_OFF);
    wave_uty_load_list(g_gameover_waves);
    create_sp_screen(task);
    PRINTF(("after wave\n"));
    g_gameover_cam = g_gameover_cam_start;

    tsk_create_model(gameover_cam_still, (unsigned int)&g_gameover_cam_start + ANIME_KIND_CAMERA,
                     NULL, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    tsk_create_model_last(gameover_cam, (unsigned int)&g_gameover_cam + ANIME_KIND_CAMERA, NULL,
                          0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    PRINTF(("after camera\n"));
    tsk_create_model_last(gameover_a_light, (unsigned int)&g_gameover_a_light + ANIME_KIND_AMBIENT,
                          NULL, 0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    PRINTF(("after a_light\n"));
    tsk_create_model_last(gameover_a_light_2,
                          (unsigned int)&g_gameover_a_light_2 + ANIME_KIND_AMBIENT, NULL, 0.0f,
                          0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    tsk_create_model_last(gameover_d_light,
                          (unsigned int)&g_gameover_d_lights[1] + ANIME_KIND_LIGHT, NULL, 0.0f,
                          0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    PRINTF(("after d_light3\n"));
    tsk_create_model_last(gameover_d_light_2,
                          (unsigned int)&g_gameover_d_lights[3] + ANIME_KIND_LIGHT, NULL, 0.0f,
                          0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    PRINTF(("after d_light4\n"));
    tsk_create_model_last(gameover_d_light_2,
                          (unsigned int)&g_gameover_d_lights[4] + ANIME_KIND_LIGHT, NULL, 0.0f,
                          0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);

    g_gameover_work.red_oni_frames = 32;
    g_gameover_work.red_oni_step = 1;
    g_gameover_red_oni_task = tsk_create_model_last(
        gameover_red_oni, (unsigned int)g_gameover_anim_C1C + ANIME_KIND_ANIME, g_gameover_model_dl,
        0.0f, -40.0f, -70.0f, 0, 0, 0, 0.095f, 0.095f, 0.095f, WAVE_GAMEOVER, 0);
    g_gameover_work.red_oni_obj = (ObjSolid *)g_gameover_red_oni_task->obj_head;
    PRINTF(("after a_model1\n"));
    g_gameover_work.blue_oni_frames = 32;
    g_gameover_work.blue_oni_step = 1;

    g_gameover_blue_oni_task = tsk_create_model_last(
        gameover_blue_oni, (unsigned int)g_gameover_anim_2910 + ANIME_KIND_ANIME,
        g_gameover_model_dl, 0.0f, -40.0f, -150.0f, 0, 0x200, 0, 0.095f, 0.095f, 0.095f,
        WAVE_GAMEOVER, 0);
    g_gameover_work.blue_oni_obj = (ObjSolid *)g_gameover_blue_oni_task->obj_head;
    PRINTF(("after a_model2\n"));
    g_gameover_work.red_oni_hoop_frames = 32;
    g_gameover_work.red_oni_hoop_step = 1;

    tsk_create_model_last(gameover_red_oni_hoop,
                          (unsigned int)g_gameover_anim_1BC0 + ANIME_KIND_ANIME,
                          g_gameover_model_dl, 0.0f, -40.0f, -70.0f, 0, 0, 0, 0.095f, 0.095f,
                          0.095f, WAVE_GAMEOVER, 0);
    PRINTF(("after a_model3\n"));
    g_gameover_work.blue_oni_hoop_frames = 32;
    g_gameover_work.blue_oni_hoop_step = 1;

    tsk_create_model_last(gameover_blue_oni_hoop,
                          (unsigned int)g_gameover_anim_3720 + ANIME_KIND_ANIME,
                          g_gameover_model_dl, 0.0f, -40.0f, -150.0f, 0, 0x200, 0, 0.095f, 0.095f,
                          0.095f, WAVE_GAMEOVER, 0);
    PRINTF(("after a_model4\n"));
    tsk_create_model_last(gameover_mirror_ball, (unsigned int)g_gameover_anim_18 + ANIME_KIND_ANIME,
                          g_gameover_mirror_ball_dl, 0.0f, 20.0f, -110.0f, 0, 0, 0, 0.3f, 0.3f,
                          0.3f, WAVE_GAMEOVER, 0);
    PRINTF(("after a_model5\n"));
    tsk_create_model_last(gameover_arrow, ANIME_MODEL(g_gameover_dl_12E60), g_gameover_arrow_dl,
                          -13.0f, -22.8f, -30.0f, 0, 0, 0, 0.02f, 0.02f, 0.02f, WAVE_GAMEOVER, 0);
    PRINTF(("after model4\n"));
    tsk_create_model_last(gameover_arrow, ANIME_MODEL(g_gameover_dl_12E60), g_gameover_arrow_dl,
                          13.0f, -22.8f, -30.0f, 0, 0, 0, 0.02f, 0.02f, 0.02f, WAVE_GAMEOVER, 0);
    PRINTF(("after model5\n"));
    tsk_create_model_last(gameover_floor_light, ANIME_MODEL(g_gameover_dl_12C40),
                          g_gameover_model_dl, 0.0f, -40.0f, -110.0f, 0x300, 0, 0, 12.0f, 12.0f,
                          12.0f, WAVE_GAMEOVER, 0);
    PRINTF(("after beta1\n"));
    tsk_create_model_last(gameover_bar, ANIME_MODEL(g_gameover_bar_dl), NULL, 0.0f, 0.0f, 0.0f, 0,
                          0, 0, 1.0f, 1.0f, 1.0f, WAVE_GAMEOVER, 0);
    tsk_create_last(gameover_spawn_spotlights, 0);

    SdSet2(0x43);
    PRINTF(("GAMEOVER_INIT_tsk_terminal\n"));
    tsk_chg(gameover_main);
}

void gameover_main(Task *task, ObjSolid *obj)
{
    g_gameover_work.phase = 2;

    if (g_gameover_work.state == 0) {
        if (g_sys->controller[0].btn_held_down & U_JPAD) {
            if (g_gameover_work.option != GAMEOVER_TRY_AGAIN) {
                SdSet(0x2A6);
                g_gameover_work.option = GAMEOVER_TRY_AGAIN;
            }
        } else if (g_sys->controller[0].btn_held_down & D_JPAD) {
            if (g_gameover_work.option != GAMEOVER_GOOD_BYE) {
                SdSet(0x2A6);
                g_gameover_work.option = GAMEOVER_GOOD_BYE;
            }
        } else if (g_sys->controller[0].stick_raw_y > 20) {
            if (g_gameover_work.option != GAMEOVER_TRY_AGAIN) {
                SdSet(0x2A6);
                g_gameover_work.option = GAMEOVER_TRY_AGAIN;
            }
        } else if (g_sys->controller[0].stick_raw_y < -20) {
            if (g_gameover_work.option != GAMEOVER_GOOD_BYE) {
                SdSet(0x2A6);
                g_gameover_work.option = GAMEOVER_GOOD_BYE;
            }
        }

        if (g_sys->controller[0].btn_pressed & A_BUTTON) {
            g_gameover_work.state = g_gameover_work.option;
            if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                SdSet(0x167);
                yamamoto_rewrite_sprite(g_gameover_sp_screen, g_gameover_choice_sprite, 120, 157,
                                        64, 16, g_gameover_img_7, 0, 0);
                yamamoto_rewrite_sprite(g_gameover_sp_screen, g_gameover_choice_sprite2, 184, 157,
                                        16, 16, g_gameover_img_8, 0, 0);
                yamamoto_finish_sp_screen(g_gameover_sp_screen);
            } else if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
                SdSet(0x245);
                yamamoto_rewrite_sprite(g_gameover_sp_screen, g_gameover_choice_sprite, 120, 173,
                                        64, 16, g_gameover_img_7, 0, 16);
                yamamoto_rewrite_sprite(g_gameover_sp_screen, g_gameover_choice_sprite2, 184, 173,
                                        16, 16, g_gameover_img_8, 0, 16);
                yamamoto_finish_sp_screen(g_gameover_sp_screen);
            }
        }
    }
}

void gameover_cam_still(Task *task, ObjSolid *obj)
{
    obj->header.pri = 7;
}

void gameover_cam(Task *task, ObjSolid *obj)
{
    float wave;

    obj->header.pri = 1;

    if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        if (g_gameover_work.red_oni_step == 3 && g_gameover_work.blue_oni_step == 3) {
            switch (task->Gphase) {
                case 0:
                    task->Gangle = 0x200;
                    task->Gphase++;
                    task->Gswing = 25.0f;
                    break;

                case 1:
                    wave = trig_sin(task->Gangle);
                    g_gameover_cam.eye.z = wave * task->Gswing + 40.0f;
                    task->Gangle = (task->Gangle + 0x80) & 0x3FF;
                    task->Gswing -= 1.0;

                    if (task->Gswing < 0.0f) {
                        task->Gswing = 0.0f;
                    }

                    PRINTF(("amp %f\n", task->Gswing));
                    PRINTF(("kakudo %x\n", task->Gangle));
                    break;
            }
        }

        if (g_gameover_work.red_oni_step >= 4 && g_gameover_work.blue_oni_step >= 4) {
            task->Gclimb += 2.0;
            g_gameover_cam.eye.z = (unsigned short)task->Gclimb + 40;
            g_gameover_cam.eye.y = (unsigned short)task->Gclimb - 30;

            if (task->Gclimb > 80.0f) {
                g_sys->stepw_end = 2;
            }
        }
    } else {
        if (g_gameover_cam.eye.y > -30.0f) {
            g_gameover_cam.eye.y -= 40.0f;

            if (g_gameover_cam.eye.y < -30.0f) {
                g_gameover_cam.eye.y = -30.0f;
            }
        }

        if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
            if (g_gameover_work.nearer == 1 && g_gameover_work.red_oni_obj->tz >= -110.0f) {
                g_gameover_cam.at.z = g_gameover_work.red_oni_obj->tz;
            } else if (g_gameover_work.nearer == 2 && g_gameover_work.blue_oni_obj->tz >= -110.0f) {
                g_gameover_cam.at.z = g_gameover_work.blue_oni_obj->tz;
            }
        }
    }

    PRINTF(("intx =%f, inty =%f, intz =%f\n", g_gameover_cam.at.x, g_gameover_cam.at.y,
            g_gameover_cam.at.z));
    PRINTF(("posx =%f, posy =%f\n", g_gameover_cam.eye.x, g_gameover_cam.eye.y));
}

void gameover_a_light(Task *task, ObjSolid *obj)
{
    obj->header.pri = 8;
}

void gameover_a_light_2(Task *task, ObjSolid *obj)
{
    obj->header.pri = 2;
}

void gameover_d_light(Task *task, ObjSolid *obj)
{
    obj->header.pri = 8;
}

void gameover_d_light_2(Task *task, ObjSolid *obj)
{
    obj->header.pri = 2;
}

void gameover_red_oni(Task *task, ObjSolid *obj)
{
    static short red_oni_speed = 2000;
    static float red_oni_run_x = 0.0f;
    static float red_oni_run_z = 0.0f;
    static unsigned short red_oni_angle;
    static int red_oni_dir_x;
    static int red_oni_dir_z;

    obj->header.pri = 6;

    if (g_sys->controller[0].btn_pressed & U_CBUTTONS) {
        if (red_oni_speed + 50 <= 4000) {
            red_oni_speed += 50;
        }
    }

    if (g_sys->controller[0].btn_pressed & D_CBUTTONS) {
        if (red_oni_speed - 50 >= 2000) {
            red_oni_speed -= 50;
        }
    }

    if (g_gameover_work.state != GAMEOVER_TRY_AGAIN && g_gameover_work.red_oni_step != 2
        && g_gameover_work.red_oni_step != 3 && g_gameover_work.blue_oni_step != 2
        && g_gameover_work.blue_oni_step != 3) {
        red_oni_angle = (task->Gangle -= g_gameover_work.turn_speed) + 0x100;
        obj->tx = trig_cos(red_oni_angle) * 40.0f;
        obj->tz = trig_sin(red_oni_angle) * 40.0f + -110.0f;
        obj->ry += g_gameover_work.turn_speed;
        obj->ry &= ANGLE_MASK;
    }

    switch (g_gameover_work.red_oni_step) {
        case 1:
            gameover_loop_anim(task, g_gameover_work.red_oni_frames, red_oni_speed);

            if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
                obj->AModel = (unsigned int)g_gameover_anim_1734 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.red_oni_step++;
                g_gameover_work.red_oni_frames = 48;
                obj->time = 0.0f;
            } else if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                if (red_oni_run_z == 0.0f) {
                    red_oni_run_z = ABS_DIFF(obj->tz, 10.0f);
                    red_oni_dir_z = (obj->tz > 10.0f) ? 1 : -1;
                    red_oni_run_x = ABSF(obj->tx);
                    red_oni_dir_x = (obj->tx > 0.0f) ? 1 : -1;
                    g_gameover_work.nearer =
                        (g_gameover_work.blue_oni_obj->tz >= g_gameover_work.red_oni_obj->tz) ? 1
                                                                                              : 2;
                }

                if (obj->ry < 0x200) {
                    if (obj->ry - 12 > 0) {
                        obj->ry -= 12;
                    } else {
                        obj->ry = 0;
                    }
                } else {
                    if (obj->ry + 12 < 0x3FF) {
                        obj->ry += 12;
                    } else {
                        obj->ry = 0;
                    }
                }

                if (obj->tz < 0.0f) {
                    obj->tz -= red_oni_dir_z * 2.0;
                    obj->tx -= red_oni_dir_x * 2.0 * (red_oni_run_x / red_oni_run_z);
                } else if (g_gameover_work.nearer == 1) {
                    g_sys->stepw_end = 1;
                    PRINTF(("s->stepw_end = %x\n", g_sys->stepw_end));
                } else if (g_gameover_blue_oni_task->obj_head != NULL) {
                    tsk_kill_self();
                }
            }
            break;

        case 2:
            obj->time += 2.6;

            if (obj->time > 5) {
                g_gameover_work.red_oni_step++;
            }
            break;

        case 3:
            obj->time += 0.8;

            if (obj->time > 27) {
                g_gameover_work.red_oni_step++;
            }
            break;

        case 4:
            obj->time += 2.6;

            if (obj->time > g_gameover_work.red_oni_frames - 1) {
                obj->AModel = (unsigned int)g_gameover_anim_1AAC + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.red_oni_step++;
                g_gameover_work.red_oni_frames = 14;
                obj->time = 0.0f;
            }
            break;

        case 5:
            gameover_loop_anim(task, g_gameover_work.red_oni_frames, 1000);
            break;
    }
}

void gameover_blue_oni(Task *task, ObjSolid *obj)
{
    static short blue_oni_speed = 2500;
    static float blue_oni_run_x = 0.0f;
    static float blue_oni_run_z = 0.0f;
    static unsigned short blue_oni_angle;
    static int blue_oni_dir_x;
    static int blue_oni_dir_z;

    obj->header.pri = 6;

    if (g_gameover_work.state != GAMEOVER_TRY_AGAIN && g_gameover_work.red_oni_step != 2
        && g_gameover_work.red_oni_step != 3 && g_gameover_work.blue_oni_step != 2
        && g_gameover_work.blue_oni_step != 3) {
        blue_oni_angle = (task->Gangle -= g_gameover_work.turn_speed) + 0x300;
        obj->tx = trig_cos(blue_oni_angle) * 40.0f;
        obj->tz = trig_sin(blue_oni_angle) * 40.0f + -110.0f;
        obj->ry += g_gameover_work.turn_speed;
        obj->ry &= ANGLE_MASK;
    }

    switch (g_gameover_work.blue_oni_step) {
        case 1:
            gameover_loop_anim(task, g_gameover_work.blue_oni_frames, blue_oni_speed);

            if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
                obj->AModel = (unsigned int)g_gameover_anim_3298 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.blue_oni_step++;
                g_gameover_work.blue_oni_frames = 48;
                obj->time = 0.0f;
            } else if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                if (blue_oni_run_z == 0.0f) {
                    blue_oni_run_z = ABS_DIFF(obj->tz, 10.0f);
                    blue_oni_dir_z = (obj->tz > 10.0f) ? 1 : -1;
                    blue_oni_run_x = ABSF(obj->tx);
                    blue_oni_dir_x = (obj->tx > 0.0f) ? 1 : -1;
                }

                if (obj->ry < 0x200) {
                    if (obj->ry - 12 > 0) {
                        obj->ry -= 12;
                    } else {
                        obj->ry = 0;
                    }
                } else {
                    if (obj->ry + 12 < 0x3FF) {
                        obj->ry += 12;
                    } else {
                        obj->ry = 0;
                    }
                }

                if (obj->tz < 0.0f) {
                    obj->tz -= blue_oni_dir_z * 2.0;
                    obj->tx -= blue_oni_dir_x * 2.0 * (blue_oni_run_x / blue_oni_run_z);
                } else if (g_gameover_work.nearer == 2) {
                    g_sys->stepw_end = 1;
                } else {
                    tsk_kill_self();
                }
            }
            break;

        case 2:
            obj->time += 2.0;

            if (obj->time > 5) {
                g_gameover_work.blue_oni_step++;
            }
            break;

        case 3:
            obj->time += 0.8;

            if (obj->time > 27) {
                g_gameover_work.blue_oni_step++;
            }
            break;

        case 4:
            obj->time += 2.0;

            if (obj->time > g_gameover_work.blue_oni_frames - 1) {
                obj->AModel = (unsigned int)g_gameover_anim_3610 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.blue_oni_step++;
                g_gameover_work.blue_oni_frames = 14;
                obj->time = 0.0f;
            }
            break;

        case 5:
            gameover_loop_anim(task, g_gameover_work.blue_oni_frames, 2000);
            break;
    }
}

void gameover_red_oni_hoop(Task *task, ObjSolid *obj)
{
    static short red_oni_hoop_speed = 2000;
    static float red_oni_hoop_run_x = 0.0f;
    static float red_oni_hoop_run_z = 0.0f;
    static unsigned short red_oni_hoop_angle;
    static int red_oni_hoop_dir_x;
    static int red_oni_hoop_dir_z;

    obj->header.pri = 6;

    if (g_sys->controller[0].btn_pressed & U_CBUTTONS) {
        if (red_oni_hoop_speed + 50 <= 4000) {
            red_oni_hoop_speed += 50;
        }
    }

    if (g_sys->controller[0].btn_pressed & D_CBUTTONS) {
        if (red_oni_hoop_speed - 50 >= 2000) {
            red_oni_hoop_speed -= 50;
        }
    }

    if (g_gameover_work.state != GAMEOVER_TRY_AGAIN && g_gameover_work.red_oni_step != 2
        && g_gameover_work.red_oni_step != 3 && g_gameover_work.blue_oni_step != 2
        && g_gameover_work.blue_oni_step != 3) {
        red_oni_hoop_angle = (task->Gangle -= g_gameover_work.turn_speed) + 0x100;
        obj->tx = trig_cos(red_oni_hoop_angle) * 40.0f;
        obj->tz = trig_sin(red_oni_hoop_angle) * 40.0f + -110.0f;
        obj->ry += g_gameover_work.turn_speed;
        obj->ry &= ANGLE_MASK;
    }

    switch (g_gameover_work.red_oni_hoop_step) {
        case 1:
            gameover_loop_anim(task, g_gameover_work.red_oni_hoop_frames, red_oni_hoop_speed);

            if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
                obj->AModel = (unsigned int)g_gameover_anim_1CD8 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.red_oni_hoop_step = 2;
                g_gameover_work.red_oni_hoop_frames = 48;
                obj->time = 0.0f;
            } else if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                if (red_oni_hoop_run_z == 0.0f) {
                    red_oni_hoop_run_z = ABS_DIFF(obj->tz, 10.0f);
                    red_oni_hoop_dir_z = (obj->tz > 10.0f) ? 1 : -1;
                    red_oni_hoop_run_x = ABSF(obj->tx);
                    red_oni_hoop_dir_x = (obj->tx > 0.0f) ? 1 : -1;
                }

                if (obj->ry < 0x200) {
                    if (obj->ry - 12 > 0) {
                        obj->ry -= 12;
                    } else {
                        obj->ry = 0;
                    }
                } else {
                    if (obj->ry + 12 < 0x3FF) {
                        obj->ry += 12;
                    } else {
                        obj->ry = 0;
                    }
                }

                if (obj->tz < 0.0f) {
                    obj->tz -= red_oni_hoop_dir_z * 2.0;
                    obj->tx -= red_oni_hoop_dir_x * 2.0 * (red_oni_hoop_run_x / red_oni_hoop_run_z);
                } else if (g_gameover_work.nearer == 1) {
                    g_sys->stepw_end = 1;
                } else {
                    tsk_kill_self();
                }
            }
            break;

        case 2:
            obj->time += 2.6;

            if (obj->time > g_gameover_work.red_oni_hoop_frames - 1) {
                obj->AModel = ANIME_MODEL(g_gameover_dl_136B0);
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.red_oni_hoop_step = 3;
                g_gameover_work.red_oni_hoop_frames = 1;
                obj->time = 0.0f;
            }
            break;

        case 3:
            obj->time += 1.0;

            if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                obj->AModel = (unsigned int)g_gameover_anim_1BC0 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.red_oni_hoop_step = 1;
                g_gameover_work.red_oni_hoop_frames = 32;
                obj->time = 0.0f;
            }
            break;
    }
}

void gameover_blue_oni_hoop(Task *task, ObjSolid *obj)
{
    static short blue_oni_hoop_speed = 2500;
    static float blue_oni_hoop_run_x = 0.0f;
    static float blue_oni_hoop_run_z = 0.0f;
    static unsigned short blue_oni_hoop_angle;
    static int blue_oni_hoop_dir_x;
    static int blue_oni_hoop_dir_z;

    obj->header.pri = 6;

    if (g_gameover_work.state != GAMEOVER_TRY_AGAIN && g_gameover_work.red_oni_step != 2
        && g_gameover_work.red_oni_step != 3 && g_gameover_work.blue_oni_step != 2
        && g_gameover_work.blue_oni_step != 3) {
        blue_oni_hoop_angle = (task->Gangle -= g_gameover_work.turn_speed) + 0x300;
        obj->tx = trig_cos(blue_oni_hoop_angle) * 40.0f;
        obj->tz = trig_sin(blue_oni_hoop_angle) * 40.0f + -110.0f;
        obj->ry += g_gameover_work.turn_speed;
        obj->ry &= ANGLE_MASK;
    }

    switch (g_gameover_work.blue_oni_hoop_step) {
        case 1:
            gameover_loop_anim(task, g_gameover_work.blue_oni_hoop_frames, blue_oni_hoop_speed);

            if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
                obj->AModel = (unsigned int)g_gameover_anim_3840 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.blue_oni_hoop_step = 2;
                g_gameover_work.blue_oni_hoop_frames = 48;
                obj->time = 0.0f;
            } else if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                if (blue_oni_hoop_run_z == 0.0f) {
                    blue_oni_hoop_run_z = ABS_DIFF(obj->tz, 10.0f);
                    blue_oni_hoop_dir_z = (obj->tz > 10.0f) ? 1 : -1;
                    blue_oni_hoop_run_x = ABSF(obj->tx);
                    blue_oni_hoop_dir_x = (obj->tx > 0.0f) ? 1 : -1;
                }

                if (obj->ry < 0x200) {
                    if (obj->ry - 12 > 0) {
                        obj->ry -= 12;
                    } else {
                        obj->ry = 0;
                    }
                } else {
                    if (obj->ry + 12 < 0x3FF) {
                        obj->ry += 12;
                    } else {
                        obj->ry = 0;
                    }
                }

                if (obj->tz < 0.0f) {
                    obj->tz -= blue_oni_hoop_dir_z * 2.0;
                    obj->tx -=
                        blue_oni_hoop_dir_x * 2.0 * (blue_oni_hoop_run_x / blue_oni_hoop_run_z);
                } else if (g_gameover_work.nearer == 2) {
                    g_sys->stepw_end = 1;
                } else {
                    tsk_kill_self();
                }
            }
            break;

        case 2:
            obj->time += 2.0;

            if (obj->time > g_gameover_work.blue_oni_hoop_frames - 1) {
                obj->AModel = ANIME_MODEL(g_gameover_dl_140F0);
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.blue_oni_hoop_step = 3;
                g_gameover_work.blue_oni_hoop_frames = 1;
                obj->time = 0.0f;
            }
            break;

        case 3:
            obj->time += 2.0;

            if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
                obj->AModel = (unsigned int)g_gameover_anim_3720 + ANIME_KIND_ANIME;
                obj->SegWave[0].wave_no = WAVE_GAMEOVER;
                wave_uty_set_solid_segments(obj);
                g_gameover_work.blue_oni_hoop_step = 1;
                g_gameover_work.blue_oni_hoop_frames = 32;
                obj->time = 0.0f;
            }
            break;
    }
}

// Defined here to match the order of .data
float g_gameover_unused = 0.0f;

void gameover_mirror_ball(Task *task, ObjSolid *obj)
{
    Gfx *gfx;

    obj->header.pri = 6;
    gfx = g_gameover_dynamic.glist;
    obj->init_glist = gfx;

    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG
                                    | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_LIGHTING | G_TEXTURE_GEN);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2);
    gDPSetCombineMode(gfx++, G_CC_DECALRGB, G_CC_DECALRGB);

    guLookAtReflect(&g_gameover_dynamic.look_at_mtx, &g_gameover_dynamic.look_at, 0.0f, -30.0f,
                    40.0f, 0.0f, 8.0f, -110.0f, 0.0f, 1.0f, 0.0f);
    gSPLookAt(gfx++, &g_gameover_dynamic.look_at);
    gDPLoadTextureBlock(gfx++, g_gameover_tex_12, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0,
                        G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 6, 5, G_TX_NOLOD,
                        G_TX_NOLOD);
    gSPTexture(gfx++, 0xFC0, 0x7C0, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPEndDisplayList(gfx++);
    obj->ry -= (unsigned short)g_gameover_work.spin_speed;

    if (g_gameover_work.state == GAMEOVER_TRY_AGAIN) {
        if (g_gameover_work.spin_speed < 8.0) {
            g_gameover_work.spin_speed += 0.1;
        }
    } else if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        if (g_gameover_work.spin_speed > 0.0) {
            g_gameover_work.spin_speed -= 0.1;
        }
    }
}

void gameover_arrow(Task *task, ObjSolid *obj)
{
    static short arrow_wobble = 0;

    obj->header.pri = 9;
    arrow_wobble += 2;
    arrow_wobble &= 0x3FF;
    obj->ry += (short)(trig_sin(arrow_wobble) * 48.0f);

    if (g_gameover_work.state == 0) {
        if (g_gameover_work.option == GAMEOVER_TRY_AGAIN) {
            obj->ty = -22.8f;
        } else if (g_gameover_work.option == GAMEOVER_GOOD_BYE) {
            obj->ty = -26.2f;
        }
    } else {
        switch (task->Gphase) {
            case 0:
            case 1:
                if (obj->sx < 0.035) {
                    obj->sx += 0.002;
                    obj->sy += 0.002;
                    obj->sz += 0.002;
                } else {
                    task->Gphase++;
                }
                break;

            case 2:
            case 3:
                if (0.02 < obj->sx) {
                    obj->sx -= 0.003;
                    obj->sy -= 0.003;
                    obj->sz -= 0.003;
                } else {
                    obj->sx = 0.02f;
                    obj->sy = 0.02f;
                    obj->sz = 0.02f;
                    task->Gphase++;
                }
                break;
        }
    }
}

void gameover_floor_light(Task *task, ObjSolid *obj)
{
    obj->header.pri = 6;

    if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        g_gameover_work.turn_speed = 8.0f;
    }

    if (g_gameover_work.state == 0 || g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        if (g_gameover_work.red_oni_step != 2 && g_gameover_work.red_oni_step != 3) {
            obj->ry += g_gameover_work.turn_speed;
        }
    }
}

void gameover_spawn_spotlights(Task *task, ObjSolid *obj)
{
    static float spotlight_last_y = 0.0f;
    unsigned short angle = 0;
    unsigned short rot_y = 0x100;
    float x;
    float z;
    float y;

    if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        tsk_kill_self();
    }

    if (g_gameover_work.phase == 1) {
        while (angle < 0x200) {
            x = trig_cos(angle) * -80.0f;
            z = trig_sin(angle) * -80.0f + -110.0f;
            okutani_rand(130);

            do {
                y = okutani_rand(130) - 35;
            } while (!(ABS_DIFF(y, spotlight_last_y) > 15.0f));

            task->Gphase++;
            spotlight_last_y = y;

            if (task->Gphase >= 7) {
                task->Gphase = 1;
            }

            switch (task->Gphase) {
                case 1:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12C40),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 2:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_127E0),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 3:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12B60),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 4:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_129A0),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 5:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_128C0),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 6:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12A80),
                                          g_gameover_spotlight_dl, x, y, z, 0, rot_y, 0, 1.5f, 1.5f,
                                          1.5f, WAVE_GAMEOVER, 0);
                    break;
            }

            angle += 40;
            rot_y -= 40;
        }
    } else if (g_gameover_work.phase == 2) {
        if (task->Gangle >= 40) {
            task->Gangle -= 40;

            do {
                y = okutani_rand(130) - 35;
            } while (!(ABS_DIFF(y, spotlight_last_y) > 15.0f));

            task->Gnext_model++;
            spotlight_last_y = y;

            if (task->Gnext_model >= 7) {
                task->Gnext_model = 1;
            }

            switch (task->Gnext_model) {
                case 1:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12A80),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 2:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_128C0),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 3:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_129A0),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 4:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12B60),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 5:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_127E0),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                case 6:
                    tsk_create_model_last(gameover_spotlight, ANIME_MODEL(g_gameover_dl_12C40),
                                          g_gameover_spotlight_dl, -80.0f, y, -110.0f, 0, 0x100, 0,
                                          1.5f, 1.5f, 1.5f, WAVE_GAMEOVER, 0);
                    break;

                default:
                    break;
            }
        }

        task->Gangle += (unsigned short)g_gameover_work.spin_speed;
    }
}

void gameover_spotlight(Task *task, ObjSolid *obj)
{
    static unsigned short spotlight_rot_y = 0x100;
    static unsigned short spotlight_angle;

    obj->header.pri = 4;

    if (g_gameover_work.state == GAMEOVER_GOOD_BYE) {
        tsk_kill_self();
    }

    if (g_gameover_work.phase == 1) {
        task->Gangle = spotlight_angle;
        obj->ry = spotlight_rot_y;
        spotlight_angle += 40;
        spotlight_rot_y -= 40;
    }

    task->Gangle = (task->Gangle += (unsigned int)g_gameover_work.spin_speed) & 0xFFFF;
    PRINTF((" a %x\n", task->Gangle));
    obj->tx = trig_cos(task->Gangle) * -80.0f;
    obj->tz = trig_sin(task->Gangle) * -80.0f + -110.0f;
    obj->ry -= (unsigned short)g_gameover_work.spin_speed;

    if (obj->tz > -110.0f) {
        tsk_kill_self();
    }
}

void gameover_bar(Task *task, ObjSolid *obj)
{
    static int bar_alpha_speed = 4;
    static int bar_alpha = 127;
    static int bar_y = 143;
    static int bar_blink = 0;
    static Gfx bar_glists[2][30];
    Gfx *list;
    Gfx *gfx;

    obj->header.pri = 10;
    list = obj->init_glist = bar_glists[g_sys->cur_frame_buf];

    if (g_gameover_work.state == 0) {
        if (g_gameover_work.option == GAMEOVER_TRY_AGAIN) {
            bar_y = 143;
        } else if (g_gameover_work.option == GAMEOVER_GOOD_BYE) {
            bar_y = 159;
        }

        if (bar_alpha < ABS(bar_alpha_speed) || 127 - ABS(bar_alpha_speed) < bar_alpha) {
            bar_alpha_speed *= -1;
        }

        bar_alpha += bar_alpha_speed;
    } else {
        if (bar_blink++ & 2) {
            bar_alpha = 0;
        } else {
            bar_alpha = 127;
        }

        if (bar_blink >= 32) {
            bar_alpha = 0;
        }
    }

    gfx = yamamoto_begin_fill(list);
    yamamoto_fill_rect(gfx, 112, bar_y + 16, 96, 12, 0, 255, 255, bar_alpha);
    osWritebackDCache((void *)obj->init_glist, sizeof(bar_glists));
}

void gameover_flash(Task *task, ObjSolid *obj)
{
    static int flash_speed = 32;
    static int flash_alpha = 255;
    static int flash_r = 255;
    static int flash_g = 255;
    static int flash_b = 255;
    static Gfx flash_glists[2][30];
    Gfx *list;
    Gfx *gfx;

    obj->header.pri = 5;
    list = obj->init_glist = flash_glists[g_sys->cur_frame_buf];
    gfx = yamamoto_begin_fill(list);
    flash_alpha = (flash_alpha - flash_speed) & 0x1FF;
    yamamoto_fill_rect(gfx, 0, 0, 319, 239, flash_r, flash_g, flash_b,
                       (flash_alpha >= 256) ? 0 : flash_alpha);
    osWritebackDCache((void *)obj->init_glist, sizeof(flash_glists));
}

void create_sp_screen(Task *task)
{
    init_sp_screen();
    g_gameover_img_1 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_1, WAVE_GAMEOVER);
    g_gameover_img_2 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_2, WAVE_GAMEOVER);
    g_gameover_img_3 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_3, WAVE_GAMEOVER);
    g_gameover_img_4 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_4, WAVE_GAMEOVER);
    g_gameover_img_5 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_5, WAVE_GAMEOVER);
    g_gameover_img_6 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_6, WAVE_GAMEOVER);
    g_gameover_img_7 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_7, WAVE_GAMEOVER);
    g_gameover_img_8 = yamamoto_alloc_tex(64, 32, 16, 0, g_gameover_tex_8, WAVE_GAMEOVER);

    g_gameover_sp_screen = yamamoto_create_sp_screen(task, 50, 11);
    if (g_gameover_sp_screen == -1) {
        PRINTF(("create_sp_screen() faild\n"));
    } else {
        PRINTF(("create_sp_screen() normal\n"));
        ((ObjSprite *)task->obj_tail)->flags.tex_width_shift = 6;
        ((ObjSprite *)task->obj_tail)->flags.tex_height_shift = 5;
    }

    write_sprite(g_gameover_sp_screen, 32, 24, 64, 32, g_gameover_img_1, 0, 0);
    write_sprite(g_gameover_sp_screen, 96, 24, 64, 32, g_gameover_img_2, 0, 0);
    write_sprite(g_gameover_sp_screen, 160, 24, 64, 32, g_gameover_img_3, 0, 0);
    write_sprite(g_gameover_sp_screen, 224, 24, 64, 32, g_gameover_img_4, 0, 0);
    write_sprite(g_gameover_sp_screen, 32, 56, 64, 16, g_gameover_img_5, 0, 0);
    write_sprite(g_gameover_sp_screen, 96, 56, 64, 16, g_gameover_img_5, 0, 16);
    write_sprite(g_gameover_sp_screen, 160, 56, 64, 16, g_gameover_img_6, 0, 0);
    write_sprite(g_gameover_sp_screen, 224, 56, 64, 16, g_gameover_img_6, 0, 16);
    g_gameover_choice_sprite =
        write_sprite(g_gameover_sp_screen, 120, 157, 64, 32, g_gameover_img_7, 0, 0);
    g_gameover_choice_sprite2 =
        write_sprite(g_gameover_sp_screen, 184, 157, 16, 32, g_gameover_img_8, 0, 0);
    yamamoto_finish_sp_screen(g_gameover_sp_screen);
}

int gameover_fade_light(AnimeLight *light, int mode, int step)
{
    int done = 1;
    unsigned char amount = step;

    switch (mode) {
        case 0:
            LIGHT_DOWN(light->col[2], amount, done);
            LIGHT_DOWN(light->col[0], amount, done);
            LIGHT_DOWN(light->col[1], amount, done);
            break;

        case 1:
            LIGHT_UP(light->col[2], step, amount, done);
            LIGHT_DOWN(light->col[0], amount, done);
            LIGHT_DOWN(light->col[1], amount, done);
            break;

        case 2:
            LIGHT_DOWN(light->col[2], amount, done);
            LIGHT_UP(light->col[0], step, amount, done);
            LIGHT_DOWN(light->col[1], amount, done);
            break;

        case 3:
            LIGHT_UP(light->col[2], step, amount, done);
            LIGHT_UP(light->col[0], step, amount, done);
            LIGHT_DOWN(light->col[1], amount, done);
            break;

        case 4:
            LIGHT_DOWN(light->col[2], amount, done);
            LIGHT_DOWN(light->col[0], amount, done);
            LIGHT_UP(light->col[1], step, amount, done);
            break;

        case 5:
            LIGHT_UP(light->col[2], step, amount, done);
            LIGHT_DOWN(light->col[0], amount, done);
            LIGHT_UP(light->col[1], step, amount, done);
            break;

        case 6:
            LIGHT_DOWN(light->col[2], amount, done);
            LIGHT_UP(light->col[0], step, amount, done);
            LIGHT_UP(light->col[1], step, amount, done);
            break;

        case 7:
            LIGHT_UP(light->col[2], step, amount, done);
            LIGHT_UP(light->col[0], step, amount, done);
            LIGHT_UP(light->col[1], step, amount, done);
            break;

        case 11:
            LIGHT_UP(light->col[2], step, amount, done);
            LIGHT_DOWN(light->col[0], amount, done);
            LIGHT_MID(light->col[1], step, amount, done);
            break;

        case 12:
            LIGHT_UP(light->col[0], step, amount, done);
            LIGHT_DOWN(light->col[1], amount, done);
            LIGHT_MID(light->col[2], step, amount, done);
            break;

        case 13:
            LIGHT_MID(light->col[0], step, amount, done);
            LIGHT_UP(light->col[1], step, amount, done);

            if (light->col[2] > 32 - step) {
                light->col[2] -= amount;
                done = 0;
            }
            break;
    }

    return done;
}

int gameover_loop_anim(Task *task, short length, short speed)
{
    ObjSolid *node = (ObjSolid *)task->obj_head;

    node->time += speed / 1000.0f;

    if (length <= node->time) {
        node->time -= length;
        return 1;
    }

    return 0;
}
