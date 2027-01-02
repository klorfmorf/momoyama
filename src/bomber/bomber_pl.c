/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_pl.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "bomber/bomber_dl.h"
#include "bomber/bomber_hit.h"
#include "bomber/bomber_shot.h"
#include "bomber/bomber_smoke.h"
#include "bomber/bomber_spark.h"
#include "bomber/bomber_spray.h"
#include "bomber/bomber_util.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "files/enums.h"
#include "gfx/impact/impact.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_bomber_pl_legs_anims[] = {
    (unsigned int)g_impact_anim_5B8 + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_2810 + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_1BDC + ANIME_KIND_ANIME,
};

unsigned int g_bomber_pl_torso_anims[] = {
    (unsigned int)g_impact_anim_EC0 + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_302C + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_22BC + ANIME_KIND_ANIME,
};

unsigned int g_bomber_pl_head_anims[] = {
    (unsigned int)g_impact_anim_F5C + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_308C + ANIME_KIND_ANIME,
    (unsigned int)g_impact_anim_232C + ANIME_KIND_ANIME,
};

unsigned int g_bomber_pl_joints[16] = {
    (unsigned int)g_impact_dl_79F0,
    (unsigned int)g_impact_dl_7E18,
    (unsigned int)g_impact_dl_7C28,
    (unsigned int)g_impact_dl_7F28,
    (unsigned int)g_impact_dl_8328,
    (unsigned int)g_impact_dl_8160,
    (unsigned int)g_impact_dl_8438,
    (unsigned int)g_impact_dl_9000,
    (unsigned int)g_impact_dl_88A8,
    (unsigned int)g_impact_dl_86C8,
    (unsigned int)g_impact_dl_8628,
    (unsigned int)g_impact_dl_8EC0,
    (unsigned int)g_impact_dl_8D80,
    (unsigned int)g_impact_dl_8948,
    (unsigned int)g_impact_dl_8CE0,
    (unsigned int)g_impact_dl_9278,
};

void (*g_bomber_pl_states[])(Task *, BomberGame *) = {
    bomber_pl_run,
    bomber_pl_jump,
    bomber_pl_trip,
    bomber_pl_burst,
    bomber_pl_fall,
    bomber_pl_slow_down,
    bomber_pl_respawn,
    bomber_pl_goal,
    bomber_pl_ready,
};

int (*g_bomber_pl_state_checks[])(Task *, BomberGame *) = {
    bomber_pl_run_next,
    bomber_pl_jump_next,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

void (*g_bomber_pl_pipe_states[])(Task *, BomberGame *) = {
    bomber_pl_pipe_start,
    bomber_pl_pipe_swing,
    bomber_pl_pipe_idle,
};

int (*g_bomber_pl_pipe_checks[])(Task *, BomberGame *) = {
    bomber_pl_pipe_start_next,
    bomber_pl_pipe_swing_next,
    bomber_pl_pipe_idle_next,
};

void (*g_bomber_pl_run_steps[])(Task *, BomberGame *) = {
    bomber_pl_run_init,
    bomber_pl_run_step,
};

void (*g_bomber_pl_jump_steps[])(Task *, BomberGame *) = {
    bomber_pl_jump_init,
    bomber_pl_jump_squat,
    bomber_pl_jump_rise,
    bomber_pl_jump_land,
    bomber_pl_jump_end,
};

void (*g_bomber_pl_trip_steps[])(Task *, BomberGame *) = {
    bomber_pl_trip_init,
    bomber_pl_trip_air,
    bomber_pl_crash,
    bomber_pl_debris,
};

void (*g_bomber_pl_trip_air_steps[])(Task *, BomberGame *) = {
    bomber_pl_trip_lift,
    bomber_pl_trip_rise,
    bomber_pl_trip_land,
    bomber_pl_trip_spin,
};

void (*g_bomber_pl_crash_steps[])(Task *, BomberGame *) = {
    bomber_pl_crash_spin,
    bomber_pl_crash_hit,
    bomber_pl_crash_stop,
};

void (*g_bomber_pl_burst_steps[])(Task *, BomberGame *) = {
    bomber_pl_burst_init,
    bomber_pl_burst_wait,
    bomber_pl_burst_fly,
};

void (*g_bomber_pl_fall_steps[])(Task *, BomberGame *) = {
    bomber_pl_fall_init,
    bomber_pl_fall_run,
    bomber_pl_fall_anim_1,
    bomber_pl_fall_anim_2,
    bomber_pl_fall_end,
};

void (*g_bomber_pl_slow_down_steps[])(Task *, BomberGame *) = {
    bomber_pl_slow_down_init,
    bomber_pl_slow_down_step,
    bomber_pl_slow_down_wait,
};

void (*g_bomber_pl_respawn_steps[])(Task *, BomberGame *) = {
    bomber_pl_respawn_init,
    bomber_pl_respawn_land,
    bomber_pl_respawn_wait,
    bomber_pl_respawn_end,
};

void (*g_bomber_pl_goal_steps[])(Task *, BomberGame *) = {
    bomber_pl_goal_init,
    bomber_pl_goal_run,
    bomber_pl_goal_steer,
    bomber_pl_goal_squat,
    bomber_pl_goal_rise,
    bomber_pl_goal_fall,
    bomber_pl_goal_coast,
};

void (*g_bomber_pl_goal_end_steps[])(Task *, BomberGame *) = {
    bomber_pl_goal_check,
    bomber_pl_goal_count,
    bomber_pl_goal_done,
};
// clang-format on

void bomber_pl_init(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    ObjSolid *node;
    Task *legs;
    Task *torso;
    Task *head;
    unsigned char i;

    BOMBER_WORK(task)->flags = 0;
    BOMBER_WORK(task)->step = 0;
    BOMBER_WORK(task)->state = BOMBER_PL_STATE_READY;
    BOMBER_PL_WORK(task)->torso_state = BOMBER_PL_PIPE_IDLE;
    BOMBER_PL_WORK(task)->safe_timer = 0;
    BOMBER_PL_WORK(task)->legs_anim = -1;
    BOMBER_PL_WORK(task)->legs_shown = -1;
    BOMBER_PL_WORK(task)->torso_anim = -1;
    BOMBER_PL_WORK(task)->torso_shown = -1;
    node = (ObjSolid *)obj_alloc_back(task, 2, 0x16);

    do {
        node->hidden = 1;
        node = (ObjSolid *)node->header.next;
    } while (node != NULL);

    BOMBER_PL_WORK(task)->spray = NULL;
    BOMBER_PL_WORK(task)->spray_x = 0.0f;
    BOMBER_PL_WORK(task)->BOMBER_PL_SPRAY_Z = 0.0f;

    legs = tsk_create_model_last(bomber_pl_legs_main, 0, g_bomber_dl_lit, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                                 0.1f, 0.1f, 0.1f, FILE_IMPACT, 0);
    BOMBER_WORK(legs)->game = game;
    BOMBER_PL_WORK(legs)->pl = task;
    BOMBER_PL_WORK(legs)->BOMBER_PL_ANIM = -1;

    torso = tsk_create_model_last(bomber_pl_torso_main, 0, g_bomber_dl_lit, 0.0f, 0.0f, 0.0f, 0, 0,
                                  0, 0.1f, 0.1f, 0.1f, FILE_IMPACT, 0);
    BOMBER_WORK(torso)->game = game;
    BOMBER_PL_WORK(torso)->pl = task;
    BOMBER_PL_WORK(torso)->legs = legs;
    BOMBER_PL_WORK(torso)->BOMBER_PL_ANIM = -1;

    head = tsk_create_model_last(bomber_pl_head_main, 0, g_bomber_dl_lit, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                                 0.1f, 0.1f, 0.1f, FILE_IMPACT, 0);
    BOMBER_WORK(head)->game = game;
    BOMBER_PL_WORK(head)->pl = task;
    BOMBER_PL_WORK(head)->BOMBER_PL_ANIM = -1;
    BOMBER_HEAD_WORK(head)->turn = 0;
    BOMBER_HEAD_WORK(head)->turn_step = 0;
    BOMBER_HEAD_WORK(head)->button_index = 0;
    BOMBER_HEAD_WORK(head)->held = 0;
    BOMBER_PL_WORK(head)->torso = torso;
    i = 32;

    do {
        i--;
        BOMBER_HEAD_WORK(head)->buttons[i >> 2][i & 3] = 0;
    } while (i != 0);

    BOMBER_PL_WORK(task)->legs = legs;
    BOMBER_PL_WORK(task)->torso = torso;
    BOMBER_PL_WORK(task)->head = head;
    tsk_chg_run(bomber_pl_main);
}

void bomber_pl_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    float ground;
    unsigned char state;
    short timer = BOMBER_PL_WORK(task)->safe_timer;

    BOMBER_WORK(task)->last.x = BOMBER_WORK(task)->x;
    BOMBER_WORK(task)->last.y = BOMBER_WORK(task)->y;
    BOMBER_WORK(task)->last.z = BOMBER_WORK(task)->z;

    if (timer != 0) {
        timer--;
        BOMBER_PL_WORK(task)->safe_timer = timer;
    }

    game->flags &= ~BOMBER_GAME_PL_SAFE;
    game->flags |= (timer > 0) << 7;

    state = BOMBER_WORK(task)->state;
    if (g_bomber_pl_state_checks[state] != NULL) {
        state = g_bomber_pl_state_checks[state](task, game);
    }

    g_bomber_pl_states[state](task, game);
    BOMBER_PL_WORK(task)->legs_time = BOMBER_PL_WORK(task)->legs_frame / 1000.0f;

    state = BOMBER_PL_WORK(task)->torso_state;
    if (g_bomber_pl_pipe_checks[state] != NULL) {
        state = g_bomber_pl_pipe_checks[state](task, game);
    }

    g_bomber_pl_pipe_states[state](task, game);
    BOMBER_PL_WORK(task)->torso_time = BOMBER_PL_WORK(task)->torso_frame / 1000.0f;

    if (game->flags & BOMBER_GAME_PL_HITS) {
        bomber_hit_pl(game, task);
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_KEEP_ON_GROUND) {
        ground = bomber_util_get_ground_y(BOMBER_WORK(task)->z, 20.0f);
        BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_OVER_HOLE;
        if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
            if (!(game->flags & BOMBER_GAME_PL_SAFE) && ground < 0.0f) {
                BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_OVER_HOLE;
                ground = 0.0f;
            }

            BOMBER_WORK(task)->y = ground;
        } else if (!(game->flags & BOMBER_GAME_PL_SAFE) && ground < 0.0f) {
            if (BOMBER_WORK(task)->y < 0.0f) {
                BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_OVER_HOLE;
            }
        } else if (BOMBER_WORK(task)->y <= ground) {
            if (BOMBER_PL_WORK(task)->rise < 0) {
                BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_ON_GROUND;
            }

            BOMBER_WORK(task)->y = ground;
        }
    }

    BOMBER_PL_WORK(task)->legs_shown = BOMBER_PL_WORK(task)->legs_anim;
    BOMBER_PL_WORK(task)->torso_shown = BOMBER_PL_WORK(task)->torso_anim;

    timer--;
    if (!(BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_SHOWN) || !(timer & 1)) {
        BOMBER_PL_WORK(task)->legs_shown = -1;
        BOMBER_PL_WORK(task)->torso_shown = -1;
    }
}

void bomber_pl_run(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;

    g_bomber_pl_run_steps[state](task, game);
    bomber_util_steer(task, game);
    bomber_util_splash(task, game);
}

void bomber_pl_run_init(Task *task, BomberGame *game)
{
    BOMBER_WORK(task)->step = 1;
    BOMBER_PL_WORK(task)->legs_anim = 0;
    BOMBER_PL_WORK(task)->legs_frame = 10000;
}

void bomber_pl_run_step(Task *task, BomberGame *game)
{
    unsigned char controller = game->controller;
    double speed;
    short stick = bomber_util_stick_to_step(g_sys->controller[controller].stick_raw_y, 6, 0x3F, 8);
    int passed;
    int value = BOMBER_PL_WORK(task)->legs_frame;
    unsigned char crossing = value < 0x32C8;
    int mark = 0x32C8;

    if (!crossing) {
        mark = 0x6978;
        crossing = value < 0x6978;
    }

    speed = stick * 50.0 + 1000.0;
    value += (int)speed;
    passed = value >= mark;
    crossing &= passed;

    if (crossing) {
        if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
            SdSet((mark != 0x32C8) + 0x29C);
        }
    }

    while (value >= 0x7148) {
        value -= 0x7148;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

int bomber_pl_run_next(Task *task, BomberGame *game)
{
    unsigned char controller;

    if (game->flags & BOMBER_GAME_GOAL_REACHED) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_GOAL;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_GOAL;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_BURST) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_BURST;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_BURST;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_TRIP) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_TRIP;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_TRIP;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_OVER_HOLE) {
        BOMBER_WORK(task)->sub_step = BOMBER_WORK(task)->state;
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_FALL;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_FALL;
    }

    controller = game->controller;
    if (g_sys->controller[controller].btn_pressed & A_BUTTON) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_JUMP;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_JUMP;
    }

    return BOMBER_PL_STATE_RUN;
}

void bomber_pl_jump(Task *task, BomberGame *game)
{
    unsigned char state;

    bomber_util_steer(task, game);
    state = BOMBER_WORK(task)->step;
    g_bomber_pl_jump_steps[state](task, game);
    bomber_util_set_pl_pitch(task, game);
    bomber_util_splash(task, game);
}

void bomber_pl_jump_init(Task *task, BomberGame *game)
{
    BOMBER_WORK(task)->step = 1;
    BOMBER_PL_WORK(task)->legs_anim = 1;
    BOMBER_PL_WORK(task)->legs_frame = 0;
    BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_JUMP_AGAIN;
    game->pl_pitch = 0;
}

void bomber_pl_jump_squat(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;

    if (value >= 9000) {
        BOMBER_WORK(task)->step = 2;
        BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_ON_GROUND;
        BOMBER_PL_WORK(task)->rise = 36000;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_jump_rise(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;
    int height;
    int rise;

    if (value <= 14000.0) {
        value += 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }

    height = BOMBER_WORK(task)->y * 1000.0f;
    rise = BOMBER_PL_WORK(task)->rise;
    height += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;

    if (rise <= 0) {
        BOMBER_WORK(task)->step = 3;
    }
}

void bomber_pl_jump_land(Task *task, BomberGame *game)
{
    int height;
    int rise;
    int value;

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
        BOMBER_WORK(task)->step = 4;
        BOMBER_PL_WORK(task)->legs_frame += 1000.0;
        game->shake_size = 2.4f;
        game->shake_count = 4;
        game->shake_length = 20;
        game->shake_timer = 20;

        SdSet(0x14B);
        return;
    }

    height = BOMBER_WORK(task)->y * 1000.0f;
    rise = BOMBER_PL_WORK(task)->rise;
    value = BOMBER_PL_WORK(task)->legs_frame;
    height += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;

    if (value <= 17000.0) {
        value += 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }
}

void bomber_pl_jump_end(Task *task, BomberGame *game)
{
    unsigned char controller = game->controller;
    int value;

    if (g_sys->controller[controller].btn_pressed & A_BUTTON) {
        BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_JUMP_AGAIN;
    }

    value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;
    if (value >= 25000) {
        value = 0;

        if (game->flags & BOMBER_GAME_GOAL_REACHED) {
            BOMBER_WORK(task)->state = BOMBER_PL_STATE_GOAL;
            BOMBER_WORK(task)->step = 0;
        } else {
            if (!(BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_JUMP_AGAIN)) {
                BOMBER_WORK(task)->state = BOMBER_PL_STATE_RUN;
            }

            BOMBER_WORK(task)->step = 0;
        }
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

int bomber_pl_jump_next(Task *task, BomberGame *game)
{
    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_BURST) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_BURST;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_BURST;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_TRIP) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_TRIP;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_TRIP;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_OVER_HOLE) {
        BOMBER_WORK(task)->sub_step = BOMBER_WORK(task)->state;
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_FALL;
        BOMBER_WORK(task)->step = 0;
        return BOMBER_PL_STATE_FALL;
    }

    return BOMBER_PL_STATE_JUMP;
}

void bomber_pl_trip(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;
    unsigned char i;
    ObjSolid *model;
    unsigned int *id;
    Task *effect;
    ObjSolid node;

    g_bomber_pl_trip_steps[state](task, game);

    if (g_sys->stage_nai_no == BOMBER_ROOM_WATER && --state < 2) {
        float ground;
        Task *part;
        double scale = 10.0;

        ground = game->water_y;
        effect = bomber_spray_hold(task, BOMBER_PL_WORK(task)->spray, 0);
        BOMBER_PL_WORK(task)->spray = effect;
        part = BOMBER_PL_WORK(task)->legs;
        model = (ObjSolid *)part->obj_head;
        id = &g_bomber_pl_joints[16];
        i = 16;

        do {
            float last_y;
            float x;
            float y;
            float z;

            id--;
            i--;
            last_y = game->joint_y[i];
            anime_locate_joint(&node, model, *id);
            x = node.tx * scale;
            y = node.ty * scale;
            z = node.tz * scale;

            game->joint_x[i] = x;
            game->joint_y[i] = y;
            game->joint_z[i] = z;

            if (ground < last_y && y <= ground) {
                bomber_spray_add(effect, 60.0f, 1.0f, 0xEF, 0xFF, 0xFF, 0, 10, 80, 0x93, 0x20, x,
                                 ground, z, 0.0f, 0.0f, 0.0f);
            }
        } while (i != 0);
    }
}

void bomber_pl_trip_init(Task *task, BomberGame *game)
{
    unsigned char i;
    unsigned char count;
    ObjSolid *model;
    unsigned int *id;
    Task *part;
    ObjSolid node;
    double scale;

    BOMBER_WORK(task)->step = 1;
    BOMBER_WORK(task)->sub_step = 0;
    game->flags &= ~(BOMBER_GAME_CAN_ATK | BOMBER_GAME_PIPE_SWING);

    BOMBER_PL_WORK(task)->legs_anim = 2;
    BOMBER_PL_WORK(task)->legs_frame = 0;
    BOMBER_PL_WORK(task)->far_z = BOMBER_WORK(task)->z * 1000.0f;
    BOMBER_PL_WORK(task)->speed = game->speed - (game->speed >> 3);
    BOMBER_PL_WORK(task)->spin = 0;

    switch (g_sys->stage_nai_no) {
        case BOMBER_ROOM_HILLS:
            if (!(BOMBER_WORK(task)->game->se_flags & BOMBER_SE_FALL)) {
                SdSet(0x2A0);
                BOMBER_WORK(task)->game->se_flags |= BOMBER_SE_FALL;
            }
            break;

        case BOMBER_ROOM_WATER:
            scale = 10.0;
            id = &g_bomber_pl_joints[16];
            i = 16;
            count = 1;
            part = BOMBER_PL_WORK(task)->head;
            model = (ObjSolid *)part->obj_head;

            do {
                do {
                    id--;
                    i--;
                    anime_locate_joint(&node, model, *id);
                    game->joint_x[i] = node.tx * scale;
                    game->joint_y[i] = node.ty * scale;
                    game->joint_z[i] = node.tz * scale;
                } while (--count != 0);

                if (i >= 8) {
                    part = BOMBER_PL_WORK(task)->torso;
                    count = 8;
                    model = (ObjSolid *)part->obj_head;
                } else {
                    part = BOMBER_PL_WORK(task)->legs;
                    count = 7;
                    model = (ObjSolid *)part->obj_head;
                }
            } while (i);
            break;
    }
}

void bomber_pl_trip_air(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->sub_step;
    unsigned short angle;
    int z;
    Vec3f dir;
    Task *legs;
    Task *legs_task;
    ObjSolid *model;

    BOMBER_PL_WORK(task)->far_y = BOMBER_WORK(task)->y * 1000.0f;
    g_bomber_pl_trip_air_steps[state](task, game);

    if (state && state <= 2) {
        z = BOMBER_PL_WORK(task)->speed + BOMBER_PL_WORK(task)->far_z;
        BOMBER_PL_WORK(task)->far_z = z;
        BOMBER_WORK(task)->z = z / 1000.0f;
    }

    if (state < 2) {
        legs = BOMBER_PL_WORK(task)->legs;
        legs_task = legs;
        model = (ObjSolid *)legs_task->obj_head;
        angle = BOMBER_PL_WORK(task)->spin + 10;
        BOMBER_PL_WORK(task)->spin = angle;

        dir.x = 0.0f;
        dir.y = 210.0f;
        dir.z = 0.0f;
        solid_atari_rotate(angle, 0, 0, &dir.x, &dir.y, &dir.z);
        math_normalize(&dir);
        math_tilt_rotation(&model->rx, &dir, 0, 0, 0);
    }
}

void bomber_pl_trip_lift(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;

    if (value >= 4000) {
        BOMBER_WORK(task)->sub_step = 1;
        BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_ON_GROUND;
        BOMBER_PL_WORK(task)->rise = 24000;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_trip_rise(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;
    int height;
    int rise;

    if (value >= 13000) {
        BOMBER_WORK(task)->sub_step = 2;
    }

    height = BOMBER_PL_WORK(task)->far_y;
    rise = BOMBER_PL_WORK(task)->rise;
    height += rise;
    rise -= 4000;

    BOMBER_PL_WORK(task)->legs_frame = value;
    BOMBER_PL_WORK(task)->far_y = height;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;
}

void bomber_pl_trip_land(Task *task, BomberGame *game)
{
    unsigned int turn;
    int height;
    int rise;

    if (BOMBER_WORK(task)->flags & (BOMBER_PL_FLAG_ON_GROUND | BOMBER_PL_FLAG_OVER_HOLE)) {
        BOMBER_WORK(task)->sub_step = 3;

        if (BOMBER_WORK(task)->y < 0.0f) {
            BOMBER_WORK(task)->y = 0.0f;
        }

        turn = BOMBER_PL_WORK(task)->spin;
        BOMBER_PL_WORK(task)->spin = turn << 22;
        turn = -((bomber_util_get_slope_angle(BOMBER_WORK(task)->z, BOMBER_WORK(task)->z + 210.0)
                  - 0x4000)
                 << 16)
             - BOMBER_PL_WORK(task)->spin;
        BOMBER_PL_WORK(task)->spin_step = turn / 4;
        bomber_pl_trip_spin(task, game);
    } else {
        height = BOMBER_PL_WORK(task)->far_y;
        rise = BOMBER_PL_WORK(task)->rise;
        height += rise;
        rise -= 4000;
        BOMBER_PL_WORK(task)->far_y = height;
        BOMBER_PL_WORK(task)->rise = rise;
        BOMBER_WORK(task)->y = height / 1000.0f;
    }
}

void bomber_pl_trip_spin(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;
    unsigned short angle;
    Vec3f dir;
    Task *part;
    ObjSolid *model;

    unsigned int turn;

    BOMBER_PL_WORK(task)->legs_frame = value;
    part = BOMBER_PL_WORK(task)->legs;
    model = (ObjSolid *)part->obj_head;
    turn = BOMBER_PL_WORK(task)->spin;
    turn += BOMBER_PL_WORK(task)->spin_step;
    BOMBER_PL_WORK(task)->spin = turn;
    turn >>= 22;
    angle = turn;

    dir.x = 0.0f;
    dir.y = 210.0f;
    dir.z = 0.0f;
    solid_atari_rotate(angle, 0, 0, &dir.x, &dir.y, &dir.z);

    if (value >= 17000) {
        BOMBER_WORK(task)->step = 2;
        BOMBER_WORK(task)->sub_step = 0;
        BOMBER_PL_WORK(task)->far_y += dir.y * 1000.0f;
        BOMBER_PL_WORK(task)->far_z += dir.z * 1000.0f;
        BOMBER_PL_WORK(task)->rise = 20000;

        turn = 0xA0000000 - BOMBER_PL_WORK(task)->spin;
        BOMBER_PL_WORK(task)->spin_step = turn / 11;
        BOMBER_WORK(task)->flags &= ~(BOMBER_PL_FLAG_ON_GROUND | BOMBER_PL_FLAG_KEEP_ON_GROUND);

        game->shake_size = 2.8f;
        game->shake_count = 4;
        game->shake_length = 16;
        game->shake_timer = 16;
        SdSet(0x245);
    }

    math_normalize(&dir);
    math_tilt_rotation(&model->rx, &dir, 0, 0, 0);
}

void bomber_pl_crash(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->sub_step;

    unsigned int spin;
    int place;
    int height;
    int rise;
    Task *legs;
    float z;
    float x;
    float y;
    Vec3f dir;
    unsigned short rot[3];
    float ground;

    int delta;

    int value;

    int turn;

    float pos;
    unsigned int *id;
    ObjSolid node;

    ObjSolid *model;
    unsigned char spark;
    unsigned char run;
    Task *puffs;
    Task *cpuffs;

    g_bomber_pl_crash_steps[state](task, game);
    state = BOMBER_WORK(task)->sub_step;
    place = BOMBER_PL_WORK(task)->far_z;

    if (state < 2) {
        height = BOMBER_PL_WORK(task)->far_y;
        rise = BOMBER_PL_WORK(task)->rise;
        height += rise;
        rise -= 4000;
        place += BOMBER_PL_WORK(task)->speed;

        BOMBER_PL_WORK(task)->far_z = place;
        BOMBER_PL_WORK(task)->far_y = height;
        BOMBER_PL_WORK(task)->rise = rise;
    }

    spin = BOMBER_PL_WORK(task)->spin;

    if (state != 1) {
        spin += BOMBER_PL_WORK(task)->spin_step;
        BOMBER_PL_WORK(task)->spin = spin;
    }

    legs = BOMBER_PL_WORK(task)->legs;
    model = (ObjSolid *)legs->obj_head;
    dir.x = 0.0f;
    dir.y = 210.0f;
    dir.z = 0.0f;

    spin >>= 22;
    solid_atari_rotate(spin, 0, 0, &dir.x, &dir.y, &dir.z);
    z = place / 1000.0f;
    ground = bomber_util_get_ground_y(z, 0.0f);
    z -= dir.z;
    BOMBER_WORK(task)->z = z;

    if (ground < 0.0f) {
        ground = 0.0f;
    }

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
        y = ground;
    } else {
        y = BOMBER_PL_WORK(task)->far_y / 1000.0f;
        if (y <= ground) {
            if (BOMBER_PL_WORK(task)->rise < 0) {
                BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_ON_GROUND;
            }

            y = ground;
        }
    }

    BOMBER_PL_WORK(task)->far_y = y * 1000.0f;
    y -= dir.y;
    BOMBER_WORK(task)->y = y;
    math_normalize(&dir);
    math_tilt_rotation(&model->rx, &dir, 0, 0, 0);

    if (BOMBER_WORK(task)->step == 2) {
        return;
    }

    game->flags &= ~BOMBER_GAME_PL_HITS;
    x = BOMBER_WORK(task)->x;
    BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_SHOWN;

    model->tx = x * 0.1;
    model->ty = y * 0.1;
    model->tz = z * 0.1;

    id = g_bomber_pl_joints;
    spark = 0xFF;
    turn = 16;
    puffs = bomber_spark_attach(legs, NULL, 0);
    cpuffs = bomber_smoke_attach(legs, NULL, 0);

    do {
        anime_locate_joint(&node, model, *id);
        x = node.tx * 10.0;
        y = node.ty * 10.0;
        z = node.tz * 10.0;
        value = okutani_rand(0x80) & 1;

        run--;
        if (value != spark || run == 0) {
            if (value == spark) {
                value ^= 1;
            }

            spark = value;
            run = 2 - spark;
        }

        if (spark) {
            y += 30.0;
            bomber_smoke_add(cpuffs, 80.0f, 1, 0x40, 0x20, 0x18, 0xC0, x, y, z, 0.0f, 0.0f, 0.0f);
        } else {
            y += 20.0;
            bomber_spark_add(puffs, 40.0f, 1, 0xC0, x, y, z, 0.0f, 0.0f, 0.0f);
        }

        turn--;
        id++;
    } while (turn != 0);

    obj_alloc_free_all(task);
    anime_spawn_parts(task, model);
    model = (ObjSolid *)task->obj_head;

    do {
        ground = bomber_util_get_ground_y_scaled(model->tz, 0.0f);
        if (ground >= 0.0f && model->ty <= ground) {
            model->ty = ground;
        }

        pos = model->tz * 10.0;
        delta = z - pos;
        value = delta;

        if (delta > 200) {
            value = 200;
        }

        rot[0] = -((value * 20 / 200 * 240 + 240) / 20);
        rot[0] -= okutani_rand(6) * 1440 / 20;
        pos = model->tx * 10.0;
        delta = pos - x;
        value = delta;

        if (delta < -96) {
            value = -96;
        }
        if (value > 96) {
            value = 96;
        }

        value += 3;
        turn = value * 16 / 96;
        rot[1] = turn * 192 / 16;

        if (turn != 0) {
            delta = okutani_rand(ABS(turn)) * ((turn >= 2) * 2 - 1) * 192 / 16;
            rot[1] += delta;
        }

        rot[2] = 0;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = BOMBER_PL_WORK(task)->speed / 1000.0f;
        dir.z *= 0.1;
        solid_atari_rotate(rot[0], rot[1], 0, &dir.x, &dir.y, &dir.z);

        BOMBER_PIECE_SOLID_WORK(model)->vel_x = dir.x;
        BOMBER_PIECE_SOLID_WORK(model)->vel_y = dir.y;
        BOMBER_PIECE_SOLID_WORK(model)->vel_z = dir.z;

        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.6f;
        solid_atari_rotate(rot[0], rot[1], rot[2], &dir.x, &dir.y, &dir.z);

        BOMBER_PIECE_SOLID_WORK(model)->vel_y += dir.y;
        BOMBER_PIECE_SOLID_WORK(model)->spin_x = 0;
        BOMBER_PIECE_SOLID_WORK(model)->spin_y = 0;

        if (!(model->rx & model->ry & model->rz & 0x8000)) {
            delta = okutani_rand(8) - 4;
            if (delta >= 0) {
                delta++;
            }

            BOMBER_PIECE_SOLID_WORK(model)->spin_x = delta * 32;
            delta = okutani_rand(8) - 4;
            if (delta >= 0) {
                delta++;
            }

            BOMBER_PIECE_SOLID_WORK(model)->spin_y = delta * 32;
        }

        model = (ObjSolid *)model->header.next;
    } while (model != NULL);

    SdSet(0x14C);
    SdSet(0x140);
}

void bomber_pl_crash_spin(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;

    if (value >= 28000) {
        BOMBER_WORK(task)->sub_step = 1;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_crash_hit(Task *task, BomberGame *game)
{
    unsigned int diff;

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
        BOMBER_WORK(task)->sub_step = 2;
        BOMBER_PL_WORK(task)->legs_frame += 1000.0;
        diff = -((bomber_util_get_slope_angle(BOMBER_WORK(task)->z, BOMBER_WORK(task)->z + 210.0)
                  + 0x4000)
                 << 16)
             - BOMBER_PL_WORK(task)->spin;
        BOMBER_PL_WORK(task)->spin_step = diff / 2;
    }
}

void bomber_pl_crash_stop(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;

    if (value >= 30000) {
        BOMBER_WORK(task)->step = 3;
        value = 30000;
        game->shake_size = 2.1f;
        game->shake_count = 3;
        game->shake_length = 12;
        game->shake_timer = 12;
        SdSet(0x245);
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_debris(Task *task, BomberGame *game)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float ground;
    float y;
    float z;
    float last_y;
    float vel_y;
    unsigned short spin_x;

    do {
        model->tx += BOMBER_PIECE_SOLID_WORK(model)->vel_x;
        z = BOMBER_PIECE_SOLID_WORK(model)->vel_z + model->tz;
        model->tz = z;
        y = model->ty;
        last_y = y;
        y += BOMBER_PIECE_SOLID_WORK(model)->vel_y;
        vel_y = BOMBER_PIECE_SOLID_WORK(model)->vel_y + -0.4;

        ground = bomber_util_get_ground_y_scaled(z, 0.0f);
        if (ground >= 0.0f && y <= ground && last_y >= 0.0f) {
            y = ground;

            if (vel_y < 0.0f) {
                vel_y = -vel_y;
            }
        }

        model->ty = y;
        BOMBER_PIECE_SOLID_WORK(model)->vel_y = vel_y;

        spin_x = BOMBER_PIECE_SOLID_WORK(model)->spin_x;
        if (spin_x != 0 || BOMBER_PIECE_SOLID_WORK(model)->spin_y != 0) {
            model->rx = (spin_x + model->rx) & 0x3FF;
            model->ry = (BOMBER_PIECE_SOLID_WORK(model)->spin_y + model->ry) & 0x3FF;
        }

        model = (ObjSolid *)model->header.next;
    } while (model != NULL);

    if (bomber_util_is_out(task)) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_SLOW_DOWN;
        BOMBER_WORK(task)->step = 0;
        model = (ObjSolid *)task->obj_head;

        do {
            model->hidden = 1;
            model = (ObjSolid *)model->header.next;
        } while (model != NULL);
    }
}

void bomber_pl_burst(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;

    g_bomber_pl_burst_steps[state](task, game);
}

void bomber_pl_burst_init(Task *task, BomberGame *game)
{
    float x;
    float y;
    float dir[3];
    unsigned short rot[3];
    float z;
    float pos;

    int delta;

    int value;

    int turn;
    Task *part;
    unsigned int *id;
    Task *legs;
    Task *torso;
    Task *head;
    ObjSolid node;

    ObjSolid *model;
    unsigned char round;
    unsigned char spark;
    unsigned char run;
    unsigned char last;
    Task *puffs;
    Task *cpuffs;

    BOMBER_WORK(task)->step = 1;
    BOMBER_PL_WORK(task)->timer = 15;
    game->flags &= ~(BOMBER_GAME_PL_HITS | BOMBER_GAME_CAN_ATK | BOMBER_GAME_PIPE_SWING);
    BOMBER_WORK(task)->flags &= ~(BOMBER_PL_FLAG_KEEP_ON_GROUND | BOMBER_PL_FLAG_SHOWN);
    obj_alloc_free_all(task);
    part = BOMBER_PL_WORK(task)->legs;
    legs = part;
    anime_spawn_parts(task, (ObjSolid *)part->obj_head);
    part = BOMBER_PL_WORK(task)->torso;
    torso = part;
    anime_spawn_parts(task, (ObjSolid *)part->obj_head);
    part = BOMBER_PL_WORK(task)->head;
    head = part;

    model = (ObjSolid *)obj_alloc_back(task, 2, 1);
    *model = *(ObjSolid *)part->obj_head;
    model->hidden = 0;
    model = (ObjSolid *)task->obj_head;

    x = BOMBER_WORK(task)->x;
    y = BOMBER_WORK(task)->y;

    do {
        pos = model->ty * 10.0;
        delta = pos - y;
        value = delta;

        if (delta > 200) {
            value = 200;
        }

        value += 5;
        rot[0] = -((value * 20 / 200 * 240 + 240) / 20);
        rot[0] -= okutani_rand(6) * 1440 / 20;
        pos = model->tx * 10.0;
        delta = pos - x;
        value = delta;

        if (delta < -96) {
            value = -96;
        }
        if (value > 96) {
            value = 96;
        }

        value += 3;
        turn = value * 16 / 96;
        rot[1] = turn * 192 / 16;

        if (turn != 0) {
            delta = okutani_rand(ABS(turn)) * ((turn >= 2) * 2 - 1) * 192 / 16;
            rot[1] += delta;
        }

        rot[2] = 0;
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 1.5f;
        solid_atari_rotate(rot[0], rot[1], rot[2], &dir[0], &dir[1], &dir[2]);

        BOMBER_PIECE_SOLID_WORK(model)->vel_x = dir[0];
        BOMBER_PIECE_SOLID_WORK(model)->vel_y = dir[1];
        BOMBER_PIECE_SOLID_WORK(model)->vel_z = dir[2];
        BOMBER_PIECE_SOLID_WORK(model)->spin_x = 0;
        BOMBER_PIECE_SOLID_WORK(model)->spin_y = 0;

        if (!(model->rx & model->ry & model->rz & 0x8000)) {
            delta = okutani_rand(8) - 4;
            if (delta >= 0) {
                delta++;
            }

            BOMBER_PIECE_SOLID_WORK(model)->spin_x = delta * 32;
            delta = okutani_rand(8) - 4;
            if (delta >= 0) {
                delta++;
            }

            BOMBER_PIECE_SOLID_WORK(model)->spin_y = delta * 32;
        }

        model = (ObjSolid *)model->header.next;
    } while (model != NULL);

    round = 3;
    spark = 0xFF;
    id = g_bomber_pl_joints;
    turn = 7;
    part = legs;
    puffs = bomber_spark_attach(legs, NULL, 0);
    cpuffs = bomber_smoke_attach(legs, NULL, 0);

    do {
        model = (ObjSolid *)part->obj_head;

        do {
            anime_locate_joint(&node, model, *id);
            last = spark;
            x = node.tx * 10.0;
            y = node.ty * 10.0;
            z = node.tz * 10.0;
            value = okutani_rand(0x80) & 1;

            run--;
            if (value != last || run == 0) {
                if (value == last) {
                    value ^= 1;
                }

                spark = value;
                run = 2 - spark;
            }

            if (spark) {
                bomber_smoke_add(cpuffs, 80.0f, 1, 0x40, 0x20, 0x18, 0xC0, x, y, z, 0.0f, 0.0f,
                                 0.0f);
            } else {
                bomber_spark_add(puffs, 40.0f, 1, 0xC0, x, y, z, 0.0f, 0.0f, 0.0f);
                bomber_spark_create(part, 0, 40.0f, 1, 0x80, x, y, z, 0.0f, 0.0f, 0.0f);
            }

            turn--;
            id++;
        } while (turn != 0);

        if (round == 3) {
            turn = 8;
            part = torso;
        } else {
            turn = 1;
            part = head;
        }
    } while (--round);

    SdSet(0x14C);
}

void bomber_pl_burst_wait(Task *task, BomberGame *game)
{
    short count = BOMBER_PL_WORK(task)->timer - 1;

    if (count == 0) {
        BOMBER_WORK(task)->step = 2;
        count = 5;
        SdSet(0x140);
    }

    BOMBER_PL_WORK(task)->timer = count;
    bomber_pl_burst_fly(task, game);
}

void bomber_pl_burst_fly(Task *task, BomberGame *game)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float ground;
    float y;
    float z;
    float last_y;
    float vel_y;
    unsigned short spin_x;

    do {
        model->tx += BOMBER_PIECE_SOLID_WORK(model)->vel_x;
        z = BOMBER_PIECE_SOLID_WORK(model)->vel_z + model->tz;
        model->tz = z;
        y = model->ty;
        last_y = y;
        y += BOMBER_PIECE_SOLID_WORK(model)->vel_y;
        vel_y = BOMBER_PIECE_SOLID_WORK(model)->vel_y + -0.4;

        ground = bomber_util_get_ground_y_scaled(z, 0.0f);
        if (ground >= 0.0f && y <= ground && last_y >= 0.0f) {
            y = ground;

            if (vel_y < 0.0f) {
                vel_y = -vel_y;
            }
        }

        model->ty = y;
        BOMBER_PIECE_SOLID_WORK(model)->vel_y = vel_y;

        spin_x = BOMBER_PIECE_SOLID_WORK(model)->spin_x;
        if (spin_x != 0 || BOMBER_PIECE_SOLID_WORK(model)->spin_y != 0) {
            model->rx = (spin_x + model->rx) & 0x3FF;
            model->ry = (BOMBER_PIECE_SOLID_WORK(model)->spin_y + model->ry) & 0x3FF;
        }

        model = (ObjSolid *)model->header.next;
    } while (model != NULL);

    BOMBER_PL_WORK(task)->timer--;

    if (BOMBER_PL_WORK(task)->timer == 0) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_SLOW_DOWN;
        BOMBER_WORK(task)->step = 0;
        model = (ObjSolid *)task->obj_head;

        do {
            model->hidden = 1;
            model = (ObjSolid *)model->header.next;
        } while (model != NULL);
    }
}

void bomber_pl_fall(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;
    float z;
    float tile;
    int value;
    int rise;

    g_bomber_pl_fall_steps[state](task, game);
    BOMBER_PL_WORK(task)->timer--;

    if (BOMBER_PL_WORK(task)->timer == 0) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_SLOW_DOWN;
        BOMBER_WORK(task)->step = 0;
        game->flags &= ~(BOMBER_GAME_PL_HITS | BOMBER_GAME_CAN_ATK | BOMBER_GAME_PIPE_SWING);
        SdSet(0x105);
        SdSet(0x14C);
        SdSet(0x140);
    }

    value = (int)(BOMBER_WORK(task)->z * 1000.0f);
    value += game->speed;

    z = value / 1000.0f;
    tile = (int)(z / 500.0f) * 500;
    if (z - tile >= 330.0) {
        z = tile + 329.0;
    }

    BOMBER_WORK(task)->z = z;
    value = (int)(BOMBER_WORK(task)->y * 1000.0f);
    rise = BOMBER_PL_WORK(task)->rise;
    value += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = value / 1000.0f;
}

void bomber_pl_fall_init(Task *task, BomberGame *game)
{
    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
        BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_ON_GROUND;
        BOMBER_PL_WORK(task)->rise = 0;
    }

    BOMBER_PL_WORK(task)->timer = 20;

    if (BOMBER_WORK(task)->sub_step == 0) {
        BOMBER_WORK(task)->step = 1;
        bomber_pl_fall_run(task, game);

        if (BOMBER_PL_WORK(task)->legs_anim) {
            BOMBER_PL_WORK(task)->legs_anim = 0;
            BOMBER_PL_WORK(task)->legs_frame = 10000;
        }
    } else if (BOMBER_PL_WORK(task)->legs_frame <= 15000) {
        BOMBER_WORK(task)->step = 2;
        bomber_pl_fall_anim_1(task, game);
    } else if (BOMBER_PL_WORK(task)->legs_frame <= 18000) {
        BOMBER_WORK(task)->step = 3;
        bomber_pl_fall_anim_2(task, game);
    } else {
        BOMBER_WORK(task)->step = 4;
        bomber_pl_fall_end(task, game);
    }
}

void bomber_pl_fall_run(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;

    value += 2000.0;

    while (value >= 29000) {
        value -= 29000;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_fall_anim_1(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;

    if (value <= 14000.0) {
        value = value + 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }
}

void bomber_pl_fall_anim_2(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;

    if (value <= 17000.0) {
        value = value + 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }
}

void bomber_pl_fall_end(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame + 1000.0;

    if (value >= 25000) {
        BOMBER_WORK(task)->step = 1;
        BOMBER_PL_WORK(task)->legs_anim = 0;
        value = 10000;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_slow_down(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;

    g_bomber_pl_slow_down_steps[state](task, game);
}

void bomber_pl_slow_down_init(Task *task, BomberGame *game)
{
    int step;
    int angle;

    BOMBER_WORK(task)->step = 1;
    BOMBER_PL_WORK(task)->timer = 20;
    step = game->speed - 24000.0;
    step /= 20;
    BOMBER_PL_WORK(task)->speed = step;
    game->speed -= step;

    game->slow_down_pitch = angle = game->pl_pitch << 20;
    if (angle < 0) {
        angle = -angle;
    }

    game->slow_down_pitch_step = (unsigned int)angle / 20;
}

void bomber_pl_slow_down_step(Task *task, BomberGame *game)
{
    unsigned int angle;
    short count;

    game->speed -= BOMBER_PL_WORK(task)->speed;
    angle = game->slow_down_pitch + game->slow_down_pitch_step;
    game->slow_down_pitch = angle;

    count = BOMBER_PL_WORK(task)->timer - 1;
    if (count == 0) {
        BOMBER_WORK(task)->step = 2;
        game->flags |= BOMBER_GAME_FIXED_SPEED;
        angle = 0;
        count = 10;
    }

    BOMBER_PL_WORK(task)->timer = count;
    game->pl_pitch = angle >> 20;
}

void bomber_pl_slow_down_wait(Task *task, BomberGame *game)
{
    BOMBER_PL_WORK(task)->timer--;

    if (BOMBER_PL_WORK(task)->timer == 0) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_RESPAWN;
        BOMBER_WORK(task)->step = 0;
        BOMBER_PL_WORK(task)->safe_timer = 0x40;
    }
}

void bomber_pl_respawn(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;
    int z;

    g_bomber_pl_respawn_steps[state](task, game);
    z = game->distance + 24000.0 + -3180000.0;
    z -= BOMBER_PL_WORK(task)->far_z;
    BOMBER_WORK(task)->z = z / 1000.0f;

    if (BOMBER_PL_WORK(task)->speed != 0) {
        BOMBER_PL_WORK(task)->far_z -= BOMBER_PL_WORK(task)->speed;
        BOMBER_PL_WORK(task)->speed -= 6000.0;
    }

    bomber_util_splash(task, game);
}

void bomber_pl_respawn_init(Task *task, BomberGame *game)
{
    signed char flags;
    int distance;
    Task *legs;
    ObjSolid *model;
    float y;

    BOMBER_WORK(task)->step = 1;
    game->flags |= BOMBER_GAME_FIXED_SPEED;
    flags = BOMBER_WORK(task)->flags;
    flags |= BOMBER_PL_FLAG_KEEP_ON_GROUND | BOMBER_PL_FLAG_SHOWN;

    BOMBER_WORK(task)->flags =
        flags & ~(BOMBER_PL_FLAG_ON_GROUND | BOMBER_PL_FLAG_BURST | BOMBER_PL_FLAG_TRIP);
    BOMBER_PL_WORK(task)->legs_anim = 1;
    BOMBER_PL_WORK(task)->legs_frame = 15000;
    BOMBER_WORK(task)->x = 200.0f;
    BOMBER_WORK(task)->last.x = 200.0f;

    distance = game->distance - 3180000;
    y = bomber_util_get_ground_y(distance / 1000.0f, 20.0f) + 300.0f;
    BOMBER_WORK(task)->y = y;
    BOMBER_WORK(task)->last.y = y;
    BOMBER_PL_WORK(task)->rise = 0;
    BOMBER_PL_WORK(task)->far_z = 330000;
    BOMBER_PL_WORK(task)->speed = 60000;

    legs = BOMBER_PL_WORK(task)->legs;
    model = (ObjSolid *)legs->obj_head;
    model->rx = 0;
    model->ry = 0;
    model->rz = 0;
    game->flags |= BOMBER_GAME_PL_HITS;
}

void bomber_pl_respawn_land(Task *task, BomberGame *game)
{
    int height;
    int rise;
    int value;

    if (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_ON_GROUND) {
        BOMBER_WORK(task)->step = 2;
        BOMBER_PL_WORK(task)->timer = 4;
        game->shake_size = 4.8f;
        game->shake_count = 6;
        game->shake_length = 30;
        game->shake_timer = 30;

        SdSet(0x14B);
        return;
    }

    height = BOMBER_WORK(task)->y * 1000.0f;
    rise = BOMBER_PL_WORK(task)->rise;
    value = BOMBER_PL_WORK(task)->legs_frame;
    height += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;

    if (value <= 17000.0) {
        value += 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }
}

void bomber_pl_respawn_wait(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;

    if (value <= 20000.0) {
        value = value + 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    } else {
        BOMBER_PL_WORK(task)->timer--;

        if (BOMBER_PL_WORK(task)->timer == 0) {
            BOMBER_WORK(task)->step = 3;
        }
    }
}

void bomber_pl_respawn_end(Task *task, BomberGame *game)
{
    int value = BOMBER_PL_WORK(task)->legs_frame;

    value += 400.0;

    if (value >= 25000) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_RUN;
        BOMBER_WORK(task)->step = 0;
        game->flags |= BOMBER_GAME_CAN_ATK;
        BOMBER_PL_WORK(task)->torso_state = BOMBER_PL_PIPE_IDLE;
        game->flags &= ~BOMBER_GAME_FIXED_SPEED;
        value = 0;
        game->speed = bomber_util_get_scroll_speed(game, BOMBER_WORK(task)->z);
        BOMBER_PL_WORK(task)->speed = 0;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_goal(Task *task, BomberGame *game)
{
    unsigned char state = BOMBER_WORK(task)->step;

    g_bomber_pl_goal_steps[state](task, game);
    state = BOMBER_WORK(task)->sub_step;
    g_bomber_pl_goal_end_steps[state](task, game);
}

void bomber_pl_goal_init(Task *task, BomberGame *game)
{
    game->flags |= BOMBER_GAME_IN_GOAL;

    if (BOMBER_PL_WORK(task)->legs_anim) {
        BOMBER_PL_WORK(task)->legs_anim = 0;
        BOMBER_PL_WORK(task)->legs_frame = 10000;
    }

    BOMBER_PL_WORK(task)->safe_timer = 0;

    if (g_sys->stage_nai_no == BOMBER_ROOM_HANGAR) {
        BOMBER_WORK(task)->step = 2;
        BOMBER_WORK(task)->sub_step = 0;
        BOMBER_PL_WORK(task)->spin = 0;
        bomber_pl_goal_steer(task, game);
    } else {
        BOMBER_WORK(task)->step = 1;
        BOMBER_WORK(task)->sub_step = 1;
        SdSet(SD_FADE_OUT);
        BOMBER_PL_WORK(task)->timer = 60;
        bomber_pl_goal_run(task, game);
    }
}

void bomber_pl_goal_run(Task *task, BomberGame *game)
{
    short stick;
    double speed;
    int passed;
    int value;
    int limit;
    unsigned char below;

    bomber_util_steer_by_stick(task, game, 0, 0x45);
    bomber_util_splash(task, game);
    value = BOMBER_PL_WORK(task)->legs_frame;
    below = value < 0x32C8;
    limit = 0x32C8;

    if (!below) {
        limit = 0x6978;
        below = value < 0x6978;
    }

    stick = bomber_util_stick_to_step(0x45, 6, 0x3F, 8);
    speed = stick * 50.0 + 1000.0;
    value += (int)speed;
    passed = value >= limit;
    below &= passed;

    if (below) {
        if (g_sys->stage_nai_no == BOMBER_ROOM_WATER) {
            SdSet((limit != 0x32C8) + 0x29C);
        }
    }

    while (value >= 0x7148) {
        value -= 0x7148;
    }

    BOMBER_PL_WORK(task)->legs_frame = value;
}

void bomber_pl_goal_steer(Task *task, BomberGame *game)
{
    int value;
    int step;
    float end;
    float z;

    bomber_util_steer_by_stick(task, game, 0, 0x45);
    end = game->goal_z;
    z = BOMBER_WORK(task)->z;
    end += 3712.0;

    if (end <= z) {
        BOMBER_WORK(task)->step = 3;
        BOMBER_PL_WORK(task)->legs_anim = 1;
        BOMBER_PL_WORK(task)->legs_frame = 0;
        game->pl_pitch = 0;
    } else {
        step = bomber_util_stick_to_step(0x45, 6, 0x3F, 8) * 50.0 + 1000.0;
        value = BOMBER_PL_WORK(task)->legs_frame;
        value += step;

        while (value >= 29000) {
            value -= 29000;
        }

        BOMBER_PL_WORK(task)->legs_frame = value;
    }
}

void bomber_pl_goal_squat(Task *task, BomberGame *game)
{
    int count;

    bomber_util_steer_by_stick(task, game, 0, 0x45);
    count = BOMBER_PL_WORK(task)->legs_frame + 1000.0;
    if (count >= 9000) {
        BOMBER_WORK(task)->step = 4;
        BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_ON_GROUND;
        BOMBER_PL_WORK(task)->rise = 36000;
    }

    BOMBER_PL_WORK(task)->legs_frame = count;
}

void bomber_pl_goal_rise(Task *task, BomberGame *game)
{
    int value;
    int height;
    int rise;
    unsigned short angle;
    Vec3f dir;
    Task *legs;
    ObjSolid *model;

    bomber_util_steer_by_stick(task, game, 0, 0x45);
    value = BOMBER_PL_WORK(task)->legs_frame;
    if (value <= 14000.0) {
        value += 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }

    angle = BOMBER_PL_WORK(task)->spin + 6;
    BOMBER_PL_WORK(task)->spin = angle;
    legs = BOMBER_PL_WORK(task)->legs;
    model = (ObjSolid *)legs->obj_head;

    dir.x = 0.0f;
    dir.y = 210.0f;
    dir.z = 0.0f;
    solid_atari_rotate(angle, 0, 0, &dir.x, &dir.y, &dir.z);
    math_normalize(&dir);
    math_tilt_rotation(&model->rx, &dir, 0, 0, 0);
    height = (int)(BOMBER_WORK(task)->y * 1000.0f);
    rise = BOMBER_PL_WORK(task)->rise;
    height += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;

    if (rise < 16000) {
        BOMBER_WORK(task)->step = 5;
    }

    bomber_util_set_pl_pitch(task, game);
}

void bomber_pl_goal_fall(Task *task, BomberGame *game)
{
    int value;
    int height;
    int rise;
    unsigned short angle;
    Vec3f dir;
    Task *legs;
    ObjSolid *model;

    bomber_util_steer_by_stick(task, game, 0, 0x45);
    value = BOMBER_PL_WORK(task)->legs_frame;
    if (value >= 13000.0) {
        value -= 1000.0;
        BOMBER_PL_WORK(task)->legs_frame = value;
    }

    angle = BOMBER_PL_WORK(task)->spin + 6;
    BOMBER_PL_WORK(task)->spin = angle;
    legs = BOMBER_PL_WORK(task)->legs;
    model = (ObjSolid *)legs->obj_head;

    dir.x = 0.0f;
    dir.y = 210.0f;
    dir.z = 0.0f;
    solid_atari_rotate(angle, 0, 0, &dir.x, &dir.y, &dir.z);
    math_normalize(&dir);
    math_tilt_rotation(&model->rx, &dir, 0, 0, 0);
    height = (int)(BOMBER_WORK(task)->y * 1000.0f);
    rise = BOMBER_PL_WORK(task)->rise;
    height += rise;
    rise -= 4000;
    BOMBER_PL_WORK(task)->rise = rise;
    BOMBER_WORK(task)->y = height / 1000.0f;

    if (rise <= 0) {
        BOMBER_WORK(task)->step = 6;
    }

    bomber_util_set_pl_pitch(task, game);
}

void bomber_pl_goal_coast(Task *task, BomberGame *game)
{
    bomber_util_steer_by_stick(task, game, 0, 0x45);
}

void bomber_pl_goal_check(Task *task, BomberGame *game)
{
    float end = game->goal_z;
    float z = BOMBER_WORK(task)->z;

    end += 2080.0;

    if (end <= z) {
        BOMBER_WORK(task)->sub_step = 1;
        BOMBER_PL_WORK(task)->timer = 60;
        SdSet(SD_FADE_OUT);
    }
}

void bomber_pl_goal_count(Task *task, BomberGame *game)
{
    signed char count = BOMBER_PL_WORK(task)->timer - 1;

    BOMBER_PL_WORK(task)->timer = count;

    if (count == 0) {
        BOMBER_WORK(task)->sub_step = 2;
        game->flags |= BOMBER_GAME_GOAL_DONE;
    }
}

void bomber_pl_goal_done(Task *task, BomberGame *game) {}

void bomber_pl_ready(Task *task, BomberGame *game)
{
    signed char flags;

    if (!(game->flags & BOMBER_GAME_READY)) {
        return;
    }

    if (g_sys->stage_nai_no != BOMBER_ROOM_DEMO) {
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_RESPAWN;
        BOMBER_WORK(task)->step = 0;
    } else {
        BOMBER_WORK(task)->step = 0;
        BOMBER_WORK(task)->state = BOMBER_PL_STATE_RUN;
        game->flags |= BOMBER_GAME_PL_HITS | BOMBER_GAME_CAN_ATK;
        BOMBER_WORK(task)->x = 200.0f;
        BOMBER_WORK(task)->last.x = 200.0f;
        flags = BOMBER_WORK(task)->flags;
        flags |= BOMBER_PL_FLAG_ON_GROUND | BOMBER_PL_FLAG_KEEP_ON_GROUND | BOMBER_PL_FLAG_SHOWN;

        BOMBER_WORK(task)->flags = flags & ~(BOMBER_PL_FLAG_BURST | BOMBER_PL_FLAG_TRIP);
        BOMBER_WORK(task)->z = 26920.0f;
        BOMBER_WORK(task)->last.z = 26920.0f;
        BOMBER_WORK(task)->y = bomber_util_get_ground_y(26920.0f, 20.0f);
        BOMBER_WORK(task)->last.y = BOMBER_WORK(task)->y;

        game->flags &= ~BOMBER_GAME_FIXED_SPEED;
        game->speed = bomber_util_get_scroll_speed(game, BOMBER_WORK(task)->z);
        BOMBER_PL_WORK(task)->speed = 0;
        bomber_pl_run(task, game);
    }

    bomber_hit_set_shape(BOMBER_PL_WORK(task)->legs, 0, 30.0f, 210.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                         0.0f, 0.0f);
}

void bomber_pl_pipe_start(Task *task, BomberGame *game)
{
    BOMBER_PL_WORK(task)->torso_state = BOMBER_PL_PIPE_SWING;
    game->flags |= BOMBER_GAME_PIPE_SWING;
    BOMBER_PL_WORK(task)->torso_anim = 2;
    BOMBER_PL_WORK(task)->torso_frame = 0;
    BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_SWING_AGAIN;
}

int bomber_pl_pipe_start_next(Task *task, BomberGame *game)
{
    if (game->flags & BOMBER_GAME_CAN_ATK) {
        return BOMBER_PL_PIPE_START;
    }

    return BOMBER_PL_PIPE_IDLE;
}

void bomber_pl_pipe_swing(Task *task, BomberGame *game)
{
    int count = BOMBER_PL_WORK(task)->torso_frame;
    int old;
    unsigned char controller = game->controller;
    unsigned char crossed;

    old = count;
    crossed = old < 6000;
    count += 1000.0;
    crossed &= count >= 6000;

    if (crossed) {
        SdSet(0x22C);
    }
    if (count >= 11000 && (g_sys->controller[controller].btn_pressed & B_BUTTON)) {
        BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_SWING_AGAIN;
    }

    if (count >= 19000.0) {
        if (!(game->flags & BOMBER_GAME_IN_GOAL)
            && (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_SWING_AGAIN)) {
            BOMBER_PL_WORK(task)->torso_frame = 0;
            BOMBER_WORK(task)->flags &= ~BOMBER_PL_FLAG_SWING_AGAIN;
            return;
        }

        BOMBER_PL_WORK(task)->torso_state = BOMBER_PL_PIPE_IDLE;
        game->flags &= ~BOMBER_GAME_PIPE_SWING;
    }

    BOMBER_PL_WORK(task)->torso_frame = count;
}

int bomber_pl_pipe_swing_next(Task *task, BomberGame *game)
{
    if (game->flags & BOMBER_GAME_CAN_ATK) {
        return BOMBER_PL_PIPE_SWING;
    }

    return BOMBER_PL_PIPE_IDLE;
}

void bomber_pl_pipe_idle(Task *task, BomberGame *game)
{
    unsigned int pending = BOMBER_PL_WORK(task)->legs_anim;

    if (pending / 2 == 0) {
        BOMBER_PL_WORK(task)->torso_anim = pending;
        BOMBER_PL_WORK(task)->torso_frame = BOMBER_PL_WORK(task)->legs_frame;
    } else {
        BOMBER_PL_WORK(task)->torso_anim = -1;
    }
}

int bomber_pl_pipe_idle_next(Task *task, BomberGame *game)
{
    unsigned char controller;

    if (!(game->flags & BOMBER_GAME_IN_GOAL) && (game->flags & BOMBER_GAME_CAN_ATK)) {
        controller = game->controller;
        if (g_sys->controller[controller].btn_pressed & B_BUTTON) {
            BOMBER_PL_WORK(task)->torso_state = BOMBER_PL_PIPE_START;
            return BOMBER_PL_PIPE_START;
        }
    }

    return BOMBER_PL_PIPE_IDLE;
}

void bomber_pl_legs_main(Task *task, ObjSolid *obj)
{
    Task *player = BOMBER_PL_WORK(task)->pl;
    unsigned char hidden;
    signed char anim;
    float x;
    float y;
    float z;

    hidden = BOMBER_PL_WORK(player)->legs_shown < 0;
    obj->hidden = hidden;

    anim = BOMBER_PL_WORK(player)->legs_anim;
    if (anim >= 0) {
        if (anim != BOMBER_PL_WORK(task)->BOMBER_PL_ANIM) {
            BOMBER_PL_WORK(task)->BOMBER_PL_ANIM = anim;
            obj->AModel = g_bomber_pl_legs_anims[anim];
        }

        obj->time = BOMBER_PL_WORK(player)->legs_time;
        x = BOMBER_WORK(player)->x;
        y = BOMBER_WORK(player)->y;
        z = BOMBER_WORK(player)->z;

        BOMBER_WORK(task)->x = x;
        BOMBER_WORK(task)->y = y;
        BOMBER_WORK(task)->z = z;

        obj->tx = x * 0.1;
        obj->ty = y * 0.1;
        obj->tz = z * 0.1;
    }

    if (!hidden) {
        bomber_util_set_depth_pri(z, task);
    }
}

void bomber_pl_torso_main(Task *task, ObjSolid *obj)
{
    Task *player = BOMBER_PL_WORK(task)->pl;
    Task *legs;
    BomberGame *game;
    short pad;
    signed char anim;
    unsigned char hidden;

    hidden = BOMBER_PL_WORK(player)->legs_shown;
    hidden = (hidden & ~1) != 0;
    obj->hidden = hidden;

    anim = BOMBER_PL_WORK(player)->torso_anim;
    if (anim >= 0) {
        ObjSolid node;

        if (anim != BOMBER_PL_WORK(task)->BOMBER_PL_ANIM) {
            BOMBER_PL_WORK(task)->BOMBER_PL_ANIM = anim;
            obj->AModel = g_bomber_pl_torso_anims[anim];
        }

        obj->time = BOMBER_PL_WORK(player)->torso_time;
        legs = BOMBER_PL_WORK(task)->legs;
        obj->time = BOMBER_PL_WORK(player)->torso_time;
        anime_locate_joint(obj, (ObjSolid *)legs->obj_head, (unsigned int)g_impact_dl_8438);
        game = BOMBER_WORK(task)->game;
        anime_locate_joint(&node, obj, (unsigned int)g_impact_dl_8CE0);

        game->pipe_points[0].x = node.tx * 10.0;
        game->pipe_points[0].y = node.ty * 10.0;
        game->pipe_points[0].z = node.tz * 10.0;

        anime_locate_joint(&node, obj, (unsigned int)g_impact_dl_8948);
        game->pipe_points[1].x = node.tx * 10.0;
        game->pipe_points[1].y = node.ty * 10.0;
        game->pipe_points[1].z = node.tz * 10.0;

        anime_locate_joint(&node, obj, (unsigned int)g_impact_dl_89E8);
        game->pipe_points[2].x = node.tx * 10.0;
        game->pipe_points[2].y = node.ty * 10.0;
        game->pipe_points[2].z = node.tz * 10.0;
    }

    if (!hidden) {
        bomber_util_set_depth_pri(BOMBER_WORK(player)->z, task);
    }
}

void bomber_pl_head_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *player;
    Task *torso;
    short held;
    signed char anim;
    unsigned char hidden;
    unsigned short turn;
    unsigned short pressed;
    short angle;
    unsigned char controller;
    unsigned char index;
    Vec3f point;
    Vec3f up;

    pressed = 0;

    if (game->flags & BOMBER_GAME_CAN_ATK) {
        controller = game->controller;
        pressed = g_sys->controller[controller].btn_pressed;
    }

    index = BOMBER_HEAD_WORK(task)->button_index;
    BOMBER_HEAD_WORK(task)->buttons[index >> 2][index & 3] = pressed & 0xFF;
    BOMBER_HEAD_WORK(task)->button_index = (index + 1) & 0x1F;

    player = BOMBER_PL_WORK(task)->pl;
    torso = BOMBER_PL_WORK(task)->torso;
    hidden = BOMBER_PL_WORK(player)->legs_shown;
    hidden = (hidden & ~1) != 0;
    obj->hidden = hidden;

    anim = BOMBER_PL_WORK(player)->torso_anim;
    if (anim >= 0) {
        if (anim != BOMBER_PL_WORK(task)->BOMBER_PL_ANIM) {
            BOMBER_PL_WORK(task)->BOMBER_PL_ANIM = anim;
            obj->AModel = g_bomber_pl_head_anims[anim];
        }

        obj->time = BOMBER_PL_WORK(player)->torso_time;
        anime_locate_joint(obj, (ObjSolid *)torso->obj_head, (unsigned int)g_impact_dl_9000);

        turn = BOMBER_HEAD_WORK(task)->turn;

        if (BOMBER_HEAD_WORK(task)->turn_step != 0) {
            turn = (turn + BOMBER_HEAD_WORK(task)->turn_step) & 0x3FF;
            BOMBER_HEAD_WORK(task)->turn = turn;

            if (!turn) {
                BOMBER_HEAD_WORK(task)->turn_step = 0;
            }
            if (turn == 0x280) {
                SdSet(0x143);
            }
        }

        if (!turn && !(pressed & Z_TRIG)) {
            if (g_sys->stage_nai_no == BOMBER_ROOM_DEMO
                || (g_sys->controller[controller].btn_held_down & 0x10)) {
                held = BOMBER_HEAD_WORK(task)->held + 1;
                if (held > 16) {
                    held = 16;
                }

                pressed &= 3;
                BOMBER_HEAD_WORK(task)->held = held;

                if (pressed) {
                    held--;
                    while (held > 0) {
                        index = (index - 1) & 0x1F;
                        if (BOMBER_HEAD_WORK(task)->buttons[index >> 2][index & 3] & pressed) {
                            pressed &= 1;
                            held = (!pressed << 1) - 1;
                            BOMBER_HEAD_WORK(task)->turn_step = held << 6;
                            break;
                        }

                        held--;
                    }
                }
            } else {
                BOMBER_HEAD_WORK(task)->held = 0;
            }
        }

        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &up.x, &up.y, &up.z);

        point.x = 0.0f;
        point.y = 0.0f;
        point.z = 1000.0f;
        solid_atari_rotate(obj->rx, obj->ry, obj->rz, &point.x, &point.y, &point.z);

        point.x += obj->tx;
        point.y += obj->ty;
        point.z += obj->tz;

        angle = math_angle_to_point(obj, &up, point.x, point.y, point.z);
        angle = (turn + angle) & 0x3FF;
        math_tilt_rotation(&obj->rx, &up, 0, angle, 0);

        if (!(game->flags & BOMBER_GAME_IN_GOAL) && (pressed & Z_TRIG)) {
            bomber_shot_create(task, obj);
        }
    }

    if (!hidden) {
        bomber_util_set_depth_pri(BOMBER_WORK(player)->z, task);
    }
}
