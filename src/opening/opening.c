/*
 * Author: Masahiro Yamamoto
 */

#include "opening/opening.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "opening/ending.h"
#include "opening/geton.h"
#include "opening/opening_chr.h"
#include "opening/opening_indoors.h"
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
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_opening_castle_eye_points[4] = {
    { 0.0f, 250.0f, 150.0f },
    { -50.0f, 250.0f, 150.0f },
    { -80.0f, 250.0f, 100.0f },
    { -80.0f, 250.0f, 85.0f },
};

SplinePath g_opening_castle_eye_path = { 1, 2, 1.0f, g_opening_castle_eye_points };

Vec3f g_opening_battleship_eye_points[4] = {
    { 0.0f, 207.5884f, -970.811f },
    { 0.0f, 60.6491f, -396.724f },
    { 0.0f, 425.0582f, 708.385f },
    { 0.0f, 607.2626f, 886.6285f },
};

SplinePath g_opening_battleship_eye_path = { 1, 2, 1.0f, g_opening_battleship_eye_points };

Vec3f g_opening_western_castle_eye_points[4] = {
    { -50.0f, 250.0f, 150.0f },
    { -80.0f, 250.0f, 100.0f },
    { -100.0f, 250.0f, 50.0f },
    { -100.0f, 250.0f, 0.0f },
};

SplinePath g_opening_western_castle_eye_path = { 1, 2, 1.0f, g_opening_western_castle_eye_points };

unsigned short g_opening_vram_files[] = { FILE_SC_OPING_TLB, FILE_OPENING_EBISUMARU, FILE_KSMOKE, FILE_LBALL, 0 };

unsigned short g_opening_battleship_files[] = { FILE_SENKAN, FILE_OPENING_SIRO, 0 };

unsigned short g_opening_chr_files[] = { FILE_TOMBI, FILE_TOWNSFOLK_RED_WOMAN, FILE_TOWNSFOLK_OLD_MAN, FILE_TOWNSFOLK_BOY, FILE_TOWNSFOLK_BLUE_MAN, FILE_TOWNSFOLK_BROWN_MAN, FILE_DANGO_PLATE, FILE_DOOR_DOTYU_UNI_TEX, FILE_OOEDO_TOBIRA, FILE_EDO_TOBIRA, 0 };

unsigned short g_opening_battleship_interior_files[] = { FILE_OPENING_DANSHIN_RANKO, 0 };

unsigned short g_opening_battleship_interior_step_files[] = { FILE_OPENING_DANSHIN_RANKO, 0 };

unsigned short g_opening_castle_files[] = { FILE_OPENING_LORD_PRINCESS, FILE_362, 0 };

// <<<<< bss >>>>>
AnimeCam g_opening_cam;
int g_opening_stage_nai_no;
Gfx *g_opening_ldl;
Gfx *g_opening_ldl_bufs[2];
Gfx g_opening_ldl_buf_0[1000];
Gfx g_opening_ldl_buf_1[1000];
Gfx *g_opening_ldl_top;
// clang-format on

void opening_ldl_start(void)
{
    int size = (unsigned int)g_opening_ldl - (unsigned int)g_opening_ldl_top;

    if (size > sizeof(g_opening_ldl_buf_0)) {
        PRINTF(("Error: local display list buffer over! \n"));
        PRINTF(("  local display list size = %d \n", size));
    }

    g_opening_ldl_top = g_opening_ldl = g_opening_ldl_bufs[g_sys->cur_graphics_pool];
}

void opening_ldl_init(void)
{
    g_opening_ldl_bufs[0] = g_opening_ldl_buf_0;
    g_opening_ldl_bufs[1] = g_opening_ldl_buf_1;
    g_opening_ldl_top = g_opening_ldl = g_opening_ldl_bufs[g_sys->cur_graphics_pool];
}

void opening_fade_main(Task *fade, ObjSolid *obj)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    if (0.001 < L->alpha_speed) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = g_opening_ldl;
    g_opening_ldl = yamamoto_begin_fill(g_opening_ldl);

    if (1.0 <= L->alpha) {
        g_opening_ldl =
            yamamoto_fill_rect(g_opening_ldl, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }

    g_opening_ldl++;

    ANIME_WRITEBACK(obj->init_glist, g_opening_ldl);
}

void opening_fade_set_frames(Task *fade, float frames)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->frames = frames;
}

void opening_fade_set_alpha(Task *fade, float level)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->alpha = level;
}

void opening_fade_set_color(Task *fade, unsigned char r, unsigned char g, unsigned char b)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->b = b;
    L->g = g;
    L->r = r;
}

void opening_fade_to(Task *fade, float target)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->target_alpha = target;
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *opening_fade_create(Task *task)
{
    Task *fade = tsk_create_last_from(task, opening_fade_main, 0);
    OpeningFadeWork *L;

    if (fade == NULL) {
        return NULL;
    }

    L = OPENING_FADE_WORK(fade);
    yamamoto_alloc_solid_front(fade, 11);
    L->frames = OPENING_FRAMES(16.0f);
    L->alpha = 255.0f;

    return fade;
}

void opening_scissor_main(Task *scissor, ObjSolid *obj)
{
    OpeningScissorWork *L = OPENING_SCISSOR_WORK(scissor);
    Gwords *gfx = L->gfx;

    obj->init_glist = (Gfx *)((unsigned int)L->gfx | ANIME_GLIST_COPY);
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, L->x, L->y, L->x + L->width - 1, L->y + L->height - 1);
    gSPEndDisplayList(gfx++);
}

Task *opening_scissor_create(Task *task, int x, int y, int width, int height, int draw_list)
{
    Task *scissor = tsk_create_last_from(task, opening_scissor_main, 0);
    OpeningScissorWork *L;

    if (scissor == NULL) {
        return NULL;
    }

    L = OPENING_SCISSOR_WORK(scissor);
    yamamoto_alloc_solid_front(scissor, draw_list);
    L->x = x;
    L->y = y;
    L->width = width;
    L->height = height;

    return scissor;
}

void opening_hide_stage_add(void)
{
    ObjSolid *model = g_sys->stage_add_solid;

    model->hidden = 1;
}

void opening_hide_stage(void)
{
    ObjSolid *model = g_sys->stage_solid;
    ObjSolid *next = (ObjSolid *)model->header.next;

    model->hidden = 1;

    if (next != NULL) {
        next->hidden = 1;
    }
}

void opening_hide_skybox(void)
{
    if (g_sys->skybox_mgr_task != NULL) {
        Task *task = g_sys->skybox_mgr_task;

        task->obj_head->kind |= 0x80;
    }
}

void opening_show_skybox(void)
{
    if (g_sys->skybox_mgr_task != NULL) {
        Task *task = g_sys->skybox_mgr_task;

        task->obj_head->kind &= 0x7F;
    }
}

void opening_show_stage(void)
{
    ObjSolid *model = g_sys->stage_solid;
    ObjSolid *next = (ObjSolid *)model->header.next;

    model->hidden = 0;

    if (next != NULL) {
        next->hidden = 0;
    }
}

void opening_load_vram(void)
{
    PRINTF(("opening: vram の展開 \n"));
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    SdSet2(SD_ALL_OFF);
    wave_uty_load_list(g_opening_vram_files);
}

void opening_load_battleship(void)
{
    wave_uty_load_list(g_opening_battleship_files);
}

void opening_clear_battleship(void)
{
    wave_uty_clear_file(FILE_SENKAN);
}

void opening_load_chr(void)
{
    PRINTF(("opening: ゴエモン \n"));
    PRINTF(("opening: えびす丸 \n"));
    PRINTF(("opening: 鳶 \n"));
    PRINTF(("opening: 町人 \n"));
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    SdSet2(SD_ALL_OFF);
    wave_uty_load_list(g_opening_chr_files);
}

void opening_clear_tombi(void)
{
    wave_uty_clear_file(FILE_TOMBI);
}

void opening_load_battleship_interior(void)
{
    PRINTF(("桃戦艦内部: 分割転送 \n"));
    wave_uty_load_list(g_opening_battleship_interior_files);
}

int opening_load_battleship_interior_step(void)
{
    PRINTF(("桃戦艦内部:\n"));
    return wave_uty_load_step(g_opening_battleship_interior_step_files);
}

void opening_clear_battleship_interior(void)
{
    wave_uty_clear_file(FILE_OPENING_DANSHIN_RANKO);
}

void opening_load_castle(void)
{
    PRINTF(("爆破光１: \n"));
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    wave_uty_load_list(g_opening_castle_files);
}

void opening_clear_castle(void)
{
    wave_uty_clear_file(FILE_OPENING_LORD_PRINCESS);
}

void opening_main(Task *opening, ObjSolid *obj)
{
    OpeningSeqWork *L = OPENING_SEQ_WORK(opening);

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
            if (L->timer >= 3) {
                L->timer = 0;
                L->state = 1;
            }
            break;

        case 1:
            stage_setup_load_stage_pl(opening, 0x15F);
            L->state = 2;
            break;

        case 2:
            opening_fade_to(L->fade, 0.0f);
            stage_setup_place_pl();
            g_sys->skybox_fallback_view = dracam_get_cam(L->camera);
            g_cam_obj->hidden = 1;

            opening_load_vram();
            opening_load_battleship();
            opening_load_chr();

            L->player = opening_chr_pl_create(opening, 90.0f, 0.0f, -80.0f);
            L->ebisumaru = opening_chr_ebi_create(opening, 90.0f, 0.0f, -90.0f);
            L->timer = 0;
            L->state = 3;

            switch (g_opening_stage_nai_no) {
                case 1:
                    L->timer = OPENING_FRAMES(449);
                    L->state = 10;
                    break;

                case 2:
                    opening_clear_tombi();
                    L->state = 17;
                    break;

                case 3:
                    opening_clear_battleship();
                    L->state = 19;
                    break;

                case 4:
                    L->state = 22;
                    break;

                case 5:
                    L->state = 25;
                    break;

                case 6:
                    opening_clear_battleship();
                    opening_load_battleship();
                    L->state = 30;
                    break;
            }
            break;

        case 3:
            if (L->timer == 1) {
                SdSet(0x126);
            } else if (L->timer == OPENING_FRAMES(120)) {
                L->tombi = opening_chr_tombi_create(opening, 20.0f, 300.0f, -400.0f);
            } else if (L->timer > OPENING_FRAMES(210)) {
                L->timer = 0;
                L->state = 4;
            }
            break;

        case 4:
            dracam_set_steps(L->camera, OPENING_FRAMES(80.0f));
            dracam_move_view(L->camera, 3200.0f);
            opening_chr_tombi_get_pos(L->tombi, &x, &y, &z);
            dracam_move_ipos(L->camera, x, y, z);
            dracam_move_pos(L->camera, 20.0f, 150.0f, -200.0f);

            if (L->timer == OPENING_FRAMES(74)) {
                SdSet(0x255);
            }

            if (L->timer > OPENING_FRAMES(360)) {
                L->timer = 0;
                L->state = 5;
            }
            break;

        case 5:
            dracam_set_steps(L->camera, OPENING_FRAMES(160.0f));
            dracam_move_ipos(L->camera, 20.0f, 300 - L->timer / 2, -400.0f);
            dracam_set_steps(L->camera, OPENING_FRAMES(80.0f));
            dracam_move_view(L->camera, 5120.0f);
            dracam_move_pos(L->camera, 20.0f, 100.0f, -200.0f);

            if (L->timer == OPENING_FRAMES(110)) {
                SdSet(0x44);
            }

            if (L->timer > OPENING_FRAMES(330)) {
                L->timer = 0;
                L->state = 6;
                dracam_set_steps(L->camera, OPENING_FRAMES(40.0f));
                dracam_move_view(L->camera, 2560.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(240.0f));
                dracam_move_ipos(L->camera, 20.0f, 20.0f, -400.0f);
                dracam_move_pos(L->camera, 20.0f, 20.0f, -100.0f);
                dracam_copy_cam(L->camera, &g_opening_cam);
                g_sys->skybox_fallback_view = &g_opening_cam;
            }
            break;

        case 6:
            g_opening_cam.at.y -= 0.8;

            if (L->timer == OPENING_FRAMES(120)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(240.0f));
                dracam_move_ipos(L->camera, 20.0f, 20.0f, -400.0f);
                dracam_move_pos(L->camera, 20.0f, 20.0f, -100.0f);

                tsk_kill_with_children(L->tombi);
                L->tombi = NULL;
                L->characters[0] = opening_chr_blue_man_create(opening, 37.0f, 0.0f, -295.0f);
                L->characters[1] = opening_chr_old_man_create(opening, -4.0f, 0.0f, -197.0f);
                L->characters[2] = opening_chr_red_woman_create(opening, -2.0f, 0.0f, -147.0f);
                L->characters[3] = opening_chr_boy_create(opening, 60.0f, 0.0f, 0.0f);
            } else if (L->timer > OPENING_FRAMES(300)) {
                L->timer = 0;
                L->state = 7;
            }
            break;

        case 7:
            g_opening_cam.at.y -= 0.8;
            dracam_set_steps(L->camera, OPENING_FRAMES(240.0f));
            dracam_move_ipos(L->camera, 20.0f, 12.0f, 0.0f);
            dracam_move_pos(L->camera, 20.0f, 5.0f, 80.0f);

            if (L->timer > OPENING_FRAMES(360)) {
                L->timer = 0;
                L->state = 8;
            }
            break;

        case 8:
            dracam_move_ipos(L->camera, 20.0f, 12.0f, 0.0f);
            dracam_move_pos(L->camera, 30.0f, 5.0f, 80.0f);

            if (L->timer > OPENING_FRAMES(80)) {
                L->timer = 0;
                L->state = 9;
                dracam_set_steps(L->camera, OPENING_FRAMES(160.0f));
                dracam_move_ipos(L->camera, 20.0f, 12.0f, 0.0f);
                dracam_move_pos(L->camera, 20.0f, 5.0f, 80.0f);
            }
            break;

        case 9:
            if (L->timer > OPENING_FRAMES(300)) {
                L->timer = 0;
                L->state = 10;
            }
            break;

        case 10:
            if (L->timer == 1) {
                L->effects[0] = opening_chr_dango_plate_create(opening, 0, 90.0f, 20.0f, -90.0f,
                                                               -1.8f, 0.5f, 0.0f);
                scTalkStart(SC_OPING_650);
            } else if (L->timer == OPENING_FRAMES(20)) {
                L->effects[1] = opening_chr_dango_plate_create(opening, 1, 90.0f, 20.0f, -85.0f,
                                                               -2.8f, 0.6f, 0.0f);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_red_woman_turn_to(L->characters[2], x, z);
            } else if (L->timer == OPENING_FRAMES(30)) {
                SdSetPosVol(0x26E, 0x50, 0xA0);
            } else if (L->timer == OPENING_FRAMES(40)) {
                L->effects[2] = opening_chr_dango_plate_create(opening, 2, 90.0f, 20.0f, -85.0f,
                                                               -1.3f, 0.4f, 0.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(80.0f));
                dracam_move_view(L->camera, 2560.0f);
                dracam_move_ipos(L->camera, 40.0f, 12.0f, 0.0f);
                dracam_move_pos(L->camera, 20.0f, 5.0f, 80.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_RUN, 0.0f, 0);
                opening_chr_pl_walk_to(L->player, 30.0f, -80.0f);
            } else if (L->timer == OPENING_FRAMES(80)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_STOP, 0.0f, 1);
                opening_chr_pl_walk_to(L->player, 30.0f, -80.0f);
                SdSet(0x22F);
            } else if (L->timer == OPENING_FRAMES(100)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(100.0f));
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_RUN, 0.0f, 0);
                opening_chr_pl_walk_to(L->player, 10.0f, 60.0f);
            } else if (L->timer == OPENING_FRAMES(70)) {
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_THROWN_OUT, 0.0f);
                opening_chr_ebi_walk_to(L->ebisumaru, 40.0f, -90.0f);
            } else if (L->timer == OPENING_FRAMES(110)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_GET_UP, 0.0f);
            } else if (L->timer == OPENING_FRAMES(195)) {
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(100.0f));
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_RUN, 4.0f);
                opening_chr_ebi_walk_to(L->ebisumaru, 0.0f, 60.0f);
                L->manager = opening_chr_manager_create(opening, 80.0f, 0.0f, -90.0f);
                opening_chr_manager_set_frames(L->manager, OPENING_FRAMES(80.0f));
                opening_chr_manager_set_anim(L->manager, OPENING_MANAGER_WALK);
                opening_chr_manager_walk_to(L->manager, 40.0f, -90.0f);
            } else if (L->timer == OPENING_FRAMES(275)) {
                opening_chr_manager_set_anim(L->manager, OPENING_MANAGER_SCOLD);
                opening_chr_manager_walk_to(L->manager, 35.0f, -75.0f);
                scTalkStart(SC_OPING_651);
            } else if (L->timer == OPENING_FRAMES(450)) {
                L->timer = 0;
                L->state = 11;
                scenario_set_wait_frames(0);

                for (i = 0; i < 4; i++) {
                    if (L->characters[i] != NULL) {
                        tsk_kill_with_children(L->characters[i]);
                        L->characters[i] = NULL;
                    }
                }

                for (i = 0; i < 3; i++) {
                    if (L->effects[i] != NULL) {
                        tsk_kill_with_children(L->effects[i]);
                        L->effects[i] = NULL;
                    }
                }

                if (L->manager != NULL) {
                    tsk_kill_with_children(L->manager);
                    L->manager = NULL;
                }

                L->manager = opening_objs_doors_create(opening);
                dracam_set_view(L->camera, 0x1400);
                dracam_set_pos(L->camera, -60.0f, 20.0f, -20.0f);
                dracam_set_ipos(L->camera, -40.0f, 15.0f, 30.0f);

                opening_chr_pl_set_pos(L->player, 40.0f, 0.0f, 20.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_RUN, 0.0f, 0);
                opening_chr_ebi_set_pos(L->ebisumaru, 80.0f, 0.0f, 40.0f);
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_RUN, 0.0f);
                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
                g_sys->skybox_fallback_view = dracam_get_cam(L->camera);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(300.0f));
                opening_chr_pl_walk_to(L->player, -270.0f, 20.0f);

                dracam_set_steps(L->camera, OPENING_FRAMES(300.0f));
                dracam_move_pos(L->camera, -300.0f, 20.0f, -20.0f);
                dracam_move_ipos(L->camera, -280.0f, 15.0f, 30.0f);
            }

            if (L->timer >= OPENING_FRAMES(100) && L->timer <= OPENING_FRAMES(200)
                && L->timer % OPENING_FRAMES(10) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                object = ksmoke_create(opening, x, y + 3.0f, z, 0.2f, 255, 255, 255, 255, 1);
                ksmoke_set_frames(object, OPENING_FRAMES(60.0f));
                ksmoke_scale_to(object, 0.0f);
                ksmoke_color_to(object, 0, 0, 0, 0);
            }

            if (L->timer >= OPENING_FRAMES(195) && L->timer <= OPENING_FRAMES(295)
                && L->timer % OPENING_FRAMES(10) == 0) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                object = ksmoke_create(opening, x, y + 3.0f, z, 0.2f, 255, 255, 255, 255, 1);
                ksmoke_set_frames(object, OPENING_FRAMES(60.0f));
                ksmoke_scale_to(object, 0.0f);
                ksmoke_color_to(object, 0, 0, 0, 0);
            }

            if (L->timer >= OPENING_FRAMES(100) && L->timer <= OPENING_FRAMES(200)
                && (L->timer - OPENING_FRAMES(100)) % OPENING_FRAMES(14) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x217, dracam_get_cam(L->camera), x, y, z, 2000.0f);
            }

            if (L->timer >= OPENING_FRAMES(195) && L->timer <= OPENING_FRAMES(295)
                && (L->timer - OPENING_FRAMES(195)) % OPENING_FRAMES(14) == 0) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x219, dracam_get_cam(L->camera), x, y, z, 2000.0f);
            }
            break;

        case 11:
            if (L->timer == OPENING_FRAMES(40)) {
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(300.0f));
                opening_chr_ebi_walk_to(L->ebisumaru, -280.0f, 40.0f);
            } else if (L->timer == OPENING_FRAMES(320)) {
                SdSet(0x127);
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                opening_chr_ebi_walk_to(L->ebisumaru, -280.0f, 40.0f);
            } else if (L->timer == OPENING_FRAMES(350)) {
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(20.0f));
                opening_chr_ebi_walk_to(L->ebisumaru, -280.0f, 40.0f);
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_STOP, 8.0f);
            } else if (L->timer == OPENING_FRAMES(280)) {
                SdSet(0x128);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                opening_chr_pl_walk_to(L->player, -270.0f, 20.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_STOP, 0.0f, 1);
            } else if (L->timer == OPENING_FRAMES(310)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(20.0f));
                opening_chr_pl_walk_to(L->player, -270.0f, 20.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_LOW_HEALTH_IDLE, 4.0f, 1);
            } else if (L->timer == OPENING_FRAMES(340)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_LOW_HEALTH_IDLE, 4.0f, 0);
            } else if (L->timer > OPENING_FRAMES(360)) {
                L->timer = 0;
                L->state = 12;
            }

            if (L->timer >= OPENING_FRAMES(260) && L->timer <= OPENING_FRAMES(300)
                && L->timer % OPENING_FRAMES(10) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                object = ksmoke_create(opening, x, y + 2.0f, z, 0.1f, 255, 255, 255, 255, 1);
                ksmoke_set_frames(object, OPENING_FRAMES(60.0f));
                ksmoke_scale_to(object, 0.0f);
                ksmoke_color_to(object, 0, 0, 0, 0);
            }

            if (L->timer >= OPENING_FRAMES(300) && L->timer <= OPENING_FRAMES(340)
                && L->timer % OPENING_FRAMES(10) == 0) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                object = ksmoke_create(opening, x, y + 2.0f, z, 0.1f, 255, 255, 255, 255, 1);
                ksmoke_set_frames(object, OPENING_FRAMES(60.0f));
                ksmoke_scale_to(object, 0.0f);
                ksmoke_color_to(object, 0, 0, 0, 0);
            }

            if (L->timer >= 0 && L->timer <= OPENING_FRAMES(300)
                && L->timer % OPENING_FRAMES(14) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x217, dracam_get_cam(L->camera), x, y, z, 2000.0f);
            }
            break;

        case 12:
            if (L->timer == OPENING_FRAMES(180)) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(20.0f));
                opening_chr_pl_turn_to(L->player, x, z);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 8.0f, 0);
                scTalkStart(SC_OPING_652);
            } else if (L->timer == OPENING_FRAMES(300)) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_IDLE, 8.0f);
                opening_chr_ebi_turn_to(L->ebisumaru, x, z);
            } else if (L->timer == OPENING_FRAMES(330)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_ANGRILY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(510)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 8.0f, 0);
            } else if (L->timer == OPENING_FRAMES(576)) {
                if (L->manager != NULL) {
                    tsk_kill_with_children(L->manager);
                    L->manager = NULL;
                }

                opening_clear_tombi();
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_ebi_get_pos(L->ebisumaru, &x2, &y2, &z2);
                x = (x + x2) / 2;
                z = (z + z2) / 2;
                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);

                dracam_set_view(L->camera, 0x780);
                dracam_set_ipos(L->camera, x, 15.0f, z);
                dracam_set_pos(L->camera, -200.0f, 10.0f, 0.0f);

                scTalkStart(SC_OPING_653);
                L->timer = 0;
                L->state = 13;
            }
            break;

        case 13:
            if (L->timer == OPENING_FRAMES(10)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_DANCE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(300)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_IDLE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(370)) {
                pl_act_set_hold(g_pl_1, PL_STATE_TALK_ANGRILY, 4.0f, 0);
            } else if (L->timer == OPENING_FRAMES(630)) {
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 8.0f, 0);
            } else if (L->timer == OPENING_FRAMES(650)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_DANCE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(910)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_IDLE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(1190)) {
                L->timer = 0;
                L->state = 14;
                SdSet(0x251);
            }
            break;

        case 14:
            opening_chr_pl_get_pos(L->player, &x, &y, &z);
            opening_chr_ebi_get_pos(L->ebisumaru, &x2, &y2, &z2);
            x = (x + x2) / 2;
            z = (z + z2) / 2;

            switch (L->timer & 7) {
                case 0:
                case 1:
                    dracam_set_ipos(L->camera, x, 14.7f, z);
                    dracam_set_pos(L->camera, -200.0f, 9.7f, 0.0f);
                    break;
                case 2:
                case 3:
                case 6:
                case 7:
                    dracam_set_ipos(L->camera, x, 15.0f, z);
                    dracam_set_pos(L->camera, -200.0f, 10.0f, 0.0f);
                    break;
                case 4:
                case 5:
                    dracam_set_ipos(L->camera, x, 15.3f, z);
                    dracam_set_pos(L->camera, -200.0f, 10.3f, 0.0f);
                    break;
            }

            if (L->timer == OPENING_FRAMES(260)) {
                SdSet(0x45);
            }

            if (L->timer == OPENING_FRAMES(30)) {
                pl_act_set_hold(g_pl_1, PL_STATE_LOOK_LEFT_SLOWLY, 4.0f, 1);
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_SHAKEN, 4.0f);
                scTalkStart(SC_OPING_654);
            } else if (L->timer == OPENING_FRAMES(210)) {
            } else if (L->timer == OPENING_FRAMES(380)) {
                L->timer = 0;
                L->state = 15;
                opening_chr_pl_set_pos(L->player, -270.0f, 0.0f, 10.0f);
                opening_chr_ebi_set_pos(L->ebisumaru, -280.0f, 0.0f, 50.0f);
                L->battleship = opening_objs_battleship_create(opening, 700.0f, 0.0f, 10.0f);
                opening_objs_battleship_set_frames(L->battleship, OPENING_FRAMES(500.0f));
                opening_objs_battleship_move_to(L->battleship, -300.0f, 300.0f, 10.0f);

                dracam_set_view(L->camera, 0x1400);
                dracam_set_ipos(L->camera, 700.0f, 100.0f, 30.0f);
                dracam_set_pos(L->camera, -320.0f, 10.0f, 30.0f);

                SdSet(0x110);
                SdSet(0x253);
            }
            break;

        case 15:
            SdSet(0x251 | SD_SE_FADE_OUT);
            opening_objs_battleship_get_pos(L->battleship, &x, &y, &z);
            dracam_set_steps(L->camera, OPENING_FRAMES(10.0f));

            if (y < 100.0) {
                y = 100.0f;
            }

            dracam_move_ipos(L->camera, x, y, z);

            if (L->timer == OPENING_FRAMES(234)) {
                SdSet(0x254);
            }

            if (L->timer == OPENING_FRAMES(60)) {
                dracam_set_steps(L->camera, OPENING_FRAMES(500.0f));
                dracam_move_pos(L->camera, -240.0f, 10.0f, 30.0f);
                dracam_move_view(L->camera, 1280.0f);
            } else if (L->timer == OPENING_FRAMES(500)) {
                opening_objs_battleship_move_to(L->battleship, -1000.0f, 0.0f, 10.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(500.0f));
                dracam_move_pos(L->camera, -160.0f, 10.0f, 30.0f);
                dracam_move_view(L->camera, 5120.0f);

                opening_chr_pl_set_frames(L->player, 1.0f);
                opening_chr_pl_turn_to(L->player, -500.0f, 30.0f);
                opening_chr_ebi_set_frames(L->ebisumaru, 1.0f);
                opening_chr_ebi_turn_to(L->ebisumaru, -500.0f, 30.0f);
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_LOOK_UP, 0.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_LOOK_UP, 0.0f, 0);
            } else if (L->timer == OPENING_FRAMES(1060)) {
                L->timer = 0;
                L->state = 16;
                opening_chr_pl_set_pos(L->player, -270.0f, 0.0f, 20.0f);
                opening_chr_ebi_set_pos(L->ebisumaru, -280.0f, 0.0f, 40.0f);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_ebi_get_pos(L->ebisumaru, &x2, &y2, &z2);

                x = (x + x2) / 2;
                z = (z + z2) / 2;
                dracam_set_view(L->camera, 0xC80);
                dracam_set_ipos(L->camera, x + 10.0f, y, z);
                dracam_set_pos(L->camera, -320.0f, 50.0f, 10.0f);

                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);
                SdSet(0x110 | SD_SE_FADE_OUT);
                scTalkStart(SC_OPING_655);
            }
            break;

        case 16:
            if (L->timer > OPENING_FRAMES(720)) {
                L->timer = 0;
                L->state = 17;
            }
            break;

        case 17:
            if (L->timer == 1) {
                if (L->battleship == NULL) {
                    L->battleship = opening_objs_battleship_create(opening, 0.0f, 0.0f, 0.0f);
                }

                opening_objs_battleship_set_pos(L->battleship, 80.0f, 300.0f, -650.0f, 0);
                opening_objs_battleship_set_scale(L->battleship, 0.6f);
                opening_objs_battleship_set_frames(L->battleship, OPENING_FRAMES(500.0f));
                opening_objs_battleship_move_to(L->battleship, 80.0f, 300.0f, -350.0f);

                SdSet(0x110);
                L->castle = opening_objs_castle_create(opening, 0.0f, 200.0f, 0.0f);
                opening_objs_castle_set_rot(L->castle, 768.0f);
                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);

                dracam_set_view(L->camera, 0xA00);
                dracam_set_ipos(L->camera, 80.0f, 330.0f, -200.0f);
                dracam_set_pos(L->camera, -50.0f, 250.0f, 150.0f);

                L->timer = 0;
                L->state = 18;
                dracam_set_steps(L->camera, OPENING_FRAMES(10.0f));
                dracam_move_pos_path(L->camera, 2, g_opening_castle_eye_points, 1.0f,
                                     OPENING_FRAMES(500));
            }
            break;

        case 18:
            if (L->timer == OPENING_FRAMES(484)) {
                opening_fade_to(L->fade, 255.0f);
                SdSet(0x110 | SD_SE_FADE_OUT);
            } else if (L->timer == OPENING_FRAMES(500)) {
                L->timer = 0;
                L->state = 19;
                tsk_kill_with_children(L->castle);
                L->castle = NULL;
                tsk_kill_with_children(L->battleship);
                L->battleship = NULL;
                opening_clear_battleship();
            }
            break;

        case 19:
            if (opening_load_battleship_interior_step()) {
                L->timer = 0;
                L->state = 20;
            }
            break;

        case 20:
#ifndef EUROPE
            if (L->timer == OPENING_FRAMES(137)) {
                dbprint();
            }
            if (L->timer == OPENING_FRAMES(167)) {
                dbprint();
            }
#endif

            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                opening_hide_stage();
                opening_hide_skybox();

                opening_chr_pl_hide(L->player);
                opening_chr_ebi_hide(L->ebisumaru);
                L->characters[0] =
                    opening_objs_monitor_create(opening, 0.0f, 10.0f, 0.0f, 0.0f, 100.0f);
                L->characters[1] = opening_indoors_baron_create(opening, 0.0f, 0.0f, 40.0f);
                opening_indoors_baron_set_anim(L->characters[1], OPENING_INDOORS_IDLE);
                opening_indoors_baron_set_frames(L->characters[1], 1.0f);
                opening_indoors_baron_turn_to(L->characters[1], 0.0f, 0.0f);

                dralig_set_dir(L->light, 0.0f, -100.0f, -200.0f);
                dralig_set_color(L->light, 0x80, 0x80, 0xFF);
                dralig_set_ambient(L->light, 0, 0, 0);

                dracam_set_view(L->camera, 0xA00);
                dracam_set_ipos(L->camera, 10.0f, 60.0f, 20.0f);
                dracam_set_pos(L->camera, -80.0f, 100.0f, 100.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(500.0f));
                dracam_move_ipos(L->camera, 10.0f, 10.0f, 20.0f);
                dracam_move_pos(L->camera, -80.0f, 50.0f, 100.0f);
            } else if (L->timer > OPENING_FRAMES(500)) {
                L->timer = 0;
                L->state = 21;
            }
            break;

        case 21:
            if (L->timer == OPENING_FRAMES(120)) {
                opening_indoors_baron_set_anim(L->characters[1], OPENING_BARON_REPORT);
                scTalkStart(SC_OPING_656);
            } else if (L->timer == OPENING_FRAMES(300)) {
                L->characters[2] = opening_indoors_dancin_create(opening, -15.0f, -5.0f, 90.0f);
                opening_indoors_dancin_face(L->characters[2], 0.0f, 0.0f);
                opening_indoors_dancin_set_anim(L->characters[2], OPENING_INDOORS_IDLE);
                L->characters[3] = opening_indoors_lily_create(opening, 10.0f, 5.0f, 100.0f);
                opening_indoors_lily_face(L->characters[3], -50.0f, 0.0f);
                opening_indoors_lily_set_anim(L->characters[3], OPENING_INDOORS_IDLE);

                dracam_set_view(L->camera, 0x780);
                dracam_set_ipos(L->camera, 0.0f, 35.0f, 100.0f);
                dracam_set_pos(L->camera, -40.0f, 20.0f, 50.0f);
                scTalkStart(SC_OPING_657);
            } else if (L->timer == OPENING_FRAMES(360)) {
                opening_indoors_dancin_set_anim(L->characters[2], OPENING_DANCIN_GESTURE);
            } else if (L->timer == OPENING_FRAMES(480)) {
                opening_indoors_lily_set_anim(L->characters[3], OPENING_LILY_LAUGH);
            } else if (L->timer == OPENING_FRAMES(460)) {
#ifdef EUROPE
            } else if (L->timer == OPENING_FRAMES(760)) {
#else
            } else if (L->timer == OPENING_FRAMES(764)) {
#endif
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(780)) {
                L->timer = 0;
                L->state = 22;
            }
            break;

        case 22:
            opening_fade_to(L->fade, 0.0f);
            opening_load_battleship();

            for (i = 0; i < 4; i++) {
                if (L->characters[i] != NULL) {
                    tsk_kill_with_children(L->characters[i]);
                    L->characters[i] = NULL;
                }
            }

            opening_hide_stage();
            opening_show_skybox();

            if (L->battleship == NULL) {
                L->battleship = opening_objs_battleship_create(opening, 0.0f, 0.0f, 0.0f);
            }

            opening_objs_battleship_set_pos(L->battleship, 0.0f, 0.0f, 0.0f, 0);
            opening_objs_battleship_set_scale(L->battleship, 2.0f);
            SdSet(0x111);
            SdSet(0x254);
            L->effects[0] =
                lball_create(opening, 0.0f, 127.0f, 120.0f, 2.0f, 255, 255, 255, 255, 0);

            dralig_set_dir(L->light, 0.0f, 0.0f, 100.0f);
            dralig_set_color(L->light, 255, 255, 255);
            dralig_set_ambient(L->light, 0x60, 0x60, 0x60);

            spline_get_pos(&point, &g_opening_battleship_eye_path, 0.0f);
            dracam_set_view(L->camera, 0xDC0);
            dracam_set_ipos(L->camera, 0.0f, 353.671 * 0.305, -1139.84 * 0.305);
            dracam_set_pos(L->camera, point.x * 0.305, point.y * 0.305, point.z * 0.305);

            L->timer = 0;
            L->state = 23;
            break;

        case 23:
            if (L->timer < OPENING_FRAMES(500)) {
                spline_get_pos(&point, &g_opening_battleship_eye_path, (float)L->timer / 600.0);
                dracam_set_steps(L->camera, OPENING_FRAMES(20.0f));
            } else {
                spline_get_pos(&point, &g_opening_battleship_eye_path, 1.0f);
                dracam_set_steps(L->camera, OPENING_FRAMES(160.0f));
            }

            dracam_move_pos(L->camera, point.x * 0.305, point.y * 0.305, point.z * 0.305);

            if (L->timer == OPENING_FRAMES(500)) {
                SdSet(0x129);
            }

            if (L->timer > OPENING_FRAMES(400) && L->timer % OPENING_FRAMES(20) == 0) {
                x = okutani_rand(80) - 40;
                y = okutani_rand(80) - 40;
                object = lball_create(L->effects[0], 0.0f + x, 127.0f + y, 150.0f, 1.0f, 0x80, 0xFF,
                                      0x80, 0x80, 0);
                lball_set_frames(object, OPENING_FRAMES(120.0f));
                lball_move_to(object, 0.0f, 127.0f, 120.0f);
                lball_color_to(object, 255, 255, 255, 255);
                lball_scale_to(object, 0.0f);
                object =
                    lball_create(L->effects[0], 0.0f, 127.0f, 120.0f, 12.0f, 255, 255, 255, 0, 0);
                lball_set_frames(object, OPENING_FRAMES(80.0f));
                lball_scale_to(object, 0.0f);
                lball_color_to(object, 255, 255, 255, 255);
            }

            if (L->timer == OPENING_FRAMES(600)) {
                L->timer = 0;
                L->state = 24;
            }
            break;

        case 24:
            if (L->timer % OPENING_FRAMES(10) == 0 && L->timer < OPENING_FRAMES(150)) {
                x = okutani_rand(80) - 40;
                y = okutani_rand(80) - 40;
                object = lball_create(L->effects[0], 0.0f + x, 127.0f + y, 150.0f, 1.0f, 0x80, 0xFF,
                                      0x80, 0x80, 0);
                lball_set_frames(object, OPENING_FRAMES(40.0f));
                lball_move_to(object, 0.0f, 127.0f, 120.0f);
                lball_color_to(object, 255, 255, 255, 255);
                lball_scale_to(object, 0.0f);
            }

            if (L->timer % OPENING_FRAMES(10) == 0 && L->timer < OPENING_FRAMES(180)) {
                object =
                    lball_create(L->effects[0], 0.0f, 127.0f, 120.0f, 10.0f, 255, 255, 255, 0, 0);
                lball_set_frames(object, OPENING_FRAMES(40.0f));
                lball_scale_to(object, 0.0f);
                lball_color_to(object, 255, 255, 255, 255);
            }

            if (L->timer == OPENING_FRAMES(60)) {
                lball_set_frames(L->effects[0], OPENING_FRAMES(240.0f));
                lball_scale_to(L->effects[0], 4.0f);
            } else if (L->timer == OPENING_FRAMES(180)) {
                lball_set_frames(L->effects[0], OPENING_FRAMES(10.0f));
                lball_scale_to(L->effects[0], 10.0f);
                lball_move_to(L->effects[0], 0.0f, 127.0f, 150.0f);
            } else if (L->timer == OPENING_FRAMES(240)) {
                L->timer = 0;
                L->state = 25;
                SdSet(0x111 | SD_SE_FADE_OUT);
                tsk_kill_with_children(L->effects[0]);
                L->effects[0] = NULL;
                tsk_kill_with_children(L->battleship);
                L->battleship = NULL;

                opening_fade_set_frames(L->fade, 1.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            }
            break;

        case 25:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);
                opening_hide_stage();
                opening_show_skybox();

                if (L->castle == NULL) {
                    L->castle = opening_objs_castle_create(opening, 0.0f, 0.0f, 0.0f);
                }

                dracam_set_view(L->camera, 0x12C0);
                dracam_set_ipos(L->camera, 0.0f, 80.0f, 30.0f);
                dracam_set_pos(L->camera, 80.0f, 40.0f, 80.0f);
                dralig_set_dir(L->light, 0.0f, 0.0f, 100.0f);
            } else if (L->timer == OPENING_FRAMES(60)) {
                SdSet(0x12A);
                L->effects[0] =
                    opening_objs_beam_create(opening, 0.0f, 80.0f, 200.0f, 0x40, 0xFF, 0x40, 0xC0);
                opening_objs_beam_face(L->effects[0], 0.0f, 80.0f, 0.0f, 80.0f, 40.0f, 80.0f);
                opening_objs_beam_set_frames(L->effects[0], OPENING_FRAMES(10.0f));
                opening_objs_beam_scale_y_to(L->effects[0], 0.48f);
                L->effects[1] =
                    opening_objs_beam_create(opening, 0.0f, 80.0f, 200.0f, 0xFF, 0xFF, 0xFF, 0xC0);
                opening_objs_beam_face(L->effects[1], 0.0f, 80.0f, 0.0f, 80.0f, 40.0f, 80.0f);
                opening_objs_beam_set_frames(L->effects[1], 1.0f);
                opening_objs_beam_scale_x_to(L->effects[1], 0.07f);
                opening_objs_beam_set_frames(L->effects[1], OPENING_FRAMES(10.0f));
                opening_objs_beam_scale_y_to(L->effects[1], 0.48f);

                L->timer = 0;
                L->state = 26;
            }
            break;

        case 26:
            if (L->timer > OPENING_FRAMES(10)) {
                switch (L->timer & 3) {
                    case 0:
                    case 2:
                        dracam_set_pos(L->camera, 80.0f, 40.0f, 80.0f);
                        break;
                    case 1:
                        dracam_set_pos(L->camera, 79.0f, 40.0f, 81.0f);
                        break;
                    case 3:
                        dracam_set_pos(L->camera, 81.0f, 40.0f, 79.0f);
                        break;
                }
            }

            if (L->timer == OPENING_FRAMES(10)) {
                SdSet(0x12B);
                dralig_set_steps(L->light, OPENING_FRAMES(40.0f));
                dralig_move_ambient(L->light, 0, 0, 0);

                L->characters[0] =
                    lball_create(opening, 0.0f, 80.0f, 30.0f, 1.0f, 255, 255, 255, 255, 0);
                lball_set_frames(L->characters[0], OPENING_FRAMES(80.0f));
                lball_scale_to(L->characters[0], 5.0f);
                L->characters[1] =
                    lball_create(opening, 0.0f, 80.0f, 30.0f, 0.1f, 255, 255, 255, 255, 0);
                lball_set_frames(L->characters[1], OPENING_FRAMES(10.0f));
                lball_scale_to(L->characters[1], 20.0f);
                lball_color_to(L->characters[1], 255, 255, 255, 0);
            } else if (L->timer == OPENING_FRAMES(40)) {
                opening_objs_beam_set_frames(L->effects[0], OPENING_FRAMES(40.0f));
                opening_objs_beam_scale_x_to(L->effects[0], 0.0f);
                opening_objs_beam_set_frames(L->effects[1], OPENING_FRAMES(40.0f));
                opening_objs_beam_scale_x_to(L->effects[1], 0.0f);
            } else if (L->timer == OPENING_FRAMES(80)) {
                lball_set_frames(L->characters[0], OPENING_FRAMES(10.0f));
                lball_scale_to(L->characters[0], 20.0f);
            } else if (L->timer == OPENING_FRAMES(120)) {
                L->timer = 0;
                L->state = 27;

                for (i = 0; i < 3; i++) {
                    if (L->effects[i] != NULL) {
                        tsk_kill_with_children(L->effects[i]);
                        L->effects[i] = NULL;
                    }
                }

                for (i = 0; i < 4; i++) {
                    if (L->characters[i] != NULL) {
                        tsk_kill_with_children(L->characters[i]);
                        L->characters[i] = NULL;
                    }
                }

                if (L->castle != NULL) {
                    tsk_kill_with_children(L->castle);
                    L->castle = NULL;
                }

                opening_fade_set_frames(L->fade, 1.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            }
            break;

        case 27:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);
                opening_clear_battleship_interior();
                opening_load_castle();

                stage_setup_add_stage(opening, 0x1C);
                opening_hide_skybox();
                opening_show_stage();

                dracam_set_view(L->camera, 0xC80);
                dracam_set_ipos(L->camera, -140.0f, -50.0f, -128.0f);
                dracam_set_pos(L->camera, -10.0f, -60.0f, -50.0f);

                dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
                L->characters[0] = opening_indoors_lord_create(opening, -30.0f, -72.0f, -70.0f);
                opening_indoors_lord_set_anim(L->characters[0], OPENING_INDOORS_IDLE);
                L->characters[1] = opening_indoors_princess_create(opening, -70.0f, -75.0f, -70.0f);
                opening_indoors_princess_set_anim(L->characters[1], OPENING_INDOORS_IDLE);
                opening_indoors_princess_face(L->characters[1], -30.0f, -70.0f);
                L->characters[2] = opening_indoors_kurobei_create(opening, -60.0f, -75.0f, -75.0f);
                opening_indoors_kurobei_set_anim(L->characters[2], OPENING_INDOORS_IDLE);
                SdSet(0x46);
            } else if (L->timer == OPENING_FRAMES(30)) {
                scTalkStart(SC_OPING_658);
            } else if (L->timer == OPENING_FRAMES(390)) {
                opening_indoors_princess_set_anim(L->characters[1], OPENING_PRINCESS_TURN_TO_BEAM);
            } else if (L->timer == OPENING_FRAMES(600)) {
                SdSet(0x112);
                L->effects[0] =
                    lball_create(opening, -80.0f, -50.0f, -20.0f, 1.0f, 255, 255, 255, 255, 0);
                lball_set_frames(L->effects[0], OPENING_FRAMES(30.0f));
                lball_scale_to(L->effects[0], 20.0f);
            } else if (L->timer == OPENING_FRAMES(720)) {
                L->timer = 0;
                L->state = 28;

                for (i = 0; i < 3; i++) {
                    if (L->effects[i] != NULL) {
                        tsk_kill_with_children(L->effects[i]);
                        L->effects[i] = NULL;
                    }
                }

                for (i = 0; i < 4; i++) {
                    if (L->characters[i] != NULL) {
                        tsk_kill_with_children(L->characters[i]);
                        L->characters[i] = NULL;
                    }
                }

                opening_fade_set_frames(L->fade, 1.0f);
                opening_fade_set_color(L->fade, 255, 255, 255);
                opening_fade_to(L->fade, 255.0f);
            }
            break;

        case 28:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);
                opening_clear_castle();
                opening_load_battleship();
                opening_hide_stage_add();
                opening_hide_stage();
                opening_show_skybox();

                if (L->castle == NULL) {
                    L->castle = opening_objs_western_castle_create(opening, 0.0f, 0.0f, 0.0f);
                }

                dracam_set_view(L->camera, 0x12C0);
                dracam_set_ipos(L->camera, 0.0f, 80.0f, 30.0f);
                dracam_set_pos(L->camera, 80.0f, 40.0f, 80.0f);
                dralig_set_dir(L->light, 0.0f, 0.0f, 100.0f);
                dralig_set_ambient(L->light, 0x60, 0x60, 0x60);
                L->characters[0] =
                    ksmoke_create(opening, 0.0f, 80.0f, 30.0f, 1.0f, 255, 255, 255, 0, 0);

                for (i = 0; i < 10; i++) {
                    side = okutani_rand(100);
                    if (side < 50) {
                        x = 0.0f;
                        y = okutani_rand(100);
                        z = side;
                    } else {
                        x = side - 50.0f;
                        y = okutani_rand(100);
                        z = 0.0f;
                    }

                    object = ksmoke_create(L->characters[0], x, y, z, 2.0f, 255, 255, 255, 255, 0);
                    ksmoke_set_frames(object, OPENING_FRAMES(250.0f));
                    ksmoke_move_to(object, x, y + 50.0f, z);
                    ksmoke_scale_to(object, 0.0f);
                    ksmoke_color_to(object, 255, 255, 255, 0);
                }
            } else if (L->timer == OPENING_FRAMES(250)) {
                SdSet(0x114);
                scTalkStart(SC_OPING_659);
            } else if (L->timer == OPENING_FRAMES(490)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(506)) {
                L->timer = 0;
                L->state = 29;
                tsk_kill_with_children(L->castle);
                L->castle = NULL;
                tsk_kill_with_children(L->characters[0]);
                L->characters[0] = NULL;
                opening_load_battleship_interior();
            }

            if (L->timer > OPENING_FRAMES(250) && L->timer < OPENING_FRAMES(400)) {
                i = (L->timer - OPENING_FRAMES(250)) * 0x400 * 15 / OPENING_FRAMES(150);
                x = OPENING_FRAMES(400 - L->timer) / (float)OPENING_FRAMES(150);
                opening_objs_western_castle_set_scale(L->castle, trig_sin(i) * 0.01 * x * x + 0.1);
            }
            break;

        case 29:
            if (L->timer == 1) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_to(L->fade, 0.0f);
                opening_hide_stage();
                opening_hide_skybox();

                L->characters[2] = opening_indoors_dancin_create(opening, -15.0f, -5.0f, 90.0f);
                opening_indoors_dancin_face(L->characters[2], 0.0f, 0.0f);
                opening_indoors_dancin_set_anim(L->characters[2], OPENING_INDOORS_IDLE);
                L->characters[3] = opening_indoors_lily_create(opening, 10.0f, 5.0f, 100.0f);
                opening_indoors_lily_face(L->characters[3], -50.0f, 0.0f);
                opening_indoors_lily_set_anim(L->characters[3], OPENING_INDOORS_IDLE);

                dracam_set_view(L->camera, 0x780);
                dracam_set_ipos(L->camera, 0.0f, 35.0f, 100.0f);
                dracam_set_pos(L->camera, -40.0f, 20.0f, 50.0f);

                dralig_set_dir(L->light, 0.0f, -100.0f, -200.0f);
                dralig_set_color(L->light, 0x80, 0x80, 0xFF);
                dralig_set_ambient(L->light, 0, 0, 0);

                SdSet(0x47);
                scTalkStart(SC_OPING_660);
            } else if (L->timer == OPENING_FRAMES(420)) {
                opening_fade_set_frames(L->fade, OPENING_FRAMES(16.0f));
                opening_fade_set_color(L->fade, 0, 0, 0);
                opening_fade_to(L->fade, 255.0f);
            } else if (L->timer == OPENING_FRAMES(436)) {
                L->timer = 0;
                L->state = 30;

                for (i = 0; i < 4; i++) {
                    if (L->characters[i] != NULL) {
                        tsk_kill_with_children(L->characters[i]);
                        L->characters[i] = NULL;
                    }
                }
            }
            break;

        case 30:
            if (L->timer > 0 && L->timer < OPENING_FRAMES(420)) {
                i = L->timer;
                spline_get_pos(&point, &g_opening_western_castle_eye_path, (float)i / 600.0);
                dracam_set_steps(L->camera, OPENING_FRAMES(10.0f));
                dracam_move_pos(L->camera, point.x, point.y, point.z);
            }

            if (L->timer == 1) {
                opening_fade_to(L->fade, 0.0f);
                opening_show_skybox();
                L->castle = opening_objs_western_castle_create(opening, 0.0f, 200.0f, 0.0f);
                opening_objs_western_castle_set_rot(L->castle, 768.0f);

                dracam_set_view(L->camera, 0xA00);
                dracam_set_ipos(L->camera, 80.0f, 330.0f, -200.0f);
                dracam_set_pos(L->camera, -80.0f, 250.0f, 100.0f);

                dralig_set_dir(L->light, -100.0f, 100.0f, 0.0f);
                dralig_set_color(L->light, 255, 255, 255);
                dralig_set_ambient(L->light, 0x40, 0x40, 0x40);

                if (L->battleship == NULL) {
                    L->battleship = opening_objs_battleship_create(opening, 0.0f, 0.0f, 0.0f);
                }

                opening_objs_battleship_set_pos(L->battleship, 80.0f, 300.0f, -350.0f, 0);
                opening_objs_battleship_set_scale(L->battleship, 0.6f);
                opening_objs_battleship_set_frames(L->battleship, 1.0f);
                opening_objs_battleship_turn_to(L->battleship, 0.0f, 100.0f);
                SdSet(0x110);
            } else if (L->timer == OPENING_FRAMES(120)) {
                opening_objs_battleship_set_frames(L->battleship, OPENING_FRAMES(500.0f));
                opening_objs_battleship_move_to(L->battleship, 0.0f, 350.0f, 100.0f);
            } else if (L->timer == OPENING_FRAMES(480)) {
                opening_show_stage();
                opening_show_skybox();
                dralig_set_ambient(L->light, 0x60, 0x60, 0x60);
                SdSet(0x110 | SD_SE_FADE_OUT);

                if (L->battleship != NULL) {
                    tsk_kill_with_children(L->battleship);
                    L->battleship = NULL;
                }

                if (L->castle != NULL) {
                    tsk_kill_with_children(L->castle);
                    L->castle = NULL;
                }

                opening_chr_pl_show(L->player);
                opening_chr_pl_set_pos(L->player, -270.0f, 0.0f, 10.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_LOOK_UP, 0.0f, 0);

                opening_chr_ebi_show(L->ebisumaru);
                opening_chr_ebi_set_pos(L->ebisumaru, -280.0f, 0.0f, 40.0f);
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_LOOK_UP, 0.0f);
                opening_chr_pl_set_frames(L->player, 1.0f);
                opening_chr_pl_turn_to(L->player, -500.0f, 30.0f);
                opening_chr_ebi_set_frames(L->ebisumaru, 1.0f);
                opening_chr_ebi_turn_to(L->ebisumaru, -500.0f, 30.0f);
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_ebi_get_pos(L->ebisumaru, &x2, &y2, &z2);

                x = (x + x2) / 2;
                z = (z + z2) / 2;
                dracam_set_view(L->camera, 0x1400);
                dracam_set_ipos(L->camera, x, y, z);
                dracam_set_pos(L->camera, -320.0f, 50.0f, 40.0f);

                dralig_set_color(L->light, 255, 255, 255);
                dralig_set_ambient(L->light, 0x60, 0x60, 0x60);
                dralig_set_dir(L->light, -100.0f, 100.0f, -100.0f);

                scTalkStart(SC_OPING_661);
                L->timer = 0;
                L->state = 31;
            }
            break;

        case 31:
            if (L->timer == OPENING_FRAMES(440)) {
                scTalkStart(SC_OPING_662);
            }

            if (L->timer == OPENING_FRAMES(650)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_RUN, 8.0f, 0);
                opening_chr_pl_walk_to(L->player, -300.0f, 10.0f);
            } else if (L->timer == OPENING_FRAMES(670)) {
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                opening_chr_pl_walk_to(L->player, -300.0f, 10.0f);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_STOP, 8.0f, 1);
            } else if (L->timer == OPENING_FRAMES(690)) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(40.0f));
                opening_chr_pl_turn_to(L->player, x, z);
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_IDLE, 8.0f, 0);
            }

            if (L->timer == OPENING_FRAMES(670)) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_IDLE, 8.0f);
                opening_chr_ebi_turn_to(L->ebisumaru, x, z);
            } else if (L->timer == OPENING_FRAMES(740)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_DANCE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(1100)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_IDLE, 8.0f);
            } else if (L->timer == OPENING_FRAMES(1180)) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(40.0f));
                opening_chr_ebi_turn_to(L->ebisumaru, x + 100.0f, z);
            } else if (L->timer == OPENING_FRAMES(1220)) {
                opening_chr_ebi_set_anim(L->ebisumaru, OPENING_EBI_RUN, 8.0f);
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                opening_chr_ebi_set_frames(L->ebisumaru, OPENING_FRAMES(100.0f));
                opening_chr_ebi_walk_to(L->ebisumaru, x + 100.0f, z);
            }

            if (L->timer > OPENING_FRAMES(1470)) {
                L->timer = 0;
                L->state = 32;
            } else if (L->timer > OPENING_FRAMES(1220)) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                opening_chr_pl_set_frames(L->player, 2.0f);
                opening_chr_pl_turn_to(L->player, x, z);
            }

            i = OPENING_FRAMES(1220);
            if (L->timer >= i && (L->timer - i) % OPENING_FRAMES(14) == 0) {
                opening_chr_ebi_get_pos(L->ebisumaru, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x219, dracam_get_cam(L->camera), x, y, z, 500.0f);
            }
            break;

        case 32:
            if (L->timer == OPENING_FRAMES(60)) {
                L->timer = 0;
                L->state = 33;
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                opening_chr_pl_set_frames(L->player, OPENING_FRAMES(100.0f));
                pl_act_set_hold(g_pl_1, PL_STATE_DEMO_RUN, 8.0f, 0);
                opening_chr_pl_walk_to(L->player, x + 100.0f, z);
            }
            break;

        case 33:
            if (L->timer >= 0 && L->timer <= OPENING_FRAMES(120)
                && L->timer % OPENING_FRAMES(14) == 0) {
                opening_chr_pl_get_pos(L->player, &x, &y, &z);
                sd_location_play_pos_yaw_range(0x217, dracam_get_cam(L->camera), x, y, z, 500.0f);
            }

            if (L->timer > OPENING_FRAMES(120)) {
#if !defined(JAPAN_0) && !defined(JAPAN_1)
                scenario_set_wait_frames(0);
#endif

                g_sys->retraces_per_game_step = 2;
                g_sys->stepw_end = 1;
            }
            break;
    }

    L->timer++;
}

void opening_delete(Task *task)
{
    tsk_kill_with_children(task);
}

Task *opening_create(Task *task)
{
    Task *opening = tsk_create_last_from(task, opening_main, 0);
    OpeningSeqWork *L;
    AnimeCam *key;

    if (opening == NULL) {
        return NULL;
    }

    tsk_create_last(scenario_task_init, 0);
    g_sys->retraces_per_game_step = 1;
    opening_ldl_init();
    pl_change_init_memory();

    L = OPENING_SEQ_WORK(opening);
    PRINTF(("opening: dralig_create \n"));
    L->light = dralig_create(opening, 0);
    PRINTF(("opening: dracam_create \n"));

    L->camera = dracam_create(opening, 0);
    dracam_set_view(L->camera, 0x500);
    dracam_set_ipos(L->camera, 20.0f, 300.0f, -400.0f);
    dracam_set_pos(L->camera, 20.0f, 280.0f, -250.0f);
    key = dracam_get_cam(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 38;
#ifdef EUROPE
    key->scissor2 = 319;
    key->scissor3 = 189;
#else
    key->scissor2 = 320;
    key->scissor3 = 190;
#endif
    key->far = 1000.0f;

    g_sys->skybox_fallback_view = key;
#ifdef EUROPE
    opening_scissor_create(opening, 0, 38, 320, 152, 10);
#endif
    L->fade = opening_fade_create(opening);
    PRINTF(("opening: out \n"));
    return opening;
}

void opening_entry_main(Task *entry, ObjSolid *obj)
{
    OpeningEntryWork *L = OPENING_ENTRY_WORK(entry);

    switch (L->state) {
        case 0:
            g_opening_stage_nai_no = g_sys->stage_nai_no;
            PRINTF(("OPENING_START:\n"));

            if (g_opening_stage_nai_no < 8) {
                opening_create(entry);
            } else if (g_opening_stage_nai_no < 15) {
                geton_create(entry);
            } else if (g_opening_stage_nai_no < 28) {
                ending_create(entry);
            }

            L->state = 1;
            break;

        case 1:
            break;
    }
}
