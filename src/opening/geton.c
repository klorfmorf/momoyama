/*
 * Author: Masahiro Yamamoto
 */

#include "opening/geton.h"
#include "math_types.h"
#include "douchu/pl_change.h"
#include "opening/geton_objs.h"
#include "opening/opening.h"
#include "opening/opening_objs.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/spline.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_geton_eye_points[4] = {
    { 200.0f, -200.0f, 0.0f },
    { 200.0f, -120.0f, 150.0f },
    { 0.0f, 0.0f, 200.0f },
    { -100.0f, 100.0f, 200.0f },
};

SplinePath g_geton_eye_path = { 1, 2, 1.0f, g_geton_eye_points };

unsigned short g_geton_waves[] = { WAVE_SC_MIZUKI_TLB, WAVE_IMPACT_BUST, WAVE_GETON_BEAM, WAVE_GETON_MACHINERY, WAVE_IMPACT, WAVE_SAKURA, WAVE_SAKURA_UNI_TEX, WAVE_LBALL, WAVE_KIRAKIRA, WAVE_GOEMON_WINK, WAVE_DEBRIS, 0 };
// <<<<< bss >>>>>
AnimeCamera g_geton_cam;
// clang-format on

void geton_load_waves(void)
{
    PRINTF(("インパクト乗り込みデモ: vram の展開 \n"));
    wave_uty_load_list(g_geton_waves);
}

void geton_nop(void) {}

void geton_main(Task *task, ObjSolid *obj)
{
    GetonSeqWork *L = GETON_SEQ_WORK(task);
    Task *spark;
    Task *object;
    int i;
    int side;
    float x;
    float y;
    float z;
    float x2;
    float y2;
    float z2;
    Vec3f point;

    opening_ldl_start();

    switch (L->state) {
        case 0:
            geton_load_waves();
            geton_objs_pl_load(g_stats.character);
            opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
            L->timer = 0;

            switch (g_sys->stage_nai_no) {
                case 8:
                    haikei_load(HAIKEI_SUNSET);
                    L->background = haikei_create(task, HAIKEI_SUNSET, 0.0f, 0.0f, 0.0f);
                    L->player =
                        geton_objs_pl_create(task, g_stats.character, 1330.0f, 170.0f, 70.0f);
                    geton_objs_pl_set_anim(L->player, GETON_PL_IDLE, 0.0f);
                    geton_objs_pl_get_pos(L->player, &x, &y, &z);

                    dracam_set_view(L->camera, 0x500);
                    dracam_set_pos(L->camera, x + 70.0f, y - 20.0f, z + 70.0f);
                    dracam_set_ipos(L->camera, x, y + 10.0f, z + 10.0f);

                    geton_objs_pl_set_pos(L->player, x - 10.0f, y, z + 10.0f);
                    geton_objs_pl_set_frames(L->player, 1.0f);
                    geton_objs_pl_turn_to(L->player, x, z + 2.0f);

                    L->x = 1330.0f;
                    L->y = 164.0f;
                    L->z = -176.0f;

                    SdSet(0x11C);
                    L->state = 1;
                    break;

                case 9:
                    haikei_load(HAIKEI_SKY);
                    L->background = haikei_create(task, HAIKEI_SKY, 0.0f, 0.0f, 0.0f);
                    L->player =
                        geton_objs_pl_create(task, g_stats.character, -31.0f, -200.0f, -11.0f);
                    geton_objs_pl_set_anim(L->player, GETON_PL_IDLE, 0.0f);

                    dracam_set_view(L->camera, 0xF00);
                    dracam_set_pos(L->camera, -73.0f, -207.0f, 0.0f);
                    dracam_set_ipos(L->camera, -31.0f, -182.0f, -7.0f);

                    L->x = -31.0f;
                    L->y = -200.0f;
                    L->z = -11.0f;

                    if (g_sys_real.prev_stage_no == 0x9D) {
                        SdSet(SD_BGM_VOLUME_DOWN);
                    } else {
                        SdSet(0x14A);
                    }

                    L->state = 1;
                    break;

                case 10:
                    haikei_load(HAIKEI_HANGAR);
                    L->background = haikei_create(task, HAIKEI_HANGAR, 0.0f, 0.0f, 0.0f);
                    L->player =
                        geton_objs_pl_create(task, g_stats.character, 117.0f, -140.0f, -17.0f);
                    geton_objs_pl_set_anim(L->player, GETON_PL_IDLE, 0.0f);

                    dracam_set_view(L->camera, 0x12C0);
                    dracam_set_pos(L->camera, 67.0f, -138.0f, -39.0f);
                    dracam_set_ipos(L->camera, 114.0f, -119.0f, -15.0f);

                    dralig_set_dir(L->light, -100.0f, 50.0f, -100.0f);
                    L->x = 117.0f;
                    L->y = -140.0f;
                    L->z = -17.0f;

                    if (g_sys_real.prev_stage_no == 0xC1) {
                        SdSet(SD_BGM_VOLUME_DOWN);
                    } else {
                        SdSet(0x14A);
                    }

                    L->state = 1;
                    break;

                case 11:
                    L->state = 5;
                    break;

                case 12:
                    L->state = 7;
                    break;

                case 13:
                    L->state = 12;
                    break;

                case 14:
                    L->state = 13;
                    break;
            }
            break;

        case 1:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
            } else if (L->timer == OPENING_FRAMES(90)) {
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                geton_objs_pl_set_anim(L->player, GETON_PL_BLOW_SHELL, 8.0f);
                L->objs[0] = geton_objs_triton_shell_create(L->player, g_stats.character, x + 10.0f,
                                                            y + 15.0f, z + 10.0f);
            } else if (L->timer == OPENING_FRAMES(120)) {
                SdSet(0x134);
            } else if (L->timer > OPENING_FRAMES(120)) {
                if (geton_objs_pl_get_anim_speed(L->player) == 0) {
                    geton_objs_pl_set_anim(L->player, GETON_PL_IDLE, 8.0f);
                    L->timer = 0;
                    L->state = 2;
                }
            }
            break;

        case 2:
            if (L->timer == 1) {
                for (i = 0; i < 1; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                geton_objs_pl_set_pos(L->player, L->x, L->y, L->z);
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                geton_objs_pl_set_frames(L->player, 1.0f);
                geton_objs_pl_turn_to(L->player, x, z + 100.0f);

                dracam_set_view(L->camera, 0xA00);
                dracam_set_ipos(L->camera, x, y + 15.0f, z + 5.0f);
                dracam_set_pos(L->camera, x - 50.0f, y + 100.0f, z + 100.0f);

                L->objs[0] = geton_objs_impact_bust_create(task, x, y + 380.0f, z + 400.0f);
                geton_objs_impact_bust_face(L->objs[0], x, z);
                L->objs[1] = geton_objs_beam_create(task, x, y + 420.0f, z + 400.0f, 0xC0);
                geton_objs_beam_set_frames(L->objs[1], 1.0f);
                geton_objs_beam_face_away(L->objs[1], x, y + 5.0f, z);
                geton_objs_beam_scale_x_to(L->objs[1], 0.1f);
                geton_objs_beam_set_frames(L->objs[1], OPENING_FRAMES(40.0f));
                geton_objs_beam_scale_y_to(L->objs[1], 12.0f);
            } else if (L->timer == 2) {
            } else if (L->timer == OPENING_FRAMES(40)) {
                geton_objs_beam_set_frames(L->objs[1], OPENING_FRAMES(20.0f));
                geton_objs_beam_scale_x_to(L->objs[1], 3.0f);
                SdSet(0x135);
            } else if (L->timer == OPENING_FRAMES(70)) {
                geton_objs_pl_set_frames(L->player, OPENING_FRAMES(300.0f));
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                geton_objs_pl_move_to(L->player, x, y + 420.0f, z + 400.0f);
                geton_objs_pl_set_anim(L->player, GETON_PL_RISE, 4.0f);
                SdSet(0x136);

                if (g_sys_real.prev_stage_no == 0x9D) {
                    PRINTF(("ボリュームをしぼります \n"));
                    SdSet(SD_FADE_OUT);
                }

                if (g_sys_real.prev_stage_no == 0xC1) {
                    PRINTF(("ボリュームをしぼります \n"));
                    SdSet(SD_FADE_OUT);
                }
            } else if (L->timer == OPENING_FRAMES(130)) {
                scTalkStart(SC_MIZUKI_775);
                SdSet(0x11);
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                dracam_set_ipos(L->camera, x, y + 15.0f, z + 5.0f);
                haikei_hide(L->background);
                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
                L->timer = 0;
                L->state = 3;
            }
            break;

        case 3:
            if (L->timer == 1) {
                geton_objs_pl_set_frames(L->player, OPENING_FRAMES(280.0f));
                geton_objs_pl_scale_to(L->player, 0.001f);
            }

            if (L->timer < OPENING_FRAMES(240)) {
                dracam_set_steps(L->camera, 5.0f);
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                dracam_move_ipos(L->camera, L->timer / 4 + x, y + 15.0f + L->timer / 5, z + 5.0f);
            }

            if (L->timer == OPENING_FRAMES(240)) {
                geton_objs_beam_set_frames(L->objs[1], OPENING_FRAMES(20.0f));
                geton_objs_beam_scale_x_to(L->objs[1], 0.0f);
                SdSet(0x137);
            } else if (L->timer == OPENING_FRAMES(260)) {
                geton_objs_impact_bust_set_anim(L->objs[0], GETON_IMPACT_RAISE_HEAD);
            } else if (L->timer == OPENING_FRAMES(280)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(296)) {
                L->timer = 0;
                L->state = 4;
            }
            break;

        case 4:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                L->objs[0] = geton_objs_tube_create(task, 0.0f, 0.0f, 0.0f);

                for (i = 1; i < 20; i++) {
                    geton_objs_tube_set_rot(geton_objs_tube_create(L->objs[0], 0.0f, i * 72, 0.0f),
                                            i * 170);
                }

                geton_objs_pl_set_anim(L->player, GETON_PL_FALL, 0.0f);
                geton_objs_pl_set_frames(L->player, 1.0f);
                geton_objs_pl_scale_to(L->player, 0.1f);
                geton_objs_pl_set_frames(L->player, OPENING_FRAMES(150.0f));
                geton_objs_pl_set_pos(L->player, 0.0f, 2160.0f, 0.0f);
                geton_objs_pl_move_to(L->player, 0.0f, -720.0f, 0.0f);
                geton_objs_pl_get_pos(L->player, &x, &y, &z);

                dracam_set_view(L->camera, 0x500);
                dracam_set_pos(L->camera, 0.0f, 720.0f, 5.0f);
                dracam_set_ipos(L->camera, x, y, z);
                dracam_set_steps(L->camera, OPENING_FRAMES(150.0f));
                dracam_move_pos(L->camera, 0.0f, 720.0f, 20.0f);
            } else if (L->timer > 1 && L->timer <= OPENING_FRAMES(150)) {
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                dracam_set_steps(L->camera, 1.0f);
                dracam_move_ipos(L->camera, x, y, z);
            }

            if (L->timer == OPENING_FRAMES(75)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(150.0f));
                dracam_move_pos(L->camera, 0.0f, 720.0f, 5.0f);
            } else if (L->timer == OPENING_FRAMES(130)) {
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(146)) {
                L->timer = 0;
                L->state = 5;
            }
            break;

        case 5:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 1; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                dralig_set_dir(L->light, 0.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);
                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0xF00);
                dracam_set_pos(L->camera, 40.0f, 0.0f, 40.0f);
                dracam_set_ipos(L->camera, 0.0f, 50.0f, 0.0f);
            } else if (L->timer == OPENING_FRAMES(20)) {
                L->objs[0] = geton_objs_foot_machinery_create(task, 0.0f, 100.0f, 0.0f);
                geton_objs_foot_machinery_set_frames(L->objs[0], OPENING_FRAMES(40.0f));
                geton_objs_foot_machinery_rise_to(L->objs[0], 0.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                geton_objs_foot_machinery_set_anim(L->objs[0], 6);
                dracam_set_steps(L->camera, OPENING_FRAMES(40.0f));
                dracam_move_ipos(L->camera, 0.0f, 16.0f, 0.0f);
                dbprint();
            } else if (L->timer == OPENING_FRAMES(160)) {
                L->objs[1] = geton_objs_foot_create(task, 0.0f, 0.0f, 0.0f);
                geton_objs_foot_set_frames(L->objs[1], OPENING_FRAMES(20.0f));
                geton_objs_foot_set_scale(L->objs[1], 0.2f);
                geton_objs_foot_scale_to(L->objs[1], 0.1f);
                geton_objs_foot_fade_to(L->objs[1], 0x80);
            } else if (L->timer == OPENING_FRAMES(200)) {
                opening_fade_set_frames(L->fade, 4.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(220)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_foot_create(task, 0.0f, 0.0f, 0.0f);
                geton_objs_foot_set_scale(L->objs[0], 0.1f);
                geton_objs_foot_set_alpha(L->objs[0], 255);
            } else if (L->timer == OPENING_FRAMES(250)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(266)) {
                L->timer = 0;
                L->state = 6;
            }

            if (L->timer > OPENING_FRAMES(160) && L->timer < OPENING_FRAMES(176)
                && L->timer % 5 == 0) {
                object = geton_objs_foot_create(L->objs[1], 0.0f, 0.0f, 0.0f);
                geton_objs_foot_set_frames(object, OPENING_FRAMES(20.0f));
                geton_objs_foot_set_scale(object, 0.2f);
                geton_objs_foot_scale_to(object, 0.1f);
                geton_objs_foot_fade_to(object, 0x80);
            }
            break;

        case 6:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_arm_machinery_create(task, 0.0f, 0.0f, 0.0f);
                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);
                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, 0.0f, 50.0f, 0.0f);
                dracam_set_pos(L->camera, 0.0f, 50.0f, 80.0f);
            } else if (L->timer == OPENING_FRAMES(140)) {
                L->objs[1] = geton_objs_arm_create(task, 0.0f, -14.0f, 0.0f);
                geton_objs_arm_set_frames(L->objs[1], OPENING_FRAMES(20.0f));
                geton_objs_arm_set_scale(L->objs[1], 0.3f);
                geton_objs_arm_scale_to(L->objs[1], 0.1f);
                geton_objs_arm_fade_to(L->objs[1], 0x80);
            } else if (L->timer == OPENING_FRAMES(180)) {
                opening_fade_set_frames(L->fade, 4.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(200)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_arm_create(task, 0.0f, -14.0f, 0.0f);
                geton_objs_arm_set_scale(L->objs[0], 0.1f);
                geton_objs_arm_set_alpha(L->objs[0], 255);
            } else if (L->timer == OPENING_FRAMES(230)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(246)) {
                L->timer = 0;
                L->state = 7;
            }

#ifdef EUROPE
            if (L->timer > OPENING_FRAMES(140) && L->timer < 131 && L->timer % 5 == 0) {
#else
            if (L->timer > OPENING_FRAMES(140) && L->timer < OPENING_FRAMES(156)
                && L->timer % 5 == 0) {
#endif
                object = geton_objs_arm_create(L->objs[1], 0.0f, -14.0f, 0.0f);
                geton_objs_arm_set_frames(object, OPENING_FRAMES(20.0f));
                geton_objs_arm_set_scale(object, 0.3f);
                geton_objs_arm_scale_to(object, 0.1f);
                geton_objs_arm_fade_to(object, 0x80);
            }

            if (L->timer < OPENING_FRAMES(120)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(80.0f));
                dracam_move_ipos(L->camera, 0.0f, -30.0f, 0.0f);
                dracam_move_pos(L->camera, 0.0f, -30.0f, 180.0f);
            } else if (L->timer == OPENING_FRAMES(120)) {
                dracam_stop(L->camera);
            }
            break;

        case 7:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_head_machinery_create(task, 0.0f, -4.0f, -30.0f);
                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);
                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0x500);
                dracam_set_ipos(L->camera, 10.0f, 0.0f, 0.0f);
                dracam_set_pos(L->camera, 10.0f, 0.0f, 100.0f);
            } else if (L->timer == OPENING_FRAMES(120)) {
                L->objs[1] = geton_objs_impact_bust_create(task, 0.0f, 20.0f, 0.0f);
                geton_objs_impact_bust_set_frames(L->objs[1], OPENING_FRAMES(20.0f));
                geton_objs_impact_bust_set_scale(L->objs[1], 0.3f);
                geton_objs_impact_bust_scale_to(L->objs[1], 0.1f);
                geton_objs_impact_bust_set_alpha(L->objs[1], 0);
                geton_objs_impact_bust_fade_to(L->objs[1], 0x80);
            } else if (L->timer == OPENING_FRAMES(160)) {
                opening_fade_set_frames(L->fade, 4.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(180)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_impact_bust_create(task, 0.0f, 20.0f, 0.0f);
                geton_objs_impact_bust_set_scale(L->objs[0], 0.1f);
                geton_objs_impact_bust_set_alpha(L->objs[0], 255);
            } else if (L->timer == OPENING_FRAMES(210)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(226)) {
                L->timer = 0;
                L->state = 8;
            }

            if (L->timer > OPENING_FRAMES(120) && L->timer < OPENING_FRAMES(136)
                && L->timer % 5 == 0) {
                object = geton_objs_impact_bust_create(L->objs[1], 0.0f, 20.0f, 0.0f);
                geton_objs_impact_bust_set_frames(object, OPENING_FRAMES(20.0f));
                geton_objs_impact_bust_set_scale(object, 0.3f);
                geton_objs_impact_bust_scale_to(object, 0.1f);
                geton_objs_impact_bust_set_alpha(object, 0);
                geton_objs_impact_bust_fade_to(object, 0x80);
            }
            break;

        case 8:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 2; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_body_machinery_create(task, 0.0f, -8.0f, -22.0f);
                dralig_set_dir(L->light, -100.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);

                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0x3C0);
                dracam_set_ipos(L->camera, 0.0f, 0.0f, 0.0f);
                dracam_set_pos(L->camera, 200.0f, -120.0f, 150.0f);

                L->timer = 0;
                L->state = 9;
            }
            break;

        case 9:
#ifdef EUROPE
            spline_get_pos(&point, &g_geton_eye_path, (float)L->timer / 84.0f);
#else
            spline_get_pos(&point, &g_geton_eye_path, (float)L->timer / 100.0);
#endif
            dracam_set_steps(L->camera, OPENING_FRAMES(10.0f));
            dracam_move_pos(L->camera, point.x, point.y, point.z);

            if (L->timer == OPENING_FRAMES(100)) {
                L->timer = 0;
                L->count = 0;
                L->state = 10;
            }
            break;

        case 10:
            if (L->timer == OPENING_FRAMES(80)) {
                for (i = 1; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[1] = geton_objs_impact_bust_create(task, 0.0f, -19.6f, 0.0f);
                geton_objs_impact_bust_set_anim(L->objs[1], GETON_IMPACT_HEAD_RAISED);
                geton_objs_impact_bust_set_scale(L->objs[1], 0.103f);
                geton_objs_impact_bust_set_alpha(L->objs[1], 255);
                geton_objs_impact_bust_set_eye_alpha(L->objs[1], 0);
                L->timer = 0;
                L->state = 11;
            }

            if (L->timer >= OPENING_FRAMES(40) && L->timer < OPENING_FRAMES(56)
                && L->timer % 5 == 0) {
                i = L->count + 1;
                L->objs[i] = geton_objs_impact_bust_create(task, 0.0f, -39.0f, 0.0f);
                geton_objs_impact_bust_set_anim(L->objs[i], GETON_IMPACT_HEAD_RAISED);
                geton_objs_impact_bust_set_frames(L->objs[i], OPENING_FRAMES(20.0f));
                geton_objs_impact_bust_move_to(L->objs[i], 0.0f, -19.0 - L->count * 0.2, 0.0f);
                geton_objs_impact_bust_set_scale(L->objs[i], 0.2f);
                geton_objs_impact_bust_scale_to(L->objs[i], L->count * 0.001 + 0.1);
                geton_objs_impact_bust_set_alpha(L->objs[i], 0);
                geton_objs_impact_bust_set_eye_alpha(L->objs[i], 0);
                geton_objs_impact_bust_fade_to(L->objs[i], L->count * 42 + 0x80);
                L->count++;
            }
            break;

        case 11:
            if (L->timer == 1) {
                dracam_set_steps(L->camera, OPENING_FRAMES(100.0f));
                dracam_move_ipos(L->camera, -8.0f, -2.0f, 0.0f);
                dracam_move_pos(L->camera, -8.0f, -2.0f, 100.0f);
                geton_objs_body_machinery_set_frames(L->objs[0], OPENING_FRAMES(100.0f));
                geton_objs_body_machinery_fade_to(L->objs[0], 0);
            } else if (L->timer == OPENING_FRAMES(100)) {
                if (L->objs[0] != NULL) {
                    tsk_kill_with_children(L->objs[0]);
                    L->objs[0] = NULL;
                }

                geton_objs_pl_show(L->player);
                geton_objs_pl_set_anim(L->player, GETON_PL_SEAT, 0.0f);
                geton_objs_pl_set_pos(L->player, -6.5f, -17.0f, 0.0f);
                geton_objs_pl_set_frames(L->player, 1.0f);
                geton_objs_pl_scale_to(L->player, 0.03f);
                geton_objs_pl_turn_to(L->player, -6.0f, 100.0f);
                geton_objs_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                geton_objs_pl_move_to(L->player, -6.5f, -6.5f, 5.0f);
                geton_objs_pl_turn_to(L->player, -6.0f, 100.0f);
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                L->objs[2] = geton_objs_seat_create(task, x, y, z - 20.0f);
                geton_objs_seat_set_frames(L->objs[2], OPENING_FRAMES(40.0f));
                geton_objs_seat_rise_to(L->objs[2], y + 10.0f);
            } else if (L->timer == OPENING_FRAMES(150)) {
                geton_objs_impact_bust_set_frames(L->objs[1], OPENING_FRAMES(16.0f));
                geton_objs_impact_bust_fade_eyes_to(L->objs[1], 255);
            } else if (L->timer == OPENING_FRAMES(160)) {
                geton_objs_pl_get_pos(L->player, &x, &y, &z);
                okutani_create_kiran(task, x, y + 5.0f, z + 20.0f, 1.0f, 0.4f, 6, 7);
            } else if (L->timer == OPENING_FRAMES(190)) {
                L->timer = 0;
                L->state = 12;
            }
            break;

        case 12:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 4; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->objs[0] = geton_objs_impact_create(task, 0.0f, 0.0f, 0.0f);
                geton_objs_impact_face(L->objs[0], 0.0f, -100.0f);
                geton_objs_impact_set_spin(L->objs[0], OPENING_SPEED(0x30));

                dralig_set_dir(L->light, -100.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);
                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, 0.0f, 50.0f, 0.0f);
                dracam_set_pos(L->camera, 0.0f, 50.0f, 100.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(76.0f));
                dracam_move_view(L->camera, 4800.0f);
                dracam_move_pos(L->camera, 0.0f, 0.0f, 180.0f);
            } else if (L->timer == OPENING_FRAMES(66)) {
                geton_objs_impact_set_anim(L->objs[0], 6);
            } else if (L->timer == OPENING_FRAMES(76)) {
                geton_objs_impact_set_spin(L->objs[0], 0);
                spark = lball_create(task, 0.0f, 50.0f, -40.0f, 0.1f, 255, 255, 255, 255, 1);
                L->objs[1] = spark;
                lball_set_frames(L->objs[1], OPENING_FRAMES(10.0f));
                lball_scale_to(L->objs[1], 40.0f);
            } else if (L->timer == OPENING_FRAMES(86)) {
                lball_color_to(L->objs[1], 255, 255, 255, 0);
                geton_objs_rising_sun_create(task, 0.0f, 60.0f, -60.0f);

                for (i = 0; i < 10; i++) {
                    geton_objs_petals_create(task, 0.0f, 50.0f, 100.0f, i * 102);
                }
            } else if (L->timer == OPENING_FRAMES(176)) {
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(196)) {
                warp_to_bomber(g_sys->stage_nai_no - 8);
            }
            break;

        case 13:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                geton_objs_pl_hide(L->player);

                if (L->background != NULL) {
                    tsk_kill_with_children(L->background);
                    L->background = NULL;
                }

                for (i = 0; i < 4; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                dralig_set_dir(L->light, -100.0f, 100.0f, 100.0f);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);
                dracam_stop(L->camera);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, 0.0f, 0.0f, 0.0f);
                dracam_set_pos(L->camera, 0.0f, 0.0f, 100.0f);
            }
            break;
    }

    L->timer++;
}

void geton_delete(Task *task)
{
    tsk_kill_with_children(task);
}

Task *geton_create(Task *task)
{
    Task *geton = tsk_create_last_from(task, geton_main, 0);
    GetonSeqWork *L;
    AnimeCamera *key;

    if (geton == NULL) {
        return NULL;
    }

    PRINTF(("geton: in \n"));
    tsk_create_last(scenario_task_init, 0);
    opening_ldl_init();
    pl_change_init_memory();
    L = GETON_SEQ_WORK(geton);
    L->light = dralig_create(geton, 0);
    dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
    dralig_set_color(L->light, 255, 255, 255);
    dralig_set_ambient(L->light, 0x60, 0x60, 0x60);

    L->camera = dracam_create(geton, 0);
    dracam_set_view(L->camera, 0x500);
    dracam_set_ipos(L->camera, 0.0f, 300.0f, 0.0f);
    dracam_set_pos(L->camera, 0.0f, 280.0f, 150.0f);
    key = dracam_get_cam(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 38;
    key->scissor2 = 320;
    key->scissor3 = 190;
    key->far = 2000.0f;

    L->fade = opening_fade_create(geton);
    PRINTF(("geton: out \n"));
    return geton;
}
