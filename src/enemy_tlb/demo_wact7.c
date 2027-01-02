/*
 * Author: Masahiro Yamamoto (likely)
 */

#include "enemy_tlb/demo_wact7.h"
#include "demo_work.h"
#include "math_types.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Gfx g_demo_wact7_hologram_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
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
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF | Z_UPD, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Vec3f g_demo_wact7_cam_pos[4] = {
    { 50.0f, -110.0f, -60.0f },
    { 0.0f, -150.0f, 40.0f },
    { -100.0f, -190.0f, 40.0f },
    { -150.0f, -230.0f, -60.0f },
};
// clang-format on

Task *demo_wact7_create_child(Task *parent, TaskFunc func, unsigned char category,
                              unsigned short wave_no)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->wave.wave_no = wave_no;
        task->wave.data = (*wave_uty_get_addr)(wave_no);
    }

    return task;
}

void demo_wact7_flash_main(Task *task, ObjSolid *obj)
{
    DemoFlashWork *L = DEMO_FLASH_WORK(task);

    switch (L->step) {
        case 0:
            L->alpha += L->alpha_step;

            if (L->alpha > L->max_alpha) {
                L->alpha = L->max_alpha;
                L->hold_left = L->hold_frames;
                L->step++;
            } else {
                break;
            }

        case 1:
            L->alpha = L->max_alpha;

            if (L->hold_left == -1) {
                L->step = 3;
            } else if (L->hold_left-- == 0) {
                L->step++;

                if (L->out_frames != 0) {
                    L->alpha_step = (float)L->max_alpha / L->out_frames;
                } else {
                    L->alpha_step = L->max_alpha;
                }
            } else {
                break;
            }

        case 2:
            L->alpha -= L->alpha_step;

            if (L->alpha <= 0.0f) {
                L->alpha = 0.0f;
                L->step++;
            } else {
                break;
            }

        case 3:
            L->active = 0;
            break;
    }

    g_sys->color_fade->a = L->alpha;
}

Task *demo_wact7_flash_create(Task *parent, int r, int g, int b, int alpha, int in_frames,
                              int hold_frames, int out_frames)
{
    Task *task = (*tsk_create_last_from)(parent, demo_wact7_flash_main, WAVE_DEMO_WACT7_TLB);
    DemoFlashWork *L;

    if (task == NULL) {
        return NULL;
    }

    (*fade_create_color)(task);
    g_sys->color_fade->r = r;
    g_sys->color_fade->g = g;
    g_sys->color_fade->b = b;
    g_sys->color_fade->a = 0;

    L = DEMO_FLASH_WORK(task);
    L->in_frames = in_frames;
    L->hold_frames = hold_frames;
    L->out_frames = out_frames;
    L->max_alpha = alpha;

    if (in_frames != 0) {
        L->alpha_step = (float)L->max_alpha / in_frames;
    } else {
        L->alpha_step = 256.0f;
    }

    L->active = 1;
    return task;
}

int demo_wact7_flash_is_active(Task *task)
{
    DemoFlashWork *L = DEMO_FLASH_WORK(task);

    return L->active;
}

void demo_wact7_flash_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
}

void demo_wact7_alarm_main(Task *task, ObjSolid *obj)
{
    DemoAlarmWork *L = DEMO_ALARM_WORK(task);

    switch (DEMO_ALARM_WORK(task)->step) {
        case 0:
            L->flash = demo_wact7_flash_create(task, 0xFF, 30, 30, 150, 10, 10, 15);
            L->step++;
            break;

        case 1:
            if (!demo_wact7_flash_is_active(L->flash)) {
                L->timer = 20;
                L->step++;
            }
            break;

        case 2:
            if (L->timer--) {
                break;
            }

            L->step = 0;
            demo_wact7_flash_delete(L->flash);
            break;
    }
}

Task *demo_wact7_alarm_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, demo_wact7_alarm_main, WAVE_DEMO_WACT7_TLB);

    if (task == NULL) {
        return NULL;
    }

    DEMO_ALARM_WORK(task)->flash = NULL;
    DEMO_ALARM_WORK(task)->step = 0;
    DEMO_ALARM_WORK(task)->timer = 0;
    return task;
}

void demo_wact7_polon_main(Task *task, ObjSolid *obj)
{
    DemoWact7PolonWork *L;

    switch (DEMO_WACT7_POLON_WORK(task)->step) {
        case 0:
            DEMO_WACT7_POLON_WORK(task)->step = 1;
            break;

        case 1:
            break;

        case 2:
            if (obj->ry < 0x300) {
                obj->ry += 0x10;
            }
            break;

        case 3:
            if (obj->ry > 0x100) {
                obj->ry -= 0x10;
            }
            break;

        case 4:
            obj->ry += 0x80;
            obj->ry &= ANGLE_MASK;
            obj->ty += 1.0f;
            break;
    }

    L = DEMO_WACT7_POLON_WORK(task);
    if (obj->ani_fg == 2 && L->anim != -1) {
        (*ene_util_set_anim)(task, L->anim, L->scale, L->loop);
    }
}

Task *demo_wact7_polon_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
    return NULL;
}

void demo_wact7_nop(void) {}

void demo_wact7_polon_set_pose(Task *task, int pose)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    DemoWact7PolonWork *L = DEMO_WACT7_POLON_WORK(task);

    switch (pose) {
        case POLON_IDLE:
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            DEMO_WACT7_POLON_WORK(task)->anim = -1;
            break;

        case POLON_GESTURE:
            (*ene_util_set_anim)(task, 1, 0.25f, 0);
            L->anim = 0;
            L->loop = 1;
            L->scale = 0.25f;
            break;

        case POLON_FACE_BACK:
            model->ry = 0x100;
            break;

        case POLON_TURN_FRONT:
            L->step++;
            break;

        case POLON_TURN_BACK:
            L->step++;
            break;

        case POLON_SPIN_AWAY:
            (*SdSet)(0x17C);
            L->step++;
            break;
    }
}

Task *demo_wact7_polon_create(Task *parent, float x, float y, float z)
{
    Task *task = (*demo_wact7_create_child)(parent, demo_wact7_polon_main, ENE_CATEGORY_MAIN,
                                            WAVE_DEMO_WACT7_TLB);
    DemoWact7PolonWork *L = DEMO_WACT7_POLON_WORK(task);
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Etype2 = 851;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    L->anim = -1;

    model->sx = model->sy = model->sz = 0.1f;
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = 0x300;

    return task;
}

void demo_wact7_ranko_main(Task *task, ObjSolid *obj)
{
    int step;
    int phase;
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);
    Gfx *gfx;

    step = L->step;
    switch (step) {
        case 0:
            L->step = 1;
            break;

        case 1:
            break;

        case 2:
            if (obj->tz > -10.0f) {
                obj->tz -= 2.0f;
            }
            if (obj->ry < 0x380) {
                obj->ry += 8;
            }
            break;

        case 3:
            if (obj->ry < 0x3D0) {
                obj->ry += 8;
            } else if (L->sounds < 3) {
                if (L->frame % 22 == 0) {
                    (*SdSetPosVol)(0x24F, 0x40, 0xA0);
                    L->sounds++;
                }

                if (L->frame % 22 == 10) {
                    (*SdSetPosVol)(0x24F, 0x40, 0xA0);
                    L->sounds++;
                }
            }
            break;
    }

    if (obj->ani_fg == 2 && L->anim != -1) {
        (*ene_util_set_anim)(task, L->anim, L->scale, L->loop);
    }

    if (L->fade_left != 0) {
        L->alpha += L->alpha_step;
        L->fade_left--;
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gSPDisplayList(gfx++, (*GetAddress)((int)g_demo_wact7_hologram_dl, WAVE_DEMO_WACT7_TLB));

    if (L->flicker_at < L->frame) {
        gDPSetAlphaCompare(gfx++, G_AC_DITHER);

        if (L->flicker_at + (*okutani_rand)(10) < L->frame) {
            L->flicker_at = (*okutani_rand)(60) + L->frame;
        }
    }

    phase = L->frame & 1;
    switch (phase) {
        case 0:
            gDPSetEnvColor(gfx++, 0, 0, 0x60, 0xD0);
            break;
        case 1:
            gDPSetEnvColor(gfx++, 0, 0, 0x60, 0x80);
            break;
    }

    gSPEndDisplayList(gfx++);
    L->frame++;
}

Task *demo_wact7_ranko_delete(Task *task)
{
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
        L->dl = NULL;
    }

    (*tsk_kill_with_children)(task);
    return NULL;
}

void demo_wact7_nop_2(void) {}

void demo_wact7_ranko_fade_to(Task *task, unsigned char target)
{
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);

    L->fade_left = 16;
    L->alpha_step = (target - L->alpha) / L->fade_left;
}

void demo_wact7_ranko_set_pose(Task *task, int pose)
{
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);

    switch (pose) {
        case RANKO_IDLE:
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            DEMO_WACT7_HOLOGRAM_WORK(task)->anim = -1;
            break;

        case RANKO_GESTURE:
            (*ene_util_set_anim)(task, 1, 0.25f, 0);
            L->anim = 2;
            L->loop = 1;
            L->scale = 0.25f;
            break;

        case RANKO_TURN_TO_DANSHIN:
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            L->anim = -1;
            L->step++;
            break;

        case RANKO_HIT_DANSHIN:
            (*ene_util_set_anim)(task, 3, 0.25f, 0);
            L->anim = 4;
            L->loop = 1;
            L->sounds = 0;
            L->frame = 0;
            L->step++;
            L->scale = 0.25f;
            break;
    }
}

Task *demo_wact7_ranko_create(Task *parent, float x, float y, float z)
{
    Task *task = (*demo_wact7_create_child)(parent, demo_wact7_ranko_main, ENE_CATEGORY_MAIN,
                                            WAVE_DEMO_WACT7_TLB);
    DemoWact7HologramWork *L;
    ObjSolid *model;

    if (task == NULL) {
        return NULL;
    }

    L = DEMO_WACT7_HOLOGRAM_WORK(task);
    model = (ObjSolid *)task->obj_head;

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 0x30);
    if (L->dl == NULL) {
        PRINTF(("Error: Not enough memory in demo_wact7 \n"));
        (*demo_wact7_ranko_delete)(task);
        return NULL;
    }

    task->Etype2 = 784;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    (*demo_wact7_ranko_set_pose)(task, RANKO_IDLE);

    model->sx = model->sy = model->sz = 0.1f;
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = 0x300;
    model->header.pri++;

    return task;
}

void demo_wact7_danshin_main(Task *task, ObjSolid *obj)
{
    int step;
    int phase;
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);
    Gfx *gfx;

    step = L->step;
    switch (step) {
        case 0:
            L->step = 1;
            break;

        case 1:
            break;

        case 2:
            if (L->frame % 20 == 0) {
                obj->tz += 2.0f;
            } else if (L->frame % 10 == 0) {
                obj->tz -= 2.0f;
            }
            break;
    }

    if (obj->ani_fg == 2 && L->anim != -1) {
        (*ene_util_set_anim)(task, L->anim, L->scale, L->loop);
    }

    if (L->fade_left != 0) {
        L->alpha += L->alpha_step;
        L->fade_left--;
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gSPDisplayList(gfx++, (*GetAddress)((int)g_demo_wact7_hologram_dl, WAVE_DEMO_WACT7_TLB));

    if (L->flicker_at < L->frame) {
        gDPSetAlphaCompare(gfx++, G_AC_DITHER);

        if (L->flicker_at + (*okutani_rand)(10) < L->frame) {
            L->flicker_at = (*okutani_rand)(60) + L->frame;
        }
    }

    phase = L->frame & 1;
    switch (phase) {
        case 0:
            gDPSetEnvColor(gfx++, 0, 0, 0x60, 0xD0);
            break;
        case 1:
            gDPSetEnvColor(gfx++, 0, 0, 0x60, 0x80);
            break;
    }

    gSPEndDisplayList(gfx++);
    L->frame++;
}

Task *demo_wact7_danshin_delete(Task *task)
{
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
        L->dl = NULL;
    }

    (*tsk_kill_with_children)(task);
    return NULL;
}

void demo_wact7_nop_3(void) {}

void demo_wact7_nop_4(void) {}

void demo_wact7_danshin_set_pose(Task *task, int pose)
{
    DemoWact7HologramWork *L = DEMO_WACT7_HOLOGRAM_WORK(task);

    switch (pose) {
        case DANSHIN_IDLE:
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            L->anim = -1;
            break;

        case DANSHIN_GET_HIT:
            (*ene_util_set_anim)(task, 0, 0.25f, 1);
            L->anim = -1;
            L->step++;
            break;
    }
}

Task *demo_wact7_danshin_create(Task *parent, float x, float y, float z)
{
    Task *task = (*demo_wact7_create_child)(parent, demo_wact7_danshin_main, ENE_CATEGORY_MAIN,
                                            WAVE_DEMO_WACT7_TLB);
    DemoWact7HologramWork *L;
    ObjSolid *model;

    if (task == NULL) {
        return NULL;
    }

    L = DEMO_WACT7_HOLOGRAM_WORK(task);
    model = (ObjSolid *)task->obj_head;

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 0x30);
    if (L->dl == NULL) {
        PRINTF(("Error: Not enough memory in demo_wact7 \n"));
        (*demo_wact7_danshin_delete)(task);
        return NULL;
    }

    task->Etype2 = 783;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    (*demo_wact7_danshin_set_pose)(task, DANSHIN_IDLE);

    model->sx = model->sy = model->sz = 0.1f;
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = 0x120;
    model->header.pri++;

    return task;
}

void demo_wact7_main(Task *task, ObjSolid *obj)
{
    DemoWact7Work *L = DEMO_WACT7_WORK(task);
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    switch (L->step) {
        case 0:
            PRINTF(("Set [サブまりん城脱出デモ]: "));
            L->polon = (*demo_wact7_polon_create)(task, 0.0f, -200.0f, 0.0f);
            (*gauge_hide)();
            g_sys->event_input_locked = 1;
            g_sys->pl_event_mode = 1;
            (*pl_act_set)(g_pl_1, PL_STATE_IDLE);

            g_pl_1_sld->tx = -100.0f;
            g_pl_1_sld->ty = -200.0f;
            g_pl_1_sld->tz = 0.0f;
            g_pl_1_sld->ry = 0x100;

            g_cam_obj->hidden = 1;
            L->cam = (*dracam_create)(task, 0);
            (*dracam_set_cam)(L->cam, key);
            (*dracam_set_pos)(L->cam, g_demo_wact7_cam_pos[1].x, g_demo_wact7_cam_pos[1].y,
                              g_demo_wact7_cam_pos[1].z);
            (*dracam_set_ipos)(L->cam, -50.0f, -170.0f, 20.0f);
            (*dracam_set_view)(L->cam, 0xF00);

            (*SdSet)(SD_FADE_OUT_FAST);
            L->step = 1;
            break;

        case 1:
            if (L->timer == 1) {
                (*dracam_set_steps)(L->cam, 200.0f);
                (*dracam_move_pos)(L->cam, g_demo_wact7_cam_pos[2].x, g_demo_wact7_cam_pos[2].y,
                                   g_demo_wact7_cam_pos[2].z);
            } else if (L->timer == 200) {
                (*SdSet)(0x69);
                (*scTalkStart)(SC_AJITO2_250);
                (*demo_wact7_polon_set_pose)(L->polon, POLON_GESTURE);
                L->step = 2;
            }
            break;

        case 2:
            if (!(*scenario_is_running)()) {
                L->ranko = (*demo_wact7_ranko_create)(task, 50.0f, -170.0f, 0.0f);
                (*demo_wact7_ranko_fade_to)(L->ranko, 0xFF);
                L->timer = 0;
                L->step = 3;
            }
            break;

        case 3:
            if (L->timer == 1) {
                (*SdSet)(SD_FADE_OUT_FAST);
            } else if (L->timer == 40) {
                (*dracam_set_steps)(L->cam, 40.0f);
                (*dracam_move_ipos)(L->cam, 50.0f, -130.0f, 0.0f);
                (*dracam_move_pos)(L->cam, 0.0f, -150.0f, 0.0f);
            } else if (L->timer == 20) {
                (*SdSet)(0x10);
            } else if (L->timer == 80) {
                (*demo_wact7_ranko_set_pose)(L->ranko, RANKO_GESTURE);
                (*scTalkStart)(SC_AJITO2_251);
                L->timer = 0;
                L->step = 4;
            }
            break;

        case 4:
            if (!(*scenario_is_running)()) {
                L->danshin = (*demo_wact7_danshin_create)(task, 50.0f, -170.0f, 8.0f);
                (*demo_wact7_ranko_set_pose)(L->ranko, RANKO_TURN_TO_DANSHIN);
                (*scTalkStart)(SC_AJITO2_252);
                L->timer = 0;
                L->step = 5;
            }
            break;

        case 5:
            if (!(*scenario_is_running)()) {
                (*demo_wact7_ranko_set_pose)(L->ranko, RANKO_HIT_DANSHIN);
                (*demo_wact7_polon_set_pose)(L->polon, POLON_FACE_BACK);
                L->timer = 0;
                L->step = 6;
            }
            break;

        case 6:
            if (L->timer == 30) {
                (*scTalkStart)(SC_AJITO2_253);
                (*dracam_set_steps)(L->cam, 40.0f);
                (*dracam_set_ipos)(L->cam, 24.0f, -158.0f, 0.0f);
                (*dracam_set_pos)(L->cam, -76.0f, -186.0f, 0.0f);
                L->timer = 0;
                L->step = 7;
            }
            break;

        case 7:
            if (!(*scenario_is_running)()) {
                L->timer = 0;
                L->step = 8;
            }
            break;

        case 8:
            if (L->timer == 1) {
                L->danshin = demo_wact7_danshin_delete(L->danshin);
            } else if (L->timer == 20) {
                L->ranko = demo_wact7_ranko_delete(L->ranko);
            } else if (L->timer == 30) {
                (*scTalkStart)(SC_AJITO2_254);
            } else if (L->timer == 60) {
                demo_wact7_polon_set_pose(L->polon, POLON_TURN_FRONT);
            } else if (L->timer == 90) {
                L->timer = 0;
                L->step = 9;
            }
            break;

        case 9:
            if (!(*scenario_is_running)()) {
                demo_wact7_polon_set_pose(L->polon, POLON_TURN_BACK);
                L->timer = 0;
                L->step = 10;
            }
            break;

        case 10:
            if (L->timer == 30) {
                (*scTalkStart)(SC_AJITO2_255);
                L->timer = 0;
                L->step = 11;
            }
            break;

        case 11:
            if (!(*scenario_is_running)()) {
                demo_wact7_polon_set_pose(L->polon, POLON_SPIN_AWAY);
                L->timer = 0;
                L->step = 12;
            }
            break;

        case 12:
            if (L->timer == 60) {
                L->polon = demo_wact7_polon_delete(L->polon);
                (*scTalkStart)(SC_AJITO2_256);
                (*dracam_set_ipos)(L->cam, -100.0f, -190.0f, 0.0f);
                (*dracam_set_pos)(L->cam, 100.0f, -150.0f, 50.0f);
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_RUN_FAST);
                L->timer = 0;
                L->step = 13;
            }
            break;

        case 13:
            g_pl_1_sld->tx += 2.0;

            if (g_pl_1_sld->tx > -20.0f) {
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                L->timer = 0;
                L->step = 14;
            }

#ifdef JAPAN_0
            g_pl_shadow_obj->ry = g_pl_1_sld->ry;
            g_pl_shadow_obj->tx = g_pl_1_sld->tx;
            g_pl_shadow_obj->ty = g_pl_1_sld->ty;
            g_pl_shadow_obj->tz = g_pl_1_sld->tz;
#endif
            break;

        case 14:
            if (L->timer == 1) {
                (*SdSet)(0x6D);
                L->alarm = demo_wact7_alarm_create(task);
            } else if (L->timer == 30) {
                (*scTalkStart)(SC_AJITO2_260);
                L->timer = 0;
                L->step = 15;
            }
            break;

        case 15:
            if (!(*scenario_is_running)()) {
                (*scTalkStart)(SC_IGA_465);
                L->timer = 0;
                L->step = 16;
            }
            break;

        case 16:
            if (!(*scenario_is_running)()) {
                L->timer = 0;
                L->step = 17;
            }
            break;

        case 17:
            if (L->timer == 30) {
                PRINTF(("stage_to_inpdemo \n"));
                (*warp_to_geton)(1);
            }
            break;
    }

    if (L->cam != NULL) {
        (*dracam_copy_cam)(L->cam, key);
    }

#ifndef JAPAN_0
    g_pl_shadow_obj->ry = g_pl_1_sld->ry;
    g_pl_shadow_obj->tx = g_pl_1_sld->tx;
    g_pl_shadow_obj->ty = g_pl_1_sld->ty;
    g_pl_shadow_obj->tz = g_pl_1_sld->tz;
#endif

    L->timer++;
}
