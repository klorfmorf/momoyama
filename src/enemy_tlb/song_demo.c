/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/song_demo.h"
#include "demo_work.h"
#include "math_types.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/butai_light_tex/butai_light_tex.h"
#include "gfx/otukitai/otukitai.h"

#ifdef EUROPE
#define ene_util_set_anim ene_util_2_set_anim
#endif

typedef enum SongDemoStep {
    INTRO_STEP = 0,
    INTRO_STEP2 = 1,
    INTRO_STEP3 = 2,
    DANSHIN_SONG_STEP = 3,
    RANKO_SONG_STEP = 4,
    DUET_SONG_STEP = 5,
    RETINUE_LEFT_STEP = 6,
    RETINUE_RIGHT_STEP = 7,
    COLON_BARON_DANCE_STEP = 8,
    POLON_SHALON_DANCE_STEP = 9,
    STAIRS_STEP = 10,
    MELODY_STEP = 16,
    COLON_BARON_DANCE_STEP2 = 11,
    STAIRS_STEP2 = 12,
    RETINUE_DANCE_STEP = 13,
    COLON_BARON_DANCE_STEP3 = 14,
    POLON_SHALON_DANCE_STEP3 = 15,
    DUET_SONG_STEP2 = 17,
    END_STEP = 18
} SongDemoStep;

// clang-format off

// <<<<< data >>>>>
Vec3f g_song_demo_eye_path[4] = {
    { -357.0f, -126.0f, -284.0f },
    { -383.0f, -126.0f, -184.0f },
    { 189.0f, -60.0f, 198.0f },
    { 284.0f, -39.0f, 211.0f },
};

unsigned short g_song_demo_waves[] = {
    WAVE_BUTAI_LIGHT_1, WAVE_BUTAI_LIGHT_2, WAVE_DANSHIN_RANKO, WAVE_COLON, WAVE_BARON, WAVE_POLON, WAVE_SHALON, WAVE_OTUKITAI, WAVE_BUTAI, WAVE_KAIDAN, WAVE_DANSHIN_RANKO_TEX, WAVE_BARON_TEX, WAVE_OTUKITAI_UNI_TEX, WAVE_BUTAI_LIGHT_TEX, 0,
};
// clang-format on

void song_demo_init(Task *task, ObjSolid *obj)
{
    SongDemoWork *work;

    task->Edemo_work = (*amem_alloc)(g_sys->memory_blocks, sizeof(SongDemoWork));
    if (task->Edemo_work == NULL) {
        PRINTF(("歌デモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("ウェーブ展開します\n"));
    work = task->Edemo_work;
    song_demo_load_waves();
    work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    (*tsk_chg)(song_demo_set_stairs);
}

void song_demo_set_stairs(Task *task, ObjSolid *obj)
{
    SongDemoWork *work = task->Edemo_work;

    work->stairs =
        (*ene_util_2_effect_create)(task, song_demo_stairs_init, 440.0f, -20.0f, 0.0f, 0);
    if (work->stairs != NULL) {
        work->stairs->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->stairs->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    (*tsk_chg)(song_demo_wait);
}

void song_demo_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(0)) {
        if (g_cam_task->Cfreeze_pl) {
            PRINTF(("しかしＬボタンオンのためデモなし\n"));
            (*tsk_kill_self_and_children)();
        } else {
            PRINTF(("歌デモはじまります\n"));
            (*ene_talk_lock_input)();
            (*tsk_chg)(song_demo_setup);
        }
    }
}

void song_demo_setup(Task *task, ObjSolid *obj)
{
    SongDemoWork *work = task->Edemo_work;
    Task *light;
    AnimeCamera *key;

    PRINTF(("カメラ＆キャラセット\n"));
    task->Eplayer->tx = -395.0f;
    task->Eplayer->ty = -160.0f;
    task->Eplayer->tz = -27.0f;

    work->danshin =
        (*ene_util_2_effect_create)(task, song_demo_danshin_init, 480.0f, -58.0f, 10.0f, 0x3F0);
    if (work->danshin != NULL) {
        work->danshin->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->danshin->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->ranko =
        (*ene_util_2_effect_create)(task, song_demo_ranko_init, 472.0f, -58.0f, -2.0f, 0x58);
    if (work->ranko != NULL) {
        work->ranko->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->ranko->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->colon =
        (*ene_util_2_effect_create)(task, song_demo_colon_init, 179.0f, -140.0f, -154.0f, 0x3B0);
    if (work->colon != NULL) {
        work->colon->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->colon->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->baron =
        (*ene_util_2_effect_create)(task, song_demo_baron_init, 193.0f, -140.0f, -141.0f, 0x3B0);
    if (work->baron != NULL) {
        work->baron->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->baron->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->polon =
        (*ene_util_2_effect_create)(task, song_demo_polon_init, 190.0f, -140.0f, 150.0f, 0x258);
    if (work->polon != NULL) {
        work->polon->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->polon->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->shalon =
        (*ene_util_2_effect_create)(task, song_demo_shalon_init, 211.0f, -140.0f, 138.0f, 0x258);
    if (work->shalon != NULL) {
        work->shalon->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->shalon->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[0] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 473.0f, -20.0f, -100.0f, 0);
    if (work->otukitai[0] != NULL) {
        work->otukitai[0]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[0]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[1] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 473.0f, -20.0f, -120.0f, 0);
    if (work->otukitai[1] != NULL) {
        work->otukitai[1]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[1]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[2] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 472.0f, -20.0f, -140.0f, 0);
    if (work->otukitai[2] != NULL) {
        work->otukitai[2]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[2]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[3] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 481.0f, -20.0f, 104.0f, 0x200);
    if (work->otukitai[3] != NULL) {
        work->otukitai[3]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[3]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[4] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 482.0f, -20.0f, 126.0f, 0x200);
    if (work->otukitai[4] != NULL) {
        work->otukitai[4]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[4]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[5] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 482.0f, -20.0f, 149.0f, 0x200);
    if (work->otukitai[5] != NULL) {
        work->otukitai[5]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[5]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[6] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 271.0f, -139.0f, -123.0f, 0x300);
    if (work->otukitai[6] != NULL) {
        work->otukitai[6]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[6]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->otukitai[7] =
        (*ene_util_2_effect_create)(task, song_demo_otukitai_init, 271.0f, -139.0f, 130.0f, 0x300);
    if (work->otukitai[7] != NULL) {
        work->otukitai[5]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->otukitai[5]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->spotlights[0] =
        (*ene_util_2_effect_create)(task, song_demo_spotlight_init, 483.0f, 48.0f, -38.0f, 0);
    if (work->spotlights[0] != NULL) {
        work->spotlights[0]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->spotlights[0]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
        work->spotlights[0]->Espotlight_side = 0;
    }

    work->spotlights[1] =
        (*ene_util_2_effect_create)(task, song_demo_spotlight_init, 483.0f, 38.0f, 22.0f, 0);
    if (work->spotlights[1] != NULL) {
        work->spotlights[1]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->spotlights[1]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
        work->spotlights[1]->Espotlight_side = 1;
    }

    work->yellow_light =
        (*ene_util_2_effect_create)(task, song_demo_yellow_light_init, 481.0f, -32.0f, 0.0f, 0);
    if (work->yellow_light != NULL) {
        work->yellow_light->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->yellow_light->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->butai_lights[0] =
        (*ene_util_2_effect_create)(task, song_demo_butai_light_init, 415.0f, 0.0f, 0.0f, 0);
    if (work->butai_lights[0] != NULL) {
        work->butai_lights[0]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->butai_lights[0]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
        work->butai_lights[0]->Ebutai_light_idx = 0;
    }

    work->butai_lights[1] =
        (*ene_util_2_effect_create)(task, song_demo_butai_light_init, 415.0f, 0.0f, 0.0f, 0);
    if (work->butai_lights[1] != NULL) {
        work->butai_lights[1]->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->butai_lights[1]->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
        work->butai_lights[1]->Ebutai_light_idx = 1;
    }

    work->curtain =
        (*ene_util_2_effect_create)(task, song_demo_curtain_init, 233.0f, 110.0f, -5.0f, 0x300);
    if (work->curtain != NULL) {
        work->curtain->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->curtain->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    work->decoration =
        (*ene_util_2_effect_create)(task, song_demo_decoration_init, 506.0f, 132.0f, -11.0f, 0);
    if (work->decoration != NULL) {
        work->decoration->wave.wave_no = WAVE_SONG_DEMO_TLB;
        work->decoration->wave.data = (*wave_uty_get_addr)(WAVE_SONG_DEMO_TLB);
    }

    light = (*dralig_create)(task, 0);
    work->light = light;
    (*dracam_set_view)(DEMO_DRACAM, 0xA00);
    (*dracam_set_pos)(DEMO_DRACAM, -383.0f, -126.0f, -184.0f);
    (*dracam_set_ipos)(DEMO_DRACAM, 471.0f, -36.0f, 16.0f);

    (*dralig_set_dir)(work->light, -100.0f, -100.0f, 0.0f);
    (*dralig_set_color)(work->light, 0xFF, 0xFF, 0xFF);
    (*dralig_set_ambient)(work->light, 0x60, 0x60, 0x60);

    key = (*dracam_get_cam)(DEMO_DRACAM);
    key->scissor0 = 0;
    key->scissor1 = 38;
    key->scissor2 = 320;
    key->scissor3 = 190;
    key->near = 10.0f;

    work->viewport = key->vp;
    key->vp = &g_anime_default_viewport;
    (*gauge_hide)();
    task->Etimer = 0;
    (*tsk_chg)(song_demo_main);
}

void song_demo_main(Task *task, ObjSolid *obj)
{
    SongDemoWork *work = task->Edemo_work;
    ObjSolid *danshin_model = (ObjSolid *)work->danshin->obj_head;
    ObjSolid *ranko_model = (ObjSolid *)work->ranko->obj_head;
    ObjSolid *colon_model = (ObjSolid *)work->colon->obj_head;
    ObjSolid *baron_model = (ObjSolid *)work->baron->obj_head;
    ObjSolid *polon_model = (ObjSolid *)work->polon->obj_head;
    ObjSolid *shalon_model = (ObjSolid *)work->shalon->obj_head;
    ObjSolid *spotlight0_model = (ObjSolid *)work->spotlights[0]->obj_head;
    ObjSolid *spotlight1_model = (ObjSolid *)work->spotlights[1]->obj_head;
    ObjSolid *yellow_light_model = (ObjSolid *)work->yellow_light->obj_head;
    ObjSolid *otukitai_0_model = (ObjSolid *)work->otukitai[0]->obj_head;
    ObjSolid *otukitai_1_model = (ObjSolid *)work->otukitai[1]->obj_head;
    ObjSolid *otukitai_2_model = (ObjSolid *)work->otukitai[2]->obj_head;
    ObjSolid *otukitai_3_model = (ObjSolid *)work->otukitai[3]->obj_head;
    ObjSolid *otukitai_4_model = (ObjSolid *)work->otukitai[4]->obj_head;
    ObjSolid *otukitai_5_model = (ObjSolid *)work->otukitai[5]->obj_head;
    ObjSolid *curtain_model = (ObjSolid *)work->curtain->obj_head;
    ObjSolid *decoration_model = (ObjSolid *)work->decoration->obj_head;

    switch (work->step) {
        case INTRO_STEP:
            if (task->Etimer == 0) {
                PRINTF(("前奏ステップ\n"));
                (*SdSet2)(0x3A);
                (*scTalkStart)(SC_DANSHIN_777);

                (*dracam_set_view)(DEMO_DRACAM, 0xA00);
                (*dracam_set_pos)(DEMO_DRACAM, -383.0f, -126.0f, -184.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 471.0f, -36.0f, 16.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 175.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 210.0f);
#endif
                (*dracam_move_ipos)(DEMO_DRACAM, 471.0f, -15.0f, 19.0f);
                (*dracam_set_steps)(DEMO_DRACAM, 5.0f);
#ifdef EUROPE
                (*dracam_move_pos_path)(DEMO_DRACAM, 2, g_song_demo_eye_path, 1.0f, 175);
#else
                (*dracam_move_pos_path)(DEMO_DRACAM, 2, g_song_demo_eye_path, 1.0f, 210);
#endif
            }

            if (decoration_model->ty > -20.0f) {
#ifdef EUROPE
                decoration_model->ty -= 0.72;
#else
                decoration_model->ty -= 0.6;
#endif
            }

            if (spotlight0_model->sx < 1.0) {
#ifdef EUROPE
                spotlight0_model->sx += 0.006;
                spotlight0_model->sz += 0.006;
                spotlight1_model->sx += 0.006;
                spotlight1_model->sz += 0.006;
#else
                spotlight0_model->sx += 0.005;
                spotlight0_model->sz += 0.005;
                spotlight1_model->sx += 0.005;
                spotlight1_model->sz += 0.005;
#endif
            } else {
                spotlight0_model->sx = 1.0f;
                spotlight0_model->sz = 1.0f;
                spotlight1_model->sx = 1.0f;
                spotlight1_model->sz = 1.0f;
            }

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                task->Etimer = 0;
                work->step = INTRO_STEP2;
            }
            break;

        case INTRO_STEP2:
            if (task->Etimer == 1) {
                PRINTF(("前奏２ステップ\n"));
                work->danshin->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->ranko->Eflags_04 |= ENE_FLAG_VISIBLE;

                (*dracam_set_pos)(DEMO_DRACAM, 400.0f, 12.0f, 146.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 449.0f, 5.0f, 64.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 87.5f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 105.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 417.0f, 47.0f, -107.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 457.0f, 0.0f, -32.0f);
            }

            if (danshin_model->ty <= -21.0f) {
#ifdef EUROPE
                danshin_model->ty += 0.18;
#else
                danshin_model->ty += 0.15;
#endif
            }
            if (ranko_model->ty <= -21.0f) {
#ifdef EUROPE
                ranko_model->ty += 0.18;
#else
                ranko_model->ty += 0.15;
#endif
            }

#ifdef EUROPE
            yellow_light_model->ty += 0.012;
#else
            yellow_light_model->ty += 0.01;
#endif

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                task->Etimer = 0;
                work->step = INTRO_STEP3;
            }
            break;

        case INTRO_STEP3:
            if (task->Etimer == 1) {
                PRINTF(("前奏３ステップ\n"));
                danshin_model->tx = 466.0f;
                ranko_model->tx = 458.0f;
                spotlight0_model->tx = 466.0f;

                spotlight1_model->tx = 467.0f;
                spotlight1_model->ty = 38.0f;
                spotlight1_model->tz = 39.0f;

                (*dracam_set_pos)(DEMO_DRACAM, 369.0f, -22.0f, 2.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 462.0f, -10.0f, 2.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 130.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 156.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 360.0f, -16.0f, 2.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 469.0f, 4.0f, 2.0f);
            }

            if (danshin_model->ty <= -21.0f) {
#ifdef EUROPE
                danshin_model->ty += 0.144;
#else
                danshin_model->ty += 0.12;
#endif
            }
            if (ranko_model->ty <= -21.0f) {
#ifdef EUROPE
                ranko_model->ty += 0.144;
#else
                ranko_model->ty += 0.12;
#endif
            }

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                (*tsk_kill_with_children)(work->spotlights[0]);
                (*tsk_kill_with_children)(work->spotlights[1]);
                task->Etimer = 0;
                work->step = DANSHIN_SONG_STEP;
            }
            break;

        case DANSHIN_SONG_STEP:
            if (task->Etimer == 1) {
                PRINTF(("ダンシン歌１ステップ\n"));
                (*ene_util_set_anim)(work->danshin, 2, 1.0f / 3, 1);
                (*dracam_set_pos)(DEMO_DRACAM, 428.0f, -5.0f, -5.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 492.0f, 31.0f, 25.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 96.0 * 0.83) {
#else
            if (task->Etimer >= 96.0) {
#endif
                task->Etimer = 0;
                work->step = RANKO_SONG_STEP;
            }
            break;

        case RANKO_SONG_STEP:
            if (task->Etimer == 1) {
                PRINTF(("蘭子歌１ステップ\n"));
                ranko_model->ry = 0x20;
                (*ene_util_set_anim)(work->ranko, 3, 0.11f, 0);
                (*dracam_set_pos)(DEMO_DRACAM, 422.0f, 4.0f, 12.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 576.0f, 10.0f, -38.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 120 * 0.83) {
#else
            if (task->Etimer >= 120) {
#endif
                task->Etimer = 0;
                work->step = DUET_SONG_STEP;
            }
            break;

        case DUET_SONG_STEP:
            if (task->Etimer == 1) {
                PRINTF(("デュエット歌１ステップ \n"));
                danshin_model->ry = 0x208;
                (*ene_util_set_anim)(work->danshin, 4, 1.0f / 3, 0);
                (*ene_util_set_anim)(work->ranko, 5, 1.0f / 3, 0);

                work->otukitai[0]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[1]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[2]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[3]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[4]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[5]->Eflags_04 |= ENE_FLAG_VISIBLE;

                (*dracam_set_pos)(DEMO_DRACAM, 404.0f, -1.0f, 6.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 498.0f, 17.0f, 2.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 125.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 150.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 274.0f, -27.0f, 11.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 367.0f, -9.0f, 7.0f);
            }

#ifdef EUROPE
            otukitai_0_model->tz += 0.48;
            otukitai_1_model->tz += 0.48;
            otukitai_2_model->tz += 0.48;
            otukitai_3_model->tz -= 0.42;
            otukitai_4_model->tz -= 0.42;
            otukitai_5_model->tz -= 0.42;
#else
            otukitai_0_model->tz += 0.4;
            otukitai_1_model->tz += 0.4;
            otukitai_2_model->tz += 0.4;
            otukitai_3_model->tz -= 0.35;
            otukitai_4_model->tz -= 0.35;
            otukitai_5_model->tz -= 0.35;
#endif

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                task->Etimer = 0;
                work->step = RETINUE_LEFT_STEP;
            }
            break;

        case RETINUE_LEFT_STEP:
            if (task->Etimer == 1) {
                PRINTF(("お付き隊左から降りるステップ\n"));
                work->otukitai[0]->Evy = -0.5f;
                work->otukitai[1]->Evy = -0.5f;
                work->otukitai[2]->Evy = -0.5f;
                work->otukitai[3]->Evy = -0.5f;
                work->otukitai[4]->Evy = -0.5f;
                work->otukitai[0]->Egravity = 25;
                work->otukitai[1]->Egravity = 25;
                work->otukitai[2]->Egravity = 25;
                work->otukitai[3]->Egravity = 25;
                work->otukitai[4]->Egravity = 25;
                work->otukitai[5]->Eflags_04 &= ~ENE_FLAG_VISIBLE;

                otukitai_0_model->ry = 0x300;
                otukitai_0_model->tz = 44.0f;
                otukitai_0_model->tx = 406.0f;
                otukitai_0_model->ty = -51.0f;

                otukitai_1_model->tx = 419.0f;
                otukitai_1_model->ty = -38.0f;
                otukitai_1_model->tz = 44.0f;
                otukitai_1_model->ry = 0x300;

                otukitai_2_model->tx = 433.0f;
                otukitai_2_model->ty = -25.0f;
                otukitai_2_model->ry = 0x300;
                otukitai_2_model->tz = 44.0f;

                otukitai_3_model->tx = 448.0f;
                otukitai_3_model->ty = -19.0f;
                otukitai_3_model->tz = 44.0f;
                otukitai_3_model->ry = 0x300;

                otukitai_4_model->tx = 466.0f;
                otukitai_4_model->ty = -19.0f;
                otukitai_4_model->tz = 44.0f;
                otukitai_4_model->ry = 0x300;

                (*dracam_set_pos)(DEMO_DRACAM, 346.0f, -39.0f, -11.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 449.0f, -28.0f, 64.0f);
                (*dralig_set_dir)(work->light, -100.0f, 0.0f, 0.0f);
            }

#ifdef EUROPE
            otukitai_0_model->tx -= 0.36;
            otukitai_1_model->tx -= 0.36;
            otukitai_2_model->tx -= 0.36;
            otukitai_3_model->tx -= 0.36;
            otukitai_4_model->tx -= 0.36;

            if (task->Etimer >= 35.0) {
#else
            otukitai_0_model->tx -= 0.3;
            otukitai_1_model->tx -= 0.3;
            otukitai_2_model->tx -= 0.3;
            otukitai_3_model->tx -= 0.3;
            otukitai_4_model->tx -= 0.3;

            if (task->Etimer >= 42.0) {
#endif
                task->Etimer = 0;
                work->step = RETINUE_RIGHT_STEP;
            }
            break;

        case RETINUE_RIGHT_STEP:
            if (task->Etimer == 1) {
                PRINTF(("お付き隊右から降りるステップ\n"));
                otukitai_0_model->ry = 0x300;
                otukitai_0_model->tz = -45.0f;
                otukitai_0_model->tx = 406.0f;
                otukitai_0_model->ty = -51.0f;

                otukitai_1_model->tx = 419.0f;
                otukitai_1_model->ty = -38.0f;
                otukitai_1_model->tz = -45.0f;
                otukitai_1_model->ry = 0x300;

                otukitai_2_model->tx = 433.0f;
                otukitai_2_model->ty = -25.0f;
                otukitai_2_model->tz = -45.0f;
                otukitai_2_model->ry = 0x300;

                otukitai_3_model->ry = 0x300;
                otukitai_3_model->tz = -45.0f;
                otukitai_3_model->ty = -19.0f;
                otukitai_3_model->tx = 448.0f;

                otukitai_4_model->ry = 0x300;
                otukitai_4_model->tz = -45.0f;
                otukitai_4_model->ty = -19.0f;
                otukitai_4_model->tx = 466.0f;

                (*dracam_set_pos)(DEMO_DRACAM, 346.0f, -40.0f, 21.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 414.0f, -24.0f, -32.0f);
            }

#ifdef EUROPE
            otukitai_0_model->tx -= 0.36;
            otukitai_1_model->tx -= 0.36;
            otukitai_2_model->tx -= 0.36;
            otukitai_3_model->tx -= 0.36;
            otukitai_4_model->tx -= 0.36;

            if (task->Etimer >= 40.0) {
#else
            otukitai_0_model->tx -= 0.3;
            otukitai_1_model->tx -= 0.3;
            otukitai_2_model->tx -= 0.3;
            otukitai_3_model->tx -= 0.3;
            otukitai_4_model->tx -= 0.3;

            if (task->Etimer >= 48.0) {
#endif
                work->otukitai[0]->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                work->otukitai[1]->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                work->otukitai[2]->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                work->otukitai[3]->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                work->otukitai[4]->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                task->Etimer = 0;
                work->step = COLON_BARON_DANCE_STEP;
            }
            break;

        case COLON_BARON_DANCE_STEP:
            if (task->Etimer == 1) {
                PRINTF(("コロン＆バロン踊り1ステップ\n"));
                work->colon->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->baron->Eflags_04 |= ENE_FLAG_VISIBLE;
                (*dracam_set_pos)(DEMO_DRACAM, 109.0f, -142.0f, -112.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 187.0f, -124.0f, -150.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 45.0) {
#else
            if (task->Etimer >= 54.0) {
#endif
                task->Etimer = 0;
                work->step = POLON_SHALON_DANCE_STEP;
            }
            break;

        case POLON_SHALON_DANCE_STEP:
            if (task->Etimer == 1) {
                PRINTF(("ポロン＆シャロン踊り1ステップ\n"));
                work->polon->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->shalon->Eflags_04 |= ENE_FLAG_VISIBLE;
                (*dracam_set_pos)(DEMO_DRACAM, 126.0f, -140.0f, 105.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 203.0f, -125.0f, 147.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 40.0) {
#else
            if (task->Etimer >= 48.0) {
#endif
                task->Etimer = 0;
                work->step = STAIRS_STEP;
            }
            break;

        case STAIRS_STEP:
            if (task->Etimer == 1) {
                PRINTF(("ダンシン＆蘭子階段降りステップ\n"));
                work->danshin->Evy = -0.1f;
                work->ranko->Evy = -0.1f;
                work->danshin->Egravity = 25;
                work->ranko->Egravity = 25;
                work->danshin->Eflags_04 |=
                    ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
                work->ranko->Eflags_04 |=
                    ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;

                danshin_model->tx = 439.0f;
                danshin_model->tz = 13.0f;
                danshin_model->ry = 0x18;

                ranko_model->ry = 0x3FF;
                ranko_model->tx = 439.0f;
                ranko_model->tz = -7.0f;

                (*ene_util_set_anim)(work->danshin, 6, 1.0f / 6, 1);
                (*ene_util_set_anim)(work->ranko, 7, 1.0f / 6, 1);
                (*dracam_set_pos)(DEMO_DRACAM, 328.0f, 2.0f, 6.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 424.0f, 8.0f, 6.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 150.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 180.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 315.0f, -34.0f, 6.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 408.0f, -15.0f, 6.0f);
            }

#ifdef EUROPE
            danshin_model->tx -= 0.18;
            ranko_model->tx -= 0.18;
#else
            danshin_model->tx -= 0.15;
            ranko_model->tx -= 0.15;
#endif

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                task->Etimer = 0;
                work->step = MELODY_STEP;
            }
            break;

        case MELODY_STEP:
            if (task->Etimer == 1) {
                PRINTF(("♪二〜人  包〜む  メロディ\n"));
                (*ene_util_set_anim)(work->danshin, 8, 0.2f, 0);
                (*ene_util_set_anim)(work->ranko, 9, 0.2f, 0);
            }

#ifdef EUROPE
            if (task->Etimer == 125) {
#else
            if (task->Etimer == 150) {
#endif
                task->Etimer = 0;
                work->step = COLON_BARON_DANCE_STEP2;
            }
            break;

        case COLON_BARON_DANCE_STEP2:
            if (task->Etimer == 1) {
                PRINTF(("コロン＆バロン踊り２ステップ\n"));
                colon_model->tx = 281.0f;
                colon_model->ty = -144.0f;
                colon_model->tz = -170.0f;
                colon_model->ry = 0x3F8;

                baron_model->tx = 263.0f;
                baron_model->ty = -144.0f;
                baron_model->tz = -165.0f;
                baron_model->ry = 8;

                (*ene_util_set_anim)(work->colon, 5, 1.0f / 3, 0);
                (*ene_util_set_anim)(work->baron, 3, 1.0f / 3, 0);
                (*dracam_set_pos)(DEMO_DRACAM, 246.0f, -133.0f, -127.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 300.0f, -112.0f, -203.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 52.5) {
#else
            if (task->Etimer >= 63.0) {
#endif
                task->Etimer = 0;
                work->step = STAIRS_STEP2;
            }
            break;

        case STAIRS_STEP2:
            if (task->Etimer == 1) {
                PRINTF(("さらにダンシン＆蘭子階段降りステップ\n"));
                (*ene_move_stop)(work->danshin);
                (*ene_move_stop)(work->ranko);

                work->danshin->Egravity = 0;
                work->ranko->Egravity = 0;
                work->danshin->Eflags_04 &=
                    ~(ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH);
                work->ranko->Eflags_04 &=
                    ~(ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH);

                danshin_model->tx = 332.0f;
                danshin_model->ty = -121.0f;
                danshin_model->tz = 15.0f;

                ranko_model->tx = 332.0f;
                ranko_model->ty = -121.0f;
                ranko_model->tz = -13.0f;

                (*ene_util_set_anim)(work->danshin, 6, 1.0f / 6, 1);
                (*ene_util_set_anim)(work->ranko, 7, 1.0f / 6, 1);
                (*dracam_set_pos)(DEMO_DRACAM, 249.0f, -106.0f, 3.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 344.0f, -90.0f, 3.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 175.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 210.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 167.0f, -138.0f, 3.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 257.0f, -121.0f, 3.0f);
            }

#ifdef EUROPE
            if (danshin_model->ty > -140.0f) {
                danshin_model->tx -= 0.24;
                danshin_model->ty -= 0.24;
            } else {
                danshin_model->tx -= 0.24;
            }

            if (ranko_model->ty > -140.0f) {
                ranko_model->tx -= 0.24;
                ranko_model->ty -= 0.24;
            } else {
                ranko_model->tx -= 0.24;
            }
#else
            if (danshin_model->ty > -140.0f) {
                danshin_model->tx -= 0.2;
                danshin_model->ty -= 0.2;
            } else {
                danshin_model->tx -= 0.2;
            }

            if (ranko_model->ty > -140.0f) {
                ranko_model->tx -= 0.2;
                ranko_model->ty -= 0.2;
            } else {
                ranko_model->tx -= 0.2;
            }
#endif

            if (!(*dracam_is_moving)(DEMO_DRACAM)) {
                task->Etimer = 0;
                work->step = RETINUE_DANCE_STEP;
            }
            break;

        case RETINUE_DANCE_STEP:
            if (task->Etimer == 1) {
                PRINTF(("お付き隊踊りステップ\n"));
                work->otukitai[0]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[1]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[2]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[3]->Eflags_04 |= ENE_FLAG_VISIBLE;

                otukitai_0_model->ry = 0x300;
                otukitai_0_model->tx = 271.0f;
                otukitai_0_model->ty = -139.0f;
                otukitai_0_model->tz = 140.0f;

                otukitai_1_model->ry = 0x300;
                otukitai_1_model->tx = 271.0f;
                otukitai_1_model->ty = -139.0f;
                otukitai_1_model->tz = 120.0f;

                otukitai_2_model->ry = 0x300;
                otukitai_2_model->tx = 271.0f;
                otukitai_2_model->ty = -139.0f;
                otukitai_2_model->tz = 100.0f;

                otukitai_3_model->ry = 0x300;
                otukitai_3_model->tx = 271.0f;
                otukitai_3_model->ty = -139.0f;
                otukitai_3_model->tz = 80.0f;

                (*dracam_set_pos)(DEMO_DRACAM, 204.0f, -138.0f, 51.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 277.0f, -124.0f, 110.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 20.0) {
#else
            if (task->Etimer >= 24.0) {
#endif
                task->Etimer = 0;
                work->step = COLON_BARON_DANCE_STEP3;
            }
            break;

        case COLON_BARON_DANCE_STEP3:
            if (task->Etimer == 1) {
                PRINTF(("コロン＆バロン踊り３ステップ\n"));
                colon_model->ry = 0x3B0;
                colon_model->tx = 179.0f;
                colon_model->ty = -140.0f;
                colon_model->tz = -154.0f;

                baron_model->ry = 0x3B0;
                baron_model->tx = 193.0f;
                baron_model->ty = -140.0f;
                baron_model->tz = -141.0f;

                (*ene_util_set_anim)(work->colon, 4, 1.0f / 3, 1);
                (*ene_util_set_anim)(work->baron, 2, 1.0f / 3, 1);
                (*dracam_set_pos)(DEMO_DRACAM, 109.0f, -142.0f, -112.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 187.0f, -124.0f, -150.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 20.0) {
#else
            if (task->Etimer >= 24.0) {
#endif
                task->Etimer = 0;
                work->step = POLON_SHALON_DANCE_STEP3;
            }
            break;

        case POLON_SHALON_DANCE_STEP3:
            if (task->Etimer == 1) {
                PRINTF(("ポロン＆シャロン踊り３ステップ\n"));
                (*dracam_set_pos)(DEMO_DRACAM, 126.0f, -140.0f, 105.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 203.0f, -125.0f, 147.0f);
            }

#ifdef EUROPE
            if (task->Etimer >= 15.0) {
#else
            if (task->Etimer >= 18.0) {
#endif
                task->Etimer = 0;
                work->step = DUET_SONG_STEP2;
            }
            break;

        case DUET_SONG_STEP2:
            if (task->Etimer == 1) {
                PRINTF(("デュエット歌２ステップ  "));
                danshin_model->ry = 0x200;
                danshin_model->tx = 313.0f;
                danshin_model->ty = -140.0f;
                danshin_model->tz = 5.0f;

                ranko_model->ry = 0x20;
                ranko_model->tx = 313.0f;
                ranko_model->ty = -138.0f;
                ranko_model->tz = -12.0f;

                work->danshin->Eflags_04 |= ENE_FLAG_ANIMATE;
                work->ranko->Eflags_04 |= ENE_FLAG_ANIMATE;
                (*ene_util_set_anim)(work->danshin, 10, 1.0f / 3, 0);
                (*ene_util_set_anim)(work->ranko, 11, 1.0f / 3, 0);

                colon_model->ry = 0x300;
                colon_model->tx = 272.0f;
                colon_model->ty = -140.0f;
                colon_model->tz = -164.0f;

                baron_model->ry = 0x300;
                baron_model->tz = -144.0f;
                baron_model->tx = 272.0f;
                baron_model->ty = -140.0f;

                polon_model->ry = 0x300;
                polon_model->tx = 272.0f;
                polon_model->ty = -140.0f;
                polon_model->tz = 170.0f;

                shalon_model->ry = 0x300;
                shalon_model->tx = 272.0f;
                shalon_model->ty = -140.0f;
                shalon_model->tz = 155.0f;

                work->otukitai[4]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[5]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[6]->Eflags_04 |= ENE_FLAG_VISIBLE;
                work->otukitai[7]->Eflags_04 |= ENE_FLAG_VISIBLE;

                otukitai_0_model->ry = 0x300;
                otukitai_0_model->tx = 271.0f;
                otukitai_0_model->ty = -139.0f;
                otukitai_0_model->tz = 50.0f;

                otukitai_1_model->ry = 0x300;
                otukitai_1_model->tx = 271.0f;
                otukitai_1_model->ty = -139.0f;
                otukitai_1_model->tz = 75.0f;

                otukitai_2_model->ry = 0x300;
                otukitai_2_model->tx = 271.0f;
                otukitai_2_model->ty = -139.0f;
                otukitai_2_model->tz = 100.0f;

                otukitai_3_model->ry = 0x300;
                otukitai_3_model->tx = 271.0f;
                otukitai_3_model->ty = -139.0f;
                otukitai_3_model->tz = -50.0f;

                otukitai_4_model->tx = 271.0f;
                otukitai_4_model->ty = -139.0f;
                otukitai_4_model->ry = 0x300;
                otukitai_4_model->tz = -74.0f;

                otukitai_5_model->ry = 0x300;
                otukitai_5_model->ty = -139.0f;
                otukitai_5_model->tx = 271.0f;
                otukitai_5_model->tz = -98.0f;

                (*dracam_set_pos)(DEMO_DRACAM, 247.0f, -116.0f, -3.0f);
                (*dracam_set_ipos)(DEMO_DRACAM, 345.0f, -104.0f, -3.0f);
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 30.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 36.0f);
#endif
                (*dracam_move_pos)(DEMO_DRACAM, 187.0f, -113.0f, -3.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, 286.0f, -113.0f, -3.0f);
            }

#ifdef EUROPE
            if (task->Etimer == 30.0) {
#else
            if (task->Etimer == 36.0) {
#endif
                PRINTF(("♪マイ…マイステェェェ\n"));
#ifdef EUROPE
                (*dracam_set_steps)(DEMO_DRACAM, 200.0f);
#else
                (*dracam_set_steps)(DEMO_DRACAM, 240.0f);
#endif
                (*dracam_move_view)(DEMO_DRACAM, 3730.0f);
                (*dracam_move_pos)(DEMO_DRACAM, -379.0f, -134.0f, -3.0f);
                (*dracam_move_ipos)(DEMO_DRACAM, -281.0f, -120.0f, -3.0f);
            }

            if (curtain_model->ty > -140.0f) {
#ifdef EUROPE
                curtain_model->ty -= 1.062;
#else
                curtain_model->ty -= 0.885;
#endif
            }

            if (!(*dracam_is_moving)(DEMO_DRACAM) && curtain_model->ty < -140.0f) {
                task->Etimer = 0;
                work->step = END_STEP;
            }
            break;

        case END_STEP:
#ifdef EUROPE
            if (task->Etimer == 12.5) {
#else
            if (task->Etimer == 15.0) {
#endif
                (*SdSet2)(0x144);
            }
            if (task->Etimer == 119) {
                g_sys_real.disable_graphics_tasks = 1;
            }

            if (task->Etimer == 120) {
                PRINTF(("終了。\n"));
                PRINTF(("キャスト消します。\n"));
                (*tsk_kill_with_children)(work->danshin);
                (*tsk_kill_with_children)(work->ranko);
                (*tsk_kill_with_children)(work->colon);
                (*tsk_kill_with_children)(work->baron);
                (*tsk_kill_with_children)(work->polon);
                (*tsk_kill_with_children)(work->shalon);
                (*tsk_kill_with_children)(work->otukitai[0]);
                (*tsk_kill_with_children)(work->otukitai[1]);
                (*tsk_kill_with_children)(work->otukitai[2]);
                (*tsk_kill_with_children)(work->otukitai[3]);
                (*tsk_kill_with_children)(work->otukitai[4]);
                (*tsk_kill_with_children)(work->otukitai[5]);
                (*tsk_kill_with_children)(work->otukitai[6]);
                (*tsk_kill_with_children)(work->otukitai[7]);
                (*tsk_kill_with_children)(work->yellow_light);
                (*tsk_kill_with_children)(work->stairs);

                PRINTF(("ウェーブクリアします\n"));
                (*ene_util_2_scroll_dl_free)(work->butai_lights[0],
                                             work->butai_lights[0]->Ebutai_light_dl);
                (*ene_util_2_scroll_dl_free)(work->butai_lights[1],
                                             work->butai_lights[1]->Ebutai_light_dl);

                (*tsk_kill_with_children)(work->butai_lights[0]);
                (*tsk_kill_with_children)(work->butai_lights[1]);
                (*tsk_kill_with_children)(work->curtain);
                (*tsk_kill_with_children)(work->decoration);

                song_demo_clear_waves();
                PRINTF(("ライト消します\n"));
                (*tsk_kill_with_children)(work->light);

                (*dracam_get_cam)(DEMO_DRACAM)->scissor0 = 0;
                (*dracam_get_cam)(DEMO_DRACAM)->scissor1 = 0;
                (*dracam_get_cam)(DEMO_DRACAM)->scissor2 = 320;
                (*dracam_get_cam)(DEMO_DRACAM)->scissor3 = 240;
                (*dracam_get_cam)(DEMO_DRACAM)->vp = work->viewport;

                (*amem_free)(g_sys->memory_blocks, task->Edemo_work);
                PRINTF(("歌デモ終了:権田大佐にバトンタッチ\n"));
                (*flag_set_temp)(1);
                (*tsk_kill_self_and_children)();

                return;
            }
            break;
    }

    if (g_cam_obj->hidden == 1) {
        (*dracam_copy_cam)(DEMO_DRACAM, work->key);
    }

    task->Etimer++;
}

void song_demo_stairs_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 857;
    PRINTF(("階段をセットします。\n"));
    (*ene_util_set_model_scaled)(task, 0);
    (*ocs_player_tex_anim_set)(task, 0, 3.0f, 1);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(song_demo_stairs_wait);
}

void song_demo_stairs_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(0)) {
        task->Eflags_04 |= ENE_FLAG_TEX_ANIMATE;
    }
}

void song_demo_spotlight_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 871;
    PRINTF(("スポットライトをセットします。\n"));
    (*ene_util_set_model_scaled)(task, 0);
    obj->header.pri = 8;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x60, 0, 0xA0, 0x20)
                              | ANIME_GLIST_COPY);

    if (task->Espotlight_side == 0) {
        obj->rx = 0x3CE;
    } else {
        obj->rx = 0x37;
    }

    obj->sz = 0.05f;
    obj->sx = 0.05f;
    obj->sy = 1.0f;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(song_demo_spotlight_idle);
}

void song_demo_spotlight_idle(Task *task, ObjSolid *obj) {}

void song_demo_butai_light_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;

    if (task->Ebutai_light_idx == 0) {
        PRINTF(("舞台ライト１をセットします。\n"));
        task->Etype2 = 858;
        (*ene_util_set_model_scaled)(task, 0);
    } else if (task->Ebutai_light_idx == 1) {
        PRINTF(("舞台ライト２をセットします。\n"));
        task->Etype2 = 859;
        (*ene_util_set_model_scaled)(task, 0);
    }

    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Ebutai_light_dl = (*ene_util_2_scroll_dl_alloc)();
    if (task->Ebutai_light_dl == NULL) {
        PRINTF(("DEMO: 舞台ライト NO MEM!\n"));
        (*tsk_kill_self)();
        return;
    }

    obj->header.pri = 5;
    obj->init_glist = (Gfx *)((unsigned int)task->Ebutai_light_dl | ANIME_GLIST_COPY);
    (*tsk_chg)(song_demo_butai_light_main);
}

void song_demo_butai_light_main(Task *task, ObjSolid *obj)
{
    (*song_demo_butai_light_scroll_by)(task, -1);
}

void song_demo_yellow_light_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 871;
    (*ene_util_set_model_scaled)(task, 1);

    obj->header.pri = 8;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xA0, 0xFF, 0xFF, 0)
                              | ANIME_GLIST_COPY);
    obj->sx = obj->sy = obj->sz = 1.0f;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    PRINTF(("黄色い光をセットします。\n"));
    (*tsk_chg)(song_demo_stairs_wait);
}

void song_demo_nop(void) {}

void song_demo_curtain_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 871;
    PRINTF(("緞帳をセットします。\n"));
    (*ene_util_set_model_scaled)(task, 3);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(song_demo_curtain_idle);
}

void song_demo_curtain_idle(Task *task, ObjSolid *obj) {}

void song_demo_decoration_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = 871;
    PRINTF(("お飾りをセットします。\n"));
    (*ene_util_set_model_scaled)(task, 2);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*tsk_chg)(song_demo_decoration_idle);
}

void song_demo_decoration_idle(Task *task, ObjSolid *obj) {}

void song_demo_danshin_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 874;
    PRINTF(("春風ダンシン登場\n"));
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES;

    (*ene_util_set_col_size)(task, 5, 5, 5, -1);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*tsk_chg)(song_demo_danshin_idle);
}

void song_demo_danshin_idle(Task *task, ObjSolid *obj) {}

void song_demo_ranko_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 874;
    PRINTF(("蘭子登場\n"));
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES;

    (*ene_util_set_col_size)(task, 5, 5, 5, -1);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 1, 0.25f, 1);
    (*tsk_chg)(song_demo_ranko_idle);
}

void song_demo_ranko_idle(Task *task, ObjSolid *obj) {}

void song_demo_colon_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 849;
    PRINTF(("コロン登場\n"));
    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 4, 0.4f, 1);
    (*tsk_chg)(song_demo_colon_idle);
}

void song_demo_colon_idle(Task *task, ObjSolid *obj) {}

void song_demo_baron_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 792;
    PRINTF(("バロン登場\n"));
    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 2, 0.4f, 1);
    (*tsk_chg)(song_demo_baron_idle);
}

void song_demo_baron_idle(Task *task, ObjSolid *obj) {}

void song_demo_shalon_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 850;
    PRINTF(("シャロン登場\n"));
    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 2, 0.4f, 1);
    (*tsk_chg)(song_demo_shalon_idle);
}

void song_demo_shalon_idle(Task *task, ObjSolid *obj) {}

void song_demo_polon_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_MOVE;
    task->Etype2 = 851;
    PRINTF(("ポロン登場\n"));
    (*ene_util_shadow_create)(task, 5, 0);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_set_anim)(task, 2, 0.4f, 1);
    (*tsk_chg)(song_demo_polon_idle);
}

void song_demo_polon_idle(Task *task, ObjSolid *obj) {}

void song_demo_otukitai_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH;
    task->Etype2 = 251;
    PRINTF(("お付き隊登場\n"));
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGES;

    (*ene_util_set_col_size)(task, 5, 5, 5, -1);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;

    (*ene_move_ground_set)(task);
    (*ene_util_set_anim)(task, 0, 1.0f / 3, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 3, 2);
    (*ene_util_set_tex)(task, (unsigned int)g_otukitai_tex_1, 4, 2);
    (*tsk_chg)(song_demo_otukitai_idle);
}

void song_demo_otukitai_idle(Task *task, ObjSolid *obj) {}

void song_demo_butai_light_scroll_by(Task *task, int scroll)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ebutai_light_scroll_t = (task->Ebutai_light_scroll_t + scroll) & 0xFF;
    (*ene_util_2_scroll_dl_make)(1, 0, 0, 0, 0x60, g_ene_util_2_scroll_dl, task->Ebutai_light_dl, 0,
                                 model->SegWave[1].data - WAVE_SEGMENT_INDEX_ADDR(1)
                                     + (unsigned int)g_butai_light_tex_1,
                                 G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 64, task->Ebutai_light_scroll_s,
                                 task->Ebutai_light_scroll_t, 0, 0, 1, 0, 4, 5, 0, 0);
}

void song_demo_load_waves(void)
{
    (*osViSetSpecialFeatures)(OS_VI_DITHER_FILTER_ON);
    (*SdSet2)(SD_ALL_OFF);
    (*wave_uty_load_list)(g_song_demo_waves);
}

void song_demo_clear_waves(void)
{
    (*wave_uty_clear)(WAVE_BUTAI_LIGHT_1);
}
