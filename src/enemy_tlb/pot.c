/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/pot.h"
#include "douchu/cam_main.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "sys/sd_location.h"
#include "sys/tsk.h"

void pot_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ブツ入りの壷をセットします。\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE
                    | ENE_FLAG_NO_DMG | ENE_FLAG_RIDEABLE;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;
    task->Epot_setting = task->Earg00U;
    task->Ecol_entry = 0;

    if (task->Epot_falls) {
        task->Eflags_04 |= ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_NO_DMG
                         | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH | ENE_FLAG_RIDE_COLLIDE;
    }

    (*ene_util_set_model_scaled)(task, 0);
    obj->sx = obj->sy = obj->sz = 0.25f;
    (*ene_util_set_hit_cylinder)(task, 25, 60, 0);
    (*ene_move_ground_set)(task);
    (*tsk_chg)(pot_wait);
}

void pot_wait(Task *task, ObjSolid *obj)
{
    if (task->Eflags_0c & ENE_STATE_HIT) {
        PRINTF(("壷は攻撃されました。\n"));
        (*sd_location_play_solid_yaw_range)(0x26E, g_cam_main_cam, obj, 800.0f);
        (*tsk_chg)(pot_hit);
    }
}

void pot_hit(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(pot_break);
}

void pot_break(Task *task, ObjSolid *obj)
{
    int i;
    unsigned short angle;

    obj->sx = obj->sy = obj->sz = 0.25f;
    i = 0;

    do {
        angle = (unsigned short)(0x400 / task->Epot_count) * i;
        (*ene_move_bullet_create)(task, g_ene_spawn_funcs[task->Earg01U - 1], ENE_CATEGORY_ITEM,
                                  0.0f, 10.0f, 0.0f, angle);
        task->Epot_thrown++;
        PRINTF_DEAD(("壷は破壊されました。\n"));
    } while (++i != task->Epot_count);

    (*tsk_chg)(pot_end);
}

void pot_end(Task *task, ObjSolid *obj)
{
    (*ene_util_explosion_create)(task, EXPLOSION_GROUND);
    task->Eflags_0c |= ENE_STATE_DEAD;
}
