/*
 * Author: Masahiro Yamamoto
 */

#include "opening/ending.h"
#include "math_types.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "opening/ending_chr.h"
#include "opening/ending_objs.h"
#include "opening/geton_objs.h"
#include "opening/opening.h"
#include "opening/opening_chr.h"
#include "opening/opening_objs.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/spline.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_ending_escape_pod_points[6] = {
    { 200.0f, -30.0f, 200.0f },
    { 50.0f, -20.0f, 150.0f },
    { 0.0f, 0.0f, 100.0f },
    { -50.0f, 40.0f, -100.0f },
    { -150.0f, 100.0f, -500.0f },
    { -200.0f, 150.0f, -550.0f },
};

SplinePath g_ending_escape_pod_path = { 1, 4, 0.6f, g_ending_escape_pod_points };

unsigned short g_ending_chr_waves[] = { WAVE_SC_EDING_TLB, WAVE_EBISUMARU_DEMO, WAVE_YAE_DEMO, WAVE_SASUKE_DEMO, WAVE_KSMOKE, 0 };

unsigned short g_ending_impact_waves[] = { WAVE_IMPACT, 0 };

unsigned short g_ending_space_waves[] = { WAVE_ENDING_SPACE, WAVE_HAIKEI_SPACE, WAVE_KIRAKIRA, WAVE_IMPACT_BUST, WAVE_BSPARK, 0 };

unsigned short g_ending_mountains_waves[] = { WAVE_ENDING_YAMA, WAVE_HAIKEI_SUNSET, 0 };

unsigned short g_ending_town_waves[] = { WAVE_ENDING_MATI, WAVE_ENDING_PHOTO, 0 };
// clang-format on

void ending_load_chr(void)
{
    PRINTF(("インパクト乗り込みデモ: vram の展開 \n"));
    g_rom_busy = 1;
    wave_uty_load_list(g_ending_chr_waves);
    g_rom_busy = 0;
}

void ending_load_impact(void)
{
    g_rom_busy = 1;
    wave_uty_load_list(g_ending_impact_waves);
    g_rom_busy = 0;
}

void ending_clear_impact(void) {}

void ending_load_space(void)
{
    g_rom_busy = 1;
    wave_uty_load_list(g_ending_space_waves);
    g_rom_busy = 0;
}

void ending_clear_space(void)
{
    wave_uty_clear(WAVE_ENDING_SPACE);
}

void ending_load_mountains(void)
{
    g_rom_busy = 1;
    wave_uty_load_list(g_ending_mountains_waves);
    g_rom_busy = 0;
}

void ending_clear_mountains(void) {}

void ending_load_town(void)
{
    wave_uty_load_list(g_ending_town_waves);
}

void ending_clear_town(void) {}

void ending_main(Task *ending, ObjSolid *obj)
{
    EndingSeqWork *L = ENDING_SEQ_WORK(ending);
    Task *spark;
    Task *object;
    int i;
    int side;
    float x;

    float y;
    float z;
    float t;
    float x2;
    float y2;
    float z2;
    Vec3f point;

    opening_ldl_start();

    switch (L->state) {
        case 0:
            if (L->timer == 2) {
                stage_setup_start_pl_no_stage(ending);
            } else if (L->timer == 3) {
                stage_setup_place_pl();
                g_cam_obj->hidden = 1;
                g_sys->event_input_locked = 1;
                g_sys->pl_event_mode = 1;
                g_sys->skybox_fallback_view = dracam_get_cam(L->camera);
                g_sys->disable_graphics_tasks = 0;

                L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                opening_chr_pl_hide(L->player);
                ending_load_chr();
                ending_load_impact();
                ending_load_space();

                dralig_set_ambient(L->light, 0x10, 0x10, 0x20);
                L->timer = 0;

                switch (g_sys->stage_nai_no) {
                    default:
                    case 15:
                        L->state = 1;
                        break;

                    case 16:
                        L->state = 5;
                        break;

                    case 17:
                        L->state = 9;
                        break;

                    case 18:
                        ending_clear_space();
                        ending_load_mountains();
                        ending_load_town();
                        L->state = 11;
                        break;

                    case 19:
                        ending_clear_space();
                        ending_load_mountains();
                        ending_load_town();
                        L->state = 14;
                        break;

                    case 20:
                        ending_clear_space();
                        ending_load_mountains();
                        ending_load_town();
                        L->state = 18;
                        break;

                    case 21:
                    case 22:
                    case 23:
                    case 24:
                    case 25:
                    case 26:
                        ending_clear_space();

                        if (g_sys->controller[1].btn_held_down & D_CBUTTONS) {
                            g_sys->stage_nai_no += 6;
                        }

                        L->state = 24;
                        break;
                }
            }
            break;

        case 1:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);
                L->backdrop = ending_objs_space_create(ending, -100.0f, 100.0f, -500.0f, 3, 255);

                dracam_set_view(L->camera, 0xA00);
                dracam_set_ipos(L->camera, 0.0f, 0.0f, 0.0f);
                dracam_set_pos(L->camera, 0.0f, 0.0f, 200.0f);

                L->objs[0] = xpot_create(ending, 80.0f, -30.0f, 120.0f);
                SdSet(0x2B4);
                L->next_smoke = 0;
                L->timer = 0;
                L->state = 2;
            }
            break;

        case 2:
            if (L->timer == 1) {
                SdSet(0x309);
                SdSet(0x355);
                L->objs[1] = bspark_create(L->objs[0], 2.0f, -4.0f, 0.0f, 0.1f, 255, 1);
            } else if (L->timer == 5) {
                L->objs[3] = bspark_create(L->objs[0], 3.0f, 0.0f, 3.0f, 0.1f, 255, 1);
            } else if (L->timer == OPENING_FRAMES(10)) {
                L->objs[2] = bspark_create(L->objs[0], 0.0f, 1.0f, 2.0f, 0.1f, 255, 1);
            }

            if (L->timer < OPENING_FRAMES(400)) {
#ifdef EUROPE
                spline_get_pos(&point, &g_ending_escape_pod_path, (float)L->timer / 334.0f);
#else
                spline_get_pos(&point, &g_ending_escape_pod_path, (float)L->timer / 400.0);
#endif
                xpot_set_frames(L->objs[0], 5.0f);
                xpot_move_to(L->objs[0], point.x, point.y, point.z);
                xpot_set_frames(L->objs[0], OPENING_FRAMES(300.0f));
                xpot_scale_to(L->objs[0], 0.0f);

                if (L->timer > L->next_smoke) {
                    xpot_get_pos(L->objs[0], &x, &y, &z);
                    spark = ksmoke_create(L->objs[0], x, y, z, 0.01f, 255, 255, 255, 224, 0);
                    if (spark != NULL) {
                        ksmoke_set_frames(spark, OPENING_FRAMES(100.0f));
                        ksmoke_scale_to(spark, 0.5f);
                        ksmoke_color_to(spark, 0, 0, 0, 0);
                    }

                    L->next_smoke = OPENING_FRAMES(okutani_rand(20) + 10) + L->timer;
                }
            } else if (L->timer == OPENING_FRAMES(400)) {
                xpot_set_frames(L->objs[0], OPENING_FRAMES(20.0f));
                xpot_scale_to(L->objs[0], 0.0f);

                for (i = 1; i < 4 && L->objs[i] != NULL; i++) {
                    bspark_set_frames(L->objs[i], OPENING_FRAMES(20.0f));
                    bspark_scale_to(L->objs[i], 0.0f);
                    L->objs[i] = NULL;
                }
            } else if (L->timer == OPENING_FRAMES(440)) {
                xpot_get_pos(L->objs[0], &x, &y, &z);
                L->objs[1] = kirakira_create(ending, x, y, z, 2.0f);
                SdSet(0x2A9);
                L->timer = 0;
                L->state = 3;
            }
            break;

        case 3:
            xpot_get_pos(L->objs[0], &x, &y, &z);

            if (L->timer == OPENING_FRAMES(120)) {
                SdSet(0x1C);
            }

            if (L->timer > OPENING_FRAMES(120) && L->timer < OPENING_FRAMES(360)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(180.0f));
                dracam_move_ipos(L->camera, x, y, z);
                dracam_move_pos(L->camera, x, y, 200.0f);
            }

            if (L->timer == OPENING_FRAMES(540)) {
                dracam_stop(L->camera);
                L->objs[2] = ending_objs_dancin_portrait_create(ending, x - 100.0f, y, z);
                ending_objs_dancin_portrait_set_frames(L->objs[2], OPENING_FRAMES(96.0f));
                ending_objs_dancin_portrait_fade_to(L->objs[2], 0x40);
                L->objs[3] = ending_objs_lily_portrait_create(ending, x + 120.0f, y, z);
                ending_objs_lily_portrait_set_frames(L->objs[3], OPENING_FRAMES(96.0f));
                ending_objs_lily_portrait_fade_to(L->objs[3], 0x40);
            } else if (L->timer == OPENING_FRAMES(640)) {
                L->timer = 0;
                L->state = 4;
            }
            break;

        case 4:
            xpot_get_pos(L->objs[0], &x, &y, &z);

            if (L->timer == 1) {
                dralig_set_dir(L->light, -100.0f, 50.0f, -50.0f);
                dralig_set_color(L->light, 0xC0, 0xC0, 0xFF);
                L->objs[4] = ending_objs_impact_create(ending, x + 50.0f, y - 80.0f, z + 600.0f);
                ending_objs_impact_face(L->objs[4], x, z);
                ending_objs_impact_set_anim(L->objs[4], ENDING_IMPACT_STAND);
                ending_objs_impact_set_frames(L->objs[4], OPENING_FRAMES(120.0f));
                ending_objs_impact_move_to(L->objs[4], x + 100.0f, y - 80.0f, z + 600.0f);

                dracam_set_steps(L->camera, OPENING_FRAMES(120.0f));
                dracam_move_ipos(L->camera, x + 50.0f, y, z);
                dracam_move_pos(L->camera, x + 50.0f, y, z + 800.0f);
            } else if (L->timer == OPENING_FRAMES(240)) {
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(260)) {
                L->timer = 0;
                L->state = 5;
            }
            break;

        case 5:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);

                for (i = 0; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                if (L->backdrop != NULL) {
                    tsk_kill_with_children(L->backdrop);

                    L->backdrop = NULL;
                }

                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                opening_chr_pl_set_pos(L->player, 0.0f, 12.0f, -10.0f);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_pos(L->ebisumaru, 10.0f, 12.0f, -13.0f);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_pos(L->yae, -8.0f, 11.0f, -12.0f);
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 0.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_pos(L->sasuke, -16.0f, 14.0f, -10.0f);
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                L->objs[0] = ending_objs_cockpit_create(ending, 0.0f, 0.0f, 0.0f);
                dracam_set_view(L->camera, 0x780);
                dracam_set_ipos(L->camera, 0.0f, 25.0f, 0.0f);
                dracam_set_pos(L->camera, 20.0f, 0.0f, 80.0f);
                dralig_set_dir(L->light, 0.0f, -100.0f, 100.0f);
            } else if (L->timer == OPENING_FRAMES(20)) {
                scTalkStart(SC_EDING_760);
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(200)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(170)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(530)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(510)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(120.0f));
                dracam_move_view(L->camera, 960.0f);
                dracam_move_pos(L->camera, 0.0f, 30.0f, 60.0f);
            } else if (L->timer == OPENING_FRAMES(630)) {
                scTalkStart(SC_EDING_761);
                pl_act_set_hold(g_pl_1, PL_STATE_YES, 8.0f, 1);
            } else if (L->timer == OPENING_FRAMES(750)) {
                L->timer = 0;
                L->state = 6;
            }
            break;

        case 6:
            if (L->timer == 1) {
                scenario_set_wait_frames(0);

                if (L->objs[0] != NULL) {
                    tsk_kill_with_children(L->objs[0]);
                    L->objs[0] = NULL;
                }

                if (L->sasuke != NULL) {
                    tsk_kill_with_children(L->sasuke);
                    L->sasuke = NULL;
                }

                if (L->backdrop == NULL) {
                    L->backdrop =
                        ending_objs_space_create(ending, -283.0f, -100.0f, -1500.0f, 6, 0);
                }

                ending_objs_space_set_frames(L->backdrop, OPENING_FRAMES(60.0f));
                ending_objs_space_fade_to(L->backdrop, 255);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);

                L->objs[1] = geton_objs_impact_bust_create(ending, x, y + 10.5, z + 10.0f);
                geton_objs_impact_bust_set_anim(L->objs[1], GETON_IMPACT_HEAD_RAISED);
                geton_objs_impact_bust_set_draw_list(L->objs[1], 7);
                geton_objs_impact_bust_set_scale(L->objs[1], 0.017f);
                geton_objs_impact_bust_set_frames(L->objs[1], OPENING_FRAMES(60.0f));
                geton_objs_impact_bust_set_alpha(L->objs[1], 0);
                geton_objs_impact_bust_fade_to(L->objs[1], 255);
            } else if (L->timer == OPENING_FRAMES(120)) {
                opening_chr_pl_hide(L->player);

                if (L->player != NULL) {
                    tsk_kill_with_children(L->player);
                    L->player = NULL;
                }

                if (L->yae != NULL) {
                    tsk_kill_with_children(L->yae);
                    L->yae = NULL;
                }

                if (L->ebisumaru != NULL) {
                    tsk_kill_with_children(L->ebisumaru);
                    L->ebisumaru = NULL;
                }

                ending_objs_space_set_draw_list(L->backdrop, 3);
                geton_objs_impact_bust_get_pos(L->objs[1], &L->x, &L->y, &L->z);
                L->objs[0] = ending_objs_earth_create(ending, -566.0f, -50.0f, -1000.0f);
                L->timer = 0;
                L->state = 7;
            }
            break;

        case 7:
            dracam_get_pos(L->camera, &x, &y, &z);
            dracam_get_ipos(L->camera, &x2, &y2, &z2);
            t = (1.0 - trig_cos(L->timer * 512 / OPENING_FRAMES(360))) / 2.0;
            x = x2 = -566.0f * t * t;

            dracam_set_steps(L->camera, 5.0f);
            dracam_move_pos(L->camera, x, y, z);
            dracam_move_ipos(L->camera, x2, y2, z2);

            geton_objs_impact_bust_set_frames(L->objs[1], 5.0f);
            geton_objs_impact_bust_move_to(L->objs[1], L->x, L->y, L->z + 250.0f * t * t);

            if (L->timer == OPENING_FRAMES(360)) {
                if (L->objs[1] != NULL) {
                    tsk_kill_with_children(L->objs[1]);
                    L->objs[1] = NULL;
                }

                L->timer = 0;
                L->state = 8;
            }
            break;

        case 8:
            if (L->timer == OPENING_FRAMES(60)) {
                ending_objs_earth_get_pos(L->objs[0], &x2, &y2, &z2);
                dracam_get_pos(L->camera, &x, &y, &z);
                L->objs[1] = ending_objs_impact_create(ending, x, y - 55.0f, z + 10.0f);
                ending_objs_impact_set_anim(L->objs[1], ENDING_IMPACT_FLY);
                ending_objs_impact_set_frames(L->objs[1], OPENING_FRAMES(180.0f));
                ending_objs_impact_move_to(L->objs[1], x2, y2, z2);
                ending_objs_impact_face(L->objs[1], x2, z2);
                ending_objs_impact_scale_to(L->objs[1], 0.0f);
                SdSet(0x2AA);
            } else if (L->timer == OPENING_FRAMES(240)) {
                ending_objs_impact_get_pos(L->objs[1], &x, &y, &z);
                okutani_create_kiran(ending, x, y, z + 20.0f, 0.5f, 1.2f, 6, 7);
            } else if (L->timer == OPENING_FRAMES(300)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(32.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(420)) {
                for (i = 0; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                if (L->backdrop != NULL) {
                    tsk_kill_with_children(L->backdrop);

                    L->backdrop = NULL;
                }

                L->timer = 0;
                L->state = 9;
            }
            break;

        case 9:

            // clang-format off
            x = 200.0f; y = 0.0f; z = -50.0f;
            // clang-format on

            if (L->timer == 1) {
                ending_clear_space();
                ending_load_mountains();
                ending_load_town();

                opening_fade_set_frames(L->fade, OPENING_FRAMES(32.0f));
                opening_fade_to(L->fade, 0.0f);
                L->backdrop = spback_create(ending, 0.0f, 0.0f, SPBACK_SUNSET);

                L->ground = ending_chr_town_create(ending, 0.0f, 0.0f, 0.0f);
                L->objs[0] = ending_objs_impact_create(ending, x, y, z - 30.0f);
                ending_objs_impact_face(L->objs[0], x - 100.0f, z + 100.0f);
                ending_objs_impact_set_anim(L->objs[0], ENDING_IMPACT_STAND);
                ending_objs_impact_set_scale(L->objs[0], 1.0f);
                L->objs[1] = ending_chr_tombi_create(ending, x - 100.0f, y + 400.0f, z + 100.0f);
                ending_chr_tombi_set_frames(L->objs[1], OPENING_FRAMES(300.0f));
                ending_chr_tombi_move_to(L->objs[1], x - 100.0f, y + 400.0f, z - 100.0f);

                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
                dralig_set_color(L->light, 255, 255, 255);
                dralig_set_ambient(L->light, 0x80, 0x40, 0x40);

                dracam_set_view(L->camera, 0x12C0);
                dracam_set_ipos(L->camera, x - 100.0f, y + 400.0f, z);
                dracam_set_pos(L->camera, x - 200.0f, y + 50.0f, z);
                SdSet(0x2AB);
            }

            if (L->timer > OPENING_FRAMES(120) && L->timer < OPENING_FRAMES(600)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(200.0f));
                dracam_move_ipos(L->camera, x, y + 105.0f, z);
            }

            if (L->timer == OPENING_FRAMES(720)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(740)) {
                L->timer = 0;
                L->state = 10;
            }
            break;

        case 10:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);

                if (L->objs[1] != NULL) {
                    tsk_kill_with_children(L->objs[1]);
                    L->objs[1] = NULL;
                }

                ending_objs_impact_set_pos(L->objs[0], 0.0f, 0.0f, 0.0f);
                ending_objs_impact_face(L->objs[0], 0.0f, 100.0f);

                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                opening_chr_pl_set_pos(L->player, 0.0f, 0.0f, 20.0f);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_pos(L->ebisumaru, -20.0f, 0.0f, 30.0f);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_face(L->ebisumaru, x - 10.0f, z + 20.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_pos(L->yae, -20.0f, 0.0f, 50.0f);
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_yae_face(L->yae, x - 10.0f, z + 20.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_pos(L->sasuke, 20.0f, 0.0f, 40.0f);
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_sas_face(L->sasuke, x - 10.0f, z + 20.0f);
                dracam_set_view(L->camera, 0xC80);
                dracam_set_ipos(L->camera, x, y, z);
                dracam_set_pos(L->camera, x + 20.0f, y + 80.0f, z + 80.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                scTalkStart(SC_EDING_762);
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(280)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(270)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(570)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(610)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(850)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(910)) {
                dracam_set_shake(L->camera, 3, -0.1f, 0.2f, 0.3f);
                SdSet(0x252);
#ifndef USA_0
            } else if (L->timer == OPENING_FRAMES(1030)) {
#else
            } else if (L->timer == OPENING_FRAMES(1006)) {
#endif

                if (L->objs[0] != NULL) {
                    tsk_kill_with_children(L->objs[0]);
                    L->objs[0] = NULL;
                }

                ending_chr_ebi_hide(L->ebisumaru);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                ending_chr_sas_get_pos(L->sasuke, &x2, &y2, &z2);
                x = (x + x2) / 2;
                z = (z + z2) / 2;
                dracam_set_view(L->camera, 0x500);
                dracam_set_ipos(L->camera, x, y + 10.0f, z);
                dracam_set_pos(L->camera, x - 100.0f, y + 10.0f, z - 20.0f);
                dracam_set_shake(L->camera, 2, 0.0f, 0.4f, 0.0f);
                ending_chr_sas_face(L->sasuke, x + 10.0f, z);
#ifndef USA_0
            } else if (L->timer == OPENING_FRAMES(1090)) {
#else
            } else if (L->timer == OPENING_FRAMES(1066)) {
#endif
                pl_act_set(g_pl_1, PL_STATE_LOOK_BEHIND);
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_LOOK_BEHIND, 4.0f);
#ifndef USA_0
            } else if (L->timer == OPENING_FRAMES(1210)) {
#else
            } else if (L->timer == OPENING_FRAMES(1186)) {
#endif

                if (L->ground != NULL) {
                    tsk_kill_with_children(L->ground);
                    L->ground = NULL;
                }

                L->timer = 0;
                L->state = 11;
            }
            break;

        case 11:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);

                if (L->backdrop == NULL) {
                    L->backdrop = spback_create(ending, 0.0f, 0.0f, SPBACK_SUNSET);
                }

                L->ground = ending_chr_mountains_create(ending, 0.0f, 0.0f, 0.0f);
                L->objs[0] = ending_chr_kyushu_create(ending, 0.0f, 300.0f, -100.0f);
                ending_chr_kyushu_set_frames(L->objs[0], OPENING_FRAMES(900.0f));
                ending_chr_kyushu_move_to(L->objs[0], 0.0f, 0.0f, -100.0f);
                L->objs[1] = ending_chr_fence_create(ending, 0.0f, 50.0f, 200.0f);

                dracam_set_view(L->camera, 0xDC0);
                dracam_set_ipos(L->camera, 0.0f, 140.0f, 0.0f);
                dracam_set_pos(L->camera, 0.0f, 100.0f, 320.0f);
                dracam_set_shake(L->camera, 2, 0.0f, 1.0f, 0.0f);

                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);
                opening_chr_pl_set_pos(L->player, -8.0f, 50.0f, 300.0f);
                opening_chr_pl_face(L->player, 0.0f, -100.0f);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_show(L->ebisumaru);
                ending_chr_ebi_set_pos(L->ebisumaru, 8.0f, 50.0f, 300.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -100.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_sas_set_pos(L->sasuke, -24.0f, 50.0f, 300.0f);
                ending_chr_sas_face(L->sasuke, 0.0f, -100.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_yae_set_pos(L->yae, 24.0f, 50.0f, 300.0f);
                ending_chr_yae_face(L->yae, 0.0f, -100.0f);
                scTalkStart(SC_EDING_763);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_TALK, 4.0f);
                SdSet(0x110);
            } else if (L->timer == OPENING_FRAMES(360)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 4.0f);
            }

            if (L->timer == OPENING_FRAMES(360)) {
                L->timer = 0;
                L->state = 12;
            }
            break;

        case 12:
            if (L->timer == 1) {
                dracam_set_steps(L->camera, OPENING_FRAMES(240.0f));
                dracam_move_pos(L->camera, 0.0f, 55.0f, 380.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(240)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 4.0f);
                dracam_set_shake(L->camera, 2, 0.0f, 0.5f, 0.0f);
            } else if (L->timer == OPENING_FRAMES(360)) {
                dracam_set_shake(L->camera, 0, 0.0f, 0.0f, 0.0f);
                SdSet(0x110 | SD_SE_FADE_OUT);
                L->timer = 0;
                L->state = 13;
            }
            break;

        case 13:
            if (L->timer == 1) {
                ending_chr_yae_set_frames(L->yae, OPENING_FRAMES(40.0f));
                ending_chr_yae_turn_to(L->yae, -100.0f, 250.0f);
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(20)) {
                scTalkStart(SC_EDING_764);
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(40)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                opening_chr_pl_turn_to(L->player, 100.0f, 250.0f);
                ending_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(60.0f));
                ending_chr_ebi_turn_to(L->ebisumaru, 100.0f, 250.0f);
                ending_chr_sas_set_frames(L->sasuke, OPENING_FRAMES(35.0f));
                ending_chr_sas_turn_to(L->sasuke, 100.0f, 250.0f);
            } else if (L->timer == OPENING_FRAMES(350)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(450)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(460)) {
#ifdef EUROPE
                ending_chr_ebi_set_frames(L->ebisumaru, 60.0f);
#else
                ending_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(60.0f));
#endif
                ending_chr_ebi_turn_to(L->ebisumaru, -100.0f, 250.0f);
            } else if (L->timer == OPENING_FRAMES(470)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(570)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_TALK, 8.0f);
            } else if (L->timer == OPENING_FRAMES(610)) {
                opening_chr_pl_turn_to(L->player, -100.0f, 250.0f);
            } else if (L->timer == OPENING_FRAMES(840)) {
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(900)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(1000)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(1060)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(1160)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(1240)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                opening_chr_pl_turn_to(L->player, 0.0f, 400.0f);
                ending_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                ending_chr_ebi_turn_to(L->ebisumaru, 0.0f, 400.0f);
                ending_chr_sas_set_frames(L->sasuke, OPENING_FRAMES(60.0f));
                ending_chr_sas_turn_to(L->sasuke, 0.0f, 400.0f);
                ending_chr_yae_set_frames(L->yae, OPENING_FRAMES(60.0f));
                ending_chr_yae_turn_to(L->yae, 0.0f, 400.0f);
            } else if (L->timer == OPENING_FRAMES(1300)) {
                for (i = 0; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                if (L->ground != NULL) {
                    tsk_kill_with_children(L->ground);
                    L->ground = NULL;
                }

                if (L->sasuke != NULL) {
                    tsk_kill_with_children(L->sasuke);
                    L->sasuke = NULL;
                }

                if (L->yae != NULL) {
                    tsk_kill_with_children(L->yae);
                    L->yae = NULL;
                }

                L->timer = 0;
                L->state = 14;
            }
            break;

        case 14:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);

                if (L->backdrop == NULL) {
                    L->backdrop = spback_create(ending, 0.0f, 0.0f, SPBACK_SUNSET);
                }

                L->ground = ending_chr_town_create(ending, 0.0f, 0.0f, 0.0f);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, 58.0f, 8.0f, 36.0f);
                dracam_set_pos(L->camera, 6.0f, 10.0f, -116.0f);
                dralig_set_dir(L->light, -100.0f, 50.0f, -20.0f);

                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                opening_chr_pl_set_pos(L->player, 64.0f, 0.0f, 36.0f);
                opening_chr_pl_face(L->player, 0.0f, -200.0f);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_show(L->ebisumaru);
                ending_chr_ebi_set_pos(L->ebisumaru, 44.0f, 0.0f, 46.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -150.0f);

                pl_act_set(g_pl_1, PL_STATE_DEMO_RUN_SLOW);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(200.0f));
                opening_chr_pl_walk_to(L->player, 0.0f, -200.0f);

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_RUN, 0.0f);
                ending_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(300.0f));
                ending_chr_ebi_walk_to(L->ebisumaru, 0.0f, -150.0f);
            } else if (L->timer == OPENING_FRAMES(40)) {
                SdSet(0x22F);
                pl_act_set(g_pl_1, PL_STATE_DEMO_STOP_SLOW);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(320.0f));
                opening_chr_pl_walk_to(L->player, 0.0f, -200.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_STOP, 4.0f);
                ending_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(480.0f));
                ending_chr_ebi_walk_to(L->ebisumaru, 0.0f, -150.0f);
                opening_chr_pl_stop(L->player);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 8.0f, 0);
                scTalkStart(SC_EDING_765);
            } else if (L->timer == OPENING_FRAMES(80)) {
                ending_chr_ebi_stop(L->ebisumaru);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 8.0f);
#ifndef USA_0
            } else if (L->timer == OPENING_FRAMES(300)) {
#else
            } else if (L->timer == OPENING_FRAMES(180)) {
#endif

                for (i = 0; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->timer = 0;
                L->state = 15;
            }

            if (L->timer >= 0 && L->timer <= OPENING_FRAMES(40)
                && L->timer % OPENING_FRAMES(14) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x217, dracam_get_cam(L->camera), x, y, z, 10000.0f);
            }

            if (L->timer >= 0 && L->timer <= OPENING_FRAMES(60)
                && L->timer % OPENING_FRAMES(14) == 0) {
                ending_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x219, dracam_get_cam(L->camera), x, y, z, 10000.0f);
            }
            break;

        case 15:
            if (L->timer == 1) {
                opening_chr_pl_set_pos(L->player, 12.0f, 0.0f, 100.0f);
                opening_chr_pl_face(L->player, 0.0f, -200.0f);
                ending_chr_ebi_set_pos(L->ebisumaru, -12.0f, 0.0f, 100.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -200.0f);
                L->objs[0] = ending_chr_crowd_create(ending, 0.0f, 0.0f, -1000.0f);
                ending_chr_crowd_set_frames(L->objs[0], OPENING_FRAMES(360.0f));
                ending_chr_crowd_move_to(L->objs[0], 0.0f, 0.0f, -600.0f);

                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
                dracam_set_view(L->camera, 0xF00);
                dracam_set_ipos(L->camera, 0.0f, 8.0f, -200.0f);
                dracam_set_pos(L->camera, 0.0f, 16.0f, 130.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(60.0f));
                dracam_move_view(L->camera, 2560.0f);
                SdSet(0x16D);
            } else if (L->timer == OPENING_FRAMES(120)) {
                scTalkStart(SC_EDING_766);
            } else if (L->timer == OPENING_FRAMES(360)) {
                for (i = 0; i < 6; i++) {
                    if (L->objs[i] != NULL) {
                        tsk_kill_with_children(L->objs[i]);
                        L->objs[i] = NULL;
                    }
                }

                L->timer = 0;
                L->state = 16;
            }
            break;

        case 16:
            if (L->timer == 1) {
                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);
                opening_chr_pl_set_pos(L->player, 0.0f, 0.0f, 52.0f);
                opening_chr_pl_face(L->player, 0.0f, -200.0f);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_show(L->ebisumaru);
                ending_chr_ebi_set_pos(L->ebisumaru, -16.0f, 0.0f, 50.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -200.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_sas_set_pos(L->sasuke, 16.0f, 0.0f, 48.0f);
                ending_chr_sas_face(L->sasuke, 0.0f, -200.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_yae_set_pos(L->yae, -32.0f, 0.0f, 52.0f);
                ending_chr_yae_face(L->yae, 0.0f, -200.0f);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, -10.0f, 10.0f, 50.0f);
                dracam_set_pos(L->camera, -100.0f, 60.0f, -100.0f);
                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                scTalkStart(SC_EDING_767);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(360)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(420)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(780)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(850)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_TALK, 4.0f);
            } else if (L->timer == OPENING_FRAMES(1050)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 4.0f);
            } else if (L->timer == OPENING_FRAMES(1080)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_SLOWLY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(1320)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(1430)) {
                L->timer = 0;
                L->state = 17;
            }
            break;

        case 17:
            if (L->timer == 1) {
                dracam_set_view(L->camera, 0x780);
                dracam_set_ipos(L->camera, 0.0f, 14.0f, 60.0f);
                dracam_set_pos(L->camera, -52.0f, 4.0f, -12.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_PROUDLY, 8.0f, 0);
                scTalkStart(SC_EDING_768);
            } else if (L->timer == OPENING_FRAMES(180)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_LAUGH, 8.0f);
#ifndef USA_0
            } else if (L->timer == OPENING_FRAMES(660)) {
#else
            } else if (L->timer == OPENING_FRAMES(630)) {
#endif
                opening_chr_pl_hide(L->player);

                if (L->player != NULL) {
                    tsk_kill_with_children(L->player);
                    L->player = NULL;
                }

                if (L->yae != NULL) {
                    tsk_kill_with_children(L->yae);
                    L->yae = NULL;
                }

                if (L->ebisumaru != NULL) {
                    tsk_kill_with_children(L->ebisumaru);
                    L->ebisumaru = NULL;
                }

                if (L->sasuke != NULL) {
                    tsk_kill_with_children(L->sasuke);
                    L->sasuke = NULL;
                }

                L->timer = 0;
                L->state = 18;
            }
            break;

        case 18:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);

                if (L->backdrop == NULL) {
                    L->backdrop = spback_create(ending, 0.0f, 0.0f, SPBACK_SUNSET);
                }
                if (L->ground == NULL) {
                    L->ground = ending_chr_town_create(ending, 0.0f, 0.0f, 0.0f);
                }

                L->objs[0] = ending_chr_fan_girls_create(ending, 0.0f, 0.0f, -800.0f);
                if (L->objs[0] != NULL) {
                    ending_chr_fan_girls_set_frames(L->objs[0], OPENING_FRAMES(240.0f));
                    ending_chr_fan_girls_move_to(L->objs[0], 0.0f, 0.0f, -400.0f);
                }

                dracam_set_view(L->camera, 0xF00);
                dracam_set_ipos(L->camera, 0.0f, 8.0f, -400.0f);
                dracam_set_pos(L->camera, 0.0f, 16.0f, -200.0f);
                SdSet(0x16E);
            } else if (L->timer == OPENING_FRAMES(230)) {
                if (L->objs[0] != NULL) {
                    tsk_kill_with_children(L->objs[0]);
                    L->objs[0] = NULL;
                }

                L->timer = 0;
                L->state = 19;
            }
            break;

        case 19:
            if (L->timer == 1) {
                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);
                opening_chr_pl_set_pos(L->player, 0.0f, 0.0f, 52.0f);
                opening_chr_pl_face(L->player, 0.0f, -200.0f);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_show(L->ebisumaru);
                ending_chr_ebi_set_pos(L->ebisumaru, -16.0f, 0.0f, 50.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -200.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_sas_set_pos(L->sasuke, 16.0f, 0.0f, 48.0f);
                ending_chr_sas_face(L->sasuke, 0.0f, -200.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_LOOK_BEHIND, 0.0f);
                ending_chr_yae_set_pos(L->yae, 10.0f, 0.0f, -50.0f);
                ending_chr_yae_face(L->yae, -100.0f, -200.0f);

                dracam_set_view(L->camera, 0x500);
                dracam_set_ipos(L->camera, 10.0f, 10.0f, -50.0f);
                dracam_set_pos(L->camera, -50.0f, 8.0f, -120.0f);

                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
                scTalkStart(SC_EDING_769);
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_PROUDLY, 0.0f, 0);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_LAUGH, 0.0f);
            } else if (L->timer == OPENING_FRAMES(160)) {
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_TURN_BACK, 0.0f);
#ifdef EUROPE
            } else if (L->timer == 180) {
#else
            } else if (L->timer == OPENING_FRAMES(180)) {
#endif
                dracam_set_steps(L->camera, OPENING_FRAMES(60.0f));
                dracam_move_ipos(L->camera, -1.0f, 10.0f, -56.0f);
                dracam_move_pos(L->camera, -8.0f, 8.0f, -172.0f);
            } else if (L->timer == OPENING_FRAMES(300)) {
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_LAUGH_ONCE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(360)) {
                opening_chr_pl_hold_time(L->player);
            } else if (L->timer == OPENING_FRAMES(460)) {
                SdSet(0x1D);
            } else if (L->timer == OPENING_FRAMES(480)) {
                opening_chr_pl_hide(L->player);

                if (L->player != NULL) {
                    tsk_kill_with_children(L->player);
                    L->player = NULL;
                }

                if (L->yae != NULL) {
                    tsk_kill_with_children(L->yae);
                    L->yae = NULL;
                }

                if (L->ebisumaru != NULL) {
                    tsk_kill_with_children(L->ebisumaru);
                    L->ebisumaru = NULL;
                }

                if (L->sasuke != NULL) {
                    tsk_kill_with_children(L->sasuke);
                    L->sasuke = NULL;
                }

                scenario_set_wait_frames(0);
                L->timer = 0;
                L->state = 20;
            }
            break;

        case 20:
            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);

                if (L->backdrop == NULL) {
                    L->backdrop = spback_create(ending, 0.0f, 0.0f, SPBACK_SUNSET);
                }
                if (L->ground == NULL) {
                    L->ground = ending_chr_town_create(ending, 0.0f, 0.0f, 0.0f);
                }

                L->objs[0] = ending_chr_fan_girls_create(ending, 0.0f, 0.0f, -400.0f);
                if (L->objs[0] != NULL) {
                    ending_chr_fan_girls_set_frames(L->objs[0], OPENING_FRAMES(960.0f));
                    ending_chr_fan_girls_move_to(L->objs[0], 0.0f, 0.0f, 0.0f);
                }

                dracam_set_view(L->camera, 0x500);
                dracam_set_ipos(L->camera, 0.0f, 18.0f, -400.0f);
                dracam_set_pos(L->camera, 0.0f, 16.0f, -200.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(960.0f));
                dracam_move_ipos(L->camera, 0.0f, 18.0f, 0.0f);
                dracam_move_pos(L->camera, 0.0f, 16.0f, 200.0f);
                SdSet(0x16F);
            } else if (L->timer == OPENING_FRAMES(60)) {
                scTalkStart(SC_EDING_770);
            } else if (L->timer == OPENING_FRAMES(880)) {
                L->timer = 0;
                L->state = 21;
            }
            break;

        case 21:
            if (L->timer == 1) {
                if (L->objs[0] != NULL) {
                    tsk_kill_with_children(L->objs[0]);
                    L->objs[0] = NULL;
                }

                if (L->player == NULL) {
                    L->player = opening_chr_pl_create(ending, 0.0f, 0.0f, 0.0f);
                }

                opening_chr_pl_show(L->player);
                pl_act_set(g_pl_1, PL_STATE_DEMO_IDLE);
                opening_chr_pl_set_pos(L->player, 0.0f, 0.0f, 52.0f);
                opening_chr_pl_face(L->player, 0.0f, -200.0f);

                if (L->ebisumaru == NULL) {
                    L->ebisumaru = ending_chr_ebi_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_ebi_show(L->ebisumaru);
                ending_chr_ebi_set_pos(L->ebisumaru, -14.0f, 0.0f, 50.0f);
                ending_chr_ebi_face(L->ebisumaru, 0.0f, -200.0f);

                if (L->sasuke == NULL) {
                    L->sasuke = ending_chr_sas_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_sas_set_pos(L->sasuke, 14.0f, 0.0f, 48.0f);
                ending_chr_sas_face(L->sasuke, 0.0f, -200.0f);

                if (L->yae == NULL) {
                    L->yae = ending_chr_yae_create(ending, 0.0f, 0.0f, 0.0f);
                }

                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_IDLE, 0.0f);
                ending_chr_yae_set_pos(L->yae, 28.0f, 0.0f, 46.0f);
                ending_chr_yae_face(L->yae, 0.0f, -200.0f);

                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
                dracam_set_view(L->camera, 0x640);
                dracam_set_ipos(L->camera, 8.0f, 8.0f, 0.0f);
                dracam_set_pos(L->camera, 8.0f, 8.0f, -132.0f);

                pl_act_set(g_pl_1, PL_STATE_GASP);
                ending_chr_ebi_set_anim(L->ebisumaru, ENDING_ANIM_GASP, 4.0f);
                ending_chr_sas_set_anim(L->sasuke, ENDING_ANIM_GASP, 4.0f);
                ending_chr_yae_set_anim(L->yae, ENDING_ANIM_GASP, 4.0f);
                scTalkStart(SC_EDING_771);
            } else if (L->timer == OPENING_FRAMES(40)) {
                SdSet(0x115);
                L->timer = 0;
                L->state = 22;
            }
            break;

        case 22:
            if (L->timer > 0 && L->timer < OPENING_FRAMES(200)) {
                i = L->timer * 0x400 * 15 / OPENING_FRAMES(200);
                x = OPENING_FRAMES(200 - L->timer) / (float)OPENING_FRAMES(200);
                dracam_set_view(L->camera, (100.0f - trig_sin(i) * 20.0f * x * x) * 16.0f);
            } else if (L->timer > OPENING_FRAMES(200)) {
                L->timer = 0;
                L->state = 23;
            }
            break;

        case 23:
            if (L->timer == 1) {
                scTalkStart(SC_EDING_772);
                dracam_set_view(L->camera, 0xC80);
                dracam_set_ipos(L->camera, 152.0f, 160.0f, 354.0f);
                dracam_set_pos(L->camera, 36.0f, 8.0f, -132.0f);
            } else if (L->timer == OPENING_FRAMES(80)) {
                L->objs[0] =
                    ending_chr_straw_sandal_create(ending, 40.0f, 10.0f, -20.0f, 0.5f, 1.8f, -1.5f);
            } else if (L->timer == OPENING_FRAMES(110)) {
                scenario_set_wait_frames(0);
                ending_chr_straw_sandal_stop(L->objs[0]);
            } else if (L->timer == OPENING_FRAMES(180)) {
                SdSet(0x50);
                L->objs[1] = ending_objs_photo_create(ending, 255, 224, 160, 80, 48, 16);
                ending_objs_photo_set_frames(L->objs[1], OPENING_FRAMES(32.0f));
                ending_objs_photo_fade_to(L->objs[1], 255.0f);
            } else if (L->timer == OPENING_FRAMES(220)) {
                L->timer = 0;
                L->state = 24;
            }
            break;

        case 24:
            if (L->timer == OPENING_FRAMES(100)) {
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_set_frames(L->fade, OPENING_FRAMES(32.0f));
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(160)) {
                g_yamamoto_dispname_id = 0;

                switch (g_sys->stage_nai_no) {
                    default:
                    case 21:
                        g_yamamoto_dispname_id = 0;
                        break;
                    case 22:
                        g_yamamoto_dispname_id = -1;
                        break;
                    case 23:
                        g_yamamoto_dispname_id = -2;
                        break;
                    case 24:
                        g_yamamoto_dispname_id = -3;
                        break;
                    case 25:
                        g_yamamoto_dispname_id = -4;
                        break;
                    case 26:
                        g_yamamoto_dispname_id = -6;
                        break;
                    case 27:
                        g_yamamoto_dispname_id = -7;
                        break;
                    case 28:
                        g_yamamoto_dispname_id = -8;
                        break;
                    case 29:
                        g_yamamoto_dispname_id = -9;
                        break;
                    case 30:
                        g_yamamoto_dispname_id = -10;
                        break;
                    case 31:
                        g_yamamoto_dispname_id = -11;
                        break;
                    case 32:
                        g_yamamoto_dispname_id = -12;
                        break;
                }

                connect_magicfix();
            }
            break;
    }

    if (L->camera != NULL && g_cam_obj != NULL) {
        dracam_copy_cam(L->camera, (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
    }

    L->timer++;
}

void ending_delete(Task *task)
{
    tsk_kill_with_children(task);
}

Task *ending_create(Task *task)
{
    Task *ending = tsk_create_last_from(task, ending_main, 0);
    EndingSeqWork *L;
    AnimeCamera *key;

    if (ending == NULL) {
        PRINTF(("warning: not enough task work! \n"));
        return NULL;
    }

    PRINTF(("ending: in \n"));
    tsk_create_last(scenario_task_init, 0);
    g_sys->retraces_per_game_step = 1;
    opening_ldl_init();
    pl_change_init_memory();
    L = ENDING_SEQ_WORK(ending);
    L->light = dralig_create(ending, 0);
    dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
    dralig_set_color(L->light, 255, 255, 255);
    dralig_set_ambient(L->light, 0x60, 0x60, 0x60);

    L->camera = dracam_create(ending, 0);
    dracam_set_view(L->camera, 0x500);
    dracam_set_ipos(L->camera, 0.0f, 300.0f, 0.0f);
    dracam_set_pos(L->camera, 0.0f, 280.0f, 150.0f);
    key = dracam_get_cam(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 38;
    key->scissor2 = 320;
    key->scissor3 = 190;
    key->far = 4000.0f;

    L->fade = opening_fade_create(ending);
    opening_fade_set_color(L->fade, 255, 255, 255);
    opening_fade_set_frames(L->fade, 1.0f);
    opening_fade_to(L->fade, 255.0f);

    PRINTF(("ending: out \n"));
    return ending;
}
