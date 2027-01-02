/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "enemy_tlb/trap.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/sd_location.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/water.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

// clang-format off

// <<<<< bss >>>>>
Task *g_trap_yari_sound;
// clang-format on

void trap_naminori_unichikkun_float(Task *task, ObjSolid *obj)
{
    ColHit ray = (*water_find_surface)(obj->tx, obj->ty - 0.9, obj->tz);

    if (ray.result != 0) {
        obj->ty += ray.ans_y;
    }
}

void trap_naminori_unichikkun_init(Task *task, ObjSolid *obj)
{
    ColHit ray;

    PRINTF(("波乗りうにちっくんセット。\n "));
    task->Etype2 = 303;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                    | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY;

    (*ene_util_set_anim)(task, 0, 0.25f, 1);
    (*ocs_player_tex_anim_set)(task, 0, 1.0f, 1);
    (*ene_util_set_hit_cylinder)(task, 50, 100, 0);
    (*ene_util_set_atk_sphere)(task, 400, 40, 0);

    ray = (*water_find_surface)(obj->tx, obj->ty - 0.9, obj->tz);
    if (ray.result != 0) {
        obj->ty += ray.ans_y;
    }

    (*tsk_chg)(trap_naminori_unichikkun_float);
}

void trap_nop(Task *task, ObjSolid *obj) {}

void trap_nop_2(Task *task, ObjSolid *obj) {}

void trap_dango_gene(Task *task, ObjSolid *obj)
{
    unsigned int addr;
    Task *child;

    if (!(g_ene_mgr.frame & 0x3F)) {
        PRINTF(("Set gene dango\n"));
        child = (*ene_util_create_child)(task, trap_dango_init, ENE_CATEGORY_ENEMY);
        if (child != NULL) {
            child->wave.wave_no = WAVE_TRAP_TLB;
            addr = (*wave_uty_get_addr)(WAVE_TRAP_TLB);
            child->wave.data = addr;
            TRAP_DANGO_COUNT++;
        }
    }
}

void trap_dango_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set gene dango2\n"));
    obj->sx = obj->sy = obj->sz = 0.15f;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;
    task->hit_kind = HIT_KIND_BODY;
    task->Etype2 = 308;
    task->Etimer = 128;
    task->Ecol_mask = ENE_COL_EDGE_BACK;

    (*ene_util_set_hit_model)(task, 1);
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*ene_move_at_angle)(task, obj->ry, 1.0f);
    (*tsk_chg)(trap_dango_scrub);
}

void trap_dango_scrub(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 80) {
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    }

    if (task->Etimer == 0) {
        (*tsk_chg)(trap_dango_fall);
    }
    if ((g_ene_mgr.frame & 3) == 3) {
        (*sd_location_play_solid_yaw_range)(0x25B, g_cam_main_cam, obj, 400.0f);
    }
}

void trap_dango_fall(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        task->Evz = 0.0f;
        task->Evx = 0.0f;
        (*tsk_chg)(trap_dango_check_ground);
    }
}

void trap_dango_check_ground(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*tsk_kill_self_and_children)();
    }
}

void trap_dango_patrol_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set gene dango3\n"));
    obj->sx = obj->sy = obj->sz = 0.15f;
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_hit_model)(task, 1);

    switch (task->Edango_patrol_facing) {
        case 0:
            obj->ry = 0;
            break;
        case 1:
            obj->ry = 0x100;
            break;
    }

    (*tsk_chg)(trap_dango_patrol_wait);
}

void trap_dango_patrol_wait(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK;
    task->Etimer = 64;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);
    (*tsk_chg)(trap_dango_patrol_turn);
}

void trap_dango_patrol_turn(Task *task, ObjSolid *obj)
{
    obj->ry += 8;

    if (--task->Etimer == 0) {
        task->Etimer = 50;
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;
        (*ene_move_at_angle)(task, obj->ry, 1.0f);
        (*tsk_chg)(trap_dango_patrol_move);
    }
}

void trap_dango_patrol_move(Task *task, ObjSolid *obj)
{
    if ((g_ene_mgr.frame & 3) == 3) {
        (*sd_location_play_solid_yaw_range)(0x25B, g_cam_main_cam, obj, 400.0f);
    }
    if (--task->Etimer == 0) {
        (*tsk_chg)(trap_dango_patrol_wait);
    }
}

void trap_nop_3(Task *task, ObjSolid *obj) {}

void trap_toge_spin(Task *task, ObjSolid *obj)
{
    obj->ry += task->Espin_speed;
}

void trap_toge_init(Task *task, ObjSolid *obj)
{
    PRINTF(("とげとげ棒をセットします。\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80;
    (*ene_util_set_anim)(task, 0, 1.0f, 1);

    if (task->Espin_size == 0) {
        obj->sx = obj->sy = obj->sz = 0.095f;
    } else if (task->Espin_size == 1) {
        obj->sx = obj->sy = obj->sz = 0.14f;
    }

    PRINTF(("Toge-scale[%f]\n", obj->sx));
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_model)(task, 1);
    (*tsk_chg)(trap_toge_spin);
}

void trap_nop_4(Task *task, ObjSolid *obj) {}

void trap_toge_chain_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [skipping.]\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80;
    (*ene_util_set_anim)(task, 0, 2.0f, 1);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_model)(task, 1);
    (*tsk_chg)(trap_nop_4);
}

void trap_skipping_spin(Task *task, ObjSolid *obj)
{
    obj->rx += task->Espin_speed;
}

void trap_skipping_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [skipping.]\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80;
    (*ene_util_set_anim)(task, 0, 2.0f, 1);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_set_hit_model)(task, 1);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg)(trap_skipping_spin);
}

void trap_lance_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Est2_lance: set \n"));
}

void trap_yari_sound_main(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    TrapYariSoundWork *L;

    PRINTF(("yari_call_sound: in \n"));
    L = TRAP_YARI_SOUND_WORK(task);
    switch (L->state) {
        case 0:
            g_trap_yari_sound = task;
            L->state = 1;
            break;

        case 1:
            if (L->timer == 40) {
                (*sd_location_play_solid_yaw_range)(0x271, key, L->model, 400.0f);
                L->toggle ^= 1;
            }

            if (L->timer > 0) {
                L->timer--;
            }
            break;
    }
}

void trap_yari_report(ObjSolid *obj)
{
    TrapYariSoundWork *L = TRAP_YARI_SOUND_WORK(g_trap_yari_sound);
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    float dx;
    float dy;
    float dz;
    float dist;

    if (g_trap_yari_sound == NULL) {
        return;
    }

    dx = key->eye.x - obj->tx;
    dy = key->eye.y - obj->ty;

    dz = key->eye.z - obj->tz;
    dist = (*sqrtf)(dx * dx + dy * dy + dz * dz);
    if (L->timer != 0 && L->dist < dist) {
        return;
    }

    L->dist = dist;
    L->timer = 40;
    L->model = obj;
}

void trap_yari_main(Task *task, ObjSolid *obj)
{
    TrapYariStateWork *work = &TRAP_YARI_WORK(task)->work;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    switch (work->state) {
        case 0:
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80;
            (*ene_util_set_atk_sphere)(task, 0, 0, 0);

            switch (TRAP_YARI_WORK(task)->type) {
                case 0:
                    PRINTF(("ヤリタイプ０をセットします\n"));
                    (*ene_util_set_anim)(task, 0, 0.05f, 0);
                    (*ene_util_set_hit_model)(task, 1);

                    obj->sx = obj->sy = 1.0f;
                    obj->sz = 1.2f;
                    task->Etimer = TRAP_YARI_WORK(task)->phase * 6;
                    work->period = 155;
                    break;

                case 1:
                    PRINTF(("ヤリタイプ１をセットします\n"));
                    (*ene_util_set_anim)(task, 2, 0.05f, 0);
                    (*ene_util_set_hit_model)(task, 3);
                    obj->sx = obj->sy = obj->sz = 1.0f;
                    task->Etimer = TRAP_YARI_WORK(task)->phase * 4;
                    work->period = 90;
                    break;

                case 2:
                    PRINTF(("ヤリタイプ２をセットします\n"));
                    (*ene_util_set_anim)(task, 0, 0.05f, 0);
                    (*ene_util_set_hit_model)(task, 1);

                    obj->ry = 0x100;
                    obj->sx = obj->sy = obj->sz = 1.0f;
                    task->Etimer = (20 - TRAP_YARI_WORK(task)->phase) * 20 % 130;
                    work->period = 90;
                    break;
            }

            work->state = 1;
            break;

        case 1:
            if (task->Etimer-- == 0) {
                (*sd_location_play_solid_yaw_range_2)(0x271, key, obj, 200.0f);
                task->Eflags_04 |= ENE_FLAG_ANIMATE;
                obj->ani_tm = 12;
                obj->ani_fg = 0;
                obj->time = 0.0f;
                work->state = 3;
            }
            break;

        case 3:
            if (obj->ani_fg & ANI_FG_END) {
                task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
                obj->ani_tm = 12;
                obj->ani_fg = 0;
                obj->time = (*anime_get_frame_count)(obj)-1.0f;
                work->state = 4;
            }
            break;

        case 4:
            if (obj->ani_fg & ANI_FG_END) {
                task->Eflags_04 &= ~(ENE_FLAG_ANIMATE | ENE_FLAG_ANIMATE_BACKWARDS);
                task->Etimer = work->period;
                work->state = 1;
            }
            break;
    }

    if (TRAP_YARI_WORK(task)->type == 2) {
        if (ABS_DIFF(g_pl_1_sld->tz, obj->tz) < 30.0f) {
            task->Eflags_04 |= ENE_FLAG_ATK | ENE_FLAG_UNK_80;
        } else {
            task->Eflags_04 &= ~(ENE_FLAG_ATK | ENE_FLAG_UNK_80);
        }
    }
}
