/*
 * Author: Masahiro Yamamoto (likely)
 */

#include "enemy_tlb/kameisi.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_util.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

AnimeCamera *g_kameisi_cam;

Task *kameisi_create_child(Task *parent, TaskFunc func, unsigned char category,
                           unsigned short wave_no)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->wave.wave_no = wave_no;
        task->wave.data = (*wave_uty_get_addr)(wave_no);
    }

    return task;
}

void kameisi_ginneko(Task *task, ObjSolid *obj)
{
    KameisiGinnekoWork *L = KAMEISI_GINNEKO_WORK(task);

    switch (L->step) {
        case 0:
            PRINTF((" ginneko start %x\n", task));
            task->Etype = task->Etype2 = 1;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
            task->hit_kind = HIT_KIND_TREASURE;

            (*ene_util_set_model_scaled)(task, 2);
            (*ene_util_set_atk_sphere)(task, 500, 50, 0);
            (*ene_util_shadow_create)(task, 8, 0);
            (*ene_util_face_cam)(task);

            L->step = 1;
            break;

        case 1:
            if (!L->landed && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
                PRINTF(("銀ねこが地面に到着しました。\n"));
                (*sd_location_play_pos_range)(0x2A5, g_kameisi_cam, obj->tx, obj->ty, obj->tz,
                                              400.0f);
                L->landed = 1;
            }

            if (task->Eflags_0c & ENE_STATE_TOUCHED) {
                (*scTalkStart)(SC_KYOTU_101);
                (*ene_util_shadow_hide)(task);
                (*ene_util_sparkle_create)(task, 0);
                (*flag_set)(SAVE_FLAG_SILVER_CAT_TURTLE_ROCK);
                task->Eflags_04 = 0;
                L->step = 2;
            }
            break;

        case 2:
            if (!(*scenario_is_running)()) {
                (*save_check_lucky_cats)();
                PRINTF(("集めた招き猫の数=%d \n"));
                (*tsk_kill_self_and_children)();
            }
            break;
    }
}

void kameisi_stone_main(Task *task, ObjSolid *obj)
{
    int step;
    Task *base = task;
    KameisiStoneWork *L = KAMEISI_STONE_WORK(task);
    ObjSolid *model = obj;

    step = L->step;
    switch (step) {
        case 0:
            PRINTF(("Set [亀石]: "));
            base->Etype = 809;
            base->Etype2 = 591;
            base->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_STAGE_COLLIDE
                            | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                            | ENE_FLAG_RIDEABLE;
            base->Ecol_entry = 0;

            (*ene_util_set_model_scaled)(base, 0);
            model->sx = 0.1f;
            model->sy = 0.1f;
            model->sz = 0.1f;
            model->tx = 440.0f;
            model->ty = -7.0f;
            model->tz = -105.0f;

            L->step = 1;
            break;

        case 1:
            if (base->Eflags_0c & ENE_STATE_PUSHED) {
                L->timer = 0;
                L->step = 2;
            }
            break;

        case 2:
            if (!(base->Eflags_0c & ENE_STATE_PUSHED)) {
                L->timer = 0;
                L->step = 1;
            }

            if (L->timer % 13 == 1) {
                if (L->last_x != model->tx || L->last_y != model->ty || L->last_z != model->tz) {
                    (*sd_location_play_pos_range)(0x270, g_kameisi_cam, model->tx, model->ty,
                                                  model->tz, 1000.0f);
                }
            }
            break;
    }

    L->last_x = model->tx;
    L->last_y = model->ty;
    L->last_z = model->tz;
    L->timer++;
}

void kameisi_get_pos(Task *task, float *x, float *y, float *z)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;

    *x = head->tx;
    *y = head->ty;
    *z = head->tz;
}

void kameisi_init(Task *task, ObjSolid *obj)
{
    KameisiWork *L = KAMEISI_WORK(task);
    Task *object;
    ObjSolid *head;
    float x;
    float y;
    float z;

    switch (L->step) {
        case 0:
            L->stone = (*kameisi_create_child)(task, kameisi_stone_main, ENE_CATEGORY_COL,
                                               WAVE_KAMEISI_TLB);
            g_kameisi_cam = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
            L->step = 1;
            break;

        case 1:
            (*kameisi_get_pos)(L->stone, &x, &y, &z);

            if (-54.0f < z && !(*flag_test)(SAVE_FLAG_TURTLE_STONE_TOWER)) {
                (*SdSet)(0x108);
                (*flag_set)(SAVE_FLAG_TURTLE_STONE_TOWER);
                (*stage_setup_set_pos_cam)(0x133, -150, 15, -10, 0x200, 0x50, 0x200);
            } else if (z < -155.0f && !(*flag_test)(SAVE_FLAG_TURTLE_STONE_CAT)) {
                (*flag_set)(SAVE_FLAG_TURTLE_STONE_CAT);
                object = (*kameisi_create_child)(task, kameisi_ginneko, ENE_CATEGORY_ITEM,
                                                 WAVE_KAMEISI_TLB);
                head = (ObjSolid *)object->obj_head;
                head->tx = 445.0f;
                head->ty = 100.0f;
                head->tz = -100.0f;
            } else if (x < 394.0f && !(*flag_test)(SAVE_FLAG_TURTLE_STONE_TORII)) {
                (*SdSet)(0x108);
                (*flag_set)(SAVE_FLAG_TURTLE_STONE_TORII);
                (*stage_setup_set_pos_cam)(0x138, 291, -33, -541, 0x300, 0x50, 0x200);
            } else if (496.0f < x && !(*flag_test)(SAVE_FLAG_TURTLE_STONE_COINS)) {
                L->timer = 0;
                L->count = 0;
                L->step = 2;
            }
            break;

        case 2:
            (*flag_set)(SAVE_FLAG_TURTLE_STONE_COINS);

            if (L->timer % 10 == 0) {
                if (L->count < 5) {
                    (*SdSet)(0x23C);
                }

                object = (*kameisi_create_child)(task, ene_common_koban_init, ENE_CATEGORY_ITEM,
                                                 WAVE_KAMEISI_TLB);
                if (object == NULL) {
                    break;
                }

                head = (ObjSolid *)object->obj_head;
                if (head == NULL) {
                    break;
                }

                head->tx = 400.0f;
                head->ty = 100.0f;
                head->tz = -100.0f;
                object->Eheading = (L->count * 0x180) & 0x3FF;
                object->Evx = object->Evy = object->Evz = 0.0f;

                if (++L->count > 20) {
                    L->step = 1;
                }
            }
            break;
    }

    L->timer++;
}
