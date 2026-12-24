/*
 * Author: Osamu Maruyama (possible)
 */

#include "actor/rolling_objects.h"
#include "math_types.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_util.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "data/files/enums.h"

void rolling_objects_rock_fall(Task *task, ObjSolid *obj)
{
    Task *dust;
    int i;

    PRINTF(("gnd_status %x \n", task->Eflags_0c));

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Erock_last_vel_y < -1.0) {
            if ((task->Etimer & 7) == 6) {
                (*ene_util_debris_create)(task);
            } else if ((task->Etimer & 1) == 1) {
                dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                if (dust != NULL) {
                    (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                }
            }
        }

        if (task->Erock_last_vel_y < 0.0f) {
            if (g_ene_mgr.boss_hit_sd_wait++ & 1) {
                (*sd_location_play_solid_on_screen)(0x165, g_cam_main_cam, obj, 800.0f);
            } else {
                (*sd_location_play_solid_on_screen)(0x166, g_cam_main_cam, obj, 800.0f);
            }

            task->Evy = -task->Erock_last_vel_y / 1.5;
            if (task->Evy <= 0.1) {
                task->Evy = 0.0f;

                if (task->Erock_rolling == 0) {
                    (*sd_location_play_solid_on_screen)(0x28F, g_cam_main_cam, obj, 800.0f);
                    task->Erock_rolling = 1;
                }
            }
        }
    } else if (task->Erock_rolling != 0 && task->Evy < 0.0f) {
        (*SdSet)(0x28F | SD_SE_FADE_OUT);
        task->Erock_rolling = 0;
    }

    task->Erock_last_vel_y = task->Evy;

    if (task->Etimer-- == 0) {
        dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (dust != NULL) {
            (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        for (i = 0; i < 5; i++) {
            (*ene_util_debris_create)(task);
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void rolling_objects_rock_wait_edge(Task *task, ObjSolid *obj)
{
    double ahead = 15.0;
    float sin = (*trig_sin)(obj->ry), cos = (*trig_cos)(obj->ry);

    if ((*vram_is_inside)(obj->tx - sin * ahead, obj->ty, obj->tz - cos * ahead) != 0) {
        PRINTF(("gnd_on\n"));
    } else {
        PRINTF(("gnd_off\n"));
        PRINTF(("rock iku\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Etimer = 150;
        (*tsk_chg)(rolling_objects_rock_fall);
    }
}

void rolling_objects_rock_init(Task *task, ObjSolid *obj)
{
    float speed = 1.0f;

    (*ene_util_set_pl)(task);
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE;
    task->Etype2 = 401;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_BACK;

    (*ene_util_set_anim)(task, 0, 0.1f, 1);
    obj->rx = obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 0.3f;
    task->Evx = (*trig_sin)(obj->ry) * speed;
    task->Evz = (*trig_cos)(obj->ry) * speed;
    PRINTF(("vx  %f vy %f \n", task->Evx, task->Evz));
    (*ene_util_set_hit_cylinder)(task, 80, 180, -10);
    task->hit_ref = 0;
    (*ene_util_set_atk_sphere)(task, 200, 20, 0);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_col_size)(task, 30, 15, 15, 0);
    task->Ecol_hits = ENE_COL_GROUND | ENE_COL_EDGE_BACK;
    (*tsk_chg)(rolling_objects_rock_wait_edge);
}

void rolling_objects_runcher_rock(Task *task, ObjSolid *obj)
{
    Task *rock;
    ObjSolid *rolling_objects_model;

    if (task->Etimer--) {
        return;
    }

    rock = (*apper_set)(task, 0x191, ENE_CATEGORY_ROCK);
    if (rock != NULL) {
        PRINTF(("rock on\n"));
        rolling_objects_model = (ObjSolid *)rock->obj_head;
        rolling_objects_model->ry = task->Edropper_yaw;
    }

    task->Etimer = 150;
}

void rolling_objects_runcher_cyoutin(Task *task, ObjSolid *obj)
{
    Task *rock;
    ObjSolid *rolling_objects_model;

    if (task->Etimer--) {
        return;
    }

    rock = (*ene_util_create_child)(task, rolling_objects_cyoutin_init, ENE_CATEGORY_ROCK);
    if (rock != NULL) {
        PRINTF(("rock on\n"));
        rock->file.file_id = FILE_ROLLING_OBJECTS_TLB;
        rock->file.data = (*wave_uty_get_addr)(FILE_ROLLING_OBJECTS_TLB);
        rolling_objects_model = (ObjSolid *)rock->obj_head;
        rolling_objects_model->ry = task->Edropper_yaw;
    }

    task->Etimer = 150;
}

void rolling_objects_runcher_taikon(Task *task, ObjSolid *obj)
{
    Task *rock;
    ObjSolid *rolling_objects_model;

    if (task->Etimer % 90 == 0) {
        (*SdSet)(0x28F);
    }
    if (task->Etimer--) {
        return;
    }

    rock = (*ene_util_create_child)(task, rolling_objects_taikon_init, ENE_CATEGORY_ROCK);
    if (rock != NULL) {
        PRINTF(("taiko on\n"));
        rock->file.file_id = FILE_ROLLING_OBJECTS_TLB;
        rock->file.data = (*wave_uty_get_addr)(FILE_ROLLING_OBJECTS_TLB);
        rolling_objects_model = (ObjSolid *)rock->obj_head;
        rolling_objects_model->ry = task->Edropper_yaw;
    }

    task->Etimer = 50;
}

void rolling_objects_runcher_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    obj->rx = obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Edropper_yaw = obj->ry;
    task->Etimer = 1;

    switch (task->Edropper_kind) {
        case RUNCHER_ROCK:
            PRINTF(("rock runcher\n"));
            (*tsk_chg)(rolling_objects_runcher_rock);
            break;

        case RUNCHER_CYOUTIN:
            PRINTF(("cyoutin runcher\n"));

            if (task->Edropper_delay != 0) {
                if (task->Edropper_delay == 1) {
                    task->Etimer = 50;
                } else {
                    task->Etimer = 100;
                }
            }

            (*tsk_chg)(rolling_objects_runcher_cyoutin);
            break;

        case RUNCHER_TAIKON:
            if (task->Edropper_delay == 0) {
                task->Etimer = 25;
            }

            (*tsk_chg)(rolling_objects_runcher_taikon);
            break;
    }
}

void rolling_objects_syaku_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    if (task->Ehopper_count & 2) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    } else {
        task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    }

    (*ene_util_set_anim)(task, task->Ehopper_anim, 0.5f, 0);
    task->Ehopper_frame = 0;
    (*tsk_chg)(rolling_objects_syaku_hop);
}

void rolling_objects_syaku_hop(Task *task, ObjSolid *obj)
{
    float sin;
    float cos;

    task->Ehopper_frame++;
    if (task->Ehopper_frame == 24 || task->Ehopper_frame == 47 || task->Ehopper_frame == 70
        || task->Ehopper_frame == 94) {
        (*sd_location_play_solid_on_screen)(0x262, g_cam_main_cam, obj, 400.0f);
    }

    if (!(obj->ani_fg & ANI_FG_END)) {
        return;
    }

    if ((task->Ehopper_count++ & 1) == 0) {
        task->Etimer = (*ene_util_rand)(100);
        (*tsk_chg)(rolling_objects_syaku_rest);
        return;
    }

    if (task->Ehopper_count & 2) {
        sin = (*trig_sin)(obj->ry);
        obj->tx += task->Ehopper_dist * sin;
        obj->ty -= task->Ehopper_drop;
        cos = (*trig_cos)(obj->ry);
        obj->tz += task->Ehopper_dist * cos;
    } else {
        sin = (*trig_sin)(obj->ry);
        obj->tx -= task->Ehopper_dist * sin;
        obj->ty += task->Ehopper_drop;
        cos = (*trig_cos)(obj->ry);
        obj->tz -= task->Ehopper_dist * cos;
    }

    (*ene_util_set_anim)(task, task->Ehopper_anim, 0.5f, 0);
}

void rolling_objects_syaku_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Ed_syaku\n"));
    task->Eflags_04 =
        ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE;
    (*ene_move_ground_set)(task);
    (*ene_util_set_anim)(task, task->Ehopper_anim, 0.0f, 0);

    if (task->Eflags_0c) {
        PRINTF(("AB\n"));
        task->Ehopper_drop = 20;
        task->Ehopper_dist = 40;
        task->Ehopper_anim = 1;
        (*ene_util_set_hit_model)(task, 3);
    } else {
        PRINTF(("AA\n"));
        task->Ehopper_drop = 10;
        task->Ehopper_anim = 0;
        task->Ehopper_dist = 60;
        (*ene_util_set_hit_model)(task, 2);
    }

    obj->ani_fg |= ANI_FG_END;
    task->Ehopper_count = 0;
    (*tsk_chg)(rolling_objects_syaku_hop);
}

void rolling_objects_cyoutin_fall(Task *task, ObjSolid *obj)
{
    Task *dust;
    int i;

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Erock_last_vel_y < -1.0) {
            if ((task->Etimer & 7) == 6) {
                (*ene_util_debris_create)(task);
            } else if ((task->Etimer & 1) == 1) {
                dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                if (dust != NULL) {
                    (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                }
            }
        }

        if (task->Erock_last_vel_y < 0.0f) {
            if (g_ene_mgr.boss_hit_sd_wait++ & 1) {
                (*sd_location_play_solid_on_screen)(0x165, g_cam_main_cam, obj, 800.0f);
            } else {
                (*sd_location_play_solid_on_screen)(0x166, g_cam_main_cam, obj, 800.0f);
            }

            task->Evy = -task->Erock_last_vel_y / 1.5;
            if (task->Evy <= 0.1) {
                task->Evy = 0.0f;

                if (task->Erock_rolling == 0) {
                    (*sd_location_play_solid_on_screen)(0x28F, g_cam_main_cam, obj, 800.0f);
                    task->Erock_rolling = 1;
                }
            }
        }
    } else if (task->Erock_rolling != 0 && task->Evy < 0.0f) {
        (*SdSet)(0x28F | SD_SE_FADE_OUT);
        task->Erock_rolling = 0;
    }

    task->Etimer--;
    task->Erock_last_vel_y = task->Evy;

    if (obj->tz > -220.0) {
        dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (dust != NULL) {
            (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        for (i = 0; i < 5; i++) {
            (*ene_util_debris_create)(task);
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void rolling_objects_cyoutin_wait_edge(Task *task, ObjSolid *obj)
{
    if ((*vram_is_inside)(obj->tx, obj->ty - 30.0f, obj->tz) == 0) {
        PRINTF(("cyoutin iku\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Etimer = 70;
        (*tsk_chg)(rolling_objects_cyoutin_fall);
    }
}

void rolling_objects_cyoutin_init(Task *task, ObjSolid *obj)
{
    float speed = 1.0f;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Etype2 = 420;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_BACK;

    (*ene_util_set_anim)(task, 0, 0.1f, 1);
    (*ene_util_set_col_size)(task, 40, 20, 20, 0);
    (*ene_util_set_hit_cylinder)(task, 80, 180, -10);

    obj->rx = obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->Evx = (*trig_sin)(obj->ry) * speed;
    task->Evz = (*trig_cos)(obj->ry) * speed;
    PRINTF(("vx  %f vy %f \n", task->Evx, task->Evz));
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_hit_model)(task, 1);
    (*tsk_chg)(rolling_objects_cyoutin_wait_edge);
}

void rolling_objects_taikon_fall(Task *task, ObjSolid *obj)
{
    Task *dust;
    int i;

    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        if (task->Erock_last_vel_y < -1.0) {
            if ((task->Etimer & 7) == 6) {
                (*ene_util_debris_create)(task);
            } else if ((task->Etimer & 1) == 1) {
                dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                if (dust != NULL) {
                    (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                }
            }
        }

        if (task->Erock_last_vel_y < 0.0f) {
            (*sd_location_play_solid_on_screen)(0x2A0, g_cam_main_cam, obj, 800.0f);
            task->Evy = -task->Erock_last_vel_y / 1.5;
            if (task->Evy <= 0.1) {
                task->Evy = 0.0f;

                if (task->Erock_rolling == 0) {
                    task->Erock_rolling = 1;
                }
            }
        }
    } else if (task->Erock_rolling != 0 && task->Evy < 0.0f) {
        task->Erock_rolling = 0;
    }

    task->Erock_last_vel_y = task->Evy;

    if (task->Etimer-- == 0) {
        dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (dust != NULL) {
            (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
        }

        for (i = 0; i < 5; i++) {
            (*ene_util_debris_create)(task);
        }

        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void rolling_objects_taikon_wait_edge(Task *task, ObjSolid *obj)
{
    if ((*vram_is_inside)(obj->tx, obj->ty - 30.0f, obj->tz) == 0) {
        PRINTF(("taikon iku\n"));
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                        | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                        | ENE_FLAG_STAGE_PUSH;
        task->Etimer = 150;
        (*tsk_chg)(rolling_objects_taikon_fall);
    }
}

void rolling_objects_taikon_init(Task *task, ObjSolid *obj)
{
    float speed = 2.0f;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Etype2 = 420;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_BACK;

    (*ene_util_set_anim)(task, 3, 0.1f, 1);
    (*ene_util_set_col_size)(task, 40, 20, 20, 0);
    (*ene_util_set_hit_cylinder)(task, 80, 180, -10);

    obj->rx = obj->rz = 0;
    obj->sx = obj->sy = obj->sz = 0.3f;
    task->Evx = (*trig_sin)(obj->ry) * speed;
    task->Evz = (*trig_cos)(obj->ry) * speed;
    PRINTF(("vx  %f vy %f \n", task->Evx, task->Evz));
    task->hit_kind = HIT_KIND_BODY;

    (*ene_util_set_hit_model)(task, 4);
    (*tsk_chg)(rolling_objects_taikon_wait_edge);
}

void rolling_objects_kon_rock_main(Task *task, ObjSolid *obj)
{
    RollingObjectsKonRockSubWork *work = &ROLLING_OBJECTS_KON_ROCK_WORK(task)->work;
    int i;
    Task *dust;

    switch (work->state) {
        case 0:
#ifndef JAPAN_0
            task->Eflags_08 |= ENE_ATTR_NO_LOCK_ON;
#endif

            if (g_save.has_charge[0]) {
                work->state = 1;
            } else {
                work->state = 2;
            }
            break;

        case 1:
            break;

        case 2:
            if (obj->tz < g_pl_1_sld->tz && g_pl_1_sld->tz - obj->tz > 100.0f
                && g_pl_1_sld->tz - obj->tz < 200.0f) {
                work->frame = 0;
                work->state = 3;
            }
            break;

        case 3:
            PRINTF(("kon_rock[start]\n"));
            task->Etype2 = 401;
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_BREAK_GROUND | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                            | ENE_FLAG_STAGE_PUSH;

#ifndef JAPAN_0
            task->Eflags_08 &= ~ENE_ATTR_NO_LOCK_ON;
#endif

            task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_BACK;
            task->hit_ref = 0;
            task->hit_kind = HIT_KIND_BODY;

            (*ene_util_set_anim)(task, 0, 0.1f, 1);
            (*ene_util_set_hit_cylinder)(task, 70, 140, -20);
            (*ene_util_set_atk_sphere)(task, 300, 20, 20);
            (*ene_util_set_col_size)(task, 40, 20, 20, 0);

            task->Evx = (*trig_sin)(obj->ry) * 0.7;
            task->Evy = 5.0f;
            task->Evz = (*trig_cos)(obj->ry) * 0.7;

            obj->sx = obj->sy = obj->sz = 0.3f;
            obj->rz = 0;
            obj->rx = 0;

            dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (dust != NULL) {
                (*ene_util_scale_by)(dust, 3.0f);
            }

            PRINTF(("vx  %f vy %f \n", task->Evx, task->Evz));
            work->frame = 0;
            work->state = 4;
            break;

        case 4:
            if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
                if (work->last_vel_y < -1.0) {
                    if ((work->frame & 7) == 6) {
                        (*ene_util_debris_create)(task);
                    } else if ((work->frame & 1) == 1) {
                        dust = (*ene_util_create_child)(task, ene_common_smoke_init,
                                                        ENE_CATEGORY_EFFECT);
                        if (dust != NULL) {
                            (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(10) / 10.0 + 0.5);
                        }
                    }
                }

                if (work->last_vel_y < 0.0f) {
                    task->Evy = work->last_vel_y / -1.5;

                    if (ROLLING_OBJECTS_KON_ROCK_WORK(task)->silent == 0) {
                        if (g_ene_mgr.boss_hit_sd_wait++ & 1) {
                            (*sd_location_play_solid_on_screen)(0x165, g_cam_main_cam, obj, 800.0f);
                        } else {
                            (*sd_location_play_solid_on_screen)(0x166, g_cam_main_cam, obj, 800.0f);
                        }

                        if (work->rolling == 0 && ABS(work->last_vel_y) < 0.001) {
                            (*sd_location_play_solid_on_screen)(0x28F, g_cam_main_cam, obj, 800.0f);
                            work->rolling = 1;
                        } else if (work->rolling != 0 && ABS(work->last_vel_y) > 0.001) {
                            (*SdSet)(0x28F | SD_SE_FADE_OUT);
                            work->rolling = 0;
                        }
                    }
                }
            }

            work->last_vel_y = task->Evy;

            if (work->frame == 150) {
                dust = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                if (dust != NULL) {
                    (*ene_util_scale_by)(dust, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
                }

                for (i = 0; i < 5; i++) {
                    (*ene_util_debris_create)(task);
                }

                task->Eflags_0c |= ENE_STATE_DEAD;
            }
            break;
    }

    work->frame++;
}
