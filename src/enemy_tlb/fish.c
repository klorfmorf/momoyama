/*
 * Author: Masaru Moriwaki (likely)
 */

#include "enemy_tlb/fish.h"
#include "save_flags.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/flag.h"
#include "sys/obj_alloc.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"

typedef enum FishState { FISH_WAIT = 0, FISH_SEARCH = 6, FISH_SWIM = 1, FISH_CAUGHT = 7 } FishState;

void fish_gen(Task *task, ObjSolid *obj)
{
    FishWork *work = FISH_WORK(task);
    int sw = task->Earg00I;
    int kind = task->Earg01I;
    int mode = task->Earg02I;

    FISH_WORK(task)->sw = sw;
    FISH_WORK(task)->kind = kind;
    FISH_WORK(task)->mode = mode;
    FISH_WORK(task)->base_y = obj->ty;

    if (!(*flag_test)(SAVE_FLAG_SEEK_RED_FISH) && !(*flag_test)(SAVE_FLAG_SEEK_BLUE_FISH)
        && !(*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
        PRINTF(("Ebuf02U [%d]\n", sw));
        PRINTF(("FISH_GEN: FISH KILL!!!!\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    if (FISH_WORK(task)->mode == 0 && (*flag_test)(FISH_WORK(task)->sw)) {
        PRINTF(("FISH_GEN: GOTTEN -> KILL!!!\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    FISH_WORK(task)->state = (*amem_alloc)(g_sys->memory_blocks, 1);
    if (FISH_WORK(task)->state == NULL) {
        PRINTF(("魚取りデモのバッファ確保に失敗しました。\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("Set [Fish] sw [%d] kind [%d]\n", sw, kind));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG
                    | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_WALLS;
    task->Egravity = 0x19;
    task->Etype2 = 824;
    task->hit_kind = HIT_KIND_PICKUP;

    if (FISH_WORK(task)->mode == 1) {
        task->Eflags_04 &= ~ENE_FLAG_ATK;
    }

    if (FISH_WORK(task)->kind == FISH_BLUE) {
        FISH_WORK(task)->speed = 0.8f;
    } else if (FISH_WORK(task)->kind == FISH_YELLOW) {
        FISH_WORK(task)->speed = 1.0f;
    } else if (FISH_WORK(task)->kind == FISH_RED) {
        FISH_WORK(task)->speed = 1.3f;
    } else {
        PRINTF(("あたりなし\n"));
    }

    (*ene_util_set_atk_sphere)(task, 1, 0, 0);
    (*ene_util_set_col_size)(task, 10, 10, 10, -2);
    (*ene_util_shadow_create)(task, 7, 0);
    (*ene_util_set_anim)(task, kind, 0.25f, 1);
    (*ene_move_ground_set)(task);

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    task->Eid = g_ene_mgr.next_id++;
    task->Etimer = 0;
    obj->sx = obj->sy = obj->sz = 0.15f;
    obj->header.pri = 3;
    (*ene_util_set_pl)(task);
    (*tsk_chg)(fish_main);
}

void fish_main(Task *task, ObjSolid *obj)
{
    FishWork *work = FISH_WORK(task);
    unsigned char *state = work->state;
    unsigned int kind;

    if ((*flag_test)(work->sw)) {
        PRINTF(("Fish: I was killed by flag[%d]\n", work->sw));
        (*amem_free)(g_sys->memory_blocks, state);
        (*tsk_kill_self_and_children)();
        return;
    }

    switch (*state) {
        case FISH_WAIT:
            if ((*ene_move_is_pl_within)(task, 100.0f) == 1) {
                PRINTF(("プレーヤーきたぞ f[%d]\n", work->sw));
                (*ene_util_set_anim)(task, FISH_WORK(task)->kind, 1.0f, 1);
                obj->ry =
                    (*ene_move_atan2)(obj->tx - task->Eplayer->tx, obj->tz - task->Eplayer->tz)
                    & 0x3FF;
                FISH_WORK(task)->turn = (*ene_util_rand)(2);
                PRINTF(("サーチ方向決定  [%d] f[%d]\n", FISH_WORK(task)->turn, work->sw));
                task->Etimer = 0;
                *state = FISH_SEARCH;
            }
            break;

        case FISH_SEARCH:
            if (FISH_WORK(task)->turn == 1) {
                obj->ry = (obj->ry + 16) & 0x3FF;
            } else {
                obj->ry = (obj->ry - 16) & 0x3FF;
            }

            if (fish_find_escape(task)) {
                PRINTF(("逃げ道みっけ！Let's & Go f[%d]\n", work->sw));
                (*ene_move_set_vel)(task, FISH_WORK(task)->speed, 0, obj->ry);
                *state = FISH_SWIM;
            }
            break;

        case FISH_SWIM:
            if ((*fish_is_wall_ahead)(task, 200) || (*ene_move_is_pl_within)(task, 20.0f)) {
                PRINTF(("壁にあたった f[%d]\n", work->sw));
                (*ene_util_set_anim)(task, FISH_WORK(task)->kind, 0.25f, 1);
                (*ene_move_stop)(task);
                *state = FISH_SEARCH;
            }

            if (task->Etimer >= 50) {
                (*ene_util_set_anim)(task, FISH_WORK(task)->kind, 0.25f, 1);
                (*ene_move_stop)(task);
                PRINTF(("泳ぎきった。。。f[%d]\n", work->sw));
                task->Etimer = 0;
                *state = FISH_WAIT;
            }
            break;

        case FISH_CAUGHT:
            obj->rz = (obj->rz + 8) & 0x3FF;
            if (obj->rz > 0x100) {
                obj->rz = 0x100;
            }
            break;
    }

    if (task->Eflags_0c & ENE_STATE_TOUCHED) {
        kind = FISH_WORK(task)->kind;
        switch (kind) {
            case FISH_RED:
                if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                    if (g_save.fish_caught[FISH_RED] < 8) {
                        g_save.fish_caught[FISH_RED]++;
                    }
                }
                break;

            case FISH_YELLOW:
                if (!(*flag_test)(SAVE_FLAG_SEEK_RED_FISH)
                    && (*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                    if (g_save.fish_caught[FISH_YELLOW] < 5) {
                        g_save.fish_caught[FISH_YELLOW]++;
                    }
                }
                break;

            case FISH_BLUE:
                if (!(*flag_test)(SAVE_FLAG_SEEK_RED_FISH)
                    && !(*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                    if (g_save.fish_caught[FISH_BLUE] < 3) {
                        g_save.fish_caught[FISH_BLUE]++;
                    }
                }
                break;
        }

        PRINTF(("FISH: kind[%d] sw[%d] -> GOT!!\n", kind, work->sw));
        (*tsk_chg)(fish_caught);
        return;
    }

    task->Etimer++;
}

void fish_caught(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    switch (FISH_WORK(task)->kind) {
        case FISH_RED:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                (*scTalkStart)(SC_KYOTU_124);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                (*scTalkStart)(SC_KYOTU_123);
            } else {
                (*scTalkStart)(SC_KYOTU_119);
            }
            break;

        case FISH_YELLOW:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                (*scTalkStart)(SC_KYOTU_127);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                (*scTalkStart)(SC_KYOTU_120);
            } else {
                (*scTalkStart)(SC_KYOTU_119);
            }
            break;

        case FISH_BLUE:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                (*scTalkStart)(SC_KYOTU_127);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                (*scTalkStart)(SC_KYOTU_123);
            } else {
                (*scTalkStart)(SC_KYOTU_116);
            }
            break;
    }
#else
    switch (FISH_WORK(task)->kind) {
        case FISH_RED:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                if (g_save.fish_caught[FISH_RED] == 8 && !(*flag_test)(SAVE_FLAG_RED_FISH_DONE)) {
                    (*scTalkStart)(SC_KYOTU_125);
                } else {
                    (*scTalkStart)(SC_KYOTU_124);
                }
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                (*scTalkStart)(SC_KYOTU_123);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_BLUE_FISH)) {
                (*scTalkStart)(SC_KYOTU_119);
            }
            break;

        case FISH_YELLOW:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                (*scTalkStart)(SC_KYOTU_127);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                if (g_save.fish_caught[FISH_YELLOW] == 5
                    && !(*flag_test)(SAVE_FLAG_YELLOW_FISH_DONE)) {
                    (*scTalkStart)(SC_KYOTU_121);
                } else {
                    (*scTalkStart)(SC_KYOTU_120);
                }
            } else if ((*flag_test)(SAVE_FLAG_SEEK_BLUE_FISH)) {
                (*scTalkStart)(SC_KYOTU_119);
            }
            break;

        case FISH_BLUE:
            if ((*flag_test)(SAVE_FLAG_SEEK_RED_FISH)) {
                (*scTalkStart)(SC_KYOTU_127);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_YELLOW_FISH)) {
                (*scTalkStart)(SC_KYOTU_123);
            } else if ((*flag_test)(SAVE_FLAG_SEEK_BLUE_FISH)) {
                if (g_save.fish_caught[FISH_BLUE] == 3 && !(*flag_test)(SAVE_FLAG_BLUE_FISH_DONE)) {
                    (*scTalkStart)(SC_KYOTU_117);
                } else {
                    (*scTalkStart)(SC_KYOTU_116);
                }
            }
            break;
    }
#endif

    (*ene_util_sparkle_create)(task, 0);
    (*flag_set)(FISH_WORK(task)->sw);
    (*obj_alloc_hide_all)(task);
    (*tsk_chg)(fish_end);
}

void fish_end(Task *task, ObjSolid *obj)
{
    unsigned char *state = FISH_WORK(task)->state;

    if (!(*scenario_is_running)()) {
        (*amem_free)(g_sys->memory_blocks, state);
        (*tsk_kill_self_and_children)();
    }
}

int fish_is_wall_ahead(Task *task, int margin)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    float left_x;
    float left_z;
    float ahead_x;
    float ahead_z;
    float right_x;
    float right_z;
    unsigned short left = (head->ry - 0x55) & 0x3FF;
    unsigned short yaw = head->ry;
    unsigned short right = (head->ry + 0x55) & 0x3FF;

    left_x = (task->Ecol_depth + margin + 10) * (*trig_sin)(left);
    left_z = (task->Ecol_depth + margin + 10) * (*trig_cos)(left);
    ahead_x = (task->Ecol_depth + margin) * (*trig_sin)(yaw);
    ahead_z = (task->Ecol_depth + margin) * (*trig_cos)(yaw);
    right_x = (task->Ecol_depth + margin - 10) * (*trig_sin)(right);

    right_z = (task->Ecol_depth + margin - 10) * (*trig_cos)(right);
    if ((*vram_is_inside)(head->tx + left_x, head->ty + 2.0f, head->tz + left_z)
        || (*vram_is_inside)(head->tx + ahead_x, head->ty + 2.0f, head->tz + ahead_z)
        || (*vram_is_inside)(head->tx + right_x, head->ty + 2.0f, head->tz + right_z)) {
        return 1;
    }

    return 0;
}

int fish_find_escape(Task *task)
{
    FishWork *work = FISH_WORK(task);
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned short angle;

    (*ene_util_set_pl)(task);

    if (!(*fish_is_wall_ahead)(task, 10)) {
        PRINTF(("かべがけチェックＯＫ[%d]\n", work->sw));
        angle =
            (*ene_move_atan2)(task->Eplayer->tx - head->tx, task->Eplayer->tz - head->tz) & 0x3FF;
        PRINTF(("魚プレーヤー角度 fs[0x%x] pl[0x%x]\n", head->ry, angle));

        if (head->ry != angle) {
            PRINTF(("逃げ道みっけ！！[%d]\n", work->sw));
            return 1;
        }
    }

    return 0;
}
