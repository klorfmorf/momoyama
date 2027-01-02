/*
 * Author: Noriyuki Gonda (likely)
 */

#include "title/title.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "douchu/pl_change.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/atan2.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/gbg.h"
#include "sys/gfx_data.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/string.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/ebisumaru_demo/ebisumaru_demo.h"
#include "gfx/geton_machinery/geton_machinery.h"
#include "gfx/goemon_demo/goemon_demo.h"
#include "gfx/impact_bust/impact_bust.h"
#include "gfx/impact_demo/impact_demo.h"
#include "gfx/logo/logo.h"
#include "gfx/sasuke_demo/sasuke_demo.h"
#include "gfx/start_option/start_option.h"
#include "gfx/title_field/title_field.h"
#include "gfx/title_house/title_house.h"
#include "gfx/title_kashiwagi/title_kashiwagi.h"
#include "gfx/title_town/title_town.h"
#include "gfx/yae_demo/yae_demo.h"

#ifdef EUROPE
#define TITLE_FRAMES(count) ((count) / 1.2f)
#define TITLE_SPEED(speed)  ((speed) * 1.2f)
#else
#define TITLE_FRAMES(count) (count)
#define TITLE_SPEED(speed)  (speed)
#endif

// clang-format off

// <<<<< data >>>>>

Vec3f g_title_demo_cam_path_1[4] = {
    { 0.0f, -15.0f, -800.0f },
    { 400.0f, -12.0f, -512.0f },
    { 52.0f, 2.0f, 64.0f },
    { -400.0f, 12.0f, -400.0f },
};

Vec3f g_title_demo_cam_path_2[4] = {
    { 0.0f, 36.0f, -100.0f },
    { 58.0f, -6.0f, 2.0f },
    { 0.0f, 36.0f, 316.0f },
    { -58.0f, 36.0f, 50.0f },
};

Vec3f g_title_demo_cam_path_3[4] = {
    { 200.0f, -120.0f, 150.0f },
    { 90.6f, -53.0f, 194.4f },
    { 0.0f, 0.0f, 200.0f },
    { -30.0f, 30.0f, 200.0f },
};

Vec3f g_title_demo_cam_path_4[6] = {
    { 48.0f, -28.0f, -50.0f },
    { 48.0f, -16.0f, -82.0f },
    { -16.0f, 6.0f, -134.0f },
    { -48.0f, 20.0f, -130.0f },
    { 2.4f, -10.0f, -120.0f },
    { -35.0f, 24.0f, -66.0f },
};

Gfx g_title_edge_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetCombineLERP(SHADE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0, SHADE, 0, TEXEL0, 0, 0, 0, 0, TEXEL0),
    gsSPEndDisplayList(),
};

unsigned int g_title_epl_anims[6] = {
    (unsigned int)g_goemon_demo_anim_BDC,
    (unsigned int)g_ebisumaru_demo_anim_4B4,
    (unsigned int)g_sasuke_demo_anim_758,
    (unsigned int)g_yae_demo_anim_CFC,
    (unsigned int)g_impact_demo_anim_10A4,
    (unsigned int)g_title_kashiwagi_anim_E64,
};

unsigned short g_title_epl_files[6] = {
    FILE_GOEMON_DEMO, FILE_EBISUMARU_DEMO, FILE_SASUKE_DEMO, FILE_YAE_DEMO, FILE_IMPACT_DEMO, FILE_TITLE_KASHIWAGI,
};

unsigned short g_title_epl_tex_files[6] = { FILE_METAL_TEX, FILE_CAMERA_TEX, FILE_KUNAI_TEX };

Gfx g_title_logo_opa_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE | CVG_DST_FULL, G_RM_AA_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};

Gfx g_title_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_title_inter_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_INTER | Z_UPD, G_RM_AA_ZB_XLU_INTER2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_title_fog_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG | G_LIGHTING),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_PASS2),
    gsDPSetFogColor(0, 0, 0, 128),
    gsSPFogPosition(900, 1000),
    gsSPEndDisplayList(),
};

Gfx g_title_scroll_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING | G_TEXTURE_GEN),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPPipeSync(),
    gsSPTexture(0x800, 0x1000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx g_title_bust_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF | Z_UPD, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>

TitleState g_title_state;

// clang-format on

void title_init(Task *task, ObjSolid *obj)
{
    osViBlack(0);
    PRINTF(("NEW TITLE\n"));
    string_clear_all();
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    anime_set_default_ambient(255, 255, 255);
    wave_uty_init();
    SdSet2(SD_ALL_OFF);
    g_sys_real.title_menu_choice = TITLE_MENU_START;
    fade_create_black(task);
    title_new(task);
    g_title_state.select = tselect_new(task);
    g_sys->mode_frame_count = 0;
    g_title_state.phase = 0;
    tsk_chg(title_main);
}

void title_main(Task *task, ObjSolid *obj)
{
    switch (g_title_state.phase) {
        case 0:
            if (fade_in(task)) {
                break;
            }

#ifdef JAPAN_1
            if (g_sys_real.controller[0].btn_held_down & Z_TRIG) {
                string_set_text(0, "V1_0", 16, 16);
            }
#endif

            g_title_state.phase++;
            break;

        case 1:
            if (tselect_get_mode(g_title_state.select) == TITLE_MENU_START) {
                if (g_sys_real.controller[0].stick_raw_x > 40
                    || (g_sys_real.controller[0].btn_pressed & R_JPAD)) {
                    SdSet(0x2A6);
                    tselect_set_mode(g_title_state.select,
                                     g_sys_real.title_menu_choice = TITLE_MENU_OPTION);
                    tselect_set_timer(g_title_state.select, 0);
                    g_sys->mode_frame_count = 0;
                }
            } else {
                if (g_sys_real.controller[0].stick_raw_x < -40
                    || (g_sys_real.controller[0].btn_pressed & L_JPAD)) {
                    SdSet(0x2A6);
                    tselect_set_mode(g_title_state.select,
                                     g_sys_real.title_menu_choice = TITLE_MENU_START);
                    tselect_set_timer(g_title_state.select, 0);
                    g_sys->mode_frame_count = 0;
                }
            }

            if (g_sys_real.controller[0].btn_pressed & B_BUTTON) {
                SdSet(0x2A6);
                g_sys_real.title_menu_choice ^= 1;
                tselect_set_mode(g_title_state.select, g_sys_real.title_menu_choice);
                tselect_set_timer(g_title_state.select, 0);
                g_sys->mode_frame_count = 0;
            }

            if (g_sys_real.controller[0].btn_pressed & (A_BUTTON | START_BUTTON)) {
                SdSet(0x167);
                tselect_decide(g_title_state.select);
                g_sys->mode_frame_count = 0;
                g_title_state.phase++;

                return;
            }

            if (g_sys->mode_frame_count > 768) {
                g_sys->stepw_end = 1;
            }
            break;

        case 2:
            if (g_sys->mode_frame_count == 32) {
                g_sys_real.stepw_end = (g_sys_real.title_menu_choice == TITLE_MENU_START) ? 2 : 3;
                g_stats.pl_count = 1;
            }
            break;
    }

    g_sys->mode_frame_count++;
}

void title_demo_main(Task *task, ObjSolid *obj)
{
    TitleDemoWork *L = TITLE_DEMO_WORK(task);
    int i;
    float x;
    float y;
    float z;
    AnimeCam *key;
    int width;
    int height;
    float bg_x;
    float bg_y;
    float dx;
    float dy;
    float dz;
    float dist;
    float yaw;
    float pitch;

    switch (L->state) {
        case 0:
            if (L->timer >= 3) {
                L->state++;
            }
            break;

        case 1:
            PRINTF(("bg create\n"));
            L->state++;
            break;

        case 2:
            PRINTF(("ステージ %d\n", g_sys->stage_nai_no));

            switch (g_sys->stage_nai_no) {
                case 0:
                    L->state = 3;
                    break;
                case 1:
                    L->state = 7;
                    break;
                case 2:
                    L->state = 14;
                    break;
                case 3:
                    L->state = 21;
                    break;
                case 4:
                    L->state = 29;
                    break;
                case 5:
                    L->state = 38;
                    break;
                case 6:
                    L->state = 44;
                    break;
                default:
                    L->state = 3;
                    break;
            }
            break;

        case 3:
            PRINTF(("SCENE 1\n"));
            title_demo_load_files(1);
            scTalkStart(SC_KAGEYAMA_776);

            L->scene1_loaded = 1;
            L->bg = bg_new(task);
            L->follow_camera = 0;

            bg_set_file(L->bg, FILE_BACKDROP_1);
            bg_set_base(L->bg, 0.0f, 200.0f);
            SdSet(0x20);
            L->fade = title_fade_new(task, 0, 0, 0, 255, 0, 0, TITLE_FRAMES(30));
            title_fade_auto_delete(L->fade);

            for (i = 0; i < 1; i++) {
                L->building2[i] = building2_new(task);
                building2_set_pos(L->building2[i], i * 450 + 130, -50.0f, 0.0f);
                building2_set_unused(L->building2[i], i * 256);
            }

            for (i = 0; i < 1; i++) {
                L->buildings1[i] = building_new(task, g_title_town_dl_A1B0, FILE_TITLE_TOWN);
                building_set_pos(L->buildings1[i], i * 290, -50.0f, -250.0f);
                building_scale(L->buildings1[i], 0.5f);
                building_set_vel(L->buildings1[i], -0.2f, 0.0f, 0.0f);
            }

            for (i = 0; i < 2; i++) {
                L->buildings2[i] = building_new(task, g_title_town_dl_E310, FILE_TITLE_TOWN);
                building_set_pos(L->buildings2[i], i * 400, -50.0f, -500.0f);
                building_scale(L->buildings2[i], 0.5f);
                building_set_vel(L->buildings2[i], -0.2f, 0.0f, 0.0f);
            }

            for (i = 0; i < 1; i++) {
                L->buildings3[i] = building_new(task, g_title_town_dl_E808, FILE_TITLE_TOWN);
                building_set_pos(L->buildings3[i], i * 500, -50.0f, 40.0f);
                building_scale(L->buildings3[i], 0.5f);
                building_set_vel(L->buildings3[i], -0.2f, 0.0f, 0.0f);
            }

            dracam_set_view(L->camera, 3200);
            dracam_set_pos(L->camera, -2.0f, 1.0f, 208.0f);
            dracam_set_ipos(L->camera, 0.0f, -12.0f, 53.0f);
            L->timer = 0;
            L->state++;
            break;

        case 4:
            if (L->timer < TITLE_FRAMES(480)) {
                break;
            }

            L->logo = logo_new(task);
            logo_scale(L->logo, 0.8f);

#if defined(JAPAN_0) || defined(JAPAN_1)
            logo_set_pos(L->logo, 0.0f, 0.0f, 190.0f);
#else
            logo_set_pos(L->logo, 0.0f, -4.0f, 190.0f);
#endif

            logo_set_fade_frames(L->logo, TITLE_FRAMES(240));
            logo_fade_to(L->logo, 255);
            logo_set_vel(L->logo, 0.0f, 0.0f, -0.27f);
            L->state++;
            break;

        case 5:
            logo_get_pos(L->logo, &x, &y, &z);

            if (z <= 130.0) {
#if defined(JAPAN_0) || defined(JAPAN_1)
                logo_set_pos(L->logo, 0.0f, 0.0f, 130.0f);
#else
                logo_set_pos(L->logo, 0.0f, -4.0f, 130.0f);
#endif

                logo_set_vel(L->logo, 0.0f, 0.0f, 0.0f);
                L->state++;
            }
            break;

        case 6:
            if (L->timer < TITLE_FRAMES(900)) {
                break;
            }

            L->logo = logo_delete(L->logo);

            // clang-format off
            for (i = 0; i < 1; i++) { L->building2[i] = building2_delete(L->building2[i]); }
            for (i = 0; i < 1; i++) { L->buildings1[i] = building_delete(L->buildings1[i]); }
            for (i = 0; i < 2; i++) { L->buildings2[i] = building_delete(L->buildings2[i]); }
            for (i = 0; i < 1; i++) { L->buildings3[i] = building_delete(L->buildings3[i]); }
            // clang-format on

            L->follow_camera = 1;
            L->state++;

        case 7:
            PRINTF(("SCENE 2\n"));
            dracam_set_view(L->camera, 1280);

            if (L->bg == NULL) {
                L->bg = bg_new(task);
            }

            bg_set_file(L->bg, FILE_BACKDROP_1);
            bg_set_base(L->bg, 0.0f, 5.0f);
            L->charas[0] = epl_new(task, EPL_GOEMON);
            epl_ani_set(L->charas[0], EPL_ANIM_GOEMON_POSE, 0.0f);
            epl_set_pos(L->charas[0], 0.0f, -6.0f, 0.0f);

            epl_set_texture(L->charas[0], (unsigned int)g_goemon_demo_tex_6);
            L->charas[1] = epl_new(task, EPL_EBISUMARU);
            epl_ani_set(L->charas[1], EPL_ANIM_EBISUMARU_EAT, 0.0f);

            epl_set_pos(L->charas[1], 12.8f, -72.0f, 41.3f);
            epl_set_rot(L->charas[1], 0x3F5);
            L->objects[0] = building_new(task, g_title_house_dl_520, FILE_TITLE_HOUSE);
            building_set_pos(L->objects[0], -23.0f, -72.0f, 118.4f);
            dracam_set_pos(L->camera, 60.0f, 4.0f, 4.0f);
            dracam_set_ipos(L->camera, 0.0f, 8.0f, 4.0f);
            L->timer = 0;
            L->state++;
            break;

        case 8:
            if (L->timer < TITLE_FRAMES(60)) {
                break;
            }

            PRINTF(("GOE_FRONT\n"));
            dracam_set_steps(L->camera, TITLE_FRAMES(240.0f));
            dracam_move_pos(L->camera, 0.0f, 0.0f, 244.0f);
            L->timer = 0;
            L->state++;
            break;

        case 9:
            if (L->timer < TITLE_FRAMES(240)) {
                break;
            }

            PRINTF(("TO_EBI\n"));
            dracam_set_steps(L->camera, TITLE_FRAMES(270.0f));
            dracam_move_pos(L->camera, 0.0f, -60.0f, 244.0f);
            dracam_move_ipos(L->camera, 0.0f, -60.0f, 4.0f);
            L->state++;
            break;

        case 10:
            if (!dracam_is_moving(L->camera)) {
                L->charas[0] = epl_delete(L->charas[0]);
                L->bg = bg_delete(L->bg);
                dracam_stop(L->camera);
                L->timer = 0;
                L->state++;
            }
            break;

        case 11:
            if (L->timer < TITLE_FRAMES(60)) {
                break;
            }

            dracam_set_pos(L->camera, 12.0f, -54.0f, 100.0f);
            dracam_set_ipos(L->camera, 14.0f, -68.0f, 4.0f);
            L->timer = 0;
            L->state++;
            break;

        case 12:
            if (!title_demo_load_files(3)) {
                L->scene3_loaded = 1;
                L->state++;
            }
            break;

        case 13:
            if (L->timer < TITLE_FRAMES(120)) {
                break;
            }

            L->charas[1] = epl_delete(L->charas[1]);
            L->objects[0] = building_delete(L->objects[0]);
            L->state++;

        case 14:
            PRINTF(("SCENE 3\n"));
            L->charas[3] = epl_new(task, EPL_YAE);
            epl_ani_set(L->charas[3], EPL_ANIM_YAE_HOLD_SPIRE, 0.0f);
            epl_set_pos(L->charas[3], 9.6f, -7.0f, 2.8f);
            epl_set_rot(L->charas[3], 0);
            L->objects[0] = building_new(task, g_title_house_dl_1D48, FILE_TITLE_HOUSE);
            building_set_pos(L->objects[0], 0.0f, -180.0f, 0.0f);
            dracam_set_pos(L->camera, 400.0f, -12.0f, -512.0f);
            dracam_set_ipos(L->camera, 24.0f, 0.0f, 0.0f);
            L->bg = bg_new(task);
            bg_set_file(L->bg, FILE_BACKDROP_3);
            bg_set_base(L->bg, 210.0f, -48.0f);
            L->timer = 0;
            L->state++;
            break;

        case 15:
            dracam_set_steps(L->camera, TITLE_FRAMES(270.0f));
            dracam_move_ipos(L->camera, 6.0f, 4.0f, 0.0f);
            dracam_set_steps(L->camera, 5.0f);
            dracam_move_pos_path(L->camera, 2, g_title_demo_cam_path_1, 1.0f, TITLE_FRAMES(270));
            L->timer = 0;
            L->state++;
            break;

        case 16:
            if (L->timer < TITLE_FRAMES(360)) {
                break;
            }

            L->charas[3] = epl_delete(L->charas[3]);
            L->objects[0] = building_delete(L->objects[0]);
            L->charas[2] = epl_new(task, EPL_SASUKE);
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_RUN, 0.0f);
            epl_set_pos(L->charas[2], 0.0f, 0.0f, 0.0f);
            epl_set_rot(L->charas[2], 0xD4);

            for (i = 0; i < 2; i++) {
                L->objects[i] = building_new(task, g_title_house_dl_E78, FILE_TITLE_HOUSE);
                building_set_pos(L->objects[i], i * 330 - 50, -81.5f, 0.0f);
                building_set_vel(L->objects[i], -1.1f, 0.0f, 0.0f);
            }

            if (L->bg != NULL) {
                L->bg = bg_delete(L->bg);
            }

            L->bg = bgn_new(task);
            L->hold_y = 1;
            bg_set_file(L->bg, FILE_TITLE_BACK_TEX);
            bg_set_base(L->bg, 260.0f, 0.0f);

            dracam_set_pos(L->camera, 58.0f, -6.0f, 2.0f);
            dracam_set_ipos(L->camera, 0.0f, 10.0f, 0.0f);
            dracam_set_steps(L->camera, TITLE_FRAMES(180.0f));
            dracam_set_steps(L->camera, TITLE_FRAMES(5.0f));
            dracam_move_pos_path(L->camera, 2, g_title_demo_cam_path_2, 1.0f, TITLE_FRAMES(240));

            L->timer = 0;
            L->state++;
            break;

        case 17:
            if (((ObjSolid *)L->objects[0]->obj_head)->tx > -140.0f) {
                break;
            }

            epl_set_vel_y(L->charas[2], 2.3f, -0.12f);
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_JUMP, 0.0f);
            L->state++;
            break;

        case 18:
            if (epl_get_vel_y(L->charas[2]) < 0.0f) {
                epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_FALL, 0.0f);
                L->state++;
            }
            break;

        case 19:
            if (((ObjSolid *)L->charas[2]->obj_head)->ty > 0.0f) {
                break;
            }

            epl_set_pos(L->charas[2], 0.0f, 0.0f, 0.0f);
            epl_set_vel_y(L->charas[2], 0.0f, 0.0f);
#ifdef EUROPE
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_RUN, 0.0f);
#else
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_LAND, 0.0f);
#endif
            L->timer = 0;
            L->state++;
            break;

        case 20:
            if (L->timer == TITLE_FRAMES(5)) {
                epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_RUN, 0.0f);
            }
#ifdef EUROPE
            if (L->timer < TITLE_FRAMES(110)) {
#else
            if (L->timer < TITLE_FRAMES(142)) {
#endif
                break;
            }

            L->charas[2] = epl_delete(L->charas[2]);

            // clang-format off
            for (i = 0; i < 2; i++) { L->objects[i] = building_delete(L->objects[i]); }
            // clang-format on

            if (L->bg != NULL) {
                L->bg = bgn_delete(L->bg);
            }

            L->hold_y = 0;
            L->state++;

        case 21:
            PRINTF(("SCENE4\n"));
            L->charas[0] = epl_new(task, EPL_GOEMON);
            epl_set_pos(L->charas[0], 0.0f, 0.0f, 0.0f);
            epl_ani_set(L->charas[0], EPL_ANIM_GOEMON_WEAPON, 0.0f);
            epl_set_texture(L->charas[0], (unsigned int)g_goemon_demo_tex_6);
            epl_set_frame(L->charas[0], 0.0f);

            dracam_stop(L->camera);
            dracam_set_pos(L->camera, 62.0f, 21.0f, 52.0f);
            dracam_set_ipos(L->camera, 0.0f, 8.0f, 0.0f);

            L->timer = 0;
            L->state++;
            break;

        case 22:
            if (L->timer < TITLE_FRAMES(25)) {
                break;
            }

            L->charas[0] = epl_delete(L->charas[0]);
            L->charas[1] = epl_new(task, EPL_EBISUMARU);
            epl_set_pos(L->charas[1], 0.0f, 0.0f, 0.0f);
            epl_ani_set(L->charas[1], EPL_ANIM_EBISUMARU_WEAPON, 0.0f);
            epl_set_frame(L->charas[1], 14.0f);
            dracam_set_pos(L->camera, -42.0f, -13.0f, 50.0f);
            dracam_set_ipos(L->camera, 2.0f, 12.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 23:
            if (L->timer < TITLE_FRAMES(25)) {
                break;
            }

            L->charas[1] = epl_delete(L->charas[1]);
            L->charas[2] = epl_new(task, EPL_SASUKE);
            epl_set_pos(L->charas[2], 0.0f, 0.0f, 0.0f);
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_WEAPON, 0.0f);
            epl_set_frame(L->charas[2], 9.0f);
            dracam_set_pos(L->camera, -14.0f, 17.0f, 46.0f);
            dracam_set_ipos(L->camera, -1.0f, 7.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 24:
            if (L->timer < TITLE_FRAMES(25)) {
                break;
            }

            L->charas[2] = epl_delete(L->charas[2]);
            L->charas[3] = epl_new(task, EPL_YAE);
            epl_set_pos(L->charas[3], 0.0f, 0.0f, 0.0f);
            epl_ani_set(L->charas[3], EPL_ANIM_YAE_WEAPON, 0.0f);
            epl_set_frame(L->charas[3], 5.0f);
            dracam_set_pos(L->camera, -24.0f, -3.0f, 46.0f);
            dracam_set_ipos(L->camera, 0.0f, 12.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 25:
            if (L->timer < TITLE_FRAMES(25)) {
                break;
            }

            L->charas[3] = epl_delete(L->charas[3]);
            L->prop = impact_new(task);
            impact_set_pos(L->prop, 0.0f, 0.0f, 0.0f);
            impact_ani_set(L->prop, 0, 0.0f);
            impact_set_frame(L->prop, 4.0f);
            L->impact = impact_new(task);
            impact_set_pos(L->impact, 0.0f, 0.0f, 0.0f);
            impact_ani_set(L->impact, 1, 0.0f);
            impact_set_frame(L->impact, 4.0f);
            dracam_set_pos(L->camera, 0.0f, -13.0f, 94.0f);
            dracam_set_ipos(L->camera, 0.0f, 17.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 26:
            if (L->timer >= 2) {
                g_sys->disable_graphics_tasks = 1;
                L->prop = impact_delete(L->prop);
                L->impact = impact_delete(L->impact);
                L->state++;
            }
            break;

        case 27:
            if (!title_demo_load_files(7)) {
                g_sys->disable_graphics_tasks = 0;
                L->state++;
            }
            break;

        case 28:
#ifndef EUROPE
            if (L->timer < TITLE_FRAMES(25)) {
                break;
            }

#endif
            L->unk_f8 = 1;
            L->state++;

        case 29:
            L->state++;

        case 30:
            L->objects[0] = title_tube_new(task, 0.0f, 0.0f, 0.0f);

            for (i = 1; i < 20; i++) {
                L->objects[i] = title_tube_new(task, 0.0f, i * 72, 0.0f);
                title_tube_set_rot(L->objects[i], i * 170);
            }

            L->charas[0] = epl_new(task, EPL_GOEMON);
            epl_set_pos(L->charas[0], 0.0f, 900.0f, 0.0f);
            epl_ani_set(L->charas[0], EPL_ANIM_GOEMON_FALL, 0.0f);
            epl_set_texture(L->charas[0], (unsigned int)g_goemon_demo_tex_6);
            epl_get_pos(L->charas[0], &x, &y, &z);
            epl_set_vel_y(L->charas[0], -8.0f, 0.0f);

            dracam_set_view(L->camera, 1280);
            dracam_set_pos(L->camera, 0.0f, 720.0f, 15.0f);
            dracam_set_ipos(L->camera, x, y, z);
            dracam_set_steps(L->camera, TITLE_FRAMES(50.0f));
            dracam_move_pos(L->camera, 0.0f, 720.0f, 20.0f);

            L->timer = 0;
            L->state++;
            break;

        case 31:
            epl_get_pos(L->charas[0], &x, &y, &z);
            dracam_set_steps(L->camera, 1.0f);
            dracam_move_ipos(L->camera, x, y, z);

            if (L->timer < TITLE_FRAMES(60)) {
                break;
            }

            L->state++;
            L->charas[0] = epl_delete(L->charas[0]);

            // clang-format off
            for (i = 0; i < 20; i++) { L->objects[i] = title_tube_delete(L->objects[i]); }
            // clang-format on

            dralig_set_dir(L->light, 0.0f, 100.0f, 100.0f);
            dralig_set_ambient(L->light, 64, 64, 64);
            dracam_stop(L->camera);
            dracam_set_view(L->camera, 3840);
            dracam_set_pos(L->camera, 40.0f, 0.0f, 40.0f);
            dracam_set_ipos(L->camera, 0.0f, 45.0f, 0.0f);

            L->prop = title_foot_new(task, 0.0f, 100.0f, 0.0f);
            title_foot_set_frames(L->prop, TITLE_FRAMES(20.0f));
            title_foot_rise_to(L->prop, 0.0f);

            L->timer = 0;
            break;

        case 32:
            if (L->timer < TITLE_FRAMES(20)) {
                break;
            }

            title_foot_set_anim(L->prop, 5);
            dracam_set_steps(L->camera, TITLE_FRAMES(40.0f));
            dracam_move_ipos(L->camera, 0.0f, 16.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 33:
            if (L->timer < TITLE_FRAMES(50)) {
                break;
            }

            L->prop = title_foot_delete(L->prop);
            L->prop = title_arm_new(task, 0.0f, 0.0f, 0.0f);
            dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
            dralig_set_ambient(L->light, 64, 64, 64);

            dracam_set_view(L->camera, 1600);
            dracam_set_pos(L->camera, -10.0f, 50.0f, 146.0f);
            dracam_set_ipos(L->camera, 0.0f, 31.0f, 0.0f);
            dracam_set_steps(L->camera, TITLE_FRAMES(90.0f));
            dracam_move_pos(L->camera, -10.0f, 35.5f, 134.0f);
            dracam_move_ipos(L->camera, 0.0f, 20.0f, 0.0f);

            L->timer = 0;
            L->state++;
            break;

        case 34:
            if (L->timer < TITLE_FRAMES(90)) {
                break;
            }

            L->prop = title_arm_delete(L->prop);
            L->objects[0] = title_body_new(task, 0.0f, -8.0f, -22.0f);
            dralig_set_dir(L->light, -100.0f, -50.0f, 100.0f);
            dralig_set_ambient(L->light, 64, 64, 64);

            dracam_stop(L->camera);
            dracam_set_view(L->camera, 960);
            dracam_set_ipos(L->camera, 0.0f, 0.0f, 0.0f);
            dracam_set_pos(L->camera, 90.6f, -53.0f, 194.4f);
            dracam_set_steps(L->camera, TITLE_FRAMES(3.0f));
            dracam_move_pos_path(L->camera, 2, g_title_demo_cam_path_3, 1.0f, TITLE_FRAMES(60));

            L->bust_count = 0;
            L->timer = -40;
            L->state++;
            break;

        case 35:
            if (L->timer >= 40 && L->timer < 56 && L->timer % 5 == 0) {
                i = L->bust_count + 1;
                L->objects[i] = title_bust_new(task, 0.0f, -39.0f, 0.0f);
                title_bust_set_anim(L->objects[i], TITLE_IMPACT_HEAD_RAISED);
                title_bust_set_frames(L->objects[i], 20.0f);
                title_bust_move_to(L->objects[i], 0.0f, -19.0 - L->bust_count * 0.2, 0.0f);
                title_bust_set_scale(L->objects[i], 0.2f);
                title_bust_scale_to(L->objects[i], L->bust_count * 0.001 + 0.1);
                title_bust_set_alpha(L->objects[i], 0);
                title_bust_set_eye_alpha(L->objects[i], 0);
                title_bust_fade_to(L->objects[i], L->bust_count * 42 + 128);
                L->bust_count++;
            }

            if (L->timer == 80) {
                for (i = 1; i < 6; i++) {
                    if (L->objects[i] != NULL) {
                        L->objects[i] = title_bust_delete(L->objects[i]);
                    }
                }

                L->objects[1] = title_bust_new(task, 0.0f, -19.6f, 0.0f);
                title_bust_set_anim(L->objects[1], TITLE_IMPACT_HEAD_RAISED);
                title_bust_set_scale(L->objects[1], 0.103f);
                title_bust_set_alpha(L->objects[1], 255);
                title_bust_set_eye_alpha(L->objects[1], 0);
                L->timer = 0;
                L->state++;
            }
            break;

        case 36:
            if (L->timer == 1) {
#ifdef EUROPE
                dracam_set_steps(L->camera, TITLE_FRAMES(75.0f));
#else
                dracam_set_steps(L->camera, TITLE_FRAMES(85.0f));
#endif
                dracam_move_ipos(L->camera, 0.0f, 0.0f, 0.0f);
                dracam_move_pos(L->camera, 2.0f, -1.3f, 145.9f);
                title_body_set_frames(L->objects[0], TITLE_FRAMES(100.0f));
                title_body_fade_to(L->objects[0], 0);
#ifdef EUROPE
            } else if (L->timer == 37) {
#else
            } else if (L->timer == TITLE_FRAMES(55)) {
#endif
                title_bust_set_frames(L->objects[1], TITLE_FRAMES(16.0f));
                title_bust_fade_eyes_to(L->objects[1], 255);
#ifdef EUROPE
            } else if (L->timer == 45) {
#else
            } else if (L->timer == TITLE_FRAMES(65)) {
#endif
                if (L->objects[0] != NULL) {
                    L->objects[0] = title_body_delete(L->objects[0]);
                }
#ifdef EUROPE
            } else if (L->timer == 62) {
#else
            } else if (L->timer == TITLE_FRAMES(85)) {
#endif
                L->timer = 0;
                L->objects[1] = title_bust_delete(L->objects[1]);
                g_sys->disable_graphics_tasks = 1;
                L->state++;
            }
            break;

        case 37:
            if (!title_demo_load_files(8)) {
#ifdef EUROPE
                PRINTF(("NO6_WAVE: %d\n", L->timer));
                g_sys->disable_graphics_tasks = 0;
#endif
                L->scene8_loaded = 1;
                L->state++;
            }
            break;

        case 38:
            g_sys->disable_graphics_tasks = 0;
            L->state++;

        case 39:
            if (L->bg == NULL) {
                L->bg = bg_new(task);
            }

            bg_set_file(L->bg, FILE_BACKDROP_3);
            L->prop = epl_new(task, EPL_IMPACT);
            epl_scale(L->prop, 0.8f);
            epl_ani_set(L->prop, EPL_ANIM_IMPACT_FIGHT, 0.0f);
            epl_set_pos(L->prop, -28.5f, -20.0f, -33.5f);
            epl_set_rot(L->prop, 0x105);

            dralig_set_dir(L->light, -100.0f, 100.0f, 100.0f);
            dralig_set_ambient(L->light, 96, 96, 96);
            dralig_set_color(L->light, 255, 100, 100);

            dracam_set_view(L->camera, 4160);
            dracam_set_pos(L->camera, 48.0f, -16.0f, -82.0f);
            epl_get_pos(L->prop, &x, &y, &z);

            dracam_set_ipos(L->camera, x, y + 25.0f, z);
            dracam_set_steps(L->camera, TITLE_FRAMES(5.0f));
            dracam_move_pos_path(L->camera, 2, g_title_demo_cam_path_4, 1.0f, TITLE_FRAMES(120));

            L->building = building_new(task, g_title_field_dl_50B0, FILE_TITLE_FIELD);
            building_scale(L->building, 0.1f);
            L->timer = 0;
            L->state++;
            break;

        case 40:
            if (L->timer < TITLE_FRAMES(132.0)) {
                break;
            }

            g_sys->retraces_per_game_step = 2;
            L->kashiwagi = epl_new(task, EPL_KASHIWAGI);
            epl_scale(L->kashiwagi, 0.8f);
            epl_ani_set(L->kashiwagi, EPL_ANIM_KASHIWAGI_FIGHT, 0.0f);
            epl_set_pos(L->kashiwagi, 28.0f, -24.0f, -37.6f);
            epl_set_rot(L->kashiwagi, 0x32E);
            dracam_set_pos(L->camera, 2.4f, -10.1f, -119.8f);
            epl_get_pos(L->kashiwagi, &x, &y, &z);

            dracam_set_ipos(L->camera, x, y + 25.0f, z);
            dracam_set_steps(L->camera, TITLE_FRAMES(45.0f));
            dracam_move_pos(L->camera, -35.6f, 23.9f, -65.8f);

            L->timer = 0;
            L->state++;
            break;

        case 41:
            if (L->timer < TITLE_FRAMES(45.0)) {
                break;
            }

            epl_set_frame(L->prop, 16.0f);
            dracam_set_pos(L->camera, -61.6f, 23.9f, -131.8f);
            dracam_set_ipos(L->camera, 5.0f, 1.0f, -37.6f);
            dracam_set_steps(L->camera, TITLE_FRAMES(60.0f));
            dracam_move_pos(L->camera, 48.4f, 23.9f, -101.8f);

            L->timer = 0;
            L->state++;
            break;

        case 42:
            if (L->scene9_loaded == 0 && !title_demo_load_files(9)) {
                L->scene9_loaded = 1;
            }
            if (L->timer < TITLE_FRAMES(69.0)) {
                break;
            }

            g_sys->retraces_per_game_step = 1;
            L->prop = epl_delete(L->prop);
            L->kashiwagi = epl_delete(L->kashiwagi);
            L->building = building_delete(L->building);

            bg_set_base(L->bg, 540.0f, 40.0f);
            L->charas[0] = epl_new(task, EPL_GOEMON);
            epl_set_pos(L->charas[0], 0.0f, 0.0f, 0.0f);
            epl_ani_set(L->charas[0], EPL_ANIM_GOEMON_RUN, 0.0f);
            epl_set_texture(L->charas[0], (unsigned int)g_goemon_demo_tex_6);

            dracam_set_view(L->camera, 2560);
            dracam_set_pos(L->camera, 22.0f, -2.0f, 14.0f);
            dracam_set_ipos(L->camera, 0.0f, 10.0f, 20.0f);
            dracam_set_steps(L->camera, TITLE_FRAMES(180.0f));
            dracam_move_pos(L->camera, 26.0f, -2.0f, 42.0f);
            dracam_move_ipos(L->camera, -20.0f, 19.0f, -4.0f);

            dralig_set_dir(L->light, -100.0f, 100.0f, 100.0f);
            dralig_set_ambient(L->light, 64, 64, 64);
            dralig_set_color(L->light, 255, 255, 255);

            L->charas[1] = epl_new(task, EPL_EBISUMARU);
            epl_set_pos(L->charas[1], -13.0f, 0.0f, -13.0f);
            epl_ani_set(L->charas[1], EPL_ANIM_EBISUMARU_RUN, 0.0f);
            epl_set_frames(L->charas[1], TITLE_FRAMES(60.0f));
            epl_move_to(L->charas[1], -13.0f, 0.0f, 0.0f);
            L->charas[2] = epl_new(task, EPL_SASUKE);
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_RUN, 0.0f);

            epl_set_pos(L->charas[2], -26.0f, 0.0f, -26.0f);
            epl_set_frames(L->charas[2], TITLE_FRAMES(120.0f));
            epl_move_to(L->charas[2], -26.0f, 0.0f, 0.0f);

            L->charas[3] = epl_new(task, EPL_YAE);
            epl_set_pos(L->charas[3], -39.0f, 0.0f, -39.0f);
            epl_ani_set(L->charas[3], EPL_ANIM_YAE_RUN, 0.0f);
            epl_set_frames(L->charas[3], TITLE_FRAMES(180.0f));
            epl_move_to(L->charas[3], -39.0f, 0.0f, 0.0f);
            L->timer = 0;
            L->state++;
            break;

        case 43:
            if (L->timer < TITLE_FRAMES(390.0)) {
                break;
            }

            L->charas[0] = epl_delete(L->charas[0]);
            L->charas[1] = epl_delete(L->charas[1]);
            L->charas[2] = epl_delete(L->charas[2]);
            L->charas[3] = epl_delete(L->charas[3]);
            L->bg = bg_delete(L->bg);
            L->state++;
            L->unk_104 = 1;

        case 44:
            PRINTF(("残像\n"));
            L->charas[0] = epl_new(task, EPL_GOEMON);
            epl_ani_set(L->charas[0], EPL_ANIM_GOEMON_FINAL, 0.0f);
            epl_set_texture(L->charas[0], (unsigned int)g_goemon_demo_tex_10);

            dracam_set_pos(L->camera, 0.0f, 2.0f, 50.0f);
            dracam_set_ipos(L->camera, 0.0f, 10.0f, 0.0f);
            dracam_set_steps(L->camera, TITLE_FRAMES(240.0f));
            dracam_move_pos(L->camera, 0.0f, 4.0f, 155.0f);
            dracam_move_ipos(L->camera, 0.0f, 18.0f, 0.0f);

            L->timer = 0;
            L->state++;
            break;

        case 45:
            if (L->timer < TITLE_FRAMES(30)) {
                break;
            }

            L->charas[1] = epl_new(task, EPL_EBISUMARU);
            epl_ani_set(L->charas[1], EPL_ANIM_EBISUMARU_FINAL, 0.0f);
            epl_set_pos(L->charas[1], 50.0f, 0.0f, 0.0f);
            epl_set_frames(L->charas[1], TITLE_FRAMES(60.0f));
            epl_move_to(L->charas[1], 13.5f, 0.0f, 0.0f);
            epl_set_rot(L->charas[1], 0);

            L->charas[3] = epl_new(task, EPL_YAE);
            epl_ani_set(L->charas[3], EPL_ANIM_YAE_FINAL, 0.0f);
            epl_set_pos(L->charas[3], -100.0f, 0.0f, 0.0f);
            epl_set_frames(L->charas[3], TITLE_FRAMES(120.0f));
            epl_move_to(L->charas[3], -13.5f, 0.0f, 0.0f);
            epl_set_rot(L->charas[3], 0);

            L->charas[2] = epl_new(task, EPL_SASUKE);
            epl_ani_set(L->charas[2], EPL_ANIM_SASUKE_FINAL, 0.0f);
            epl_set_pos(L->charas[2], -150.0f, 0.0f, 0.0f);
            epl_set_frames(L->charas[2], TITLE_FRAMES(180.0f));
            epl_move_to(L->charas[2], -27.0f, 0.0f, 0.0f);
            epl_set_rot(L->charas[2], 0);

            L->timer = 0;
            L->state++;
            break;

        case 46:
            if (L->timer < TITLE_FRAMES(300)) {
                break;
            }

            L->fade = title_fade_new(task, 255, 255, 255, 150, 3, 3, 10);
            L->prop = impact_new(task);
            impact_scale(L->prop, 1.5f);
            impact_set_frame(L->prop, 4.0f);
            impact_set_pos(L->prop, 0.0f, 20.0f, -90.0f);

            L->impact = impact_new(task);
            impact_ani_set(L->impact, 1, 0.0f);
            impact_scale(L->impact, 1.5f);
            impact_set_frame(L->impact, 4.0f);
            impact_set_pos(L->impact, 0.0f, 20.0f, -90.0f);

            L->objects[0] = building_new(task, g_title_house_dl_520, FILE_TITLE_HOUSE);
            building_set_pos(L->objects[0], -2.0f, -66.0f, 118.4f);
            L->bg = bg_new(task);
            bg_set_file(L->bg, FILE_BACKDROP_1);
            L->timer = 0;
            L->state++;
            break;

        case 47:
            if (L->timer < 90) {
                break;
            }

            title_fade_delete(L->fade);
            L->fade = NULL;
            L->state++;
            break;

        case 48:
            PRINTF(("■■■■■■■■ gopen started\n"));
            g_sys->stepw_end++;
            break;
    }

    L->timer++;

    if (L->follow_camera && L->bg != NULL && L->camera != NULL) {
        key = dracam_get_cam(L->camera);
        dx = key->eye.x - key->at.x;
        dy = key->eye.y - key->at.y;
        dz = key->eye.z - key->at.z;
        dist = sqrtf(dx * dx + dz * dz);
        yaw = atan2_radian(dz, dx) / M_PI;
        pitch = atan2_radian(dy, dist) / M_PI + 0.5;

        if (yaw < 0.0f) {
            yaw += 1.0f;
        }

        if (pitch < 0.0f) {
            pitch += 1.0f;
        } else if (pitch > 1.0f) {
            pitch -= (int)pitch;
        }

        bg_get_scroll(L->bg, &bg_x, &bg_y);
        bg_get_size(L->bg, &width, &height);
        bg_set_scroll(L->bg, width * yaw, L->hold_y ? bg_y : height * pitch);
    }
}

Task *title_demo_new(Task *task)
{
    Task *title = tsk_create_last_from(task, title_demo_main, 0);
    TitleDemoWork *L;
    AnimeCam *key;

    if (title == NULL) {
        return NULL;
    }

    TITLE_DEMO_WORK(title) = amem_alloc(g_sys->memory_blocks, sizeof(TitleDemoWork));
    if (TITLE_DEMO_WORK(title) == NULL) {
        return NULL;
    }

    L = TITLE_DEMO_WORK(title);
    tsk_create_last(scenario_task_init, 0);
    g_sys->retraces_per_game_step = 1;
    pl_change_init_memory();
    anime_set_default_ambient(128, 128, 128);

    L->light = dralig_create(title, 0);
    dralig_set_color(L->light, 255, 255, 255);
    dralig_set_ambient(L->light, 255, 255, 255);

    L->camera = dracam_create(title, 0);
    dracam_set_view(L->camera, 2560);
    dracam_set_ipos(L->camera, 0.0f, 0.0f, 0.0f);
    dracam_set_pos(L->camera, 0.0f, 0.0f, 200.0f);
    key = dracam_get_cam(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 0;
    key->scissor2 = 320;
    key->scissor3 = 240;
    key->far = 1000.0f;

    L->follow_camera = 1;
    L->bust_count = 0;
    L->unk_f0 = 0;
    L->scene3_loaded = 0;
    L->unk_f8 = 0;
    L->scene8_loaded = 0;
    L->scene9_loaded = 0;
    L->unk_104 = 0;

    return title;
}

void epl_main(Task *task, ObjSolid *obj)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    if (L->move_count != 0) {
        if (--L->move_count != 0) {
            L->x += L->step_x;
            L->y += L->step_y;
            L->z += L->step_z;
        } else {
            L->x = L->target_x;
            L->y = L->target_y;
            L->z = L->target_z;
        }
    }

    if (L->turn_frames != 0) {
        L->rot_y = (L->rot_y + L->turn_step) & ANGLE_MASK;
        L->turn_frames--;
    }

    if (obj->blend < 0.1) {
        obj->time += L->anim_speed;

        if (L->end_frame < obj->time) {
            if (L->loop) {
                obj->time -= L->end_frame;
            } else {
                obj->time = L->end_frame;
            }
        }
    }

    L->y += L->vel_y;
    L->vel_y += L->accel_y;
    obj->ry = L->rot_y;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *epl_new(Task *task, int type)
{
    Task *chara = tsk_create_last_from(task, epl_main, 0);
    ObjSolid *model;
    TitleEplWork *L;

    if (chara == NULL) {
        return NULL;
    }

    L = TITLE_EPL_WORK(chara);
    model = okutani_add_solid(chara, g_title_epl_anims[type] + ANIME_KIND_JCHAR, g_title_edge_dl,
                              0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, g_title_epl_files[type],
                              g_title_epl_tex_files[type]);
    L->x = L->y = L->z = 0.0f;
    L->model = yamamoto_alloc_solid_back(chara, 9);
    PRINTF(("epl_new success (%08x)\n", model));

    return chara;
}

void *epl_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("epl_delete success (%08x)\n", task));
    return NULL;
}

void epl_ani_set(Task *task, int anim, float delay)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (anim) {
        case EPL_ANIM_GOEMON_POSE:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.2f);
            model->AModel = (unsigned int)g_goemon_demo_anim_58C + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model);
            break;

        case EPL_ANIM_GOEMON_WEAPON:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_goemon_demo_anim_32E0 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_GOEMON_FALL:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.2f);
            model->AModel = (unsigned int)g_goemon_demo_anim_17A8 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_GOEMON_RUN:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.5f);
            model->AModel = (unsigned int)g_goemon_demo_anim_4178 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_GOEMON_FINAL:
            L->loop = 0;
            L->anim_speed = TITLE_SPEED(0.15f);
            model->AModel = (unsigned int)g_goemon_demo_anim_4E48 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_EBISUMARU_EAT:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.2f);
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_3DA0 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model);
            break;

        case EPL_ANIM_EBISUMARU_WEAPON:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_463C + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_EBISUMARU_RUN:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.5f);
            model->AModel = (unsigned int)g_ebisumaru_demo_anim_1200 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_EBISUMARU_FINAL:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = ANIME_MODEL(g_ebisumaru_demo_dl_B578);
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_SASUKE_RUN:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(1.0f);
            model->AModel = (unsigned int)g_sasuke_demo_anim_36F0 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_SASUKE_JUMP:
            L->loop = 0;
            L->anim_speed = TITLE_SPEED(0.9f);
            model->AModel = (unsigned int)g_sasuke_demo_anim_3AF4 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_SASUKE_FALL:
            L->loop = 0;
            L->anim_speed = TITLE_SPEED(1.0f);
            model->AModel = (unsigned int)g_sasuke_demo_anim_6F5C + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_SASUKE_LAND:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.2f);
            model->AModel = (unsigned int)g_sasuke_demo_anim_4018 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_SASUKE_WEAPON:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_sasuke_demo_anim_638C + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_SASUKE_FINAL:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = ANIME_MODEL(g_sasuke_demo_dl_CA18);
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_YAE_HOLD_SPIRE:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.2f);
            model->AModel = (unsigned int)g_yae_demo_anim_6310 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_YAE_WEAPON:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_yae_demo_anim_7238 + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_YAE_RUN:
            L->loop = 1;
            L->anim_speed = TITLE_SPEED(0.5f);
            model->AModel = (unsigned int)g_yae_demo_anim_3B8C + ANIME_KIND_JCHAR;
            L->end_frame = anime_get_frame_count(model) - 2.0f;
            break;

        case EPL_ANIM_YAE_FINAL:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = ANIME_MODEL(g_yae_demo_dl_D6D0);
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_IMPACT_FIGHT:
            L->loop = 0;
            L->anim_speed = TITLE_SPEED(0.1f);
            model->AModel = (unsigned int)g_impact_demo_anim_10A4 + ANIME_KIND_ANIME;
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        case EPL_ANIM_KASHIWAGI_FIGHT:
            L->loop = 0;
#ifdef EUROPE
            L->anim_speed = 0.216f;
#else
            L->anim_speed = 0.18f;
#endif
            model->AModel = (unsigned int)g_title_kashiwagi_anim_E64 + ANIME_KIND_ANIME;
            L->end_frame = anime_get_frame_count(model) - 1.0f;
            break;

        default:
            PRINTF(("epl_ani_set: unknown\n"));
            break;
    }

    L->anim_speed *= g_sys->retraces_per_game_step;
    model->time = 0.0f;
    model->blend = delay;
}

void epl_set_frames(Task *task, float frames)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    L->frames = frames;
}

void epl_set_pos(Task *task, float x, float y, float z)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void epl_get_pos(Task *task, float *x, float *y, float *z)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void epl_nop(void) {}

void epl_nop_2(void) {}

void epl_move_to(Task *task, float x, float y, float z)
{
    float dist;

    TITLE_EPL_WORK(task)->target_x = x;
    TITLE_EPL_WORK(task)->target_y = y;
    TITLE_EPL_WORK(task)->target_z = z;
    TITLE_EPL_WORK(task)->move_count = TITLE_EPL_WORK(task)->frames;
    TITLE_EPL_WORK(task)->step_x = (x - TITLE_EPL_WORK(task)->x) / TITLE_EPL_WORK(task)->frames;
    TITLE_EPL_WORK(task)->step_y = (y - TITLE_EPL_WORK(task)->y) / TITLE_EPL_WORK(task)->frames;
    TITLE_EPL_WORK(task)->step_z = (z - TITLE_EPL_WORK(task)->z) / TITLE_EPL_WORK(task)->frames;

    dist = sqrtf(SQ(x - TITLE_EPL_WORK(task)->x) + SQ(z - TITLE_EPL_WORK(task)->z));
    TITLE_EPL_WORK(task)->rot_y =
        trig_atan2(x - TITLE_EPL_WORK(task)->x, z - TITLE_EPL_WORK(task)->z) & 0x3FF;
}

void epl_nop_3(void) {}

void epl_nop_4(void) {}

void epl_set_rot(Task *task, unsigned short rot)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    L->rot_y = rot;
}

void epl_set_vel_y(Task *task, float vel_y, float accel_y)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    L->vel_y = TITLE_SPEED(vel_y);
    L->accel_y = TITLE_SPEED(accel_y);
}

void epl_set_frame(Task *task, float frame)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->time = frame;
}

void epl_scale(Task *task, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= scale;
    model->sy *= scale;
    model->sz *= scale;
}

float epl_get_vel_y(Task *task)
{
    TitleEplWork *L = TITLE_EPL_WORK(task);

    return L->vel_y;
}

void epl_set_texture(Task *task, unsigned int offset)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->SegWave[3].data = model->SegWave[0].data + offset - 0x08000000;
    PRINTF(("epl_set_texture (tex:%08x)\n", model->SegWave[3].data));
}

void impact_main(Task *task, ObjSolid *obj)
{
    TitleImpactWork *L = TITLE_IMPACT_WORK(task);
    float end;

    if (obj->blend < 0.1) {
        end = anime_get_frame_count(obj) - 1.0f;
        obj->time += L->anim_speed;

        if (end < obj->time) {
            if (L->loop) {
                obj->time = 0.0f;
            } else {
                obj->time = end;
            }
        }
    }

    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *impact_new(Task *task)
{
    Task *impact = tsk_create_last_from(task, impact_main, 0);
    ObjSolid *model;
    TitleImpactWork *L;

    if (impact == NULL) {
        return NULL;
    }

    L = TITLE_IMPACT_WORK(impact);
    model = okutani_add_solid(impact, (unsigned int)g_impact_demo_anim_123C + ANIME_KIND_JCHAR,
                              g_title_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                              FILE_IMPACT_DEMO, 0);
    L->x = L->y = L->z = 0.0f;
    L->model = yamamoto_alloc_solid_back(impact, 9);
    PRINTF(("impact_new success (%08x)\n", model));

    return impact;
}

void *impact_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("impact_delete success (%08x)\n", task));
    return NULL;
}

void impact_ani_set(Task *task, int anim, float delay)
{
    TitleImpactWork *L = TITLE_IMPACT_WORK(task);
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (anim) {
        case 0:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_impact_demo_anim_123C + ANIME_KIND_JCHAR;
            break;

        case 1:
            L->loop = 0;
            L->anim_speed = 0.0f;
            model->AModel = (unsigned int)g_impact_demo_anim_1288 + ANIME_KIND_JCHAR;
            break;

        default:
            PRINTF(("impact_ani_set: unknown\n"));
            break;
    }

    model->blend = delay;
    model->time = 0.0f;
}

void impact_nop(void) {}

void impact_set_pos(Task *task, float x, float y, float z)
{
    TitleImpactWork *L = TITLE_IMPACT_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void impact_set_frame(Task *task, float frame)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->time = frame;
}

void impact_scale(Task *task, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= scale;
    model->sy *= scale;
    model->sz *= scale;
}

void building_main(Task *task, ObjSolid *obj)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);
    ObjSolid *model;

    L->x += L->vel_x;
    L->y += L->vel_y;
    L->z += L->vel_z;
    model = (ObjSolid *)task->obj_head;
    model->tx = L->x;
    model->ty = L->y;
    model->tz = L->z;
}

Task *building_new(Task *task, Gfx *model_dl, unsigned short file_id)
{
    Task *building = tsk_create_last_from(task, building_main, 0);
    TitleBuildingWork *L;
    ObjSolid *model;

    if (building == NULL) {
        return NULL;
    }

    L = TITLE_BUILDING_WORK(building);
    model = okutani_add_solid(building, ANIME_MODEL(model_dl), g_title_edge_dl, 0.0f, 0.0f, 0.0f, 0,
                              0, 0, 0.1f, 0.1f, 0.1f, file_id, 0);
    L->x = L->y = L->z = 0.0f;
    model->sx = model->sy = model->sz = 1.0f;
    PRINTF(("building_new success\n"));

    return building;
}

void *building_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("building_delete success\n"));
    return NULL;
}

void building_set_pos(Task *task, float x, float y, float z)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void building_set_vel(Task *task, float vx, float vy, float vz)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    L->vel_x = vx;
    L->vel_y = vy;
    L->vel_z = vz;
}

void building_scale(Task *task, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= scale;
    model->sy *= scale;
    model->sz *= scale;
}

void building_get_pos(Task *task, float *x, float *y, float *z)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void building2_main(Task *task, ObjSolid *obj)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    L->x += L->vel_x;
    L->y += L->vel_y;
    L->z += L->vel_z;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *building2_new(Task *task)
{
    Task *building = tsk_create_last_from(task, building2_main, 0);
    TitleBuildingWork *L;
    ObjSolid *model;

    if (building == NULL) {
        return NULL;
    }

    L = TITLE_BUILDING_WORK(building);
    model = okutani_add_solid(building, (unsigned int)g_title_town_anim_BB8 + ANIME_KIND_ANIME,
                              g_title_edge_dl, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f,
                              FILE_TITLE_TOWN, 0);
    L->x = L->y = L->z = 0.0f;
    model->sx = model->sy = model->sz = 0.5f;
    L->vel_x -= 0.2;
    PRINTF(("building2_new success\n"));

    return building;
}

void *building2_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("building2_delete success\n"));
    return NULL;
}

void building2_set_pos(Task *task, float x, float y, float z)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void building2_set_unused(Task *task, unsigned short value)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    L->unused = value;
}

void building2_get_pos(Task *task, float *x, float *y, float *z)
{
    TitleBuildingWork *L = TITLE_BUILDING_WORK(task);

    *x = L->x;
    *y = L->y;
    *z = L->z;
}

void logo_main(Task *task, ObjSolid *obj)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    if (L->fade_count != 0) {
        if (--L->fade_count == 0) {
            L->alpha = L->target_alpha;
        } else {
            L->alpha += L->alpha_step;
        }

        if (L->alpha == 255.0f) {
            logo_make_edge_dl((Gfx *)L->dl, 0, 0, 0, 255);
            logo_set_opaque(task);
        } else {
            logo_make_xlu_dl((Gfx *)L->dl, 0, 0, 0, L->alpha);
        }
    }

    if (0.001 < L->zoom_speed) {
        if (ABS_DIFF(L->zoom_target, obj->sz) < L->zoom_speed) {
            obj->sz = L->zoom_target;
            L->zoom_speed = 0.0f;
        } else if (L->zoom_target < obj->sz) {
            obj->sz -= L->zoom_speed;
        } else {
            obj->sz += L->zoom_speed;
        }
    }

    L->x += L->vel_x;
    L->y += L->vel_y;
    L->z += L->vel_z;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
    obj->sx = obj->sy = obj->sz;
}

Task *logo_new(Task *task)
{
    Task *logo = tsk_create_last_from(task, logo_main, 0);
    ObjSolid *model;
    TitleLogoWork *L;

    if (logo == NULL) {
        return NULL;
    }

    L = TITLE_LOGO_WORK(logo);
    L->alpha = 0.0f;
    model =
        okutani_add_solid(logo, ANIME_MODEL(g_logo_dl),
                          (Gfx *)((unsigned int)logo_make_inter_dl((Gfx *)L->dl, 0, 0, 0, L->alpha)
                                  | ANIME_GLIST_COPY),
                          0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_LOGO, 0);
    model->header.pri = 7;
    L->x = L->y = L->z = L->vel_x = L->vel_y = L->vel_z = 0.0f;
    model->sx = model->sy = model->sz = 0.1f;
    PRINTF(("logo_new success\n"));

    return logo;
}

void *logo_delete(Task *task)
{
    tsk_kill_with_children(task);
    PRINTF(("logo_delete success\n"));
    return NULL;
}

void logo_set_pos(Task *task, float x, float y, float z)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void logo_get_pos(Task *task, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    *x = model->tx;
    *y = model->ty;
    *z = model->tz;
}

void logo_set_vel(Task *task, float vx, float vy, float vz)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    L->vel_x = vx;
    L->vel_y = vy;
    L->vel_z = vz;
}

void logo_scale(Task *task, float scale)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= scale;
    model->sy *= scale;
    model->sz *= scale;
}

void logo_set_fade_frames(Task *task, int frames)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    L->fade_frames = frames;
}

void logo_fade_to(Task *task, int target)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    L->target_alpha = target;
    L->fade_count = L->fade_frames;
    L->alpha_step = (target - L->alpha) / L->fade_frames;
}

void logo_nop(void) {}

void logo_set_alpha(Task *task, int level)
{
    TitleLogoWork *L = TITLE_LOGO_WORK(task);

    L->alpha = level;
    if (L->alpha == 255.0f) {
        logo_make_edge_dl((Gfx *)L->dl, 0, 0, 0, 255);
        logo_set_opaque(task);
    } else {
        logo_make_xlu_dl((Gfx *)L->dl, 0, 0, 0, L->alpha);
    }
}

void logo_set_opaque(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->init_glist = g_title_logo_opa_dl;
}

Gfx *logo_make_xlu_dl(Gfx *dl, int r, int g, int b, int a)
{
    Gfx *start = dl;

    gSPDisplayList(dl++, g_title_xlu_dl);
    gDPSetEnvColor(dl++, r, g, b, a);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return start;
}

Gfx *logo_make_inter_dl(Gfx *dl, int r, int g, int b, int a)
{
    Gfx *start = dl;

    gSPDisplayList(dl++, g_title_inter_dl);
    gDPSetEnvColor(dl++, r, g, b, a);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return start;
}

Gfx *logo_make_edge_dl(Gfx *dl, int r, int g, int b, int a)
{
    Gfx *start = dl;

    gSPDisplayList(dl++, g_title_edge_dl);
    gDPSetEnvColor(dl++, r, g, b, a);
    gDPSetColorDither(dl++, G_CD_DISABLE);
    gSPEndDisplayList(dl++);
    osWritebackDCache(start, (unsigned int)start - (unsigned int)dl);

    return start;
}

void logo_nop_2(void) {}

void title_tube_main(Task *task, ObjSolid *obj) {}

void title_tube_nop(void) {}

void title_tube_set_rot(Task *task, float rot)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->ry = rot;
}

Task *title_tube_new(Task *task, float x, float y, float z)
{
    Task *tube = tsk_create_last_from(task, title_tube_main, 0);

    if (tube == NULL) {
        return NULL;
    }

    okutani_add_solid(tube, ANIME_MODEL(g_geton_machinery_tube_dl), g_title_fog_dl, x, y, z, 0, 0,
                      0, 0.3f, 0.3f, 0.3f, FILE_GETON_MACHINERY, 0);
    return tube;
}

void *title_tube_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void title_foot_main(Task *task, ObjSolid *obj)
{
    TitleFootWork *L = TITLE_FOOT_WORK(task);
    Gwords *dl;
    float last;

    if (0.001 < L->rise_speed) {
        if (ABS_DIFF(L->target_y, L->y) < L->rise_speed) {
            L->y = L->target_y;
            L->rise_speed = 0.0f;
        } else if (L->target_y < L->y) {
            L->y -= L->rise_speed;
        } else {
            L->y += L->rise_speed;
        }
    }

    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->model->time += L->anim_speed;

    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
            PRINTF(("Frame: %.1f\n", L->model->time));
        } else {
            L->model->time = last;
            PRINTF(("Frame: %.1f\n", L->model->time));
        }
    }

    PRINTF(("POS=(%.1f, %.1f, %.1f), ry=0x%03x, scale=%.2f, frame=%.1f\n", L->x, L->y, L->z,
            L->model->ry, L->model->sx, L->model->time));
    dl = L->dl;
    L->model->init_glist = (Gfx *)((unsigned int)L->dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    gSPDisplayList(dl++, g_title_scroll_dl);
    gDPPipeSync(dl++);
    GDP_LOAD_SCROLLED_BLOCK(dl++, g_geton_machinery_tex_15, 0, G_TX_RENDERTILE, G_IM_FMT_RGBA,
                            G_IM_SIZ_16b, 32, 64, L->scroll, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, 5, 6, G_TX_NOLOD, G_TX_NOLOD);
    gSPEndDisplayList(dl++);

    ANIME_WRITEBACK(L->model->init_glist, L->dl);
    L->scroll += 2;
}

void title_foot_set_frames(Task *task, float frames)
{
    TitleFootWork *L = TITLE_FOOT_WORK(task);

    L->frames = frames;
}

void title_foot_set_anim(Task *task, int mode)
{
    TitleFootWork *L = TITLE_FOOT_WORK(task);

    if (mode == 5) {
        L->loop = 0;
        L->anim_speed = 0.2f;
        L->model->AModel = (unsigned int)g_geton_machinery_foot_anim + ANIME_KIND_ANIME;
    }

    L->model->time = 0.0f;
}

void title_foot_nop(void) {}

void title_foot_rise_to(Task *task, float target)
{
    TitleFootWork *L = TITLE_FOOT_WORK(task);

    L->target_y = target;
    L->rise_speed = ABS_DIFF(L->target_y, L->y) / L->frames;
}

Task *title_foot_new(Task *task, float x, float y, float z)
{
    Task *foot = tsk_create_last_from(task, title_foot_main, 0);

    if (foot == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    // clang-format off
    TITLE_FOOT_WORK(foot)->x = x; TITLE_FOOT_WORK(foot)->y = y; TITLE_FOOT_WORK(foot)->z = z;
    // clang-format on
    TITLE_FOOT_WORK(foot)->model = okutani_add_solid(
        foot, (unsigned int)g_geton_machinery_foot_anim + ANIME_KIND_ANIME, g_title_scroll_dl, x, y,
        z, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
    return foot;
}

void *title_foot_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void title_arm_main(Task *task, ObjSolid *obj)
{
    TitleArmWork *L = TITLE_ARM_WORK(task);
    Gwords *dl;
    float last;
    int i;

    L->loop = 1;
    L->anim_speed = 0.1f;

    for (i = 0; i < 5; i++) {
        L->models[i]->time += L->anim_speed;
        last = anime_get_frame_count(L->models[i]) - 1.0f;
        if (last < L->models[i]->time) {
            if (L->loop == 1) {
                L->models[i]->time = 0.0f;
            } else {
                L->models[i]->time = last;
            }
        }
    }

    dl = L->dl;

    for (i = 0; i < 5; i++) {
        L->models[i]->init_glist = ANIME_COPY_GLIST(dl, 0);
    }

    gSPDisplayList(dl++, g_title_scroll_dl);
    gDPPipeSync(dl++);
    GDP_LOAD_SCROLLED_BLOCK(dl++, g_geton_machinery_tex_15, 0, G_TX_RENDERTILE, G_IM_FMT_RGBA,
                            G_IM_SIZ_16b, 32, 64, L->scroll, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, 5, 6, G_TX_NOLOD, G_TX_NOLOD);
    gSPEndDisplayList(dl++);

    ANIME_WRITEBACK(L->models[0]->init_glist, dl);
    L->scroll++;
}

Task *title_arm_new(Task *task, float x, float y, float z)
{
    Task *arm = tsk_create_last_from(task, title_arm_main, 0);
    TitleArmWork *L;
    ObjSolid *model;
    int i;
    unsigned int dl = (unsigned int)g_title_scroll_dl;

    if (arm == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    L = TITLE_ARM_WORK(arm);
    L->models[0] = okutani_add_solid(
        arm, (unsigned int)g_geton_machinery_arm_1_anim + ANIME_KIND_ANIME, (Gfx *)dl, x, y, z, 0,
        0x300, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);

    for (i = 1; i < 5; i++) {
        model = okutani_add_solid(
            arm, (unsigned int)g_geton_machinery_arm_2_anim + ANIME_KIND_ANIME, (Gfx *)dl, x,
            y + (i - 1) * 18.0, z, 0, 0x300, 0, 0.1f, 0.1f, 0.1f, FILE_GETON_MACHINERY, 0);
        L->models[i] = model;
        model->time = i * (float)2;
    }

    return arm;
}

void *title_arm_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void title_body_main(Task *task, ObjSolid *obj)
{
    TitleBodyWork *L = TITLE_BODY_WORK(task);
    Gwords *dl;
    float frames;
    float last;

    L->loop = 1;
    L->anim_speed = 0.1f;
    L->model->time += L->anim_speed;
    dl = L->dl;

    frames = anime_get_frame_count(L->model);
    last = frames - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    if (L->alpha_speed > 0.001) {
        if (ABS(L->target_alpha - L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    L->model->init_glist = (Gfx *)((unsigned int)dl | ANIME_GLIST_COPY);
    gSPDisplayList(dl++, g_title_scroll_dl);
    gDPPipeSync(dl++);
    gDPSetCycleType(dl++, G_CYC_2CYCLE);

    GDP_LOAD_SCROLLED_BLOCK(dl++, g_geton_machinery_tex_1, 0, G_TX_RENDERTILE, G_IM_FMT_RGBA,
                            G_IM_SIZ_16b, 64, 32, 0, L->scroll / 2, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_WRAP, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPTexture(dl++, 0x1000, 0x0800, 0, G_TX_RENDERTILE, G_ON);
    gDPSetEnvColor(dl++, L->alpha, L->alpha, L->alpha, L->alpha);
    gDPSetCombineLERP(dl++, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, COMBINED, 0, ENVIRONMENT, 0, 0, 0,
                      0, COMBINED);
    gDPSetRenderMode(dl++, G_RM_PASS, G_RM_AA_ZB_TEX_EDGE2);
    gDPSetAlphaCompare(dl++, G_AC_NONE);
    gSPEndDisplayList(dl++);
    L->scroll++;
}

void title_body_set_frames(Task *task, float frames)
{
    TitleBodyWork *L = TITLE_BODY_WORK(task);

    L->frames = frames;
}

void title_body_fade_to(Task *task, unsigned char target)
{
    TitleBodyWork *L = TITLE_BODY_WORK(task);

    L->target_alpha = target;
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *title_body_new(Task *task, float x, float y, float z)
{
    Task *body = tsk_create_last_from(task, title_body_main, 0);
    TitleBodyWork *L;
    ObjSolid *model;

    if (body == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    L = TITLE_BODY_WORK(body);
    model = okutani_add_solid(body, (unsigned int)g_geton_machinery_body_anim + ANIME_KIND_ANIME,
                              g_title_scroll_dl, x, y, z, 0, 0, 0, 0.08f, 0.08f, 0.08f,
                              FILE_GETON_MACHINERY, 0);
    L->model = model;
    L->alpha = 255.0f;
    model = (ObjSolid *)body->obj_head;
    model->time = 2.0f;

    return body;
}

void *title_body_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void title_bust_main(Task *task, ObjSolid *obj)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);
    float last;
    Gfx *dl = L->dl;

    L->model->time += L->anim_speed;
    last = anime_get_frame_count(L->model) - 1.0f;
    if (last < L->model->time) {
        if (L->loop == 1) {
            L->model->time = 0.0f;
        } else {
            L->model->time = last;
        }
    }

    L->eyes->time += L->anim_speed;
    last = anime_get_frame_count(L->eyes) - 1.0f;
    if (last < L->eyes->time) {
        if (L->loop == 1) {
            L->eyes->time = 0.0f;
        } else {
            L->eyes->time = last;
        }
    }

    if (0.001 < L->step_x) {
        if (ABS_DIFF(L->target_x, L->x) < L->step_x) {
            L->x = L->target_x;
            L->step_x = 0.0f;
        } else if (L->target_x < L->x) {
            L->x -= L->step_x;
        } else {
            L->x += L->step_x;
        }
    }

    if (0.001 < L->step_y) {
        if (ABS_DIFF(L->target_y, L->y) < L->step_y) {
            L->y = L->target_y;
            L->step_y = 0.0f;
        } else if (L->target_y < L->y) {
            L->y -= L->step_y;
        } else {
            L->y += L->step_y;
        }
    }

    if (0.001 < L->step_z) {
        if (ABS_DIFF(L->target_z, L->z) < L->step_z) {
            L->z = L->target_z;
            L->step_z = 0.0f;
        } else if (L->target_z < L->z) {
            L->z -= L->step_z;
        } else {
            L->z += L->step_z;
        }
    }

    L->model->ry = L->rot_y;
    L->model->tx = L->x;
    L->model->ty = L->y;
    L->model->tz = L->z;
    L->eyes->ry = L->rot_y;
    L->eyes->tx = L->x;
    L->eyes->ty = L->y;
    L->eyes->tz = L->z;

    if (0.000001 < L->scale_step) {
        if (ABS_DIFF(L->target_scale, L->model->sz) < L->scale_step) {
            L->model->sz = L->target_scale;
            L->scale_step = 0.0f;
        } else if (L->target_scale < L->model->sz) {
            L->model->sz -= L->scale_step;
        } else {
            L->model->sz += L->scale_step;
        }
    }

    L->eyes->sx = L->eyes->sy = L->eyes->sz = L->model->sx = L->model->sy = L->model->sz;

    if (0.001 < L->alpha_step) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_step) {
            L->alpha = L->target_alpha;
            L->alpha_step = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_step;
        } else {
            L->alpha += L->alpha_step;
        }

        if (L->alpha < 0.001) {
            tsk_kill_self_and_children();
            return;
        }
    }

    if (0.001 < L->eye_alpha_step) {
        if (ABS_DIFF(L->target_eye_alpha, L->eye_alpha) < L->eye_alpha_step) {
            L->eye_alpha = L->target_eye_alpha;
            L->eye_alpha_step = 0.0f;
        } else if (L->target_eye_alpha < L->eye_alpha) {
            L->eye_alpha -= L->eye_alpha_step;
        } else {
            L->eye_alpha += L->eye_alpha_step;
        }
    }

    L->model->init_glist = ANIME_COPY_GLIST(dl, 0);
    L->eyes->init_glist = ANIME_COPY_GLIST(dl, 0);

    if ((unsigned int)L->alpha >= 255) {
        gSPDisplayList(dl++, g_title_edge_dl);
    } else {
        gSPDisplayList(dl++, g_title_bust_xlu_dl);
    }

    gDPSetEnvColor(dl++, 0, 0, 0, L->alpha);
    gSPEndDisplayList(dl++);

    ANIME_WRITEBACK(L->model->init_glist, dl);

    if (L->eye_alpha_set != 0) {
        L->eyes->init_glist = ANIME_COPY_GLIST(dl, 0);

        if ((unsigned int)L->eye_alpha >= 255) {
            gSPDisplayList(dl++, g_title_edge_dl);
        } else {
            gSPDisplayList(dl++, g_title_bust_xlu_dl);
        }

        gDPSetEnvColor(dl++, 0, 0, 0, L->eye_alpha);
        gSPEndDisplayList(dl++);
        ANIME_WRITEBACK(L->model->init_glist, dl);
    }
}

void title_bust_set_anim(Task *task, int anim)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    switch (anim) {
        case TITLE_IMPACT_RAISE_HEAD:
            L->loop = 0;
            L->anim_speed = 0.2f;
            L->model->AModel = (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME;
            L->eyes->AModel = (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME;
            break;

        case TITLE_IMPACT_HEAD_RAISED:
            L->loop = 0;
            L->anim_speed = 0.0f;
            L->model->AModel = (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME;
            L->eyes->AModel = (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME;
            L->model->time = anime_get_frame_count(L->model) - 1.0f;
            L->eyes->time = anime_get_frame_count(L->eyes) - 1.0f;
            return;
    }

    L->model->time = 0.0f;
    L->eyes->time = 0.0f;
}

void title_bust_nop(void) {}

void title_bust_move_to(Task *task, float x, float y, float z)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->target_x = x;
    L->target_y = y;
    L->target_z = z;
    L->step_x = ABS_DIFF(L->target_x, L->x) / L->frames;
    L->step_y = ABS_DIFF(L->target_y, L->y) / L->frames;
    L->step_z = ABS_DIFF(L->target_z, L->z) / L->frames;
}

void title_bust_nop_2(void) {}

void title_bust_set_frames(Task *task, float frames)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->frames = frames;
}

void title_bust_scale_to(Task *task, float scale)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->target_scale = scale;
    L->scale_step = ABS_DIFF(L->target_scale, L->model->sz) / L->frames;
}

void title_bust_set_scale(Task *task, float scale)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->model->sx = L->model->sy = L->model->sz = scale;
    L->eyes->sx = L->eyes->sy = L->eyes->sz = scale;
}

void title_bust_fade_to(Task *task, unsigned char alpha)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->target_alpha = alpha;
    L->alpha_step = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

void title_bust_set_alpha(Task *task, unsigned char alpha)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->alpha = alpha;
}

void title_bust_fade_eyes_to(Task *task, unsigned char value)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->target_eye_alpha = value;
    L->eye_alpha_step = ABS_DIFF(L->target_eye_alpha, L->eye_alpha) / L->frames;
    L->eye_alpha_set = 1;
}

void title_bust_set_eye_alpha(Task *task, unsigned char value)
{
    TitleBustWork *L = TITLE_BUST_WORK(task);

    L->eye_alpha = value;
    L->eye_alpha_set = 1;
}

Task *title_bust_new(Task *task, float x, float y, float z)
{
    Task *bust = tsk_create_last_from(task, title_bust_main, 0);
    TitleBustWork *work;

    if (bust == NULL) {
        PRINTF(("Error: task work が確保出来ませんでした \n"));
        return NULL;
    }

    work = amem_alloc(g_sys->memory_blocks, sizeof(TitleBustWork));
    TITLE_BUST_WORK(bust) = work;
    work->model =
        okutani_add_solid(bust, (unsigned int)g_impact_bust_anim_37C + ANIME_KIND_ANIME,
                          g_title_edge_dl, x, y, z, 0, 0, 0, 0.3f, 0.3f, 0.3f, FILE_IMPACT_BUST, 0);
    work->eyes =
        okutani_add_solid(bust, (unsigned int)g_impact_bust_anim_3C8 + ANIME_KIND_ANIME,
                          g_title_edge_dl, x, y, z, 0, 0, 0, 0.3f, 0.3f, 0.3f, FILE_IMPACT_BUST, 0);
    work->x = x;
    work->y = y;
    work->z = z;
    work->alpha = 255.0f;

    return bust;
}

void *title_bust_delete(Task *task)
{
    amem_free(g_sys->memory_blocks, TITLE_BUST_WORK(task));
    tsk_kill_with_children(task);
}

void bg_main(Task *task, ObjSolid *obj)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    if (L->timer > 0) {
        L->scroll_x += L->vel_x;
        L->timer--;
        L->scroll_y += L->vel_y;
    }

    L->image->u = L->base_x + L->scroll_x;
    L->image->v = L->base_y + L->scroll_y;
}

Task *bg_new(Task *task)
{
    Task *bg = tsk_create_last_from(task, bg_main, 0);
    TitleBgWork *L;

    if (bg == NULL) {
        return NULL;
    }

    L = TITLE_BG_WORK(bg);
    L->image = (ObjGbg *)obj_alloc_back(bg, OBJ_KIND_GBG, 1);
    if (L->image == NULL) {
        PRINTF(("Error: in bg_new\n"));
        return NULL;
    }

    L->image->flags = GBG_PANORAMA | GBG_8B | GBG_CI;
    L->scroll_x = 0.0f;
    L->image->u = 0.0f;
    L->scroll_y = 0.0f;
    L->image->v = 0.0f;
    L->image->file_id = FILE_BACKDROP_1;
    L->image->header.pri = 1;
    L->image->tex_width = 640;
    L->image->tex_height = 240;
    L->image->w = 319.0f;
    L->image->h = 239.0f;

    PRINTF(("bg_new (%08x)\n", bg));
    return bg;
}

void *bg_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void bg_nop(void) {}

void bg_nop_2(void) {}

void bg_nop_3(void) {}

void bg_set_scroll(Task *task, float x, float y)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    L->scroll_x = x;
    L->scroll_y = y;
}

void bg_set_base(Task *task, float x, float y)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    L->base_x = x;
    L->base_y = y;
}

void bg_set_file(Task *task, int file_id)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    L->image->file_id = file_id;
}

void bg_get_size(Task *task, int *width, int *height)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    *width = L->image->tex_width;
    *height = L->image->tex_height;
}

void bg_get_scroll(Task *task, float *x, float *y)
{
    TitleBgWork *L = TITLE_BG_WORK(task);

    *x = L->scroll_x;
    *y = L->scroll_y;
}

Task *bgn_new(Task *task)
{
    Task *bg = tsk_create_last_from(task, bg_main, 0);
    TitleBgWork *L;

    if (bg == NULL) {
        return NULL;
    }

    L = TITLE_BG_WORK(bg);
    L->image = (ObjGbg *)obj_alloc_back(bg, OBJ_KIND_GBG, 1);
    if (L->image == NULL) {
        PRINTF(("Error: in bgn_new\n"));
        return NULL;
    }

    L->image->flags = GBG_8B | GBG_CI;
    L->scroll_x = 0.0f;
    L->image->u = 0.0f;
    L->scroll_y = 0.0f;
    L->image->v = 0.0f;
    L->image->file_id = FILE_TITLE_BACK_TEX;
    L->image->header.pri = 1;
    L->image->tex_width = 320;
    L->image->tex_height = 240;
    L->image->w = 319.0f;
    L->image->h = 239.0f;
    L->image->x = 0.0f;
    L->image->y = 0.0f;
    L->image->min_x = 0;
    L->image->min_y = 0;
    L->image->max_x = 319;
    L->image->max_y = 239;

    return bg;
}

void *bgn_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

void bgn_nop(void) {}

void bgn_nop_2(void) {}

void title_fade_main(Task *task, ObjSolid *obj)
{
    TitleFadeWork *L = TITLE_FADE_WORK(task);

    switch (L->phase) {
        case 0:
            L->level += L->step;

            if (L->level > L->target) {
                L->level = L->target;
                L->hold_count = L->hold_frames;
                L->phase++;
            } else {
                break;
            }

        case 1:
            L->level = L->target;

            if (L->hold_count == -1) {
                L->phase = 3;
            } else if (L->hold_count-- == 0) {
                L->phase++;

                if (L->fall_frames != 0) {
                    L->step = (float)L->target / L->fall_frames;
                } else {
                    L->step = L->target;
                }
            } else {
                break;
            }

        case 2:
            L->level -= L->step;

            if (L->level <= 0.0f) {
                L->level = 0.0f;
                obj_alloc_free_all(task);
                L->phase++;
            } else {
                break;
            }

        case 3:
            L->running = 0;

            if (L->destroy) {
                title_fade_delete(task);
            }
            break;
    }

    g_sys->fade->a = L->level;
}

Task *title_fade_new(Task *task, int r, int g, int b, int target, int rise_frames, int hold_frames,
                     int fall_frames)
{
    Task *fade = (*tsk_create_last_from)(task, title_fade_main, 0);
    TitleFadeWork *L;

    if (fade == NULL) {
        return NULL;
    }

    (*fade_create)(fade);
    g_sys->fade->r = r;
    g_sys->fade->g = g;
    g_sys->fade->b = b;
    g_sys->fade->a = 0;

    L = TITLE_FADE_WORK(fade);
    L->rise_frames = rise_frames;
    L->hold_frames = hold_frames;
    L->fall_frames = fall_frames;
    L->target = target;

    if (rise_frames != 0) {
        L->step = (float)L->target / rise_frames;
    } else {
        L->step = 256.0f;
    }

    L->running = 1;
    return fade;
}

void title_fade_nop(void) {}

void title_fade_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
}

void title_fade_auto_delete(Task *task)
{
    TitleFadeWork *L = TITLE_FADE_WORK(task);

    L->destroy = 1;
}

int title_demo_load_files(int scene)
{
    static unsigned short demo_files_1[] = {
        FILE_SC_KAGEYAMA_TLB, FILE_BACKDROP_3, FILE_GOEMON_DEMO,    FILE_METAL_TEX,
        FILE_EBISUMARU_DEMO,  FILE_CAMERA_TEX, FILE_TITLE_BACK_TEX, FILE_TITLE_TOWN,
        FILE_TITLE_HOUSE,     FILE_BACKDROP_1, FILE_LOGO,           0
    };
    static unsigned short demo_files_2[] = {
        FILE_IMPACT_DEMO, FILE_YAE_DEMO, FILE_SASUKE_DEMO, FILE_KUNAI_TEX, 0, 0, 0, 0
    };
    static unsigned short demo_files_7[] = { FILE_IMPACT_BUST, FILE_GETON_MACHINERY, 0, 0 };
    static unsigned short demo_files_8[] = { FILE_BACKDROP_3,      FILE_TITLE_FIELD,
                                             FILE_TITLE_KASHIWAGI, FILE_IMPACT_DEMO,
                                             FILE_BACKDROP_1,      0 };
    static unsigned short demo_files_9[] = { FILE_YAE_DEMO, FILE_SASUKE_DEMO, FILE_TITLE_HOUSE, 0 };
    static unsigned short *demo_loading = NULL;
    static int demo_load_step = 1;
    int done = 1;

    if (demo_loading != NULL) {
        if (demo_load_step <= 0 || demo_load_step >= 4) {
            demo_load_step = 1;
        }
        if (!wave_uty_load_step_by(demo_loading, demo_load_step)) {
            return 1;
        }

        demo_load_step = 1;
        demo_loading = NULL;
        return 0;
    }

    switch (scene) {
        case 1:
            wave_uty_load_list(demo_files_1);
            break;

        case 2:
        case 3:
            wave_uty_clear_file(FILE_BACKDROP_1);
            demo_load_step = 1;
            done = wave_uty_load_step_by(demo_loading = demo_files_2, demo_load_step);
            break;

        case 7:
            wave_uty_clear_file(FILE_IMPACT_DEMO);
            demo_load_step = 1;
            done = wave_uty_load_step_by(demo_loading = demo_files_7, demo_load_step);
            break;

        case 8:
            wave_uty_clear_file(FILE_TITLE_BACK_TEX);
            demo_load_step = 2;
            done = wave_uty_load_step_by(demo_loading = demo_files_8, demo_load_step);
            break;

        case 9:
            demo_load_step = 1;
            done = wave_uty_load_step_by(demo_loading = demo_files_9, demo_load_step);
            break;

        case 10:
            break;
    }

    if (!done) {
        return 1;
    }

    demo_loading = NULL;
    return 0;
}

// Defined here to match the order of .data
unsigned short g_title_files[] = {
    FILE_TITLE_TOWN,      FILE_BACKDROP_1, FILE_LOGO, FILE_START_OPTION,
    FILE_GETON_MACHINERY, FILE_GLOGO,      0
};

Vtx g_title_cursor_vtx[] = {
    { { { -40, -8, 0 }, 0, { 0, 0 }, { 0, 0, 0x7F, 0xFF } } },
    { { { -40, 8, 0 }, 0, { 0, 0 }, { 0, 0, 0x7F, 0xFF } } },
    { { { 40, 8, 0 }, 0, { 0, 0 }, { 0, 0, 0x7F, 0xFF } } },
    { { { 40, -8, 0 }, 0, { 0, 0 }, { 0, 0, 0x7F, 0xFF } } },
};

Gfx g_title_cursor_setup_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_LIGHTING | G_TEXTURE_GEN
                          | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetCombineMode(G_CC_PRIMITIVE, G_CC_PRIMITIVE),
    gsDPSetPrimColor(0, 0, 0, 0, 128, 128),
    gsSPEndDisplayList(),
};

Gfx g_title_cursor_dl[] = {
    gsSPVertex(g_title_cursor_vtx, 4, 0),
    gsSP2Triangles(2, 1, 0, 0, 3, 2, 0, 0),
    gsSPEndDisplayList(),
};

void title_demo_init(Task *task, ObjSolid *obj)
{
    title_demo_new(task);
    tsk_chg(tsk_nop);
}

void title_scene_main(Task *task, ObjSolid *obj)
{
    TitleSceneWork *L = TITLE_SCENE_WORK(task);
    int i;
    float x;
    float y;
    float z;

    switch (L->phase) {
        case 0:
            L->sun = title_sun_new(task, 0.0f, 30.0f, -600.0f);

            for (i = 0; i < 2; i++) {
                L->building2[i] = building2_new(task);
                building2_set_pos(L->building2[i], i * 450 + 130, -50.0f, 0.0f);
            }

            for (i = 0; i < 2; i++) {
                L->buildings1[i] = building_new(task, g_title_town_dl_A1B0, FILE_TITLE_TOWN);
                building_set_pos(L->buildings1[i], i * 290, -50.0f, -250.0f);
                building_scale(L->buildings1[i], 0.5f);
                building_set_vel(L->buildings1[i], -0.2f, 0.0f, 0.0f);
            }

            for (i = 0; i < 3; i++) {
                L->buildings2[i] = building_new(task, g_title_town_dl_E310, FILE_TITLE_TOWN);
                building_set_pos(L->buildings2[i], i * 400 - 50, -50.0f, -500.0f);
                building_scale(L->buildings2[i], 0.5f);
                building_set_vel(L->buildings2[i], -0.2f, 0.0f, 0.0f);
            }

            for (i = 0; i < 2; i++) {
                L->buildings3[i] = building_new(task, g_title_town_dl_E808, FILE_TITLE_TOWN);
                building_set_pos(L->buildings3[i], i * 500, -50.0f, 40.0f);
                building_scale(L->buildings3[i], 0.5f);
                building_set_vel(L->buildings3[i], -0.2f, 0.0f, 0.0f);
            }

            L->logo = logo_new(task);
            logo_scale(L->logo, 3.7155557f);

#if defined(JAPAN_0) || defined(JAPAN_1)
            logo_set_pos(L->logo, 0.0f, -32.0f, -160.0f);
#else
            logo_set_pos(L->logo, 0.0f, -16.0f, -160.0f);
#endif

            logo_set_alpha(L->logo, 255);
            ((ObjSolid *)L->logo->obj_head)->ry = 0x200;
            ((ObjSolid *)L->logo->obj_head)->rz = 0x200;
            logo_set_opaque(L->logo);
            title_copyright_new(task);
            L->phase++;
            break;

        case 1:
            for (i = 0; i < 2; i++) {
                building2_get_pos(L->building2[i], &x, &y, &z);

                if (x < -350.0f) {
                    building2_set_pos(L->building2[i], x + 900.0f, y, z);
                }
            }

            for (i = 0; i < 2; i++) {
                building_get_pos(L->buildings1[i], &x, &y, &z);

                if (x < -300.0f) {
                    building_set_pos(L->buildings1[i], x + 580.0f, y, z);
                }
            }

            for (i = 0; i < 3; i++) {
                building_get_pos(L->buildings2[i], &x, &y, &z);

                if (x < -600.0f) {
                    building_set_pos(L->buildings2[i], x + 1200.0f, y, z);
                }
            }

            for (i = 0; i < 2; i++) {
                building_get_pos(L->buildings3[i], &x, &y, &z);

                if (x < -400.0f) {
                    PRINTF(("手前の建物 %d\n", i));
                    building_set_pos(L->buildings3[i], x + 1000.0f, y, z);
                }
            }
            break;
    }
}

Task *title_new(Task *task)
{
    Task *scene = tsk_create_last_from(task, title_scene_main, 0);
    TitleSceneWork *L;
    AnimeCam *key;

    PRINTF(("title_new start\n"));

    if (scene == NULL) {
        return NULL;
    }

    wave_uty_load_list(g_title_files);
    g_sys->retraces_per_game_step = 1;
    anime_set_default_ambient(255, 255, 255);
    L = TITLE_SCENE_WORK(scene);
    L->light = dralig_create(scene, 0);
    dralig_set_dir(L->light, 100.0f, 100.0f, 100.0f);
    dralig_set_color(L->light, 255, 255, 255);
    dralig_set_ambient(L->light, 255, 255, 255);

    L->camera = dracam_create(scene, 0);
    dracam_set_view(L->camera, 3200);
    dracam_set_pos(L->camera, -2.0f, 1.0f, 208.0f);
    dracam_set_ipos(L->camera, 0.0f, -12.0f, 53.0f);
    key = dracam_get_cam(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 0;
    key->scissor2 = 320;
    key->scissor3 = 240;
    key->far = 2000.0f;

    L->ortho_camera = dracam_create(scene, 6);
    key = dracam_get_cam(L->ortho_camera);
    key->scissor0 = 0;
    key->scissor1 = 0;
    key->scissor2 = 320;
    key->scissor3 = 240;
    key->flags = 0x1;
    key->far = 2000.0f;

    L->start_selects[0] = start_select_new(scene);
#if defined(JAPAN_0) || defined(JAPAN_1)
    start_select_set_pos(L->start_selects[0], -50.0f, 69.0f, -100.0f);
#else
    start_select_set_pos(L->start_selects[0], -50.0f, 59.0f, -100.0f);
#endif

    start_select_set_model(L->start_selects[0], (unsigned int)g_start_option_dl_40);
    L->start_selects[1] = start_select_new(scene);
#if defined(JAPAN_0) || defined(JAPAN_1)
    start_select_set_pos(L->start_selects[1], 32.0f, 69.0f, -100.0f);
#else
    start_select_set_pos(L->start_selects[1], 32.0f, 59.0f, -100.0f);
#endif

    start_select_set_model(L->start_selects[1], (unsigned int)g_start_option_dl_120);
    PRINTF(("title_new success (%08x)\n", scene));
    return scene;
}

void *title_delete(Task *task)
{
    tsk_kill_with_children(task);
    return NULL;
}

Task *title_copyright_new(Task *task)
{
    Task *copyright = tsk_create_last_from(task, tsk_nop, 0);
    ObjGbg *image;
    float x;
    float y;
    float width;
    float height;

    if (copyright == NULL) {
        return NULL;
    }

    image = (ObjGbg *)obj_alloc_back(copyright, OBJ_KIND_GBG, 1);
    if (image == NULL) {
        tsk_kill_with_children(copyright);
        return NULL;
    }

    image->flags = GBG_CLIP | GBG_RAW_DATA | GBG_CUTOUT;
    image->u = 0.0f;
    image->v = 0.0f;
    image->tex_data = (unsigned char *)GetAddress((int)g_start_option_tex_1, FILE_START_OPTION);
    image->pal_data = 0;
    image->tex_width = 221;

#if defined(JAPAN_0) || defined(JAPAN_1)
    image->tex_height = 18;
#else
    image->tex_height = 28;
#endif

    image->header.pri = 8;
    x = 40.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
    y = 200.0f;
#else
    y = 190.0f;
#endif

    width = 221.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
    height = 18.0f;
#else
    height = 28.0f;
#endif

    image->x = x;
    image->y = y;
    image->w = width;
    image->h = height;
    image->min_x = x;
    image->max_x = image->min_x + width;
    image->min_y = y;
    image->max_y = image->min_y + height;

    return copyright;
}

void tselect_main(Task *task, ObjSolid *obj)
{
    TitleSelectWork *L = TITLE_SELECT_WORK(task);
    Gwords *dl;

    if (L->decided == 1) {
        L->prim_r = (L->timer & 1) << 7;
        L->prim_g = (L->timer & 1) << 7;
    } else {
        L->prim_r = ABS(__sinf((float)L->timer / 30.0)) * 64.0f;
        L->prim_g = ABS(__sinf((float)L->timer / 30.0)) * 128.0f;
    }

    dl = L->dl;
    gSPDisplayList(dl++, g_title_cursor_setup_dl);
    gDPSetPrimColor(dl++, 0, 0, L->prim_r, L->prim_g, L->prim_b, L->prim_a);
    gSPEndDisplayList(dl++);

    osWritebackDCache(L->dl, (unsigned int)dl - (unsigned int)L->dl);
    L->timer++;
    obj->init_glist = (Gfx *)((unsigned int)L->dl | ANIME_GLIST_COPY);
    obj->ry = L->rot_y;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *tselect_new(Task *task)
{
    Task *marker = tsk_create_last_from(task, tselect_main, 0);
    TitleSelectWork *L;
    ObjSolid *model;

    if (marker == NULL) {
        return NULL;
    }

    L = TITLE_SELECT_WORK(marker);
    model = okutani_add_solid(marker, ANIME_MODEL(g_title_cursor_dl), g_title_cursor_setup_dl, 0.0f,
                              0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, 0, 0);
    model->header.pri = 8;
    model->sx = model->sy = model->sz = 1.0f;
    L->rot_y = 0x200;
    L->x = -50.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->y = 69.0f;
#else
    L->y = 59.0f;
#endif

    L->z = -100.0f;
    model->rz = 0x200;
    L->prim_r = L->prim_g = 0;
    L->prim_b = 255;
    L->prim_a = 128;
    L->mode = 0;

    PRINTF(("tselect_new success (%08x)\n", marker));
    return marker;
}

void tselect_nop(void) {}

void tselect_set_timer(Task *task, int value)
{
    TitleSelectWork *L = TITLE_SELECT_WORK(task);

    L->timer = value;
}

void tselect_set_mode(Task *task, int mode)
{
    TitleSelectWork *L = TITLE_SELECT_WORK(task);

    L->mode = mode;

    if (mode == TITLE_MENU_START) {
        L->x = -50.0f;
    } else {
        L->x = 32.0f;
    }
}

unsigned short tselect_get_mode(Task *task)
{
    TitleSelectWork *L = TITLE_SELECT_WORK(task);

    return L->mode;
}

void tselect_decide(Task *task)
{
    TitleSelectWork *L = TITLE_SELECT_WORK(task);

    L->decided = 1;
}

void start_select_main(Task *task, ObjSolid *obj)
{
    TitleStartSelectWork *L = TITLE_START_SELECT_WORK(task);

    obj->ry = L->rot_y;
    obj->tx = L->x;
    obj->ty = L->y;
    obj->tz = L->z;
}

Task *start_select_new(Task *task)
{
    Task *start_select = tsk_create_last_from(task, start_select_main, 0);
    TitleStartSelectWork *L;
    ObjSolid *model;

    if (start_select == NULL) {
        return NULL;
    }

    L = TITLE_START_SELECT_WORK(start_select);
    model = okutani_add_solid(start_select, ANIME_MODEL(g_start_option_dl_40), g_title_edge_dl,
                              0.0f, 0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, FILE_START_OPTION, 0);
    model->header.pri = 9;
    model->sx = model->sy = model->sz = 1.6f;
    L->rot_y = 0x200;
    L->x = -50.0f;

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->y = 45.0f;
#else
    L->y = 35.0f;
#endif

    L->z = -100.0f;
    model->rz = 0x200;
    PRINTF(("start_select_new success (%08x)\n", start_select));
    return start_select;
}

void start_select_nop(void) {}

void start_select_set_pos(Task *task, float x, float y, float z)
{
    TitleStartSelectWork *L = TITLE_START_SELECT_WORK(task);

    L->x = x;
    L->y = y;
    L->z = z;
}

void start_select_set_model(Task *task, unsigned int addr)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->AModel = ANIME_MODEL(addr);
}

void title_sun_main(Task *task, ObjSolid *obj)
{
    obj->rz -= 2;
    obj->rz &= ANGLE_MASK;
}

Task *title_sun_new(Task *task, float x, float y, float z)
{
    Task *sun = tsk_create_last_from(task, title_sun_main, 0);

    if (sun == NULL) {
        return NULL;
    }

    okutani_add_solid(sun, ANIME_MODEL(g_geton_machinery_rising_sun_dl), g_gfx_data_lit_opa_dl, x,
                      y, z, 0x100, 0, 0, 1.0f, 1.0f, 1.0f, FILE_GETON_MACHINERY, 0);
    return sun;
}
