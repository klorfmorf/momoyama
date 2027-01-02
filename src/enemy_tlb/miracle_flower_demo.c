/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/miracle_flower_demo.h"
#include "demo_work.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

#ifdef EUROPE
#define FRAMES(count) ((count) * 5 / 6)
#else
#define FRAMES(count) (count)
#endif

// clang-format off

// <<<<< data >>>>>
Gfx g_miracle_flower_demo_hologram_dl[] = {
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
// clang-format on

void miracle_flower_demo_init(Task *task, ObjSolid *obj)
{
    MiracleFlowerDemoSubWork *work = MIRACLE_FLOWER_DEMO_WORK(task)->work =
        (*amem_alloc)(g_sys->memory_blocks, sizeof(MiracleFlowerDemoSubWork));

    work->step = 0;

    if ((*flag_test)(SAVE_FLAG_DHARUMANYO_BEATEN)) {
        (*tsk_kill_self_and_children)();
    } else {
        (*tsk_chg)(miracle_flower_demo_main);
    }
}

void miracle_flower_demo_main(Task *task, ObjSolid *obj)
{
    MiracleFlowerDemoSubWork *work = MIRACLE_FLOWER_DEMO_WORK(task)->work;

    switch (work->step) {
        case 0:
            if ((*flag_test)(SAVE_FLAG_DARUMA_CAM_DONE)) {
                (*flag_clear)(SAVE_FLAG_DARUMA_CAM_DONE);
                (*gauge_hide)();
                work->player = miracle_flower_demo_pl_create(task);
                work->cam = (*dracam_create)(task, 0);
                work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
                work->at_x = work->key->at.x;
                work->at_y = work->key->at.y;
                work->at_z = work->key->at.z;

                (*dracam_set_cam)(work->cam, work->key);
                g_cam_obj->hidden = 1;
                (*dracam_set_steps)(work->cam, FRAMES(60.0f));
                (*dracam_move_view)(work->cam, 2560.0f);
                (*dracam_set_steps)(work->cam, FRAMES(90.0f));
                (*dracam_move_pos)(work->cam, -470.0f, 370.0f, 30.0f);
                (*dracam_set_steps)(work->cam, FRAMES(90.0f));
                (*dracam_move_ipos)(work->cam, -350.0f, 330.0f, 0.0f);

                work->timer = FRAMES(105);
                work->step++;
            }
            break;

        case 1:
            if (work->timer--) {
                break;
            }

            work->flower = mf_new(task);
            work->timer = FRAMES(60);
            work->step++;
            break;

        case 2:
            if (work->timer == FRAMES(30)) {
                mf_throw(work->flower);
            }
            if (work->timer--) {
                break;
            }

            (*dracam_set_steps)(work->cam, FRAMES(30.0f));
            (*dracam_move_ipos)(work->cam, work->at_x, work->at_y, work->at_z);
            work->step++;
            break;

        case 3:
            if ((*dracam_is_moving)(work->cam)) {
                break;
            }

            (*dracam_set_steps)(work->cam, FRAMES(90.0f));
            (*dracam_move_pos)(work->cam, -470.0f, 370.0f, 30.0f);
            miracle_flower_demo_pl_walk(work->player, 5);
            work->step++;
            break;

        case 4:
            (*dracam_set_steps)(work->cam, FRAMES(5.0f));
            (*dracam_move_ipos)(work->cam, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);

            if ((*miracle_flower_demo_pl_is_walking)(work->player)) {
                break;
            }

            mf_vanish(work->flower);
            PRINTF(("エビス丸「なまえ\n"));
            (*scTalkStart)(SC_KYOTU_114);
            work->step++;
            break;

        case 5:
            if (!(*scenario_is_running)()) {
                work->timer = FRAMES(15);
                work->step++;
            }
            break;

        case 6:
            if (work->timer--) {
                break;
            }

            work->colon = miracle_flower_demo_colon_create(task);
            (*SdSet)(0x69);
            miracle_flower_demo_colon_set_pos(work->colon, -292.0f, 370.0f, 16.0f);
            miracle_flower_demo_colon_move_to(work->colon, -292.0f, 310.0f, 16.0f, 1.0f);
            miracle_flower_demo_colon_set_spin(work->colon, 0x7F);

            (*SdSet)(0x17E);
            work->step++;
            break;

        case 7:
            if (!miracle_flower_demo_colon_is_moving(work->colon)) {
                work->timer = 0;
                work->step++;
            }
            break;

        case 8:
            miracle_flower_demo_colon_set_spin(work->colon, 0x7F - work->timer);

            if (0x7F - work->timer < 20) {
                ObjSolid *chara_model = (ObjSolid *)work->colon->obj_head;

                if (chara_model->ry <= 0x2E8 && chara_model->ry >= 0x2D5) {
                    miracle_flower_demo_colon_set_spin(work->colon, 0);
                    chara_model->ry = 0x2E8;
                    work->step++;
                    break;
                }
            }

            if (work->timer == 0x40) {
                g_sys_real.pl_event_mode = 1;
                miracle_flower_demo_pl_set_turn_frames(work->player, FRAMES(30));
                miracle_flower_demo_pl_turn_to(work->player, 0x118);
            }

            work->timer += 2;
            break;

        case 9:
            (*ene_util_set_anim)(work->colon, 3, 0.5f, 1);
            (*scTalkStart)(SC_AGITO_206);
            work->step++;
            break;

        case 10:
            if ((*scenario_is_running)()) {
                break;
            }

            work->timer = 255;
            g_sys->stage_lighting_task->status = 1;
            work->light = (*dralig_create)(task, 0);
            (*dralig_set_dir)(work->light, 0.0f, -1.0f, 0.0f);
            (*dralig_set_color)(work->light, 0, 0, 0);
            work->step++;
            break;

        case 11:
            (*stage_setup_light_color)(work->timer, work->timer, work->timer);
            (*dralig_set_color)(work->light, 0, 0x80 - work->timer / 2, 0);
            work->timer -= 5;

            if (work->timer < 31) {
                work->timer = 0;
                work->step++;
            }
            break;

        case 12: {
            ObjSolid *danshin_model;
            Task *danshin;

            danshin = miracle_flower_demo_danshin_create(task);
            work->danshin = danshin;
            (*ene_util_set_anim)(work->colon, 1, 0.5f, 0);
            danshin_model = (ObjSolid *)work->danshin->obj_head;
            (*dracam_set_steps)(work->cam, FRAMES(30.0f));
            (*dracam_move_ipos)(work->cam, danshin_model->tx, danshin_model->ty + 20.0f,
                                danshin_model->tz);
            (*SdSet)(0x10);
            work->timer = FRAMES(60);
            work->step++;
            break;
        }

        case 13:
            if (work->timer--) {
                break;
            }

            (*scTalkStart)(SC_AGITO_207);
            work->timer = FRAMES(30);
            work->step++;
            break;

        case 14:
            if (work->timer--) {
                break;
            }

            miracle_flower_demo_colon_set_turn_frames(work->colon, FRAMES(30));
            miracle_flower_demo_colon_turn_to(work->colon, 0x168);
            work->step++;
            break;

        case 15:
            (*dracam_set_steps)(work->cam, FRAMES(30.0f));
            (*dracam_move_pos)(work->cam, -317.0f, 337.0f, -20.0f);
            (*dracam_move_ipos)(work->cam, -251.0f, 365.0f, -21.0f);
            work->step++;
            break;

        case 16:
            if ((*flag_test)(SAVE_FLAG_DHARUMANYO_DEMO_1)) {
                ObjSolid *danshin_model = (ObjSolid *)work->danshin->obj_head;

                (*dracam_set_pos)(work->cam, -430.0f, 320.0f, 40.0f);
                (*dracam_set_ipos)(work->cam, danshin_model->tx, danshin_model->ty + 50.0f,
                                   danshin_model->tz);
                work->step++;
            }
            break;

        case 17:
            if ((*flag_test)(SAVE_FLAG_DHARUMANYO_DEMO_2)) {
                miracle_flower_demo_colon_set_turn_frames(work->colon, FRAMES(30));
                miracle_flower_demo_colon_turn_to(work->colon, 0x2E8);
                work->step++;
            }
            break;

        case 18:
            if ((*flag_test)(SAVE_FLAG_DHARUMANYO_DEMO_3)) {
                miracle_flower_demo_colon_set_turn_frames(work->colon, FRAMES(30));
                miracle_flower_demo_colon_turn_to(work->colon, 0x168);
                work->step++;
            }
            break;

        case 19:
            if ((*scenario_is_running)()) {
                break;
            }

            miracle_flower_demo_danshin_set_fade_frames(work->danshin, FRAMES(30));
            miracle_flower_demo_danshin_fade_out(work->danshin, 0xFF);
            work->step++;
            break;

        case 20:
            (*scTalkStart)(SC_AGITO_208);
            work->step++;
            break;

        case 21:
            if ((*flag_test)(SAVE_FLAG_DHARUMANYO_DEMO_4)) {
                miracle_flower_demo_colon_set_turn_frames(work->colon, FRAMES(30));
                miracle_flower_demo_colon_turn_to(work->colon, 0x2E8);
                work->step++;
            }
            break;

        case 22:
            if (miracle_flower_demo_colon_is_turning(work->colon)) {
                break;
            }

            (*ene_util_set_anim)(work->colon, 1, 0.5f, 1);
            work->step++;
            break;

        case 23:
            if (!(*scenario_is_running)()) {
                work->timer = FRAMES(15);
                work->step++;
            }
            break;

        case 24:
            if (work->timer--) {
                break;
            }

            (*SdSet)(0x17F);
            miracle_flower_demo_colon_set_spin(work->colon, 0x80);
            miracle_flower_demo_colon_move_to(work->colon, -292.0f, 310.0f, 50.0f, 0.8f);
            work->timer = FRAMES(60);
            work->step++;
            break;

        case 25:
            (*scTalkStart)(SC_AGITO_215);
            work->step++;
            break;

        case 26:
            if ((*scenario_is_running)()) {
                break;
            }

            (*ene_talk_unlock_input)();
            g_sys_real.pause_disabled = 0;
            (*stage_setup_set_start_pos)(0x142, 0x94, 0xE6, -0x1D6, 0, 0);
            (*gauge_show)();
            work->step++;
            break;

        case 27:
            break;

        case 28:
            miracle_flower_demo_danshin_delete(work->danshin);
            miracle_flower_demo_pl_delete(work->player);
            (*dracam_destroy)(work->cam);
            g_cam_obj->hidden = 0;
            g_sys->stage_lighting_task->status = 0;
            (*stage_setup_light_color)(0xFF, 0xFF, 0xFF);
            (*tsk_kill_self_and_children)();
            return;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }
}

void miracle_flower_demo_pl_main(Task *task, ObjSolid *obj)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    if (DEMO_PL_WORK(task)->turn_left != 0) {
        L->angle += L->turn_step;

        if (L->angle >= 1024.0f) {
            L->angle -= 1024.0f;
        } else if (L->angle < 0.0f) {
            L->angle += 1024.0f;
        }

        L->turn_left--;
        g_pl_1_sld->ry = L->angle;
    }
}

Task *miracle_flower_demo_pl_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, miracle_flower_demo_pl_main, 0);

    if (task == NULL) {
        return NULL;
    }

    PRINTF(("プレイヤー制御\n"));
    DEMO_PL_WORK(task)->unk_00 = 0;
    DEMO_PL_WORK(task)->turn_frames = 10;
    DEMO_PL_WORK(task)->turn_left = 0;
    DEMO_PL_WORK(task)->walk_done = 1;
    DEMO_PL_WORK(task)->turn_step = 0.0f;

    g_sys_real.event_input_locked = 1;
    g_sys_real.controller[0].btn_held_down = 0;
    g_sys_real.controller[0].btn_pressed = 0;
    g_sys_real.pl_controller[0].btn_held_down = 0;
    g_sys_real.pl_controller[0].btn_pressed = 0;

    return task;
}

void miracle_flower_demo_pl_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
    g_sys_real.event_input_locked = 0;
    g_sys_real.pl_event_mode = 0;
}

void miracle_flower_demo_pl_walk(Task *task, int path)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->walk_done = 0;
    L->walk = (*ocs_player_set_abs)(g_pl_1, path, &L->walk_done);
}

int miracle_flower_demo_pl_is_walking(Task *task)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    return L->walk_done == 0;
}

void miracle_flower_demo_pl_set_turn_frames(Task *task, int frames)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->turn_frames = frames;
}

void miracle_flower_demo_nop(void) {}

void miracle_flower_demo_pl_turn_to(Task *task, unsigned short angle)
{
    DemoPlWork *L = DEMO_PL_WORK(task);
    int diff = g_pl_1_sld->ry - angle;

    if (diff < 0) {
        diff += 0x400;
    }

    if (diff > 0x200) {
        L->turn_step = (float)(0x400 - diff) / L->turn_frames;
    } else {
        L->turn_step = -(float)diff / L->turn_frames;
    }

    L->turn_left = L->turn_frames;
    L->angle = g_pl_1_sld->ry;
}

void mf_main(Task *task, ObjSolid *obj)
{
    DemoObjectWork *L = DEMO_OBJECT_WORK(task);

    if (DEMO_OBJECT_WORK(task)->thrown != 0 && !(g_sys->game_loops_count & 3)) {
        (*ene_util_sparkle_create)(task, 0);
    }

    if ((task->Eflags_0c & ENE_STATE_TOUCHED) || L->leave != 0) {
        (*ene_util_sparkle_create)(task, 0);
        (*tsk_kill_self_and_children)();
        return;
    }

    if (task->Eflags_0c & ENE_STATE_ON_FLOOR) {
        L->thrown = 0;
        task->Evx = 0.0f;
        task->Evy = 0.0f;
        task->Evz = 0.0f;
    }

    obj->ry = (obj->ry + 8) & 0x3FF;
}

Task *mf_new(Task *parent)
{
    Task *task = (*ene_util_create_child)(parent, mf_main, ENE_CATEGORY_TOUCH);
    float scale = 0.2f;
    ObjSolid *model;

    PRINTF(("mf_new\n"));

    if (task == NULL) {
        return NULL;
    }

    PRINTF(("mf_new success\n"));
    task->wave.wave_no = WAVE_MIRACLE_FLOWER_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_FLOWER_DEMO_TLB);

    model = (ObjSolid *)task->obj_head;
    task->Etype2 = 848;
    (*ene_util_set_model)(task, 0);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;

    model->tx = -350.0f;
    model->ty = 325.0f;
    model->sx = scale;
    model->sy = scale;
    model->sz = scale;

    (*SdSet)(0x39);
    return task;
}

void mf_throw(Task *task)
{
    DemoObjectWork *L = DEMO_OBJECT_WORK(task);

    task->Eflags_04 |=
        ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Egravity = 10;
    L->thrown = 1;
}

void mf_vanish(Task *task)
{
    DemoObjectWork *L = DEMO_OBJECT_WORK(task);

    L->leave = 1;
}

void miracle_flower_demo_colon_main(Task *task, ObjSolid *obj)
{
    DemoCharaWork *work = task->Ebuf00P;

    obj->ry = (obj->ry + work->spin) & 0x3FF;

    if (work->anim_wait != 0 && (*enemy_control)(task) != 0) {
        work->anim_wait = 0;
    }

    if (work->moving != 0
        && (*ene_move_to_point)(task, work->target_x, work->target_y, work->target_z, work->speed)
               == 0) {
        work->moving = 0;
    }

    if (work->turn_left != 0) {
        work->angle += work->turn_step;

        if (work->angle >= 1024.0f) {
            work->angle -= 1024.0f;
        } else if (work->angle < 0.0f) {
            work->angle += 1024.0f;
        }

        work->turn_left--;
        obj->ry = work->angle;
    }
}

Task *miracle_flower_demo_colon_create(Task *parent)
{
    DemoCharaWork *work;
    Task *task =
        (*ene_util_create_child)(parent, miracle_flower_demo_colon_main, ENE_CATEGORY_MAIN);

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_MIRACLE_FLOWER_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_FLOWER_DEMO_TLB);
    work = task->Ebuf00P = (*amem_alloc)(g_sys->memory_blocks, sizeof(DemoCharaWork));
    PRINTF(("コロン発生\n"));
    task->Etype2 = 849;
    (*ene_util_set_anim)(task, 0, 0.5f, 1);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    work->anim_wait = 0;
    work->angle = 0.0f;

    return task;
}

void miracle_flower_demo_nop_2(void) {}

void miracle_flower_demo_colon_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void miracle_flower_demo_colon_move_to(Task *task, float x, float y, float z, float speed)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->moving = 1;
    work->target_x = x;
    work->target_y = y;
    work->target_z = z;
    work->speed = speed;
}

int miracle_flower_demo_colon_is_moving(Task *task)
{
    DemoCharaWork *work = task->Ebuf00P;

    return work->moving;
}

void miracle_flower_demo_nop_3(void) {}

void miracle_flower_demo_nop_4(void) {}

void miracle_flower_demo_colon_set_spin(Task *task, int spin)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->spin = spin;
}

void miracle_flower_demo_colon_set_turn_frames(Task *task, int frames)
{
    DemoCharaWork *work = task->Ebuf00P;

    work->turn_frames = frames;
}

void miracle_flower_demo_colon_turn_to(Task *task, unsigned short angle)
{
    DemoCharaWork *work = task->Ebuf00P;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int diff = model->ry - angle;

    if (diff < 0) {
        diff += 0x400;
    }

    if (diff > 0x200) {
        work->turn_step = (float)(0x400 - diff) / work->turn_frames;
    } else {
        work->turn_step = -(float)diff / work->turn_frames;
    }

    work->turn_left = work->turn_frames;
    work->angle = model->ry;
    PRINTF(("コロンターン\n"));
}

int miracle_flower_demo_colon_is_turning(Task *task)
{
    DemoCharaWork *work = task->Ebuf00P;

    return work->turn_left != 0;
}

void miracle_flower_demo_danshin_main(Task *task, ObjSolid *obj)
{
    MiracleFlowerDemoDanshinWork *L = MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task);
    Gfx *gfx;
    ObjSolid *model = obj;

    if (L->fade_left != 0) {
        L->alpha -= L->fade_step;
        L->fade_left--;

        if (L->alpha < 0.0f) {
            L->alpha = 0.0f;
        }
    }

    gfx = L->gfx;
    model->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gSPDisplayList(
        gfx++, (*GetAddress)((int)g_miracle_flower_demo_hologram_dl, WAVE_MIRACLE_FLOWER_DEMO_TLB));

    if (L->flicker_at < L->frame) {
        gDPSetAlphaCompare(gfx++, G_AC_DITHER);

        if ((*okutani_rand)(10) + L->flicker_at < L->frame) {
            L->flicker_at = (*okutani_rand)(60) + L->frame;
        }
    }

    gDPSetEnvColor(gfx++, 0, 0, 0x60, (L->frame & 1) ? L->alpha : L->alpha * 0.5);
    gSPEndDisplayList(gfx++);
    L->frame++;
}

Task *miracle_flower_demo_danshin_create(Task *parent)
{
    Task *task =
        (*ene_util_create_child)(parent, miracle_flower_demo_danshin_main, ENE_CATEGORY_TOUCH);
    ObjSolid *model;
    MiracleFlowerDemoDanshinWork *L;

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_MIRACLE_FLOWER_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_MIRACLE_FLOWER_DEMO_TLB);
    model = (ObjSolid *)task->obj_head;
    model->init_glist =
        (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, 255, 0, 0, 0) | ANIME_GLIST_COPY);
    PRINTF(("ダンシン\n"));
    task->Etype2 = 783;
    (*ene_util_set_anim)(task, 2, 0.05f, 0);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    (*ene_util_scale_by)(task, 1.2f);
    L = MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task);
    L->gfx = (*amem_alloc)(g_sys->memory_blocks, 0x80);

    model->ry = 0x160;
    model->tx = -230.0f;
    model->ty = 320.0f;
    model->tz = -30.0f;

    L->fade_frames = 0;
    L->frame = 0;
    L->fade_left = 0;
    L->alpha = 255.0f;

    return task;
}

void miracle_flower_demo_danshin_delete(Task *task)
{
    MiracleFlowerDemoDanshinWork *L = MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task);

    (*amem_free)(g_sys->memory_blocks, L->gfx);
    (*tsk_kill_with_children)(task);
}

void miracle_flower_demo_danshin_set_fade_frames(Task *task, int frames)
{
    MiracleFlowerDemoDanshinWork *L = MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task);

    L->fade_frames = frames;
}

void miracle_flower_demo_danshin_fade_out(Task *task, int alpha)
{
    MiracleFlowerDemoDanshinWork *L = MIRACLE_FLOWER_DEMO_DANSHIN_WORK(task);

    L->fade_left = L->fade_frames;
    L->alpha = alpha;
    L->fade_step = L->alpha / L->fade_frames;
}
