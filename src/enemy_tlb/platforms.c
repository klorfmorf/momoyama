/*
 * Author: Katsuma Kashiwagi and Osamu Maruyama (likely)
 */

#include "enemy_tlb/platforms.h"
#include "math_types.h"
#include "save_flags.h"
#include "enemy_tlb/door.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_round_trip.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/asiba5_uni_tex/asiba5_uni_tex.h"

// clang-format off

// <<<<< data >>>>>
PlatformsLiftPath g_platforms_lift_paths[17] = {
    { -146, { 0 }, -50.0f, -66.0f, 280.0f, -50.0f, -225.0f, 280.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 3, 3 },
    { -82, { 0 }, -50.0f, -70.0f, 280.0f, -50.0f, -235.0f, 280.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 3, 3 },
    { -82, { 0 }, -50.0f, -70.0f, 280.0f, -50.0f, -235.0f, 280.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 0, 0 },
    { -82, { 0 }, -50.0f, -70.0f, 280.0f, -50.0f, -235.0f, 280.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 0, 0 },
    { 51, { 0 }, 110.0f, 130.0f, -190.0f, 110.0f, -28.0f, -190.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
    { 95, { 0 }, -177.0f, 294.0f, -5.0f, -177.0f, -104.0f, -5.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 2, 2 },
    { 66, { 0 }, 125.0f, 132.0f, -193.0f, 125.0f, 0.0f, -193.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
    { 71, { 0 }, 275.0f, 143.0f, 117.0f, 275.0f, 0.0f, 117.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
    { -145, { 0 }, -40.0f, -65.0f, 160.0f, -40.0f, -225.0f, 160.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 3, 3 },
    { -285, { 0 }, 325.0f, -90.0f, -240.0f, 325.0f, -480.0f, -240.0f, 30.0f, 30.0f, 1.0f, 0x3E3, 0, 0 },
    { -137, { 0 }, 245.0f, -75.0f, -160.0f, 245.0f, -200.0f, -160.0f, 30.0f, 30.0f, 1.0f, 0x3E3, 0, 0 },
    { -147, { 0 }, -165.0f, -90.0f, 85.0f, -165.0f, -205.0f, 85.0f, 30.0f, 30.0f, 1.0f, 0x3E3, 0, 0 },
    { 35, { 0 }, -40.0f, 150.0f, 0.0f, -40.0f, -80.0f, 0.0f, 30.0f, 30.0f, 1.0f, 0x3E3, 0, 0 },
    { -40, { 0 }, 8.0f, 0.0f, 13.0f, 8.0f, -80.0f, 13.0f, 35.0f, 30.0f, 1.0f, 0x1FC, 0, 0 },
    { 45, { 0 }, 110.0f, 125.0f, -187.0f, 110.0f, -34.0f, -187.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
    { 70, { 0 }, 122.0f, 140.0f, -190.0f, 122.0f, 0.0f, -190.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
    { 75, { 0 }, 278.0f, 140.0f, 115.0f, 278.0f, 10.0f, 115.0f, 30.0f, 30.0f, 1.0f, 0x1FC, 1, 1 },
};
// clang-format on

Task *g_platforms_target;

void platforms_set_model(Task *task, int kind)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (kind) {
        case 0:
            task->Eflags_04 |= ENE_FLAG_RIDEABLE;
            task->Etype2 = 500;
            task->Ecol_entry = 0;
            (*ene_util_set_model_scaled)(task, 0);
            (*ene_util_scale_by)(task, 10.0f);
            break;

        case 1:
            task->Etype2 = 416;
            task->Eflags_04 |= ENE_FLAG_RIDEABLE;
            task->Ecol_entry = 0;
            (*ene_util_set_model_scaled)(task, 0);
            model->sx = model->sy = model->sz = 2.0f;
            break;

        case 2:
            task->Etype2 = 505;
            task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
            (*ene_util_set_model_scaled)(task, 2);
            model->sx = model->sy = model->sz = 1.0f;
            break;

        case 3:
            task->Etype2 = 994;
            task->Eflags_04 |= ENE_FLAG_RIDEABLE;
            task->Ecol_entry = 0;
            (*ene_util_set_model_scaled)(task, 0);
            model->sz = model->sx = model->sy = 1.0f;
            break;

        case 4:
            task->Eflags_04 |= ENE_FLAG_RIDEABLE;
            task->Etype2 = 500;
            task->Ecol_entry = 0;
            (*ene_util_set_model_scaled)(task, 0);
            (*ene_util_scale_by)(task, 10.0f);
            break;
    }
}

void platforms_nop(void) {}

void platforms_still_init(Task *task, ObjSolid *obj)
{
    if (task->Estill_waits == 0) {
        goto start;
    }

    if (task->Estill_waits != 0 && (*flag_test_temp)(task->Estill_model)) {
        (*ene_util_explosion_create)(task, EXPLOSION_SMOKE);
    start:
        task->Eflags_04 = ENE_FLAG_VISIBLE;
        platforms_set_model(task, task->Estill_model);
    }
}

void platforms_round_trip_main(Task *task, ObjSolid *obj)
{
    (*ene_round_trip_move)(task);

    if (g_pl_1->Pfloor_solid == obj) {
        g_pl_1->Ppush_x = task->Evx;
        g_pl_1->Ppush_y = task->Evy;
        g_pl_1->Ppush_z = task->Evz;
    }
}

void platforms_round_trip_setup(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    platforms_set_model(task, task->Eswing_model);
    (*ene_round_trip_init)(task, task->Eround_trip_angle_x * 4, task->Eround_trip_angle_y * 4,
                           task->Eround_trip_dist, task->Eround_trip_period);
    (*tsk_chg)(platforms_round_trip_main);
}

void platforms_round_trip_init(Task *task, ObjSolid *obj)
{
    if (task->Eround_trip_waits == 0) {
        (*tsk_chg)(platforms_round_trip_setup);
    } else if ((*flag_test)(SAVE_FLAG_PASS_GATE_OPEN)) {
        (*ene_util_explosion_create)(task, EXPLOSION_SMOKE);
        (*tsk_chg)(platforms_round_trip_setup);
    }
}

void platforms_idle(Task *task, ObjSolid *obj) {}

void platforms_circle_main(Task *task, ObjSolid *obj)
{
    obj->ty = task->Etarget_y + task->Ecircle_radius * (*trig_sin)(task->Ecircle_angle);
    obj->tx = task->Etarget_x + task->Ecircle_radius * (*trig_cos)(task->Ecircle_angle);
    task->Ecircle_angle += 8;
}

void platforms_kazura_return(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        task->Eflags_04 &= ~ENE_FLAG_GRAVITY;
        task->Evx = task->Evy = task->Evz = 0.0f;
        obj->tx = task->Etarget_x;
        obj->ty = task->Etarget_y;
        obj->tz = task->Etarget_z;
        task->Ekazura_player_y = g_pl_1_sld->ty;
        (*tsk_chg)(platforms_kazura_watch);
    }
}

void platforms_kazura_shake(Task *task, ObjSolid *obj)
{
    if (task->Etimer & 1) {
        obj->tx += 1 - (task->Etimer & 2);
    }

    if (--task->Etimer == 0) {
        task->Eflags_04 |= ENE_FLAG_GRAVITY;
        task->Etimer = 200;
        (*SdSet)(0x2AE);
        (*tsk_chg)(platforms_kazura_return);
    }
}

void platforms_kazura_watch(Task *task, ObjSolid *obj)
{
    if (obj == g_pl_1->Pfloor_solid) {
        PRINTF(("kazura %f \n", (*sqrtf)(PLATFORMS_PL_SPEED_SQ)));

        if (ABS(task->Ekazura_player_y - g_pl_1_sld->ty) > 1.0f
            || (*sqrtf)(PLATFORMS_PL_SPEED_SQ) > 0.3) {
            task->Etimer = 1;
            (*tsk_chg)(platforms_kazura_shake);
        }
    }

    task->Ekazura_player_y = g_pl_1_sld->ty;
}

void platforms_castella_main(Task *task, ObjSolid *obj)
{
    obj->ty = (*trig_sin)(task->Ecastella_angle) * 20.0f - 50.0f;
    task->Ecastella_angle += 8;
    task->Ecastella_angle &= 0x3FF;
}

void platforms_castella_init(Task *task, ObjSolid *obj)
{
    task->Ecastella_angle = task->Eplatform_phase;
    (*tsk_chg)(platforms_castella_main);
}

void platforms_wave5_source_main(Task *task, ObjSolid *obj)
{
    Task *wave;

    obj->ty = (*trig_sin)(task->Ewave5_source_angle) * 20.0f - 70.0f;
    task->Ewave5_source_angle += 8;
    task->Ewave5_source_angle &= 0x3FF;
    task->Ewave5_source_angle &= 0x3FF;

    if (task->Ewave5_source_angle == 0) {
        wave = (*ene_util_create_child)(task, platforms_wave5_init, ENE_CATEGORY_TOUCH);
        if (wave != NULL) {
            wave->file.file_id = FILE_PLATFORMS_TLB;
            wave->file.data = (*wave_uty_get_addr)(FILE_PLATFORMS_TLB);
            wave->Ewave5_lane = task->Eplatform_phase;
        }
    }
}

void platforms_wave5_source_init(Task *task, ObjSolid *obj)
{
    task->Ewave5_source_angle = task->Eplatform_param * 4;
    (*tsk_chg)(platforms_wave5_source_main);
}

void platforms_loop_wait(Task *task, ObjSolid *obj)
{
    if (!(--task->Etimer - 1)) {
        (*tsk_chg)(platforms_loop_rise);
    }
}

void platforms_loop_back_z(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        task->Etimer = 50;
        task->Evz = -0.5f;
        task->Evy = 0.0f;
        (*tsk_chg)(platforms_loop_wait);
    }
}

void platforms_loop_down(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        task->Evz = 0.0f;
        task->Evy = -0.5f;
        task->Etimer = 90;
        (*tsk_chg)(platforms_loop_back_z);
    }
}

void platforms_loop_fwd_z(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        task->Etimer = 50;
        task->Evz = 0.5f;
        task->Evy = 0.0f;
        (*tsk_chg)(platforms_loop_down);
    }
}

void platforms_loop_rise(Task *task, ObjSolid *obj)
{
    task->Etimer = 90;
    task->Evz = 0.0f;
    task->Evy = 0.5f;
    (*tsk_chg)(platforms_loop_fwd_z);
}

void platforms_zigzag_count_leg(Task *task, ObjSolid *obj)
{
    int left = task->Etimer - 1;

    task->Etimer--;

    if (left == 0) {
        (*tsk_chg)(platforms_zigzag_init);
    }
}

void platforms_zigzag_back_x_2(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 40;
    task->Evx = -0.5f;
    (*tsk_chg)(platforms_zigzag_count_leg);
}

void platforms_zigzag_fwd_x_back_z(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Evx = 0.5f;
    task->Etimer = 40;
    task->Evz = -(float)task->Ezigzag_length / 10.0;
    (*tsk_chg)(platforms_zigzag_back_x_2);
}

void platforms_zigzag_back_x(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 40;
    task->Evx = -0.5f;
    (*tsk_chg)(platforms_zigzag_fwd_x_back_z);
}

void platforms_zigzag_init(Task *task, ObjSolid *obj)
{
    task->Evz = (float)task->Ezigzag_length / 10.0;
    task->Etimer = 40;
    task->Evx = 0.5f;
    (*tsk_chg)(platforms_zigzag_back_x);
}

void platforms_tip_rest(Task *task, ObjSolid *obj)
{
    if (--task->Etimer == 0) {
        obj->rx = 0;
        task->Etip_count = task->Etip_period;
        (*tsk_chg)(platforms_tip_swing);
    }
}

void platforms_tip_swing(Task *task, ObjSolid *obj)
{
    obj->rx -= 1024.0 / 3 / (float)task->Etip_period;
    task->Etip_count--;
    if (task->Etip_count == 0) {
        task->Etimer = task->Etip_period * 2;
        (*sd_location_play_solid_on_screen)(0x2A0, g_cam_main_cam, obj, 800.0f);
        (*tsk_chg)(platforms_tip_rest);
    }
}

void platforms_tip_init(Task *task, ObjSolid *obj)
{
    task->Etip_count = task->Etip_period;
    (*tsk_chg)(platforms_tip_swing);
}

void platforms_roll_next_leg(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if (task->Eroll_legs-- == 0) {
        task->Eroll_legs = task->Eroll_period;
        task->Eroll_vel_x = -task->Eroll_vel_x;
        task->Eroll_vel_y = -task->Eroll_vel_y;
        task->Eroll_vel_z = -task->Eroll_vel_z;
        task->Eroll_spin = -task->Eroll_spin;
    }

    task->Evx = (float)task->Eroll_vel_x / 100.0;
    task->Evy = (float)task->Eroll_vel_y / 100.0;
    task->Evz = (float)task->Eroll_vel_z / 100.0;

    if (!(task->Eroll_legs & 1)) {
        task->Evy *= -1.0f;
    }

    (*tsk_chg)(platforms_roll_turn);
}

void platforms_roll_turn(Task *task, ObjSolid *obj)
{
    obj->rx += task->Eroll_spin;

    if ((obj->rx & 0xFF) == 0) {
        (*sd_location_play_solid_on_screen)(0x2A0, g_cam_main_cam, obj, 800.0f);
        task->Etimer = 50;
        task->Evz = task->Evy = task->Evx = 0.0f;
        (*tsk_chg)(platforms_roll_next_leg);
    }
}

void platforms_roll_init(Task *task, ObjSolid *obj)
{
    task->Eroll_legs = task->Eroll_period;
    task->Evx = (float)task->Eroll_vel_x / 100.0;
    task->Evy = (float)task->Eroll_vel_y / 100.0;
    task->Evz = (float)task->Eroll_vel_z / 100.0;
    task->Eroll_spin = 8;
    (*tsk_chg)(platforms_roll_turn);
}

void platforms_nop_2(void) {}

void platforms_roll_2_next_leg(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if (task->Eroll_legs-- == 0) {
        task->Eroll_legs = task->Eroll_period;
        task->Eroll_vel_x = -task->Eroll_vel_x;
        task->Eroll_vel_y = -task->Eroll_vel_y;
        task->Eroll_vel_z = -task->Eroll_vel_z;
        task->Eroll_spin = -task->Eroll_spin;
    }

    task->Evx = (float)task->Eroll_vel_x / 100.0;
    task->Evy = (float)task->Eroll_vel_y / 100.0;
    task->Evz = (float)task->Eroll_vel_z / 100.0;
    (*tsk_chg)(platforms_roll_2_turn);
}

void platforms_roll_2_turn(Task *task, ObjSolid *obj)
{
    obj->rx += task->Eroll_spin;

    if ((obj->rx & 0xFF) == 0) {
        (*sd_location_play_solid_on_screen)(0x2A0, g_cam_main_cam, obj, 800.0f);
        task->Etimer = 50;
        task->Evz = task->Evy = task->Evx = 0.0f;
        (*tsk_chg)(platforms_roll_2_next_leg);
    }
}

void platforms_roll_2_init(Task *task, ObjSolid *obj)
{
    task->Eroll_legs = task->Eroll_period;
    task->Evx = (float)task->Eroll_vel_x / 100.0;
    task->Evy = (float)task->Eroll_vel_y / 100.0;
    task->Evz = (float)task->Eroll_vel_z / 100.0;
    task->Eroll_spin = 8;
    (*tsk_chg)(platforms_roll_2_turn);
}

void platforms_flip_back(Task *task, ObjSolid *obj)
{
    obj->rx -= 8;
}

void platforms_flip_turn(Task *task, ObjSolid *obj)
{
    if (task->Eplatform_dir) {
        obj->rx += 8;
    } else {
        obj->rx -= 8;
    }

    if ((obj->rx & 0x1FF) == 0) {
        (*sd_location_play_solid_near_screen)(0x2A0, g_cam_main_cam, obj, 800.0f);
        task->Etimer = 100;
        (*tsk_chg)(platforms_flip_rest);
    }
}

void platforms_flip_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- == 0) {
        (*tsk_chg)(platforms_flip_turn);
    }
}

void platforms_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Etimer = 100;
    (*ene_util_scale_by)(task, 10.0f);

    switch (task->Eplatform_kind) {
        case PLATFORM_FLIP:
            task->Etype2 = 504;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            (*tsk_chg)(platforms_flip_rest);
            break;

        case PLATFORM_TIP:
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 4);
            task->Ecol_entry = 4;
            (*tsk_chg)(platforms_tip_init);
            break;

        case PLATFORM_SPIN:
            task->Etype2 = 504;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            (*tsk_chg)(platforms_flip_back);
            break;

        case PLATFORM_ROLL_Y:
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            task->Eroll_period = 1;
            task->Eroll_vel_x = -23;
            task->Eroll_vel_y = 70;
            task->Eroll_vel_z = 0;

            (*tsk_chg)(platforms_roll_2_init);
            break;

        case PLATFORM_ROLL_Z:
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            task->Eroll_period = 2;
            task->Eroll_vel_x = 0;
            task->Eroll_vel_y = 0;
            task->Eroll_vel_z = 57;

            (*tsk_chg)(platforms_roll_2_init);
            break;

        case PLATFORM_ROLL_X:
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            task->Eroll_period = 1;
            task->Eroll_vel_x = 62;
            task->Eroll_vel_y = -31;
            task->Eroll_vel_z = 0;

            (*tsk_chg)(platforms_roll_init);
            break;

        case PLATFORM_FLIP_2:
            task->Etype2 = 504;
            (*ene_util_set_model)(task, 1);
            task->Ecol_entry = 1;
            task->Etimer = task->Eplatform_param;
            (*tsk_chg)(platforms_flip_rest);
            break;

        case PLATFORM_SPIN_2:
            task->Etype2 = 504;
            (*ene_util_set_model)(task, 0);
            task->Ecol_entry = 0;
            (*tsk_chg)(platforms_flip_back);
            break;

        case PLATFORM_ZIGZAG:
            task->Ezigzag_length = task->Eplatform_dir - 10;
            task->Eflags_08 |= ENE_ATTR_CARRY_PL;
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 3);
            task->Ecol_entry = 3;
            (*tsk_chg)(platforms_zigzag_init);
            break;

        case PLATFORM_WAVE5_SOURCE:
            task->Eflags_08 |= ENE_ATTR_CARRY_PL;
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 2);
            task->Ecol_entry = 2;
            (*tsk_chg)(platforms_wave5_source_init);
            break;

        case PLATFORM_LOOP:
            task->Eflags_08 |= ENE_ATTR_CARRY_PL;
            task->Etype2 = 507;
            (*ene_util_set_model)(task, 3);
            task->Ecol_entry = 3;
            (*tsk_chg)(platforms_loop_rise);
            break;

        case PLATFORM_CASTELLA:
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;

            switch (task->Eplatform_param) {
                case 0:
                    task->Etype2 = 811;
                    (*ene_util_set_model)(task, 0);
                    (*tsk_chg)(platforms_castella_init);
                    return;

                case 1:
                    task->Etype2 = 811;
                    task->Eflags_04 |= ENE_FLAG_RIDEABLE;
                    (*ene_util_set_model)(task, 4);
                    task->Ecol_entry = 4;
                    (*ene_util_scale_by)(task, 0.1f);
                    (*tsk_chg)(platforms_castella_init);
                    return;
            }

        case PLATFORM_KAZURA:
            platforms_set_model(task, task->Eplatform_param);
            task->Eflags_08 |= ENE_ATTR_STEP_SOUND;
            task->Etarget_x = obj->tx;
            task->Etarget_y = obj->ty;
            task->Etarget_z = obj->tz;
            task->Ekazura_player_y = g_pl_1_sld->ty;

            (*tsk_chg)(platforms_kazura_watch);
            break;

        case PLATFORM_CIRCLE:
            platforms_set_model(task, 0);
            task->Etarget_x = obj->tx;
            task->Etarget_y = obj->ty;
            task->Etarget_z = obj->tz;
            (*tsk_chg)(platforms_circle_main);
            break;
    }
}

void platforms_belcon5_scroll(Task *task, int speed)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    task->Ebelcon5_scroll_s = (task->Ebelcon5_scroll_s + speed) & (64 * 4 - 1);
    (*ene_util_2_scroll_dl_make)(
        1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl, task->Ebelcon5_gfx, 0,
        model->SegWave[1].data - 0x09000000 + (unsigned int)g_asiba5_uni_tex_5, G_IM_FMT_RGBA,
        G_IM_SIZ_16b, 32, 64, task->Ebelcon5_scroll_s, task->Ebelcon5_scroll_t, 0, 0, 0, 0, 4, 6, 0,
        0);
}

void platforms_belcon5_init(Task *task, ObjSolid *obj)
{
    PRINTF(("５ステベルトコンベアをセットします。\n"));
    task->Eflags_04 =
        ENE_FLAG_ANIMATE | ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;

    if (task->Ebelcon5_kind == 0) {
        (*ene_util_set_model_scaled)(task, 0);
        (*SdSet)(0x2AD);
        task->Ecol_entry = 0;
    }

    if (task->Ebelcon5_kind == 1) {
        (*ene_util_set_model_scaled)(task, 1);
        task->Ecol_entry = 1;
    }

    if (task->Ebelcon5_kind == 2) {
        (*ene_util_set_model_scaled)(task, 2);
        task->Ecol_entry = 2;
    }

    obj->sx = obj->sy = obj->sz = 1.0f;

    if ((task->Ebelcon5_gfx = (*ene_util_2_scroll_dl_alloc)()) == NULL) {
        PRINTF(("........５ベルトコンベアメモリ確保に失敗しました。\n"));
        (*tsk_kill_self)();
    } else {
        PRINTF(("........５ベルトコンベアメモリ確保に成功しました。\n"));
        obj->init_glist = (Gfx *)((unsigned int)task->Ebelcon5_gfx | ANIME_GLIST_COPY);
        (*tsk_chg)(platforms_belcon5_main);
    }
}

void platforms_belcon5_main(Task *task, ObjSolid *obj)
{
    if (task->Ebelcon5_kind == 0) {
        if (obj == g_pl_1->Pfloor_solid) {
            g_pl_1->Ppush_z = 0.43f;
        }

        (*platforms_belcon5_scroll)(task, 2);
    }

    if (task->Ebelcon5_kind == 1) {
        if (obj == g_pl_1->Pfloor_solid) {
            g_pl_1->Ppush_x = 0.86f;
        }

        (*platforms_belcon5_scroll)(task, 4);
    }

    if (task->Ebelcon5_kind == 2) {
        if (obj == g_pl_1->Pfloor_solid) {
            g_pl_1->Ppush_x = 0.86f;
        }

        (*platforms_belcon5_scroll)(task, 4);
    }
}

void platforms_syougi_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Ecol_entry = 0;
    (*ene_util_set_model_scaled)(task, task->Esyougi_anim);
    obj->sx = obj->sy = obj->sz = 0.11f;
    task->Esyougi_yaw = obj->ry;
    PRINTF(("Set [syougi]\n"));
    (*tsk_chg)(platforms_syougi_main);
}

void platforms_syougi_main(Task *task, ObjSolid *obj)
{
    float m[4][4];
    float off[3];
    Vec3f dir;
    unsigned short rot[3];
    int dist;
    int step;
    int angle;
    int turned;
    int diff;
    int size;

    off[0] = -(obj->tx - task->Eplayer->tx);
    off[1] = 0.0f;
    off[2] = -(obj->tz - task->Eplayer->tz);

    if (obj != g_pl_1->Pfloor_solid) {
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.0f;
        task->Esyougi_sway = 50;
        (*math_normalize)(&dir);
        (*math_tilt_rotation)(rot, &dir.x, 0, task->Esyougi_yaw, 0);
    } else {
        dir.x = off[0];
        dir.y = task->Esyougi_sway + 200;
        dir.z = off[2];
        (*math_normalize)(&dir);
        (*math_tilt_rotation)(rot, &dir.x, 0, task->Esyougi_yaw, 0);
    }

    PRINTF(("rot %f %f\n", dir.x, dir.z));
    turned = 0;

    dist = (*sqrtf)(off[0] * off[0] + off[2] * off[2]);
    if (dist < 3 && dir.y > 0.85) {
        return;
    }

    step = dist * 0.05 + 1.0;

    angle = ((unsigned short)(rot[0] - obj->rx) + 0x200) & 0x3FF;
    diff = angle - 0x200;
    size = (diff < 0) ? 0x200 - angle : diff;
    if (size < step) {
        obj->rx = rot[0];
    } else {
        if (diff >= 0) {
            obj->rx += step;
        } else {
            obj->rx -= step;
        }

        turned = 1;
        obj->rx &= ANGLE_MASK;
    }

    angle = ((unsigned short)(rot[2] - obj->rz) + 0x200) & 0x3FF;
    diff = angle - 0x200;
    size = (diff < 0) ? 0x200 - angle : diff;
    if (size < step) {
        obj->rz = rot[2];
    } else {
        turned = 1;

        if (diff >= 0) {
            obj->rz += step;
        } else {
            obj->rz -= step;
        }

        obj->rz &= ANGLE_MASK;
    }

    if (!turned) {
        task->Esyougi_sway = -task->Esyougi_sway * 1.0;
    }
}

void platforms_idle_2(Task *task, ObjSolid *obj) {}

void platforms_idle_3(Task *task, ObjSolid *obj) {}

void platforms_lift_init(Task *task, ObjSolid *obj)
{
    PlatformsLiftPath *path = &g_platforms_lift_paths[task->Elift_index];

    task->Elift_path = path;
    g_ene_mgr.baron_start_floor = obj;

    if (path->call_y < g_pl_1_sld->ty) {
        obj->tx = path->up_x;
        obj->ty = path->up_y;
        obj->tz = path->up_z;
    } else {
        obj->tx = path->down_x;
        obj->ty = path->down_y;
        obj->tz = path->down_z;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;
    task->Etype2 = path->model;
    task->Ecol_entry = path->mesh;
    (*ene_util_set_model_scaled)(task, path->anim);
    (*ene_util_scale_by)(task, 1.0f);
    (*tsk_chg)(platforms_lift_rest);
}

void platforms_lift_rest(Task *task, ObjSolid *obj)
{
    PlatformsLiftPath *path = task->Elift_path;

    if (g_ene_mgr.lift_lock != 0) {
        return;
    }

    if (obj->ty == path->down_y && (path->call_y < g_pl_1_sld->ty || obj == g_pl_1->Pfloor_solid)) {
        (*sd_location_play_solid_yaw_range)(0x154, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(platforms_lift_up);
    } else if (obj->ty == path->up_y
               && (g_pl_1_sld->ty < path->call_y || obj == g_pl_1->Pfloor_solid)) {
        (*sd_location_play_solid_yaw_range)(0x154, g_cam_main_cam, obj, 400.0f);
        (*tsk_chg)(platforms_lift_down);
    }
}

void platforms_lift_up(Task *task, ObjSolid *obj)
{
    PlatformsLiftPath *path = task->Elift_path;

    PRINTF(("ele2 \n"));

    if (!(*ene_move_to_point)(task, path->up_x, path->up_y, path->up_z, path->speed)) {
        obj->tx = path->up_x;
        obj->ty = path->up_y;
        obj->tz = path->up_z;
        task->Etimer = 10;
        (*tsk_chg)(platforms_lift_stop_sound);
    }
}

void platforms_lift_down(Task *task, ObjSolid *obj)
{
    PlatformsLiftPath *path = task->Elift_path;

    if (!(*ene_move_to_point)(task, path->down_x, path->down_y, path->down_z, path->speed)) {
        obj->tx = path->down_x;
        obj->ty = path->down_y;
        obj->tz = path->down_z;
        task->Etimer = 10;
        (*tsk_chg)(platforms_lift_stop_sound);
    }
}

void platforms_lift_stop_sound(Task *task, ObjSolid *obj)
{
    (*sd_location_play_solid_yaw_range)(0x155, g_cam_main_cam, obj, 400.0f);
    (*tsk_chg)(platforms_lift_wait_clear);
}

void platforms_lift_wait_clear(Task *task, ObjSolid *obj)
{
    PlatformsLiftPath *path = task->Elift_path;

    if (!(g_pl_1_sld->tx < obj->tx + path->size_x && obj->tx - path->size_x < g_pl_1_sld->tx
          && g_pl_1_sld->tz < obj->tz + path->size_z && obj->tz - path->size_z < g_pl_1_sld->tz)) {
        (*tsk_chg)(platforms_lift_rest);
    }
}

void platforms_drum_idle(Task *task, ObjSolid *obj) {}

void platforms_drum_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    (*ene_util_set_model_scaled)(task, 0);
    task->Ecol_entry = 0;
    obj->sx = obj->sy = obj->sz = 2.0f;
    PRINTF(("Set [Drum.]\n"));
    (*tsk_chg)(platforms_drum_idle);
}

void platforms_wave5_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 411;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE;

    if (task->Ewave5_lane == 0) {
        obj->tx = -20.0f;
    } else if (task->Ewave5_lane == 1) {
        obj->tx = -60.0f;
    } else if (task->Ewave5_lane == 2) {
        obj->tx = -100.0f;
    }

    task->Evz = 2.0f;
    (*ene_util_set_anim)(task, 0, 0.0f, 2);
    (*ene_util_set_hit_model)(task, 1);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_scale_by)(task, 10.0f);
    task->Ewave5_y = -50;
    PRINTF(("団地波をセットします。\n"));
    (*tsk_chg)(platforms_wave5_float);
}

void platforms_wave5_float(Task *task, ObjSolid *obj)
{
    float wave = (*trig_sin)(task->Ewave5_angle);

    obj->ty = task->Ewave5_y + wave * 20.0f;

    if (obj->tz > 230.0f) {
        (*tsk_chg)(platforms_wave5_sink);
    }
}

void platforms_wave5_sink(Task *task, ObjSolid *obj)
{
    float wave;

    task->Ewave5_y--;
    wave = (*trig_sin)(task->Ewave5_angle);
    obj->ty = task->Ewave5_y + wave * 20.0f;

    if (task->Ewave5_y < -70) {
        (*tsk_kill_self_and_children)();
    }
}

void platforms_ukiita2_init(Task *task, ObjSolid *obj)
{
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;

    if (task->Epath_flag == 0) {
        (*tsk_chg)(platforms_ukiita2_setup);
    } else if ((*flag_test_temp)(task->Epath_flag - 1)) {
        PRINTF(
            ("ukiita2 1 %d %d\n", task->Epath_flag - 1, (*flag_test_temp)(task->Epath_flag - 1)));
        (*ene_util_smoke_in_front)(task, 2.0f);

        if (task->Epath_sound) {
            (*sd_location_play_solid_yaw_range)(0x21A, g_cam_main_cam, obj, 400.0f);
        }

        (*tsk_chg)(platforms_ukiita2_setup);
    }
}

void platforms_ukiita2_setup(Task *task, ObjSolid *obj)
{
    PRINTF(("ukiita2 2\n"));
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    platforms_set_model(task, task->Epath_model);

    task->Etarget_x = obj->tx;
    task->Etarget_y = obj->ty;
    task->Etarget_z = obj->tz;
    task->Epath_x = (unsigned short)task->Epath_x - 0x8000;
    task->Epath_y = (unsigned short)task->Epath_y - 0x8000;
    task->Epath_z = (unsigned short)task->Epath_z - 0x8000;
    task->Epath_speed -= 0x8000;
    (*tsk_chg)(platforms_ukiita2_go_home);
}

void platforms_ukiita2_go_home(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point)(task, task->Etarget_x, task->Etarget_y, task->Etarget_z,
                              (float)task->Epath_speed / 20.0)) {
        (*tsk_chg)(platforms_ukiita2_go_point);
    }
}

void platforms_ukiita2_go_point(Task *task, ObjSolid *obj)
{
    if (!(*ene_move_to_point)(task, task->Epath_x, task->Epath_y, task->Epath_z,
                              task->Epath_speed / 20.0)) {
        (*tsk_chg)(platforms_ukiita2_go_home);
    }
}

void fire_foot_sub1(Task *task)
{
    float alpha = (*trig_sin)(task->Efire_foot_angle) * 30.0 + 158.0;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *hit_by;

    g_platforms_target = task->Ectrl_target;
    if (g_platforms_target == NULL) {
        return;
    }

    switch (task->Efire_foot_state) {
        case 0:
            PRINTF(("fire_foot_sub1 0\n"));
            task->Efire_foot_angle += 0xA0;
            (*ene_move_tint_dl)(task, alpha, 0xFF, 0x50, 0);

            hit_by = g_platforms_target->Efire_foot_hit_by;
            if (hit_by == NULL || !(g_platforms_target->Eflags_0c & ENE_STATE_HIT)) {
                return;
            }

            g_platforms_target->Ehealth = 50;

            if (hit_by->hit_kind == HIT_KIND_PL_ICE) {
                task->Etimer = 40;
                task->Efire_foot_state = 1;
                task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
                task->Efire_foot_g = 80.0f;
                task->Efire_foot_r = 255.0f;

                g_platforms_target->Eflags_04 = 0;
                (*sd_location_play_solid_range)(0x2A3, g_cam_main_cam, model, 800.0f);
                task->Efire_foot_timer = 10;
                task->Evx = task->Evy = task->Evz = 0.0f;
                (*tsk_chg)(platforms_fire_foot_shake);

                return;
            }
            break;

        case 1:
            if ((task->Efire_foot_angle & 0x3FF) < 0x3E0) {
                task->Efire_foot_angle += 0xA0;
            }

            if (--task->Etimer != 0) {
                if (task->Efire_foot_r > 0.0f) {
                    task->Efire_foot_r -= 255.0 / 40;
                } else {
                    task->Efire_foot_angle = 0;
                }

                if (task->Efire_foot_g > 0.0f) {
                    task->Efire_foot_g -= 2.0;
                } else {
                    task->Efire_foot_g = 0.0f;
                }

                (*ene_move_tint_dl)(task, alpha, task->Efire_foot_r, task->Efire_foot_g, 0);
                return;
            }

            task->Etimer = 40;
            task->Efire_foot_state = 2;
            task->Efire_foot_r = 0.0f;
            break;

        case 2:
            if (--task->Etimer != 0) {
                if (task->Efire_foot_r < 255.0) {
                    task->Efire_foot_r += 255.0 / 40;
                } else {
                    task->Efire_foot_r = 255.0f;
                }
                break;
            }

            task->Efire_foot_r = 255.0f;
            task->Etimer = 0x100;
            task->Efire_foot_state = 3;
            break;

        case 3:
            if (--task->Etimer != 0) {
                if (task->Efire_foot_r > 0.0f) {
                    task->Efire_foot_r -= 255.0 / 256;
                } else {
                    task->Efire_foot_r = 0.0f;
                }
                break;
            }

            task->Etimer = 40;
            task->Efire_foot_state = 4;
            task->Efire_foot_g = 0.0f;
            task->Efire_foot_r = 0.0f;
            break;

        case 4:
            if (--task->Etimer != 0) {
                if (task->Efire_foot_r < 255.0) {
                    task->Efire_foot_r += 255.0 / 40;
                } else {
                    task->Efire_foot_r = 255.0f;
                }

                if (task->Efire_foot_g < 80.0) {
                    task->Efire_foot_g += 2.0;
                } else {
                    task->Efire_foot_g = 80.0f;
                }

                (*ene_move_tint_dl)(task, alpha, task->Efire_foot_r, task->Efire_foot_g, 0);
                return;
            }

            task->Efire_foot_state = 0;
            g_platforms_target->Eflags_0c &= ~ENE_STATE_HIT;
            g_platforms_target->Eflags_04 = ENE_FLAG_UNK_80 | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;

            if (task->Efire_foot_away) {
                (*tsk_chg)(platforms_fire_foot_go_point);
            } else {
                (*tsk_chg)(platforms_fire_foot_go_home);
            }

            return;

        case 5:
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
            g_platforms_target->Eflags_04 = 0;
            (*ene_move_tint_dl)(task, 0x80, 0, 0, 0);
            break;
    }
}

void platforms_fire_foot_target_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_UNK_80 | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
    (*ene_util_set_hit_cylinder)(task, 30, 4, -2);
    obj->tx = task->Efire_foot_x;
    obj->ty = task->Efire_foot_y;
    obj->tz = task->Efire_foot_z;
    task->Efire_foot_hit_by = task->hit_by;
}

void platforms_fire_foot_init(Task *task, ObjSolid *obj)
{
    Task *glow;
    ObjSolid *glow_model;

    if ((task->Efire_foot_flags & 2) && !(*flag_test)(SAVE_FLAG_GOT_ICE_KUNAI)) {
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_MOVE | ENE_FLAG_RIDEABLE;
    task->Ehealth = 50;
    task->Etype2 = 505;
    task->Eflags_08 |= ENE_ATTR_CARRY_PL;
    task->Ecol_entry = 0;

    (*ene_util_set_hit_cylinder)(task, 20, 10, -5);
    (*ene_util_set_anim)(task, 2, 0.0f, 2);
    (*ene_util_set_hit_model)(task, 3);
    (*ene_util_scale_by)(task, 10.0f);

    task->hit_kind = HIT_KIND_BODY;
    task->Etarget_x = obj->tx;
    task->Etarget_y = obj->ty;
    task->Etarget_z = obj->tz;
    task->Efire_foot_path_x = (unsigned short)task->Efire_foot_path_x - 0x8000;
    task->Efire_foot_path_y = (unsigned short)task->Efire_foot_path_y - 0x8000;
    task->Efire_foot_path_z = (unsigned short)task->Efire_foot_path_z - 0x8000;
    task->Efire_foot_speed -= 0x8000;
    obj->init_glist = (*ene_move_tint_dl)(task, 0x80, 0xFF,
                                          (*trig_sin)(task->Efire_foot_angle) * 50.0 + 130.0, 0);

    glow = (*ene_util_create_child)(task, platforms_fire_foot_target_init, ENE_CATEGORY_TARGET);
    if (glow != NULL) {
        glow->file.file_id = FILE_PLATFORMS_TLB;
        glow->file.data = (*wave_uty_get_addr)(FILE_PLATFORMS_TLB);
        glow->Etype2 = 505;

        glow_model = (ObjSolid *)glow->obj_head;
        glow_model->sx = glow_model->sy = glow_model->sz = obj->sx;
        glow->Efire_foot_x = obj->tx;
        glow->Efire_foot_y = obj->ty;
        glow->Efire_foot_z = obj->tz;
        task->Ectrl_target = glow;
    }

    if (task->Efire_foot_flags & 1) {
        task->Efire_foot_state = 5;
    }

    (*tsk_chg)(platforms_fire_foot_go_home);
}

void platforms_fire_foot_go_home(Task *task, ObjSolid *obj)
{
    Task *glow = task->Ectrl_target;

    if (glow != NULL) {
        glow->Efire_foot_x = obj->tx;
        glow->Efire_foot_y = obj->ty;
        glow->Efire_foot_z = obj->tz;
    }

    if (!(*ene_move_to_point)(task, task->Etarget_x, task->Etarget_y, task->Etarget_z,
                              (float)task->Efire_foot_speed / 20.0)) {
        (*tsk_chg)(platforms_fire_foot_go_point);
    }

    task->Efire_foot_away = 0;
    fire_foot_sub1(task);
}

void platforms_fire_foot_go_point(Task *task, ObjSolid *obj)
{
    Task *glow = task->Ectrl_target;

    if (glow != NULL) {
        glow->Efire_foot_x = obj->tx;
        glow->Efire_foot_y = obj->ty;
        glow->Efire_foot_z = obj->tz;
    }

    if (!(*ene_move_to_point)(task, task->Efire_foot_path_x, task->Efire_foot_path_y,
                              task->Efire_foot_path_z, task->Efire_foot_speed / 20.0)) {
        (*tsk_chg)(platforms_fire_foot_go_home);
    }

    task->Efire_foot_away = 1;
    fire_foot_sub1(task);
}

void platforms_fire_foot_shake(Task *task, ObjSolid *obj)
{
    if (task->Efire_foot_timer & 1) {
        obj->ty += 1 - (task->Efire_foot_timer & 2);
    }

    if (--task->Efire_foot_timer == 0) {
        (*tsk_chg)(platforms_fire_foot_color_only);
        fire_foot_sub1(task);
    }
}

void platforms_fire_foot_color_only(Task *task, ObjSolid *obj)
{
    fire_foot_sub1(task);
}
