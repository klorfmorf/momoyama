/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/kyoseki.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

typedef enum KyosekiDemoStep {
    CAMERA_PAN_STEP = 0,
    ROCK_SHAKE_STEP = 2,
    ROCK_FLY_STEP = 1,
    ROCK_SPLIT_STEP = 3,
    DEMO_END_STEP = 4
} KyosekiDemoStep;

void kyoseki_init(Task *task, ObjSolid *obj)
{
    int gone = (*flag_test)(SAVE_FLAG_MEGALITH_DEMO_DONE);
    KyosekiWork *L = KYOSEKI_WORK(task);
    ObjSolid *kyoseki_2_model;

    if (gone) {
        PRINTF(("DEMO: KYOSEKI HAKAI DEMO KILL\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                    | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                    | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDEABLE;
    task->Etype2 = 591;
    task->Ecol_entry = 1;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Ehealth = 30;

    obj->tx = -515.0f;
    obj->ty = -230.0f;
    obj->tz = -49.0f;
    obj->ry = 0x2CF;

    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_cylinder)(task, 310, 600, 0);
    (*ene_util_set_model_scaled)(task, 1);
    (*ene_move_ground_set)(task);
    obj->sx = obj->sy = obj->sz = 0.15f;

    L->kyoseki_2 =
        (*ene_util_2_effect_create)(task, kyoseki_2_init, obj->tx, obj->ty, obj->tz, obj->ry);
    if (L->kyoseki_2 != NULL) {
        L->kyoseki_2->wave.wave_no = WAVE_KYOSEKI_TLB;
        L->kyoseki_2->wave.data = (*wave_uty_get_addr)(WAVE_KYOSEKI_TLB);
    }

    kyoseki_2_model = (ObjSolid *)L->kyoseki_2->obj_head;
    kyoseki_2_model->tx = obj->tx;
    kyoseki_2_model->ty = obj->ty;
    kyoseki_2_model->tz = obj->tz;
    PRINTF(("Set [Kyoseki]\n"));
    (*tsk_chg)(kyoseki_wait_hit);
}

void kyoseki_wait_hit(Task *task, ObjSolid *obj)
{
    Task *attacker;

    if (task->Eflags_0c & ENE_STATE_HIT) {
        attacker = task->hit_by;
        PRINTF(("pD [%x]\n", attacker));
        task->Ehealth = 30;

        if (attacker != NULL) {
            if ((attacker->hit_kind == HIT_KIND_PL_BLUNT_2
                 || attacker->hit_kind == HIT_KIND_PL_BLUNT_3
                 || attacker->hit_kind == HIT_KIND_PL_BLADE_2
                 || attacker->hit_kind == HIT_KIND_PL_BLADE_3)
                && (g_save.weapon_level[0] == 1 || g_save.weapon_level[1] == 1
                    || g_save.weapon_level[2] == 1 || g_save.weapon_level[3] == 1
                    || g_save.weapon_level[0] == 2 || g_save.weapon_level[1] == 2
                    || g_save.weapon_level[2] == 2 || g_save.weapon_level[3] == 2)) {
                PRINTF(("ATK: LEVEL 2 !!\n"));
                (*SdSet2)(0x24F);
                (*SdSet2)(0x119);

                (*ene_talk_lock_input)();
                (*ene_talk_stop_enemies)();
                task->Eflags_0c &= ~ENE_STATE_HIT;
                task->Etimer = 60;
                (*tsk_chg)(kyoseki_demo_wait);
            } else {
                PRINTF(("ATK: NOT LEVEL 3 !!\n"));
                (*SdSet2)(0x24F);
                task->Eflags_0c &= ~ENE_STATE_HIT;
                task->Etimer = 7;
                (*tsk_chg)(kyoseki_hit_pause);
            }
        }
    }
}

void kyoseki_hit_pause(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("ATK OK!!\n"));
    (*tsk_chg)(kyoseki_wait_hit);
}

void kyoseki_demo_wait(Task *task, ObjSolid *obj)
{
    Task *cam;
    KyosekiWork *L = KYOSEKI_WORK(task);

    if (task->Etimer--) {
        return;
    }

    PRINTF(("DESTROY!! START\n"));
    L->key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    cam = (*dracam_create)(task, 0);
    L->cam = cam;
    (*dracam_set_cam)(cam, L->key);
    g_cam_obj->hidden = 1;
    task->Etimer = 0;
    (*tsk_chg)(kyoseki_demo);
}

void kyoseki_demo(Task *self, ObjSolid *model)
{
    Task *task = self;
    KyosekiWork *L = KYOSEKI_WORK(task);
    ObjSolid *kyoseki_2_model = (ObjSolid *)L->kyoseki_2->obj_head;

    Task *blast;
    ObjSolid *blast_model;

    switch (L->state) {
        case CAMERA_PAN_STEP:
            if (task->Etimer == 0) {
                PRINTF(("CAMERA_PAN_STEP\n"));
                (*flag_set_temp)(0);
                (*dracam_set_steps)(L->cam, 25.0f);
                (*dracam_move_view)(L->cam, 2816.0f);
                (*dracam_move_pos)(L->cam, -714.0f, -121.0f, 151.0f);
                (*dracam_move_ipos)(L->cam, -600.0f, -149.0f, 39.0f);
            }

            if (!(*dracam_is_moving)(L->cam)) {
                task->Etimer = 0;
                L->state = ROCK_SHAKE_STEP;
            }
            break;

        case ROCK_SHAKE_STEP:
            task->Eflags_04 &= ~ENE_FLAG_GRAVITY;

            if (task->Etimer == 1) {
                (*SdSet2)(0x251);
            }

#ifdef EUROPE
            switch (task->Etimer % 2) {
                case 0:
                    model->tx = kyoseki_2_model->tx = model->tx + 1.0f;
                    (*dracam_set_ipos)(L->cam, -600.0f, -148.7f, 39.0f);
                    (*dracam_set_pos)(L->cam, -714.0f, -120.7f, 151.0f);
                    break;

                case 1:
                    model->tx = kyoseki_2_model->tx = model->tx - 1.0f;
                    (*dracam_set_ipos)(L->cam, -600.0f, -149.3f, 39.0f);
                    (*dracam_set_pos)(L->cam, -714.0f, -121.3f, 151.0f);
                    break;
            }

            if (task->Etimer == 50) {
#else
            switch (task->Etimer & 3) {
                case 0:
                    model->tx = kyoseki_2_model->tx = model->tx + 1.0f;
                    (*dracam_set_ipos)(L->cam, -600.0f, -148.7f, 39.0f);
                    (*dracam_set_pos)(L->cam, -714.0f, -120.7f, 151.0f);
                    break;

                case 1:
                    break;

                case 2:
                    model->tx = kyoseki_2_model->tx = model->tx - 1.0f;
                    (*dracam_set_ipos)(L->cam, -600.0f, -149.3f, 39.0f);
                    (*dracam_set_pos)(L->cam, -714.0f, -121.3f, 151.0f);
                    break;

                case 3:
                    break;
            }

            if (task->Etimer == 60) {
#endif
                (*SdSet2)(0x251 | SD_SE_FADE_OUT);
                task->Etimer = 0;
                L->state = ROCK_FLY_STEP;
            }
            break;

        case ROCK_FLY_STEP:
            if (task->Etimer == 1) {
                PRINTF(("ROCK_FLY_STEP\n"));
                (*ene_util_set_model_scaled)(task, 2);
                model->sx = model->sy = model->sz = 0.15f;
                L->kyoseki_2->Eflags_04 |= ENE_FLAG_VISIBLE;
                (*kyoseki_smoke)(task);
                (*SdSet2)(0x13C);
            }

#ifdef EUROPE
            model->ty = kyoseki_2_model->ty = model->ty + 20.0 * 6.0 / 5.0;
#else
            model->ty = kyoseki_2_model->ty = model->ty + 20.0;
#endif
            model->ry = kyoseki_2_model->ry = (model->ry + 0x40) & 0x3FF;
            (*dracam_set_ipos)(L->cam, model->tx, model->ty + 20.0f, model->tz);

#ifdef EUROPE
            if (task->Etimer == 40) {
#else
            if (task->Etimer == 48) {
#endif
                task->Etimer = 0;
                L->state = ROCK_SPLIT_STEP;
            }
            break;

        case ROCK_SPLIT_STEP:
            if (task->Etimer == 1) {
                PRINTF(("ROCK_SPLIT_STEP\n"));
            }

#ifdef EUROPE
            if (task->Etimer == 15) {
#else
            if (task->Etimer == 20) {
#endif
                blast = kyoseki_explode(task);
                if (blast == NULL) {
                    PRINTF(("WARN bakuhatsu_D == NULL\n"));
                    break;
                }

                blast_model = (ObjSolid *)blast->obj_head;
#ifdef EUROPE
                blast_model->ty -= 24.0;
                blast_model->tx -= 24.0;
#else
                blast_model->ty -= 20.0;
                blast_model->tx -= 20.0;
#endif
                (*SdSet2)(0x13D);
            }

#ifdef EUROPE
            if (task->Etimer >= 15 && task->Etimer < 26) {
                model->tx += (*trig_sin)(model->ry) * 3.0 * 6.0 / 5.0;
                model->tz += (*trig_cos)(model->ry) * 3.0 * 6.0 / 5.0;
                kyoseki_2_model->tx -= (*trig_sin)(kyoseki_2_model->ry) * 3.0 * 6.0 / 5.0;
                kyoseki_2_model->tz -= (*trig_cos)(kyoseki_2_model->ry) * 3.0 * 6.0 / 5.0;
            }

            if (task->Etimer >= 25) {
                model->tx += (*trig_sin)(model->ry) * 2.0 * 12.0 / 5.0;
                model->tz += (*trig_cos)(model->ry) * 2.0 * 12.0 / 5.0;
                kyoseki_2_model->tx -= (*trig_sin)(kyoseki_2_model->ry) * 2.0 * 7.0 / 5.0;
                kyoseki_2_model->tz -= (*trig_cos)(kyoseki_2_model->ry) * 2.0 * 7.0 / 5.0;
                model->rz = (model->rz - 6) & 0x3FF;
                kyoseki_2_model->rz = (kyoseki_2_model->rz + 6) & 0x3FF;
            }
#else
            if (task->Etimer >= 20 && task->Etimer < 31) {
                model->tx += (*trig_sin)(model->ry) * 3.0;
                model->tz += (*trig_cos)(model->ry) * 3.0;
                kyoseki_2_model->tx -= (*trig_sin)(kyoseki_2_model->ry) * 3.0;
                kyoseki_2_model->tz -= (*trig_cos)(kyoseki_2_model->ry) * 3.0;
            }

            if (task->Etimer >= 30) {
                model->tx += (*trig_sin)(model->ry) * 2.0;
                model->tz += (*trig_cos)(model->ry) * 2.0;
                kyoseki_2_model->tx -= (*trig_sin)(kyoseki_2_model->ry) * 2.0;
                kyoseki_2_model->tz -= (*trig_cos)(kyoseki_2_model->ry) * 2.0;
                model->rz = (model->rz + 5) & 0x3FF;
                kyoseki_2_model->rz = (kyoseki_2_model->rz - 5) & 0x3FF;
            }
#endif

            if (task->Etimer == 90) {
                task->Etimer = 0;
                L->state = DEMO_END_STEP;
            }
            break;

        case DEMO_END_STEP:
            if (task->Etimer == 1) {
                PRINTF(("DEMO_END\n"));
                (*dracam_set_steps)(L->cam, 125.0f);
                (*dracam_move_view)(L->cam, 2816.0f);
                (*dracam_move_pos)(L->cam, -486.0f, -206.0f, 95.0f);
                (*dracam_move_ipos)(L->cam, -494.0f, -206.0f, -9.0f);
            }

            if (!(*dracam_is_moving)(L->cam)) {
                (*flag_clear_temp)(0);
                (*tsk_chg)(kyoseki_demo_end);
            }
            break;
    }

    (*dracam_copy_cam)(L->cam, L->key);
    task->Etimer++;
}

void kyoseki_demo_end(Task *task, ObjSolid *obj)
{
    KyosekiWork *L = KYOSEKI_WORK(task);
    AnimeCamera *key = (*dracam_get_cam)(L->cam);
    int i;

    (*flag_set)(SAVE_FLAG_MEGALITH_DEMO_DONE);
    L->key = key;
    for (i = 0; i < 60; i++) {
    }
    (*ene_talk_unlock_input)();
    g_cam_obj->hidden = 0;
    g_cam_task->Ctarget_blend_frames = 30;
    (*ene_talk_resume_enemies)();
    (*dracam_destroy)(L->cam);
    (*tsk_kill_self_and_children)();
}

void kyoseki_2_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Kyoseki2]\n"));
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 591;
    (*ene_util_set_model_scaled)(task, 3);
    obj->sx = obj->sy = obj->sz = 0.15f;
    (*tsk_chg)(kyoseki_2_idle);
}

void kyoseki_2_idle(Task *task, ObjSolid *obj) {}

Task *kyoseki_explode(Task *task)
{
    Task *blast;
    Task *piece;
    int i;

    blast = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
    if (blast != NULL) {
        blast->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
        blast->Eeffect_silent = 1;
        (*ene_util_scale_by)(blast, 14.0f);

        for (i = 0; i < 6; i++) {
            piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                (*ene_util_scale_by)(piece, 10.0f);
                (*ene_move_set_vel)(piece, 3.5f, 0x3F0, i * 170);
            }
        }

        for (i = 0; i < 3; i++) {
            piece = (*ene_util_create_child)(task, ene_common_debris_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
                (*ene_move_set_vel)(piece, 3.5f, 0x301, i * 0x60);
                piece->Etimer = 6;
            }
        }

        return blast;
    }

    return NULL;
}

Task *kyoseki_smoke(Task *task)
{
    int i;
    Task *piece;

    for (i = 0; i < 6; i++) {
        piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            piece->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
            (*ene_util_scale_by)(piece, 3.0f);
            (*ene_move_set_vel)(piece, -10.0f, 0x90, i * 170);
        }
    }

    return piece;
}
