/*
 * Author: Noriyuki Gonda (likely)
 */

#include "enemy_tlb/dogu_demo.h"
#include "demo_work.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_dogu_demo_cam_path[4] = {
    { -340.9f, -63.2f, -131.7f },
    { 6.2f, -33.1f, -222.6f },
    { 254.1f, 121.5f, 239.7f },
    { 122.6f, 120.6f, 372.7f },
};
// clang-format on

void dogu_demo_init(Task *task, ObjSolid *obj)
{
    DoguDemoSubWork *work = DOGU_DEMO_WORK(task)->work =
        (*amem_alloc)(g_sys->memory_blocks, sizeof(DoguDemoSubWork));

    PRINTF(("pemo_new c\n"));
    work->dogu = dogu_demo_dogu_create(g_ene_mgr.main_task);
    PRINTF(("pemo_new c2\n"));
    task->Estep_count = 2000;

    ENE_TALK_SEQUENCE_FAR(task, ene_talk_wait_touch_init, dogu_demo_main);
}

void dogu_demo_main(Task *task, ObjSolid *obj)
{
    DoguDemoSubWork *work = DOGU_DEMO_WORK(task)->work;
    Task *ring;
    ObjSolid *node;
    Task *header = task;

    switch (work->step) {
        case 0:
            if (g_save.has_miracle_item[0] && g_save.has_miracle_item[1]
                && g_save.has_miracle_item[2] && g_save.has_miracle_item[3]) {
                work->step++;
            } else {
                PRINTF(("アイテムが揃っていません\n"));
                (*amem_free)(g_sys->memory_blocks, DOGU_DEMO_WORK(task)->work);
                (*tsk_kill_self)();
                return;
            }
            break;

        case 1:
            PRINTF(("遮光器土偶デモ突入\n"));
            work->player = dogu_demo_pl_create(header);
            dogu_demo_pl_walk(work->player, 0x66);
            work->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
            work->cam = (*dracam_create)(header, 0);
            (*dracam_set_cam)(work->cam, work->key);
            g_cam_obj->hidden = 1;

            (*dracam_set_steps)(work->cam, 30.0f);
            (*dracam_move_view)(work->cam, 2560.0f);
            (*dracam_set_steps)(work->cam, 60.0f);
            (*dracam_move_ipos)(work->cam, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz);
            (*dracam_set_steps)(work->cam, 5.0f);
            (*dracam_move_pos_path)(work->cam, 2, g_dogu_demo_cam_path, 1.0f, 120);

            (*flag_set_temp)(0);
            work->step++;
            break;

        case 2:
            if (!dogu_demo_pl_is_walking(work->player) && !(*dracam_is_moving)(work->cam)) {
                (*scTalkStart)(SC_DOUTYU_502);
                work->step++;
            }
            break;

        case 3:
            if ((*scenario_is_running)()) {
                break;
            }
            if ((*flag_test)(SAVE_FLAG_GOING_TO_SPACE)) {
                (*flag_clear)(SAVE_FLAG_GOING_TO_SPACE);
            }

            (*dracam_set_steps)(work->cam, 60.0f);
            (*dracam_move_ipos)(work->cam, 0.0f, g_pl_1_sld->ty, g_pl_1_sld->tz);
            (*dracam_set_steps)(work->cam, 90.0f);
            (*dracam_move_pos)(work->cam, 0.0f, -75.4f, 525.7f);
            work->step++;
            break;

        case 4:
            if (!(*dracam_is_moving)(work->cam)) {
                (*scTalkStart)(SC_DOUTYU_505);
                work->step++;
            }
            break;

        case 5:
            if ((*scenario_is_running)()) {
                break;
            }

            if ((*flag_test)(SAVE_FLAG_WENT_TO_SPACE)) {
                work->step++;
            } else {
                if (work->player != NULL) {
                    dogu_demo_pl_delete(work->player);
                }

                if (work->cam != NULL) {
                    g_cam_task->Ctarget_blend_frames = 60;
                    g_cam_obj->hidden = 0;
                    (*dracam_set_view)(work->cam, 0x1400);
                    (*dracam_destroy)(work->cam);
                }

                (*amem_free)(g_sys->memory_blocks, DOGU_DEMO_WORK(task)->work);
                PRINTF(("遮光器土偶デモは完全に終了しました\n"));
                (*tsk_kill_self_and_children)();
            }
            break;

        case 6:
#ifndef JAPAN_0
            if (g_pl_1->Pcharacter == CHR_GOE) {
                g_pl_1->Pcontrol->jyutu_time = 0;
                g_pl_1->Pcontrol->model_swap = 2;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
            }
#endif

            g_ene_mgr.limits[0] = 50;
            dogu_demo_dogu_start_tex_anim(work->dogu);
            ring = gring_create(work->dogu, 0xFF, 0xFF, 50, 60, 1.15f);
            gring_set_pos(ring, 20.0f, -60.0f, 148.0f);
            gring_set_rot(ring, 0x100, 0, 0);
            ring = gring_create(work->dogu, 0xFF, 0xFF, 50, 60, 1.15f);
            gring_set_pos(ring, -30.0f, -60.0f, 148.0f);
            gring_set_rot(ring, 0x100, 0, 0);

            (*SdSet)(0x139);
            work->timer = 60;
            work->step++;
            break;

        case 7:
            if (work->timer--) {
                break;
            }

            g_sys_real.pl_event_mode = 1;
            (*SdSet2)(0x251);
            work->timer = 90;
            work->step++;
            break;

        case 8:
            if (work->timer & 1) {
                (*dracam_set_pos)(work->cam, 0.0f, -75.4f, 525.7f);
                (*dracam_set_ipos)(work->cam, 0.0f, g_pl_1_sld->ty, g_pl_1_sld->tz);
            } else {
                (*dracam_set_pos)(work->cam, 0.0f, -72.4f, 525.7f);
                (*dracam_set_ipos)(work->cam, 0.0f, g_pl_1_sld->ty - 3.0f, g_pl_1_sld->tz);
            }

            if (work->timer--) {
                break;
            }

            (*fade_start_color_timed)(header, 0xFF, 0xFF, 0xFF, 3, 3, 7);
            dogu_demo_dogu_set_vel(work->dogu, 3.0f, 10.0f, 2.0f);
            dogu_demo_pl_set_pos(work->player, 0.0f, -100.0f, 525.7f);
            (*SdSet)(0x138);
            work->timer = 15;
            work->step++;
            break;

        case 9:
            if (!(work->timer & 1)) {
                node =
                    (ObjSolid *)gring_create(work->dogu, 60, 0xFF, 0xFF, 60, 1.15f)->obj_head->next;
                node->rx = 0;
                node->rz = 0x200;
            }

            if (work->timer--) {
                break;
            }

            work->timer = 60;
            work->step++;
            break;

        case 10:
            if (work->timer == 30) {
                (*SdSet)(0x251 | SD_SE_FADE_OUT);
            }
            if (work->timer--) {
                break;
            }

            work->step++;
            break;

        case 11:
            dogu_demo_dogu_set_pos(work->dogu, 632.0f, 399.0f, -284.0f);
            dogu_demo_dogu_set_vel(work->dogu, 3.0f, 10.0f, 2.0f);
            dogu_demo_dogu_set_growth(work->dogu, 0.93f);

            (*dracam_set_pos)(work->cam, 396.0f, -165.0f, -76.0f);
            (*dracam_set_ipos)(work->cam, 455.0f, -24.0f, -128.0f);
            (*dracam_set_steps)(work->cam, 90.0f);
            (*dracam_move_pos)(work->cam, 400.0f, -176.0f, -127.0f);
            (*dracam_set_steps)(work->cam, 90.0f);
            (*dracam_move_ipos)(work->cam, 455.0f, -25.0f, -129.0f);

            work->timer = 75;
            work->step++;
            break;

        case 12:
            if (work->timer--) {
                break;
            }

            (*SdSet)(0x28E);
            (*okutani_create_kiran)(header, 455.0f, 0.0f, -125.0f, 2.0f, 1.0f, 8, 7);

            if (work->dogu != NULL) {
                (*tsk_kill_with_children)(work->dogu);
                work->dogu = NULL;
            }

            work->timer = 120;
            work->step++;
            break;

        case 13:
            if (!(*dracam_is_moving)(work->cam)) {
                (*dracam_set_steps)(work->cam, 360.0f);
                (*dracam_move_pos)(work->cam, 404.0f, -187.0f, -178.0f);
            }

            if (work->timer--) {
                break;
            }

            (*flag_clear)(SAVE_FLAG_DOGU_DEMO);

            if (work->player != NULL) {
                dogu_demo_pl_delete(work->player);
            }
            if (work->dogu != NULL) {
                (*tsk_kill_with_children)(work->dogu);
            }

            (*amem_free)(g_sys->memory_blocks, DOGU_DEMO_WORK(task)->work);
            (*tsk_kill_self_and_children)();
            (*stage_setup_set_start_pos)(0xA8, 0, -75, 435, 0x200, 0);
            return;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, work->key);
    }
}

void dogu_demo_pl_main(Task *task, ObjSolid *obj)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    if (DEMO_PL_WORK(task)->turn_left != 0) {
        L->angle += L->turn_step;

        if (L->angle >= 16399.0f) {
            L->angle -= 16399.0f;
        }

        L->turn_left--;
        g_pl_1_sld->ry = L->angle;
    }
}

Task *dogu_demo_pl_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, dogu_demo_pl_main, 0);

    if (task == NULL) {
        return NULL;
    }

    DEMO_PL_WORK(task)->unk_00 = 0;
    DEMO_PL_WORK(task)->turn_frames = 10;
    DEMO_PL_WORK(task)->turn_left = 0;
    DEMO_PL_WORK(task)->walk_done = 1;
    DEMO_PL_WORK(task)->turn_step = 0.0f;
    g_sys_real.event_input_locked = 1;

    return task;
}

void dogu_demo_pl_delete(Task *task)
{
    (*tsk_kill_with_children)(task);
    g_sys_real.event_input_locked = 0;
    g_sys_real.pl_event_mode = 0;
}

void dogu_demo_pl_walk(Task *task, int path)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    L->walk_done = 0;
    L->walk = (*ocs_player_set_abs)(g_pl_1, path, &L->walk_done);
}

int dogu_demo_pl_is_walking(Task *task)
{
    DemoPlWork *L = DEMO_PL_WORK(task);

    return L->walk_done == 0;
}

void dogu_demo_nop(void) {}

void dogu_demo_pl_set_pos(Task *player, float x, float y, float z)
{
    g_pl_1_sld->tx = x;
    g_pl_1_sld->ty = y;
    g_pl_1_sld->tz = z;
}

void dogu_demo_nop_2(void) {}

void dogu_demo_dogu_main(Task *task, ObjSolid *obj)
{
    DoguDemoDoguWork *L = DOGU_DEMO_DOGU_WORK(task);

    obj->tx += DOGU_DEMO_DOGU_WORK(task)->shake;
    DOGU_DEMO_DOGU_WORK(task)->shake = -DOGU_DEMO_DOGU_WORK(task)->shake;

    if (DOGU_DEMO_DOGU_WORK(task)->anim_wait != 0 && (*enemy_control)(task) != 0) {
        DOGU_DEMO_DOGU_WORK(task)->anim_wait = 0;
    }

    obj->tx += L->vel_x;
    obj->ty += L->vel_y;
    obj->tz += L->vel_z;
    obj->sx *= L->growth;
    obj->sy *= L->growth;
    obj->sz *= L->growth;
}

Task *dogu_demo_dogu_create(Task *parent)
{
    Task *task = (*ene_util_create_child)(parent, dogu_demo_dogu_main, ENE_CATEGORY_COL);
    DoguDemoDoguWork *L;
    ObjSolid *model;

    if (task == NULL) {
        return NULL;
    }

    task->wave.wave_no = WAVE_DOGU_DEMO_TLB;
    task->wave.data = (*wave_uty_get_addr)(WAVE_DOGU_DEMO_TLB);
    L = DOGU_DEMO_DOGU_WORK(task);
    model = (ObjSolid *)task->obj_head;
    task->Etype2 = 822;
    task->Ecol_entry = 0;
    (*ene_util_set_model)(task, 0);
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    (*ocs_player_tex_anim_set)(task, 0, 0.0f, 0);
    task->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;

    model->init_glist = g_gfx_data_stage_fog_dl;
    model->sx = 0.1f;
    model->sy = 0.1f;
    model->sz = 0.1f;
    model->tx = -4.0f;
    model->ty = -90.0f;
    model->tz = 67.0f;

    L->unk_00 = 0;
    L->unk_04 = 10;
    L->anim_wait = 0;
    L->growth = 1.0f;

    return task;
}

void dogu_demo_nop_3(void) {}

void dogu_demo_nop_4(void) {}

void dogu_demo_dogu_start_tex_anim(Task *task)
{
    task->Eflags_04 |= ENE_FLAG_TEX_ANIMATE;
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 0);
}

void dogu_demo_dogu_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void dogu_demo_dogu_set_vel(Task *task, float x, float y, float z)
{
    DoguDemoDoguWork *L = DOGU_DEMO_DOGU_WORK(task);

    L->vel_x = x;
    L->vel_y = y;
    L->vel_z = z;
}

void dogu_demo_dogu_set_growth(Task *task, float growth)
{
    DoguDemoDoguWork *L = DOGU_DEMO_DOGU_WORK(task);

    L->growth = growth;
}

void gring_main(Task *task, ObjSolid *obj)
{
    GringWork *L = GRING_WORK(task);

    gring_scale_by(task, GRING_WORK(task)->growth);
    L->alpha -= L->alpha_step;

    if (L->alpha <= 0.0f) {
        (*tsk_kill_self_and_children)();
        return;
    }

    L->alpha8 = L->alpha;
    (*ene_util_env_color_dl)(task, L->alpha8, L->r, L->g, L->b);
}

Task *gring_create(Task *task, int r, int g, int b, int frames, float scale)
{
    Task *ring = (*ene_util_create_child)(task, gring_main, ENE_CATEGORY_EFFECT);
    GringWork *L;
    ObjSolid *model;
    ObjSolid *node;
    Gfx *dl;

    if (ring == NULL) {
        return NULL;
    }

    PRINTF(("gring: %.1f\n", scale));
    ring->wave.wave_no = WAVE_DOGU_DEMO_TLB;
    ring->wave.data = (*wave_uty_get_addr)(WAVE_DOGU_DEMO_TLB);

    GRING_WORK(ring)->dogu = task;
    GRING_WORK(ring)->dogu_model = (ObjSolid *)task->obj_head;
    model = (ObjSolid *)ring->obj_head;
    ring->Etype2 = 649;
    L = GRING_WORK(ring);
    (*ene_util_set_model)(ring, 0);
    ring->Eid = g_ene_mgr.next_id;
    g_ene_mgr.next_id++;
    ring->Eflags_04 = ENE_FLAG_VISIBLE;
    model->sx = model->sy = model->sz = 0.1f;

    L->alpha8 = 0xFF;
    L->alpha = 255.0f;
    L->alpha_step = 256.0f / frames;
    L->growth = 1.1f;
    L->r = r;
    L->g = g;
    L->b = b;

    dl = model->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(ring, L->alpha8, r, g, b)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    model->tx = L->dogu_model->tx;
    model->ty = L->dogu_model->ty;
    model->tz = L->dogu_model->tz;

    node = (ObjSolid *)(*obj_alloc_front)(ring, 2, 1);
    if (node == NULL) {
        return ring;
    }

    (*ene_util_set_model)(ring, 0);
    node->init_glist = dl;
    node->tx = L->dogu_model->tx;
    node->ty = L->dogu_model->ty;
    node->tz = L->dogu_model->tz;
    gring_set_rot(ring, 0, 0, 0);

    return ring;
}

void gring_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
    model = (ObjSolid *)model->header.next;
    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void gring_set_rot(Task *task, int rot_x, int rot_y, int rot_z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->rx = rot_x;
    model->ry = rot_y;
    model->rz = rot_z;
    model = (ObjSolid *)model->header.next;
    model->rx = (rot_x + 0x200) & 0x3FF;
    model->ry = rot_y;
    model->rz = rot_z;
}

void gring_scale_by(Task *task, float factor)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->sx *= factor;
    model->sy *= factor;
    model->sz *= factor;
    model = (ObjSolid *)model->header.next;
    model->sx *= factor;
    model->sy *= factor;
    model->sz *= factor;
}
