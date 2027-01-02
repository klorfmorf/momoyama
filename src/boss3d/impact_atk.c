/*
 * Author: Tomoharu Okutani
 */

#include "boss3d/impact_atk.h"
#include "boss3d/boss3d.h"
#include "boss3d/boss3d_battle.h"
#include "boss3d/boss3d_imgs.h"
#include "boss3d/boss3d_util.h"
#include "boss3d/momo_objs.h"
#include "boss3d/taisanba.h"
#include "sys/anime.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vpak.h"
#include "sys/vram.h"
#include "files/enums.h"
#include "gfx/boss3d_uni/boss3d_uni.h"
#include "gfx/bspark/bspark.h"
#include "gfx/burst/burst.h"
#include "gfx/ksmoke/ksmoke.h"
#include "gfx/rock/rock.h"
#include "gfx/spray/spray.h"
#include "gfx/taisanba/taisanba.h"

extern Gfx g_impact_atk_missile_dl[25];
extern Gfx g_impact_atk_missile_trail_dl[11];
extern ImpactAtkBeamKind g_impact_atk_beam_kinds[8];

void impact_atk_ctrl(int port, int port2)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    int count;
    unsigned int flags;
    int time;
    int sub_time;

    impact_atk_read_rush_command(port);
    impact_atk_read_nga_hou_command(port);

    if (port != port2) {
        impact_atk_read_nga_hou_command(port2);
    }

    impact_atk_read_kick_command(port);
    impact_atk_read_guard_command(port);

    if (g_sys->controller[port].btn_pressed & A_BUTTON) {
        if (state->command == 0) {
            if (state->rush_ready) {
                state->next = IMPACT_ATK_RUSH;
            } else if (state->kick_ready) {
                state->next = IMPACT_ATK_KICK;
            } else {
                state->next = IMPACT_ATK_PUNCH_RIGHT;
            }
        } else {
            if (state->command == IMPACT_ATK_PUNCH_LEFT) {
                count = impact_atk_count_press(&state->combo, 1);
                if (count == 2) {
                    state->next = IMPACT_ATK_PUNCH_RIGHT_LIGHT;
                    impact_atk_cut_time(0);
                } else {
                    state->next = IMPACT_ATK_PUNCH_RIGHT;
                    impact_atk_cut_time(0);
                }
            }

            if (state->command == IMPACT_ATK_PUNCH_LEFT_END) {
                state->next = IMPACT_ATK_KICK_RIGHT;
                impact_atk_cut_time(0);
            }

            if (state->command == IMPACT_ATK_PIPE_SWING_BACK) {
                state->next = IMPACT_ATK_KICK;
                impact_atk_cut_time(0);
            }

            if (state->command == IMPACT_ATK_RUSH_END) {
                state->next = IMPACT_ATK_KICK;
                impact_atk_cut_time(7);
            }
        }
    }

    if (g_sys->controller[port].btn_pressed & B_BUTTON) {
        if (state->command == 0) {
            state->next = IMPACT_ATK_PUNCH_LEFT;
            state->presses = 1;
            state->combo = 1;
        } else if (state->command == IMPACT_ATK_PUNCH_LEFT && state->presses < 3) {
            state->combo = 0;
            state->presses++;
            if (state->presses >= 3) {
                state->next = IMPACT_ATK_PUNCH_LEFT_END;
                impact_atk_cut_time(0);
            } else {
                state->next = IMPACT_ATK_PUNCH_LEFT;
                impact_atk_cut_time(0);
            }
        }
    }

    if (g_sys->controller[port].btn_pressed & R_TRIG) {
        if (state->command == 0) {
            state->next = IMPACT_ATK_PIPE;
        } else if (state->command == IMPACT_ATK_PUNCH_RIGHT_LIGHT) {
            count = impact_atk_count_press(&state->combo, 2);
            if (count == 3) {
                state->next = IMPACT_ATK_PIPE_SWING;
                impact_atk_cut_time(0);
            }
        }
    }

    if (g_sys->controller[port2].btn_pressed & Z_TRIG) {
        if (port == port2) {
            if (state->command == 0) {
                state->next = IMPACT_ATK_KOBAN;
            }
        } else if (((state->busy[IMPACT_BUSY_RUSH] == 0)
                    | (state->busy[IMPACT_BUSY_NGA_HOU] | state->busy[IMPACT_BUSY_GUARD]))
                   && state->sub_cmd == 0) {
            state->sub_next = IMPACT_ATK_KOBAN_2P;
        }
    }

    if (g_sys->controller[port].btn_pressed & Z_TRIG) {
        if (state->command == 0 && state->nga_hou_ready[port]) {
            state->next = IMPACT_ATK_NGA_HOU;
        }
    }

    if (g_sys->controller[port2].btn_pressed & Z_TRIG) {
        if (state->command == 0 && state->nga_hou_ready[port2]) {
            state->next = IMPACT_ATK_NGA_HOU_2P;
        }
    }

    if (g_sys->controller[port2].btn_held_down & state->guard_btn) {
        if (state->command == 0 && state->guard_ready) {
            if (state->guard_btn == L_CBUTTONS) {
                state->next = IMPACT_ATK_GUARD_LEFT;
            } else {
                state->next = IMPACT_ATK_GUARD_RIGHT;
            }
        }
    }

    switch (state->phase) {
        default:
        case 0:
            if (state->next != 0) {
                state->command = state->next;
                state->next = 0;
                time = impact_atk_start(state->command, port);
                state->time = time;
                state->phase++;
            } else {
                state->combo = 0;
            }
            break;

        case 1:
            flags = boss3d_util_get_busy_flags();
            if (flags == 0) {
                state->phase++;
                state->command = IMPACT_ATK_DONE;
            }
            break;

        case 2:
            if (state->time != 0) {
                state->time--;
            } else {
                state->time = 0;
                state->command = 0;
                state->phase = 0;
            }
            break;
    }

    switch (state->sub_phase) {
        default:
        case 0:
            if (state->sub_next != 0) {
                state->sub_cmd = state->sub_next;
                state->sub_next = 0;
                sub_time = impact_atk_sub_start(state->sub_cmd, port2);
                state->sub_time = sub_time;
                state->sub_phase++;
            }
            break;

        case 1:
            if (state->sub_time != 0) {
                state->sub_time--;
            } else {
                state->sub_time = 0;
                state->sub_cmd = 0;
                state->sub_phase = 0;
            }
            break;
    }
}

unsigned char impact_atk_start(unsigned char command, int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    unsigned char time = 0;
    Task *left;
    Task *task;
    Task *right;

    switch (command) {
        case 0:
            break;

        case IMPACT_ATK_PUNCH_RIGHT:
            if (impact_atk_punch_create(-50, 0.3f, 0.2f, 0.25f, 15.0f, HIT_KIND_IMPACT_HARD_PUNCH)
                == 1) {
                state->busy[IMPACT_BUSY_RIGHT_ARM] = 1;
                time = 5;
                SdSet2(0x22A);
                boss3d_battle_add_gauge(3);
            }
            break;

        case IMPACT_ATK_PUNCH_LEFT:
            if (impact_atk_punch_create(50, 0.3f, 0.25f, 0.25f, 3.0f, HIT_KIND_IMPACT_PUNCH) == 1) {
                state->busy[IMPACT_BUSY_LEFT_ARM] = 1;
                time = 1;
                SdSet2(0x229);
                boss3d_battle_add_gauge(2);
            }
            break;

        case IMPACT_ATK_PUNCH_LEFT_END:
            if (impact_atk_punch_create(50, 0.3f, 0.25f, 0.25f, 3.0f, HIT_KIND_IMPACT_PUNCH) == 1) {
                state->busy[IMPACT_BUSY_LEFT_ARM] = 1;
                time = 8;
                SdSet2(0x229);
                boss3d_battle_add_gauge(2);
            }
            break;

        case IMPACT_ATK_PUNCH_RIGHT_LIGHT:
            if (impact_atk_punch_create(-50, 0.3f, 0.25f, 0.25f, 3.0f, HIT_KIND_IMPACT_PUNCH)
                == 1) {
                state->busy[IMPACT_BUSY_RIGHT_ARM] = 1;
                time = 1;
                SdSet2(0x229);
                boss3d_battle_add_gauge(2);
            }
            break;

        case IMPACT_ATK_PIPE:
#ifdef EUROPE
            if (impact_atk_pipe_create(-50, port, 0.3f, 0.26f) == 1) {
#else
            if (impact_atk_pipe_create(-50, port, 0.3f, 0.2f) == 1) {
#endif
                time = 15;
                state->busy[IMPACT_BUSY_PIPE] = 1;
                work->status.hook_gauge = 0;
                SdSet2(0x22B);
                boss3d_battle_add_gauge(1);
            }
            break;

        case IMPACT_ATK_PIPE_SWING:
#ifdef EUROPE
            if (impact_atk_pipe_swing_create(-50, port, 0.3f, 0.26f) == 1) {
#else
            if (impact_atk_pipe_swing_create(-50, port, 0.3f, 0.2f) == 1) {
#endif
                time = 15;
                state->busy[IMPACT_BUSY_PIPE] = 2;
                SdSet2(0x22B);
                boss3d_battle_add_gauge(8);
            }
            break;

        case IMPACT_ATK_KICK_RIGHT:
            if (impact_atk_kick_create(1.9f, 1) == 1) {
                time = 15;
                state->busy[IMPACT_BUSY_KICK] = 1;
                SdSet2(0x22B);
                boss3d_battle_add_gauge(4);
            }
            break;

        case IMPACT_ATK_KICK_LEFT:
            if (impact_atk_kick_create(1.9f, -1) == 1) {
                time = 15;
                state->busy[IMPACT_BUSY_KICK] = 1;
                SdSet2(0x22B);
                boss3d_battle_add_gauge(3);
            }
            break;

        case IMPACT_ATK_KICK:
            if (impact_atk_kick_create(1.9f, 0) == 1) {
                time = 15;
                state->busy[IMPACT_BUSY_KICK] = 1;
                SdSet2(0x22B);
                boss3d_battle_add_gauge(3);
            }
            break;

        case IMPACT_ATK_NGA_HOU:
            if (impact_atk_nga_hou_create(1.6f, 0, 0) == 1) {
                time = 15;
                state->busy[IMPACT_BUSY_NGA_HOU] = 1;
            }
            break;

        case IMPACT_ATK_NGA_HOU_2P:
            if (impact_atk_nga_hou_create(1.6f, 1, 0) == 1) {
                time = 15;
                state->busy[IMPACT_BUSY_NGA_HOU] = 1;
            }
            break;

        case IMPACT_ATK_GUARD_RIGHT:
            if ((right = impact_atk_guard_create(-50, port, 0.3f)) != NULL) {
                if ((left = impact_atk_guard_create(50, port, 0.3f)) != NULL) {
                    time = 20;
                    state->busy[IMPACT_BUSY_GUARD] = 2;
                } else {
                    tsk_kill_with_children(right);
                }
            }
            break;

        case IMPACT_ATK_GUARD_LEFT:
            if ((right = impact_atk_guard_create(-50, port, 0.3f)) != NULL) {
                if ((left = impact_atk_guard_create(50, port, 0.3f)) != NULL) {
                    time = 20;
                    state->busy[IMPACT_BUSY_GUARD] = 2;
                } else {
                    tsk_kill_with_children(right);
                }
            }
            break;

        case IMPACT_ATK_RUSH:
            task = tsk_create_last(impact_atk_rush_init, 0);
            if (task != NULL) {
                time = 15;
                state->busy[IMPACT_BUSY_RUSH] = 1;
            }
            break;

        case IMPACT_ATK_KOBAN:
            if (work->status.money > 0) {
                if (impact_atk_koban_create(state->koban_hand == 0 ? -5 : 5, 0.2f) == 1) {
                    time = 1;
                    state->koban_hand ^= 1;
                    SdSet2(0x22D);
                    boss3d_battle_add_gauge(1);
                    work->status.money--;
                }
            }
            break;

        case IMPACT_ATK_MISSILES:
            task = tsk_create_last(impact_atk_missiles_init, 0);
            if (task != NULL) {
                time = 15;
                state->busy[IMPACT_BUSY_MISSILES] = 1;
                boss3d_battle_add_gauge(3);
            }
            break;
    }

    return time;
}

unsigned char impact_atk_sub_start(unsigned char command, int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;
    unsigned char time = 0;

    if (work->status.money > 0) {
        if (impact_atk_koban_create(state->koban_hand == 0 ? -5 : 5, 0.2f) == 1) {
            time = 1;
            state->koban_hand ^= 1;
            SdSet2(0x22D);
            boss3d_battle_add_gauge(1);
            work->status.money--;
        }
    }

    return time;
}

int impact_atk_cut_time(unsigned char value)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (value < state->time) {
        state->time = value;
    }
}

unsigned char impact_atk_count_press(unsigned char *counter, unsigned char value)
{
    unsigned char next;

    if (value == *counter) {
        next = value + 1;
    } else {
        next = 0;
    }

    *counter = next;
    return next;
}

void impact_atk_read_rush_command(int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (state->rush_timer > 0) {
        if (--state->rush_timer == 0) {
            state->rush_step = 0;
            state->rush_ready = 0;
        }
    }

    switch (state->rush_step) {
        default:
        case 0:
            state->rush_step = 0;

            if ((g_sys->controller[port].btn_pressed & U_CBUTTONS)
                && !(g_sys->controller[port].btn_held_down
                     & (D_CBUTTONS | L_CBUTTONS | R_CBUTTONS))) {
                state->rush_step++;
                state->rush_timer = 18;
            }
            break;

        case 1:
            if (g_sys->controller[port].btn_pressed & D_CBUTTONS) {
                state->rush_step++;
                state->rush_timer = 18;
            }
            break;

        case 2:
            if (g_sys->controller[port].btn_pressed & U_CBUTTONS) {
                state->rush_step++;
                state->rush_timer = 20;
            }
            break;

        case 3:
            state->rush_ready = 1;
            break;
    }
}

void impact_atk_read_nga_hou_command(int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;

    if (state->nga_hou_timer[port] > 0) {
        if (--state->nga_hou_timer[port] == 0) {
            state->nga_hou_step[port] = 0;
            state->nga_hou_ready[port] = 0;
        }
    }

    switch (state->nga_hou_step[port]) {
        default:
        case 0:
            state->nga_hou_step[port] = 0;

            if (g_sys->controller[port].btn_pressed & U_CBUTTONS) {
                state->nga_hou_step[port]++;
                state->nga_hou_timer[port] = 20;
            }
            break;

        case 1:
            if (g_sys->controller[port].btn_pressed & (L_CBUTTONS | R_CBUTTONS)) {
                state->nga_hou_step[port]++;
                state->nga_hou_timer[port] = 20;

                if (g_sys->controller[port].btn_pressed & L_CBUTTONS) {
                    state->nga_hou_btn[port] = R_CBUTTONS;
                } else {
                    state->nga_hou_btn[port] = L_CBUTTONS;
                }
            }
            break;

        case 2:
            if (g_sys->controller[port].btn_pressed & D_CBUTTONS) {
                state->nga_hou_step[port]++;
                state->nga_hou_timer[port] = 20;
            }
            break;

        case 3:
            if (g_sys->controller[port].btn_pressed & state->nga_hou_btn[port]) {
                state->nga_hou_step[port]++;
                state->nga_hou_timer[port] = 20;
            }
            break;

        case 4:
            if (work->status.gauge == 100) {
                state->nga_hou_step[port]++;
                state->nga_hou_timer[port] = 20;
            }
            break;

        case 5:
            state->nga_hou_ready[port] = port + 0x80;
            break;
    }
}

void impact_atk_read_kick_command(int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (state->kick_timer > 0) {
        if (--state->kick_timer == 0) {
            state->kick_step = 0;
            state->kick_ready = 0;
        }
    }

    switch (state->kick_step) {
        default:
        case 0:
            state->kick_step = 0;

            if (g_sys->controller[port].btn_pressed & D_CBUTTONS) {
                state->kick_step++;
                state->kick_timer = 18;
            }
            break;

        case 1:
            if (g_sys->controller[port].btn_pressed & D_CBUTTONS) {
                state->kick_step++;
                state->kick_timer = 18;
            }
            break;

        case 2:
            state->kick_ready = 1;
            break;
    }
}

void impact_atk_nop(void) {}

void impact_atk_read_guard_command(int port)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    if (state->guard_timer > 0) {
        if (--state->guard_timer == 0) {
            state->guard_step = 0;
            state->guard_ready = 0;
            state->guard_btn = 0;
            state->guard_hold = 0;
        }
    }

    switch (state->guard_step) {
        default:
        case 0:
            state->guard_step = 0;

            if (g_sys->controller[port].btn_pressed & (L_CBUTTONS | R_CBUTTONS)) {
                state->guard_step++;
                state->guard_timer = 18;

                if (g_sys->controller[port].btn_pressed & L_CBUTTONS) {
                    state->guard_btn = L_CBUTTONS;
                } else {
                    state->guard_btn = R_CBUTTONS;
                }
            }
            break;

        case 1:
            if (g_sys->controller[port].btn_pressed & state->guard_btn) {
                state->guard_step++;
                state->guard_timer = 30;
                state->guard_hold = 0;
            }
            break;

        case 2:
            if (g_sys->controller[port].btn_held_down & state->guard_btn) {
                if (++state->guard_hold > 16) {
                    state->guard_step++;
                    state->guard_timer = 10;
                }
            } else {
                state->guard_timer = 0;
                state->guard_step = 0;
                state->guard_ready = 0;
                state->guard_btn = 0;
                state->guard_hold = 0;
            }
            break;

        case 3:
            state->guard_ready = 1;
            break;
    }
}

int impact_atk_punch_create(int kind, float scale, float grow, float shrink, float life,
                            unsigned char hit_kind)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    ObjSolid *model;
    ObjSolid *source;
    float x;
    unsigned char *flag;
    Task *shot;
    unsigned int id;
    unsigned int frames;

    if (kind == 50) {
        x = -35.0f;
        flag = &state->busy[IMPACT_BUSY_LEFT_ARM];
        source = work->status.left_arm;
    } else {
        x = 35.0f;
        flag = &state->busy[IMPACT_BUSY_RIGHT_ARM];
        source = work->status.right_arm;
    }

    id = (unsigned int)g_boss3d_uni_anim_B4 + ANIME_KIND_ANIME;
    shot = tsk_create_model_last(impact_atk_punch_init, id, g_impact_atk_fist_dl, x, 0.0f, 0.0f, 0,
                                 0x200, 0, scale, scale, scale * 0.8, FILE_BOSS3D_UNI, 0);
    if (shot != NULL) {
        shot->hit_flags = HIT_FLAG_ATK;
        shot->hit_ref = (unsigned int)&g_boss3d_uni_hit_1D5C;
        shot->hit_kind = hit_kind;
        shot->contact = &shot->BSarm_hit_x;

        model = (ObjSolid *)shot->obj_head;
        okutani_set_anim(model, id, 2, FILE_BOSS3D_UNI);
        model->cull = 0;
        shot->BSpunch_grow = grow;
        shot->BSpunch_shrink = shrink;
        frames = life;
        shot->BSpunch_hold = frames;
        shot->BSbuf03I = 0;
        shot->BSpunch_flag = flag;
        shot->BSarm_yaw = (work->status.aim_yaw + kind) / 360.0f * 1024.0f;
        shot->BSarm_pitch = work->status.aim_pitch / 360.0f * 1024.0f;
        shot->BSarm_base_yaw = source->ry;
        shot->BSarm_base_pitch = source->rx;
        shot->BSarm_part = source;
        shot->BSarm_kind = kind;
        shot->BSarm_x = 35;
        shot->BSarm_y = -12;
        shot->BSarm_z = 0;
        shot->BSarm_hit_x = 0.0f;
        shot->BSarm_hit_y = 0.0f;
        shot->BSarm_hit_z = 0.0f;
        impact_atk_arm_aim(shot);

        if (shot->hit_kind == HIT_KIND_IMPACT_HARD_PUNCH) {
            vpak_set_duration(0, 2);
            vpak_action(0, VPAK_START, -1);
        }

        return 1;
    }

    return 0;
}

void impact_atk_punch_init(Task *task, ObjSolid *obj)
{
    impact_atk_arm_aim(task);
    tsk_chg(impact_atk_punch_out);
}

void impact_atk_punch_out(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    Task *header = task;
    Task *hit;
    Task *target;

    model->time += task->BSpunch_grow;

    if (1.0f < model->time) {
        model->time = 1.0f;
        tsk_chg(impact_atk_punch_hold);
    }

    hit = header->hit;
    if (hit != NULL) {
        target = hit;

        if (header->hit_kind == HIT_KIND_IMPACT_HARD_PUNCH) {
            if (target->BSguard_flags & BOSS3D_GUARD_PUNCH_THROUGH) {
                impact_atk_punch_hit_hard(task, (Task *)header->hit);
                header->hit_flags = 0;
                task->BSpunch_hold = 3;
                boss3d_util_clear_hit(header);
                tsk_chg(impact_atk_punch_hold);
            } else {
                impact_atk_punch_hit_hard(task, (Task *)header->hit);
                tsk_chg(impact_atk_punch_stop);
            }
        } else {
            impact_atk_punch_hit(task, (Task *)header->hit);
            header->hit_flags = 0;
            task->BSpunch_hold = 3;
            boss3d_util_clear_hit(header);
            tsk_chg(impact_atk_punch_hold);
        }
    }

    impact_atk_arm_aim(header);
}

void impact_atk_punch_hold(Task *task, ObjSolid *obj)
{
    Task *target;

    if (task->BSpunch_hold-- <= 0) {
        task->hit_flags = 0;
        tsk_chg(impact_atk_punch_back);
    }

    target = (Task *)task->hit;
    if (target != NULL) {
        if (task->hit_kind == HIT_KIND_IMPACT_HARD_PUNCH) {
            impact_atk_punch_hit_hard(task, target);
            task->hit_flags = 0;
            boss3d_util_clear_hit(task);
            task->BSpunch_hold = 3;
        } else {
            impact_atk_punch_hit(task, target);
            task->hit_flags = 0;
            boss3d_util_clear_hit(task);
            task->BSpunch_hold = 3;
        }
    }

    impact_atk_arm_aim(task);
}

void impact_atk_punch_back(Task *task, ObjSolid *obj)
{
    obj->time -= task->BSpunch_shrink;

    if (obj->time < 0.0f) {
        obj->time = 0.0f;
        tsk_chg(impact_atk_punch_end);
    }

    impact_atk_arm_aim(task);
}

void impact_atk_punch_end(Task *task, ObjSolid *obj)
{
    unsigned char *flag = task->BSpunch_flag;

    *flag = 0;
    tsk_kill_self_and_children();
}

void impact_atk_punch_stop(Task *task, ObjSolid *obj)
{
    if (task->BStimer-- == 0) {
        tsk_chg(impact_atk_punch_out);
        boss3d_util_clear_hit(task);
    }
}

void impact_atk_punch_hit_hard(Task *shot, Task *target)
{
    if (target == boss3D_all_work->BOSS_MAIN) {
        sd_location_play_pos(0x230, &boss3D_all_work->view, shot->BSarm_hit_x, shot->BSarm_hit_y,
                             shot->BSarm_hit_z);
        vpak_set_duration(0, 12);
        vpak_action(0, VPAK_START, -1);
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, shot->BSarm_hit_x,
                                   shot->BSarm_hit_y, shot->BSarm_hit_z, 0.2f);
    } else {
        if (target->BSguard_flags & BOSS3D_GUARD_HIT_SE) {
            sd_location_play_pos(0x230, &boss3D_all_work->view, shot->BSarm_hit_x,
                                 shot->BSarm_hit_y, shot->BSarm_hit_z);
        }

        vpak_set_duration(0, 8);
        vpak_action(0, VPAK_START, -1);
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, shot->BSarm_hit_x,
                                   shot->BSarm_hit_y, shot->BSarm_hit_z, 0.1f);
    }

    shot->BStimer = 15;
}

void impact_atk_punch_hit(Task *shot, Task *target)
{
    if (target == boss3D_all_work->BOSS_MAIN) {
        sd_location_play_pos(0x231, &boss3D_all_work->view, shot->BSarm_hit_x, shot->BSarm_hit_y,
                             shot->BSarm_hit_z);
        vpak_set_duration(0, 6);
        vpak_action(0, VPAK_START, -1);
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, shot->BSarm_hit_x,
                                   shot->BSarm_hit_y, shot->BSarm_hit_z, 0.1f);
    } else {
        if (target->BSguard_flags & BOSS3D_GUARD_HIT_SE) {
            sd_location_play_pos(0x230, &boss3D_all_work->view, shot->BSarm_hit_x,
                                 shot->BSarm_hit_y, shot->BSarm_hit_z);
        }

        vpak_set_duration(0, 3);
        vpak_action(0, VPAK_START, -1);
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, shot->BSarm_hit_x,
                                   shot->BSarm_hit_y, shot->BSarm_hit_z, 0.05f);
    }
}

void impact_atk_arm_aim(Task *task)
{
    Boss3d *work = boss3D_all_work;
    Task *shot = task;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    short yaw;
    short pitch;
    float angle;
    float x;
    float y;
    float z;
    short aim_yaw;
    short aim_pitch;
    ObjSolid *part = shot->BSarm_part;

    yaw = shot->BSarm_yaw - shot->BSarm_base_yaw;
    if (yaw < -0x1FF) {
        yaw += 0x400;
    }

    yaw = model->time / (model->Oseg_frames - 1.0f) * yaw;
    angle = shot->BSarm_base_yaw + yaw;
    if (angle < 0.0f) {
        angle += 1024.0f;
    }
    if (angle > 1023.0f) {
        angle -= 1024.0f;
    }

    part->ry = angle;
    pitch = (shot->BSarm_pitch - shot->BSarm_base_pitch) / 2;
    if (pitch < -0x1FF) {
        pitch += 0x400;
    }

    pitch = model->time / (model->Oseg_frames - 1.0f) * pitch;
    angle = shot->BSarm_base_pitch - pitch;
    if (angle < 0.0f) {
        angle += 1024.0f;
    }
    if (angle > 1023.0f) {
        angle -= 1024.0f;
    }

    part->rx = angle;

    if (shot->BSarm_kind == 50) {
        okutani_rotate_xz(pitch * 2, shot->BSarm_y, shot->BSarm_z, &model->ty, &model->tz);
        okutani_rotate_xz(yaw, -shot->BSarm_x, model->tz, &model->tx, &model->tz);
    } else {
        okutani_rotate_xz(pitch * 2, shot->BSarm_y, shot->BSarm_z, &model->ty, &model->tz);
        okutani_rotate_xz(yaw, shot->BSarm_x, model->tz, &model->tx, &model->tz);
    }

    aim_pitch = (short)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    aim_yaw = 0x400 - (short)(work->status.aim_pitch / 360.0f * 1024.0f);
    okutani_polar_to_xyz(1000.0f, aim_yaw, aim_pitch, &x, &y, &z);
    okutani_turn_solid_to(x, y, z, model);
}

int impact_atk_pipe_create(int kind, int port, float scale, float grow)
{
    Boss3d *work = boss3D_all_work;
    Task *hook;
    float x;
    unsigned int id;
    Task *head;
    ObjSolid *model;
    ObjSolid *source;

    if (kind == 50) {
        x = -35.0f;
        source = work->status.left_arm;
    } else {
        x = 35.0f;
        source = work->status.right_arm;
    }

    id = (unsigned int)g_boss3d_uni_anim_40C + ANIME_KIND_ANIME;
    hook = tsk_create_model_last(impact_atk_pipe_init, id, g_impact_atk_fist_dl, x, 0.0f, 0.0f, 0,
                                 0, 0, scale * 2, scale * 2, scale * 0.8 * 2, FILE_BOSS3D_UNI, 0);
    if (hook != NULL) {
        head = tsk_create_model_last_from(
            hook, impact_atk_pipe_head_hide, (unsigned int)g_boss3d_uni_anim_488 + ANIME_KIND_ANIME,
            g_impact_atk_fist_dl, x, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 0.0f, FILE_BOSS3D_UNI, 0);
        if (head == NULL) {
            tsk_kill_with_children(hook);
            return 0;
        }

        model = (ObjSolid *)hook->obj_head;
        okutani_set_anim(model, id, 4, FILE_BOSS3D_UNI);
        model->cull = 0;

        hook->BSpipe_state = 0;
        hook->BSpipe_head = head;
        hook->BSpipe_grow = grow;
        hook->BSpipe_port = port;
        hook->BSpipe_rx = 0;
        hook->BSpipe_ry = 0;
        hook->BSarm_yaw = (work->status.aim_yaw + kind * 1.5) / 360.0 * 1024.0;
        hook->BSarm_pitch = work->status.aim_pitch / 360.0f * 1024.0f;
        hook->BSarm_base_yaw = source->ry;
        hook->BSarm_base_pitch = source->rx;
        hook->BSarm_x = 50;
        hook->BSarm_y = -22;
        hook->BSarm_z = 0;
        hook->BSarm_part = source;

        return 1;
    }

    return 0;
}

void impact_atk_pipe_init(Task *task, ObjSolid *obj)
{
    impact_atk_arm_aim(task);
    tsk_chg(impact_atk_pipe_out);
}

void impact_atk_pipe_out(Task *task, ObjSolid *obj)
{
    Task *head;
    ObjSolid *head_model;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = 980.0f;
    obj->time += task->BSpipe_grow;

    if (obj->time > 3.0f) {
        impact_atk_arm_aim(task);
        okutani_set_anim(obj, (unsigned int)g_boss3d_uni_anim_248 + ANIME_KIND_ANIME, 0,
                         FILE_BOSS3D_UNI);
        obj->sx /= 2;
        obj->sy /= 2;
        obj->sz /= 2;

        task->BStimer = 60;
        x = obj->sx * x;
        y = obj->sy * y;
        z = obj->sz * z;
        okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &x, &y, &z);
        head = task->BSpipe_head;
        head_model = (ObjSolid *)head->obj_head;
        head_model->tx = obj->tx + x;
        head_model->ty = obj->ty + y;
        head_model->tz = obj->tz + z;
        head_model->rx = obj->rx;
        head_model->ry = obj->ry;
        head_model->rz = obj->rz;
        head_model->sx = obj->sx;
        head_model->sy = obj->sy;
        head_model->sz = obj->sz;
        head_model->hidden = 0;

        task->BSpipe_state = 1;
        head->BSpipe_head_pipe = task;
        head->BSpipe_port = 0;
        head->BSbuf02I = 0;
        head->BSbuf03I = 0;
        head->BSpipe_head_held = NULL;
        head->BSpipe_state = 1;
        head->hit_flags = HIT_FLAG_ATK;
        head->hit_ref = -1;
        head->hit_kind = HIT_KIND_IMPACT_PIPE_HEAD;
        head->atk_radius = 50;
        head->atk_offset_y = 0;
        head->atk_offset_z = 100;
        head->contact = &head->BSpipe_head_hit_x;
        head->BSpipe_head_hit_x = 0.0f;
        head->BSpipe_head_hit_y = 0.0f;
        head->BSpipe_head_hit_z = 0.0f;

        tsk_chg_for(head, impact_atk_pipe_head_init);
        tsk_chg(impact_atk_pipe_main);
    }

    impact_atk_arm_aim(task);
}

void impact_atk_pipe_main(Task *task, ObjSolid *obj)
{
    Task *hook = task;
    ObjSolid *model = obj;
    Task *boss = hook;
    int state;
    Task *head;
    Task *head_boss;
    Task *head_task;
    ObjSolid *head_model;
    float x;
    float y;
    float z;
    int port;

    head = hook->BSpipe_head;
    head_boss = head;
    head_task = head_boss;
    head_model = (ObjSolid *)head_task->obj_head;

    state = hook->BSpipe_state;
    switch (state) {
        case 0:
            x = y = 0.0f;
            z = model->sz * 980.0f;
            okutani_rotate_xyz(model->rx, model->ry, model->rz, &x, &y, &z);
            okutani_set_vel_to(20.0f, model->tx + x, model->ty + y, model->tz + z, hook);

            boss->BSvx = -boss->BSvx;
            boss->BSvy = -boss->BSvy;
            boss->BSvz = -boss->BSvz;
            boss->BStimer = 10;

            okutani_set_anim(model, (unsigned int)g_boss3d_uni_anim_40C + ANIME_KIND_ANIME, 4,
                             FILE_BOSS3D_UNI);
            model->time = 3.0f;
            model->sx *= 2;
            model->sy *= 2;
            model->sz *= 2;

            tsk_chg(impact_atk_pipe_back);
            break;

        case 1:
            okutani_turn_solid_to(head_model->tx, head_model->ty, head_model->tz, model);
            hook->BSpipe_rx = model->rx;
            hook->BSpipe_ry = model->ry;
            break;

        case 2: {
            float stick_x;
            float stick_y;
            float yaw;
            float pitch;

            port = hook->BSpipe_port;
            okutani_turn_solid_to(head_model->tx, head_model->ty, head_model->tz, model);
            hook->BSpipe_rx = model->rx;
            hook->BSpipe_ry = model->ry;
            stick_x = g_sys->controller[port].stick_raw_x * 1.1;
            stick_y = g_sys->controller[port].stick_raw_y * 1.1;

            yaw = hook->BSpipe_ry - stick_x;
            if (yaw >= 1024.0f) {
                yaw -= 1024.0f;
            }
            if (yaw < 0.0f) {
                yaw += 1024.0f;
            }

            pitch = hook->BSpipe_rx - stick_y;
            if (pitch >= 1024.0f) {
                pitch -= 1024.0f;
            }
            if (pitch < 0.0f) {
                pitch += 1024.0f;
            }

            model->ry = yaw;
            model->rx = pitch;
            break;
        }
    }
}

void impact_atk_pipe_back(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (--task->BStimer == 0) {
        obj->time = 0.0f;
        impact_atk_arm_aim(task);
        tsk_chg(impact_atk_pipe_end);
    }
}

void impact_atk_pipe_end(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    state->busy[IMPACT_BUSY_PIPE] = 0;
    tsk_kill_self_and_children();
}

void impact_atk_pipe_head_hide(Task *task, ObjSolid *obj)
{
    obj->hidden = 1;
}

void impact_atk_pipe_head_init(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Task *source;
    ObjSolid *aim;
    float x;
    float y;
    float z;
    short yaw;
    short pitch;

    obj->header.pri = 5;
    source = work->status.sight_task;
    aim = (ObjSolid *)source->obj_head;
    yaw = 0x400 - aim->rx;
    pitch = aim->ry - 0x100;
    okutani_polar_to_xyz(1000.0f, yaw, pitch, &x, &y, &z);
    okutani_set_vel_to(45.0f, x, y, z, task);
    okutani_turn_solid_to(x, y, z, obj);

    task->BStimer = task->BStimer2 = 50;
    tsk_chg(impact_atk_pipe_head_fly);
    impact_atk_pipe_head_links(task, task->BSpipe_head_pipe);
    SdSet2(0x121);
}

void impact_atk_pipe_head_fly(Task *task, ObjSolid *obj)
{
    Task *hook;
    Task *head = task;
    ObjSolid *model = obj;
    Boss3dControls *state = &boss3D_all_work->controls;
    ObjSolid *held;

    boss3d_util_move_head(head);
    impact_atk_pipe_head_links(head, head->BSpipe_head_pipe);
    hook = head->BSpipe_head_pipe;

    if (head->hit != NULL) {
        Task *hit = head->hit;
        Task *target = hit;

        if (boss3D_all_work->BOSS_MAIN == hit) {
            if (target->BSguard_flags & BOSS3D_GUARD_PIPE_HOOK) {
                impact_atk_pipe_head_return(head);
                return;
            }

            state->hooked = head->hit;
            held = (ObjSolid *)target->obj_head;
            head->hit_flags = 0;
            head->BSpipe_head_held = held;
            head->BSpipe_head_hit_x = (head->BSpipe_head_hit_x - held->tx) / 1.5;
            head->BSpipe_head_hit_y = (head->BSpipe_head_hit_y - held->ty) / 1.5;
            head->BSpipe_head_hit_z = (head->BSpipe_head_hit_z - held->tz) / 1.5;

            model->sx /= 1.7;
            model->sy /= 1.7;
            model->sz /= 1.7;

            SdSet2(0x239);
            vpak_set_duration(0, 3);
            vpak_action(0, VPAK_START, -1);
            hook->BSpipe_state = 2;
            tsk_chg(impact_atk_pipe_head_hold);

            return;
        }

        if (target->BSguard_flags & BOSS3D_GUARD_PIPE_HOOK) {
            impact_atk_pipe_head_return(head);
            return;
        }

        boss3d_util_clear_hit(head);
        return;
    }

    if (--head->BStimer < 0) {
        impact_atk_pipe_head_return(head);
        return;
    }

    if (boss3d_util_check_floors(head, 0.0f)) {
        impact_atk_pipe_head_return(head);
    }
}

void impact_atk_pipe_head_return(Task *task)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Task *hook;

    state->hooked = NULL;
    task->hit_flags = 0;
    SdSet2(0x238);

    task->BSvx = -task->BSvx;
    task->BSvy = -task->BSvy;
    task->BSvz = -task->BSvz;
    task->BStimer = task->BStimer2;

    hook = task->BSpipe_head_pipe;
    hook->BSpipe_state = 3;
    tsk_chg(impact_atk_pipe_head_back);
}

void impact_atk_pipe_head_back(Task *task, ObjSolid *obj)
{
    Task *hook = task->BSpipe_head_pipe;
    ObjSolid *hook_model = (ObjSolid *)hook->obj_head;
    float dist;
    float x;
    float y;
    float z;

    x = 0.0f;
    y = 0.0f;
    z = hook_model->sz * 980.0f;
    okutani_rotate_xyz(hook_model->rx, hook_model->ry, hook_model->rz, &x, &y, &z);
    okutani_set_vel_to(45.0f, hook_model->tx + x, hook_model->ty + y, hook_model->tz + z, task);
    boss3d_util_move_head(task);

    dist = impact_atk_pipe_head_links(task, task->BSpipe_head_pipe);
    if (dist < 60.0f) {
        hook = task->BSpipe_head_pipe;
        hook->BSpipe_state = 0;
        tsk_chg(impact_atk_pipe_head_end);
    }
}

void impact_atk_pipe_head_end(Task *task, ObjSolid *obj)
{
    SdSet2(0x23A);
    tsk_kill_self_and_children();
}

void impact_atk_pipe_head_hold(Task *task, ObjSolid *obj)
{
    Task *hook;
    Task *head = task;
    ObjSolid *model = obj;
    Vec3f *hit = (Vec3f *)&head->BSpipe_head_hit_x;
    int gone;
    ObjSolid *held;
    float dist;
    Boss3dControls *state;

    hook = head->BSpipe_head_pipe;
    state = &boss3D_all_work->controls;
    held = head->BSpipe_head_held;
    model->tx = hit->x + held->tx;
    model->ty = hit->y + held->ty;
    model->tz = hit->z + held->tz;

    dist = impact_atk_pipe_head_links(head, hook);
    if (dist < 60.0f) {
        hook->BSpipe_state = 0;
        model->sx *= 1.7;
        model->sy *= 1.7;
        model->sz *= 1.7;

        state->hooked = NULL;
        state->time = 0;
        tsk_chg(impact_atk_pipe_head_end);
        return;
    }

    gone = boss3d_util_is_oil_empty();
    if (gone || boss3d_util_is_boss_hp_empty() || boss3D_all_work->no_damage) {
        state->hooked = NULL;
    }

    if (state->hooked == NULL) {
        hook->BSpipe_state = 3;
        model->sx *= 1.7;
        model->sy *= 1.7;
        model->sz *= 1.7;
        tsk_chg(impact_atk_pipe_head_back);
    }
}

float impact_atk_pipe_head_links(Task *head, Task *hook)
{
    float link_len = 45.0f;
    float spacing = link_len * 8;
    int i = 0;
    ObjSolid *head_model;
    ObjSolid *hook_model;
    float dist;
    int count;
    int index;
    float left;
    float along;
    float x;
    float y;
    float z;
    float link_x;
    float link_y;
    float link_z;
    float dx;
    float dy;
    float dz;
    unsigned short pitch;
    unsigned short yaw;
    float beyond;
    unsigned int models[] = {
        ANIME_MODEL(g_boss3d_uni_dl_A380), ANIME_MODEL(g_boss3d_uni_dl_A460),
        ANIME_MODEL(g_boss3d_uni_dl_A540), ANIME_MODEL(g_boss3d_uni_dl_A620),
        ANIME_MODEL(g_boss3d_uni_dl_A700), ANIME_MODEL(g_boss3d_uni_dl_A7E0),
        ANIME_MODEL(g_boss3d_uni_dl_A8C0), ANIME_MODEL(g_boss3d_uni_dl_A9A0),
        ANIME_MODEL(g_boss3d_uni_dl_A9A0),
    };

    head_model = (ObjSolid *)head->obj_head;
    hook_model = (ObjSolid *)hook->obj_head;

    if (head_model->header.next != NULL) {
        obj_alloc_free_from(head, head_model->header.next, 127);
    }

    x = y = 0.0f;
    z = hook_model->sz * 980.0f;
    okutani_rotate_xyz(hook_model->rx, hook_model->ry, hook_model->rz, &x, &y, &z);
    okutani_pitch_yaw_to(head_model->tx, head_model->ty, head_model->tz, hook_model->tx + x,
                         hook_model->ty + y, hook_model->tz + z, &pitch, &yaw);

    head_model->rx = pitch;
    head_model->ry = yaw;
    head_model->rz = 0;

    dx = x - head_model->tx;
    dy = y - head_model->ty;
    dz = z - head_model->tz;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    count = dist / spacing;

    beyond = okutani_solid_dist(head_model, hook_model) - 980.0f * hook_model->sz;
    if (beyond > 0.0f) {
        for (; i <= count; i++) {
            link_x = link_y = 0.0f;
            link_z = along = i * spacing;
            okutani_rotate_xyz(head_model->rx, head_model->ry, head_model->rz, &link_x, &link_y,
                               &link_z);

            left = dist - along;
            if (left >= spacing) {
                index = 8;
            } else {
                index = left / link_len;
            }

            okutani_add_solid(head, models[index], g_impact_atk_fist_dl,
                              x + link_x + hook_model->tx, y + link_y + hook_model->ty,
                              z + link_z + hook_model->tz, head_model->rx, head_model->ry,
                              head_model->rz, hook_model->sx, hook_model->sy, hook_model->sz,
                              FILE_BOSS3D_UNI, 0);
        }

        return dist;
    }

    return -1.0f;
}

int impact_atk_pipe_swing_create(int kind, int port, float scale, float grow)
{
    Boss3d *work = boss3D_all_work;
    float x;
    unsigned int id;
    Task *chain;
    ObjSolid *model;
    ObjSolid *source;

    if (kind == 50) {
        x = -35.0f;
        source = work->status.left_arm;
    } else {
        x = 35.0f;
        source = work->status.right_arm;
    }

    id = (unsigned int)g_boss3d_uni_anim_40C + ANIME_KIND_ANIME;
    chain =
        tsk_create_model_last(impact_atk_pipe_swing_out, id, g_impact_atk_fist_dl, x, 0.0f, 0.0f, 0,
                              0, 0, scale * 2, scale * 2, scale * 0.8 * 2, FILE_BOSS3D_UNI, 0);
    if (chain != NULL) {
        model = (ObjSolid *)chain->obj_head;
        model->cull = 0;
        okutani_set_anim(model, id, 4, FILE_BOSS3D_UNI);

        chain->hit_flags = 0;
        chain->hit_ref = (unsigned int)&g_boss3d_uni_hit_1E1C;
        chain->hit_kind = HIT_KIND_IMPACT_PIPE_SWING;
        chain->contact = &chain->BSarm_hit_x;
        chain->BSpipe_swing_grow = grow;
        chain->BSpipe_swing_port = port;
        chain->BSpipe_swing_spin = 0;
        chain->BSpipe_swing_count = 0;
        chain->BSarm_yaw = (work->status.aim_yaw + kind * 1.4) / 360.0 * 1024.0;
        chain->BSarm_pitch = work->status.aim_pitch / 360.0f * 1024.0f;
        chain->BSarm_base_yaw = source->ry;
        chain->BSarm_base_pitch = source->rx;
        chain->BSarm_x = 0x41;
        chain->BSarm_y = -37;
        chain->BSarm_z = 35;
        chain->BSarm_part = source;
        chain->BSarm_hit_x = 0.0f;
        chain->BSarm_hit_y = 0.0f;
        chain->BSarm_hit_z = 0.0f;

        chain->BSpipe_swing_yaw = (work->status.aim_yaw + kind / 2) / 360.0f * 1024.0f + 512.0f;
        if (chain->BSpipe_swing_yaw > 0x400) {
            chain->BSpipe_swing_yaw -= 0x400;
        }

        chain->BSpipe_swing_sway = 0;
        return 1;
    }

    return 0;
}

void impact_atk_pipe_swing_out(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *model = obj;

    impact_atk_pipe_swing_count(task);
    model->time += task->BSpipe_swing_grow;

    if (model->time > 3.0f) {
        model->time = 3.0f;
        task->BSvx = -3.0f;
        task->BSvy = 0.0f;
        task->BSvz = 0.0f;
        task->hit_flags = HIT_FLAG_ATK;
        task->BSpipe_swing_sway = 18;

        work->status.aim_yaw += 18.0f;
        tsk_chg(impact_atk_pipe_swing_main);
    }

    impact_atk_arm_aim(task);
    task->BSpipe_swing_spin += 4;
    model->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;
}

void impact_atk_pipe_swing_main(Task *task, ObjSolid *obj)
{
    impact_atk_arm_aim(task);
    impact_atk_pipe_swing_count(task);
    task->BSpipe_swing_spin += 16;

    if (task->BSpipe_swing_spin > 256) {
        task->BSpipe_swing_spin = 256;
        task->BStimer = 10;
        tsk_chg(impact_atk_pipe_swing_wait);
    }

    obj->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;

    if (task->hit != NULL) {
        impact_atk_pipe_swing_hit(task, task->hit);
    }

    boss3d_util_clear_hit(task);
}

void impact_atk_pipe_swing_wait(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Boss3d *work = boss3D_all_work;

    impact_atk_pipe_swing_count(task);

    if (task->BStimer-- < 0) {
        if (task->BSpipe_swing_count != 0) {
            task->BSpipe_swing_sway -= 36;
            work->status.aim_yaw -= 36.0f;
            state->command = IMPACT_ATK_PIPE_SWING_BACK;
            task->hit_flags = HIT_FLAG_ATK;
            task->hit_kind = HIT_KIND_IMPACT_PIPE_SWING;
            boss3d_util_clear_hit_2(task);

            task->BSvy = 0.0f;
            task->BSvz = 0.0f;
            task->BSarm_hit_x = 0.0f;
            task->BSarm_hit_y = 0.0f;
            task->BSarm_hit_z = 0.0f;
            task->BSvx = 3.0f;

            SdSet2(0x22B);
            tsk_chg(impact_atk_pipe_swing_turn);
        } else {
            tsk_chg(impact_atk_pipe_swing_pull);
        }
    }
}

void impact_atk_pipe_swing_turn(Task *task, ObjSolid *obj)
{
    impact_atk_arm_aim(task);
    task->BSpipe_swing_spin -= 19;

    if (task->BSpipe_swing_spin <= -50) {
        task->BSpipe_swing_spin = -50;
        tsk_chg(impact_atk_pipe_swing_back);
    }

    obj->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;

    if (task->hit != NULL) {
        impact_atk_pipe_swing_hit(task, task->hit);
    }

    boss3d_util_clear_hit(task);
}

void impact_atk_pipe_swing_back(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    obj->time -= task->BSpipe_swing_grow * 2;

    if (obj->time <= 0.0f) {
        obj->time = 0.0f;
        work->status.aim_yaw -= task->BSpipe_swing_sway;
        tsk_chg(impact_atk_pipe_end);
    }

    impact_atk_arm_aim(task);
    obj->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;
}

void impact_atk_pipe_swing_pull(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;

    impact_atk_arm_aim(task);
    obj->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;
    x = 0.0f;
    y = 0.0f;
    z = obj->sz * 980.0f;
    okutani_rotate_xyz(obj->rx, obj->ry, obj->rz, &x, &y, &z);
    okutani_set_vel_to(10.0f, obj->tx + x, obj->ty + y, obj->tz + z, task);

    task->BSvx = -task->BSvx;
    task->BSvy = -task->BSvy;
    task->BSvz = -task->BSvz;
    task->BStimer = 20;
    tsk_chg(impact_atk_pipe_swing_return);
}

void impact_atk_pipe_swing_return(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;

    boss3d_util_move(task);

    if (task->BStimer-- < 0) {
        obj->time = 0.0f;
        impact_atk_arm_aim(task);
        work->status.aim_yaw -= task->BSpipe_swing_sway;
        tsk_chg(impact_atk_pipe_end);
    }

    task->BSpipe_swing_spin -= 8;
    obj->ry = task->BSpipe_swing_spin + task->BSpipe_swing_yaw;
}

void impact_atk_pipe_swing_count(Task *task)
{
    if (g_sys->controller[task->BSpipe_swing_port].btn_pressed & R_TRIG) {
        task->BSpipe_swing_count++;
    }
}

void impact_atk_pipe_swing_hit(Task *chain, Task *target)
{
    if (target == boss3D_all_work->BOSS_MAIN) {
        SdSet2(0x24F);
        vpak_set_duration(0, 10);
        vpak_action(0, VPAK_START, -1);
        chain->hit_flags = 0;
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, chain->BSarm_hit_x,
                                   chain->BSarm_hit_y, chain->BSarm_hit_z, 0.2f);
    } else {
        chain->hit_flags = 0;
        impact_atk_hit_mark_create(boss3D_all_work->effect_task, chain->BSarm_hit_x,
                                   chain->BSarm_hit_y, chain->BSarm_hit_z, 0.1f);
    }
}

int impact_atk_koban_create(int side, float size)
{
    Boss3d *work = boss3D_all_work;
    Task *coin;
    ObjSolid *model;
    Task *player;
    ObjSolid *aim;
    float x;
    float z;
    short yaw;
    short pitch;
    float aim_x;
    float aim_y;
    float aim_z;

    pitch = (unsigned short)(work->status.aim_yaw / 360.0f * 1024.0f) & 0x3FF;
    okutani_polar_to_xy(side, pitch, &x, &z);

    coin = tsk_create_model_last(impact_atk_koban_fly, ANIME_MODEL(g_boss3d_uni_dl_9AC0),
                                 g_impact_atk_decal_dl, x, -10.0f, z - 18.0f, 0x8000, 0x8000,
                                 0x8000, size, size, size, FILE_BOSS3D_UNI, 0);
    if (coin != NULL) {
        model = (ObjSolid *)coin->obj_head;
        coin->BSkoban_x = x;
        coin->BSkoban_z = z;
        coin->hit_flags = HIT_FLAG_ATK;
        coin->hit_ref = -1;
        coin->hit_kind = HIT_KIND_IMPACT_KOBAN;
        coin->atk_radius = 50;
        coin->atk_offset_y = 0;
        coin->atk_offset_z = 0;

        model->header.pri = 5;
        player = work->status.sight2_task;
        aim = (ObjSolid *)player->obj_head;
        yaw = 0x400 - aim->rx;
        pitch = aim->ry - 0x100;
        okutani_polar_to_xyz(400.0f, yaw, pitch, &aim_x, &aim_y, &aim_z);
#ifdef EUROPE
        okutani_set_vel_to(14.0f, coin->BSkoban_x + aim_x, aim_y, coin->BSkoban_z + aim_z, coin);
#else
        okutani_set_vel_to(12.0f, coin->BSkoban_x + aim_x, aim_y, coin->BSkoban_z + aim_z, coin);
#endif

        return 1;
    }

    return 0;
}

void impact_atk_koban_fly(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    Task *header = task;
    int kind;
    Task *source = boss3D_all_work->status.sight2_task;
    float dist;
    ColHit ray;
    Task *hit;

    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.004f);

    hit = boss3d_util_get_hit_2(header);
    if (hit != NULL) {
        kind = hit->BSguard_flags;
        if (kind & BOSS3D_GUARD_KOBAN_BOUNCE) {
            header->hit_flags = 0;
            impact_atk_koban_bounce(task, hit);
        } else if (kind & BOSS3D_GUARD_KOBAN_BURST) {
            header->hit_flags = 0;
            impact_atk_smoke_create(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz - 2.0f, 0.0f,
                                    2.0f, 0.0f, 0x20, 0x20, 0x20);
            impact_atk_explosion_set(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f,
                                     0.0f);
            sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
        } else {
            tsk_chg(impact_atk_koban_vanish);
        }

        return;
    }

    dist = okutani_task_dist(header, source);
    if (dist > 1500.0f) {
        tsk_kill_self_and_children();
        return;
    }

    if (g_sys->stage_nai_no != BOSS3D_ROOM_BALBERRA && g_sys->stage_nai_no != BOSS3D_ROOM_MOMO) {
        ray.result = 0;
        boss3d_util_put_on_ground_ray(&ray, state->floors[0], header, -5.0f);

        if (ray.result != 0x7FFF) {
            boss3d_util_put_on_ground_ray(&ray, state->floors[1], header, -5.0f);

            if (ray.result != 0x7FFF) {
                boss3d_util_put_on_ground_ray(&ray, state->floors[2], header, -5.0f);
            }
        }

        if (ray.result == 0x7FFF) {
            boss3d_util_clear_hit_2(header);
            header->hit_flags = 0;
            impact_atk_smoke_create(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 2.0f,
                                    state->vel.z, 0x20, 0x20, 0x20);
            impact_atk_burst_set(task, obj->sx * 25.0f, obj->tx, obj->ty, obj->tz);
        }
    } else if (boss3d_util_check_floors(header, -5.0f)) {
        header->hit_flags = 0;
        impact_atk_smoke_create(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz - 2.0f, 0.0f,
                                2.0f, 0.0f, 0x20, 0x20, 0x20);
        impact_atk_explosion_set(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f,
                                 0.0f);
        sd_location_play_solid_range(0x106, &boss3D_all_work->view, obj, 1500.0f);
    }
}

void impact_atk_koban_vanish(Task *task, ObjSolid *obj)
{
    task->hit_flags = 0;
    obj->hidden = 1;
    tsk_chg(impact_atk_koban_end);
}

void impact_atk_koban_end(Task *task, ObjSolid *obj)
{
    tsk_kill_self_and_children();
}

void impact_atk_koban_bounce(Task *task, Task *target)
{
    float speed;
    ObjSolid *head = (ObjSolid *)task->obj_head;

    sd_location_play_solid_range(0x23B, &boss3D_all_work->view, head, 1500.0f);
    speed = sqrtf(task->BSvz * task->BSvz + (task->BSvx * task->BSvx + task->BSvy * task->BSvy));
    okutani_polar_to_xy(speed, okutani_rand(0x100) + 0x80, &task->BSvx, &task->BSvy);
    task->BSvz = target->BSvz;
    task->hit_flags = 0;
    task->BStimer2 = 30;
    tsk_chg_for(task, impact_atk_koban_fly_off);
}

void impact_atk_koban_fly_off(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BStimer2-- == 0) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_missiles_init(Task *task, ObjSolid *obj)
{
    task->BStimer = 0;
    tsk_chg(impact_atk_missiles_main);
}

void impact_atk_missiles_main(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    switch (++task->BStimer) {
        case 10:
            impact_atk_missile_create(5, 0);
            break;
        case 20:
            impact_atk_missile_create(-5, 1);
            break;
        case 30:
            impact_atk_missile_create(5, 2);
            break;
        case 40:
            impact_atk_missile_create(-5, 3);
            break;
        case 50:
            impact_atk_missile_create(5, 4);
            break;
        case 60:
            impact_atk_missile_create(-5, 5);
            break;
        case 70:
            impact_atk_missile_create(5, 6);
            break;
        case 80:
            impact_atk_missile_create(5, 7);
            break;
        case 90:
            tsk_kill_self();
            state->busy[IMPACT_BUSY_MISSILES] = 0;
            break;
    }
}

int impact_atk_missile_create(int radius, int kind)
{
    Boss3d *work = boss3D_all_work;
    Task *beam;
    unsigned short angle;
    float x;
    float z;

    angle = work->status.aim_yaw / 360.0f * 1024.0f;
    angle &= 0x3FF;
    okutani_polar_to_xy(radius, angle, &x, &z);

    beam = tsk_create_model_last(impact_atk_missile_init, ANIME_MODEL(g_boss3d_uni_dl_9BA0),
                                 g_impact_atk_missile_dl, x, -4.5f, z - 15.0f, 0x8000, 0x8000,
                                 0x8000, 0.2f, 0.2f, 0.2f, FILE_BOSS3D_UNI, 0);
    if (beam != NULL) {
        beam->BSmissile_trail = NULL;
        beam->BSmissile_trail_len = 0;
        beam->BSmissile_trail_count = 0;
        beam->BSmissile_kind = kind;
        beam->BSbuf01I = 0;
        beam->BSbuf02I = 0;
        beam->hit_flags = 0;
        beam->hit_ref = -1;
        beam->hit_kind = HIT_KIND_IMPACT_MISSILE;
        beam->atk_radius = 50;
        beam->atk_offset_y = 0;
        beam->atk_offset_z = 0;
        beam->BSmissile_aim_x = 0.0f;
        beam->BSmissile_aim_y = 0.0f;
        beam->BSmissile_aim_z = 0.0f;
        beam->BSmissile_aim_vx = 0.0f;
        beam->BSmissile_aim_vy = 0.0f;
        beam->BSmissile_aim_vz = 0.0f;
        SdSet2(0x22D);
    }
}

void impact_atk_missile_init(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Task *source;
    ObjSolid *aim;
    ObjSolid unused;
    short t_kaku;
    short y_kaku;
    float x;
    float y;
    float z;
    ImpactAtkBeamKind *kind;

    obj->header.pri = 6;
    source = work->status.sight2_task;
    aim = (ObjSolid *)source->obj_head;
    t_kaku = 0x400 - aim->rx;
    y_kaku = aim->ry - 0x100;
    okutani_polar_to_xyz(400.0f, t_kaku, y_kaku, &x, &y, &z);
    okutani_calc_vel_to(10.0f, x, y, z, &task->BSmissile_aim_vx, &task->BSmissile_aim_vy,
                        &task->BSmissile_aim_vz);
    task->BSmissile_aim_x = obj->tx;
    task->BSmissile_aim_y = obj->ty;
    task->BSmissile_aim_z = obj->tz;
    kind = &g_impact_atk_beam_kinds[task->BSmissile_kind];
    task->BSvx = kind->x;
    task->BSvy = kind->y;
    task->BSvz = kind->z;
    task->BStimer = kind->unk_0c;
    task->BStimer2 = 0;
    task->BSmissile_trail = impact_atk_missile_add_trail(task);
    task->BSmissile_trail_len = 0;
    task->BSmissile_trail_count = 1;
    task->hit_flags = HIT_FLAG_ATK;
    tsk_chg(impact_atk_missile_rise);
}

void impact_atk_missile_rise(Task *task, ObjSolid *obj)
{
    boss3d_util_model_move(obj, task->BSvx, task->BSvy, task->BSvz);
    task->BSmissile_aim_x += task->BSmissile_aim_vx;
    task->BSmissile_aim_y += task->BSmissile_aim_vy;
    task->BSmissile_aim_z += task->BSmissile_aim_vz;
    impact_atk_missile_set_trail(task, task->BSmissile_trail, ++task->BSmissile_trail_len, 10.0f);

    if (task->BStimer-- < 0) {
        task->BStimer = 60;
        task->BStimer2 = 255;
        tsk_chg(impact_atk_missile_fly);
    }
}

void impact_atk_missile_fly(Task *task, ObjSolid *obj)
{
    Boss3dStage *state = &boss3D_all_work->stage;
    Task *header = task;
    Task *source = boss3D_all_work->status.sight2_task;
    Task *boss = task;
    float dist;
    ObjSolid *segment;
    int length;
    ObjSolid *tail;
    Task *hit;
    ColHit ray;

    task->BSmissile_aim_x += task->BSmissile_aim_vx;
    task->BSmissile_aim_y += task->BSmissile_aim_vy;
    task->BSmissile_aim_z += task->BSmissile_aim_vz;

    if (boss->BStimer2 >= 4) {
        boss->BStimer2 = 0;
        boss3d_util_steer_to(task->BSmissile_aim_x, task->BSmissile_aim_y, task->BSmissile_aim_z,
                             boss, 0xC0);
        task->BSmissile_trail_count++;
        segment = impact_atk_missile_add_trail(header);
        task->BSmissile_trail = segment;
        task->BSmissile_trail_len = 0;
    }

    boss3d_util_model_move(obj, boss->BSvx, boss->BSvy, boss->BSvz);
    boss->BStimer2++;
    length = ++task->BSmissile_trail_len;
    impact_atk_missile_set_trail(task, task->BSmissile_trail, length, 10.0f);

    if (task->BSmissile_trail_count >= 4) {
        tail = impact_atk_missile_cut_trail(task, 10.0f);
        if (tail != NULL) {
            task->BSmissile_trail_count--;
        }
    }

    hit = boss3d_util_get_hit_2(header);
    if (hit != NULL) {
        impact_atk_smoke_create(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz - 2.0f, 0.0f,
                                2.0f, 0.0f, 0x20, 0x20, 0x20);
        impact_atk_explosion_set(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f,
                                 0.0f);
        SdSet2(0x106);
        return;
    }

    ray.result = 0;
    boss3d_util_put_on_ground_ray(&ray, state->floors[0], header, -5.0f);

    if (ray.result != 0x7FFF) {
        boss3d_util_put_on_ground_ray(&ray, state->floors[1], header, -5.0f);

        if (ray.result != 0x7FFF) {
            boss3d_util_put_on_ground_ray(&ray, state->floors[2], header, -5.0f);
        }
    }

    if (ray.result == 0x7FFF) {
        impact_atk_smoke_create(header, obj->sx * 3.0f, obj->tx, obj->ty, obj->tz, 0.0f, 2.0f,
                                state->vel.z, 0x20, 0x20, 0x20);
        impact_atk_burst_set(task, obj->sx * 25.0f, obj->tx, obj->ty, obj->tz);
        return;
    }

    dist = okutani_task_dist(header, source);
    if (dist > 1500.0f) {
        tsk_kill_self_and_children();
        return;
    }

    if (boss->BStimer-- <= 0) {
        tsk_kill_self_and_children();
    }
}

ObjSolid *impact_atk_missile_add_trail(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *model = okutani_add_solid(task, ANIME_MODEL(g_boss3d_uni_dl_AA80),
                                        g_impact_atk_missile_trail_dl, head->tx, head->ty, head->tz,
                                        0x100, 0, 0, 3.0f, 3.0f, 0.0f, FILE_BOSS3D_UNI, 0);

    if (model != NULL) {
        model->header.pri = 6;
        return model;
    }

    return NULL;
}

ObjSolid *impact_atk_missile_set_trail(Task *task, ObjSolid *obj, int length, float scale)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    float step = scale / 10.0;

    if (obj == NULL) {
        return NULL;
    }

    okutani_turn_solid_to(head->tx, head->ty, head->tz, obj);
    obj->Oline_x = head->tx;
    obj->Oline_y = head->ty;
    obj->Oline_z = head->tz;
    obj->Oline_length = length;

    obj->sx = 3.0f;
    obj->sy = 3.0f;
    obj->sz = length * step;
    return obj;
}

ObjSolid *impact_atk_missile_cut_trail(Task *task, float scale)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *segment = (ObjSolid *)head->header.next;
    float x;
    float y;
    float z;
    float step = scale / 10.0;

    if (segment->AModel != ANIME_MODEL(g_boss3d_uni_dl_AA80)) {
        return NULL;
    }

    if (--segment->Oline_length <= 0) {
        obj_alloc_free_from(task, &segment->header, 1);
        return segment;
    }

    x = segment->tx;
    y = segment->ty;
    z = segment->tz;
    okutani_calc_vel_to(10.0f * step, segment->Oline_x, segment->Oline_y, segment->Oline_z, &x, &y,
                        &z);

    segment->tx += x;
    segment->ty += y;
    segment->tz += z;
    segment->sz = segment->Oline_length * step;

    return NULL;
}

void impact_atk_rush_init(Task *task, ObjSolid *obj)
{
    Boss3d *work;
    Boss3dControls *state;
    Task *contact;
    float x;
    float y;
    float z;

    task->BSrush_time = 200;
    task->BSrush_step = 0;
    task->BSrush_fist_idx = 0;

    work = boss3D_all_work;
    state = &boss3D_all_work->controls;
    task->BSrush_pitch = 0x400 - (int)(work->status.aim_pitch / 360.0f * 1024.0f);
    task->BSrush_yaw = (int)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    x = 0.0f;
    y = 0.0f;
    z = -150.0f;
    okutani_rotate_xyz(task->BSrush_pitch, task->BSrush_yaw - 0x100, 0, &x, &y, &z);

    contact = tsk_create_model_last(impact_atk_rush_hit_main, 0, NULL, x, y, z, 0x8000, 0x8000,
                                    0x8000, 1.0f, 1.0f, 1.0f, 0, 0);
    if (contact != NULL) {
        contact->hit_flags = HIT_FLAG_ATK;
        contact->hit_ref = -1;
        contact->hit_kind = HIT_KIND_IMPACT_RUSH;
        contact->atk_radius = 50;
        contact->atk_offset_y = 0;
        contact->atk_offset_z = 0;
        contact->BStimer = 0;
        contact->BSrush_hit_side = 10;
        contact->BSrush_hit_spark_wait = 0;
        contact->BSrush_hit_sd_wait = 0;
        contact->BSrush_hit_sd_alt = 0;

        work->status.reaction = IMPACT_REACTION_RUSH_SWAY;
        tsk_chg(impact_atk_rush_main);
        boss3d_battle_add_gauge(5);
        vpak_set_duration(0, 200);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
    } else {
        state->time = 0;
        state->busy[IMPACT_BUSY_RUSH] = 0;
        tsk_kill_self_and_children();
    }
}

// clang-format off
// Defined here to match the order of .data
ImpactAtkBeamKind g_impact_atk_beam_kinds[8] = {
    { 0.0f, 5.0f, -8.66f, 4, { 0, 0 } },
    { 0.0f, -5.0f, -8.66f, 4, { 0, 0 } },
    { 5.0f, 0.0f, -8.66f, 4, { 0, 0 } },
    { -5.0f, 0.0f, -8.66f, 4, { 0, 0 } },
    { 3.536f, 3.536f, -8.66f, 4, { 0, 0 } },
    { -3.536f, 3.536f, -8.66f, 4, { 0, 0 } },
    { 3.536f, -3.536f, -8.66f, 4, { 0, 0 } },
    { -3.536f, -3.536f, -8.66f, 4, { 0, 0 } },
};

ImpactAtkRushPoint g_impact_atk_rush_points_right[8] = {
    { { -23.0f, 9.0f, 0.0f }, 0xFF000000 },
    { { -5.0f, -21.0f, 0.0f }, 0xFF000000 },
    { { -25.0f, 5.0f, 0.0f }, 0xFF000000 },
    { { -20.0f, -13.0f, 0.0f }, 0xFF000000 },
    { { -25.5f, 0.0f, 0.0f }, 0xFF000000 },
    { { -15.0f, -17.0f, 0.0f }, 0xFF000000 },
    { { -25.0f, -5.0f, 0.0f }, 0xFF000000 },
    { { -23.0f, -9.0f, 0.0f }, 0xFF000000 },
};

ImpactAtkRushPoint g_impact_atk_rush_points_left[8] = {
    { { 5.0f, -21.0f, 0.0f }, 0xFF000000 },
    { { 25.0f, -5.0f, 0.0f }, 0xFF000000 },
    { { 15.0f, -17.0f, 0.0f }, 0xFF000000 },
    { { 25.5f, 0.0f, 0.0f }, 0xFF000000 },
    { { 20.0f, -13.0f, 0.0f }, 0xFF000000 },
    { { 25.0f, 5.0f, 0.0f }, 0xFF000000 },
    { { 23.0f, -9.0f, 0.0f }, 0xFF000000 },
    { { 23.0f, 9.0f, 0.0f }, 0xFF000000 },
};
// clang-format on

void impact_atk_rush_main(Task *task, ObjSolid *obj)
{
    Boss3d *work;
    Boss3dControls *state;
    unsigned int phase;
    Task *header = task;
    Task *contact;
    float left_rise[10] = { 0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f, 0.8f, 0.6f, 0.4f, 0.2f };
    float right_rise[10] = { 1.0f, 0.8f, 0.6f, 0.4f, 0.2f, 0.0f, 0.2f, 0.4f, 0.6f, 0.8f };

    state = &boss3D_all_work->controls;
    work = boss3D_all_work;

    switch (task->BSrush_step) {
        case 0:
            impact_atk_rush_fist_create(header, task->BSrush_fist_idx, 50, 0.3f, task->BSrush_pitch,
                                        task->BSrush_yaw);
            SdSet2(0x229);
            break;

        case 5:
            impact_atk_rush_fist_create(header, task->BSrush_fist_idx, -50, 0.3f,
                                        task->BSrush_pitch, task->BSrush_yaw);
            SdSet2(0x22A);
            break;

        case 9:
            if (++task->BSrush_fist_idx >= 7) {
                task->BSrush_fist_idx = 0;
            }
            break;
    }

    if (++task->BSrush_step >= 10) {
        task->BSrush_step = 0;
    }

    phase = task->BSrush_step;
    impact_atk_rush_arm(50, left_rise[phase]);
    impact_atk_rush_arm(-50, right_rise[task->BSrush_step]);

    if (task->BSrush_time == 100) {
        state->command = IMPACT_ATK_RUSH_END;
    }

    if (--task->BSrush_time == 0) {
        state->busy[IMPACT_BUSY_RUSH] = 0;
        impact_atk_rush_arm(50, 0.0f);
        impact_atk_rush_arm(-50, 0.0f);
        work->status.reaction = IMPACT_REACTION_NONE;
        contact = header->next;
        tsk_kill_with_children(contact);
        tsk_kill_self();
    }
}

// clang-format off
// Defined here to match the order of .data
Vec3f g_impact_atk_guard_offsets[2] = { { -70.0f, -70.0f, -40.0f }, { 70.0f, -70.0f, -40.0f } };

unsigned short g_impact_atk_guard_angles[2] = { 65522, 14 };

ImpactAtkNgaHouView g_impact_atk_nga_hou_views[8] = {
    { 200.0f, 150.0f, 384, 0.0f, 0.0f, 3, { 0, 0 } },
    { 200.0f, 150.0f, 640, 0.0f, 0.0f, -3, { 0, 0 } },
    { 200.0f, -50.0f, 416, 0.0f, 2.0f, 0, { 0, 0 } },
    { 200.0f, -50.0f, 608, 0.0f, 2.0f, 0, { 0, 0 } },
    { 200.0f, -50.0f, 608, 0.0f, 0.0f, 0, { 0, 0 } },
    { 200.0f, -50.0f, 416, 0.0f, 0.0f, 0, { 0, 0 } },
    { 1000.0f, -100.0f, 608, 0.0f, 0.0f, 0, { 0, 0 } },
    { 1000.0f, -100.0f, 416, 0.0f, 0.0f, 0, { 0, 0 } },
};

Boss3dModelAnim g_impact_atk_hit_mark_anim = {
    (unsigned int)g_boss3d_uni_anim_1C50 + ANIME_KIND_ANIME, 20, FILE_BOSS3D_UNI,
};

Vec3f g_impact_atk_effect_directions[37] = {
    { 0.0f, 1.0f, 0.0f },
    { 1.0f, 1.0f, 0.0f },
    { -1.0f, 1.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 1.0f, 2.41f, 0.0f },
    { -1.0f, 2.41f, 0.0f },
    { 2.41f, 1.0f, 0.0f },
    { -2.41f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -1.0f },
    { 1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },
    { -1.0f, 0.0f, 1.0f },
    { 1.0f, 0.0f, -1.0f },
    { -1.0f, 0.0f, -1.0f },
    { 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 0.0f },
    { -1.0f, 0.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f },
    { 1.0f, -1.0f, 0.0f },
    { -1.0f, -1.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 1.0f, 1.0f, 0.0f },
    { -1.0f, 1.0f, 0.0f },
    { 0.0f, 1.0f, -1.0f },
    { 1.0f, 1.0f, -1.0f },
    { -1.0f, 1.0f, -1.0f },
    { 1.0f, 0.5f, 0.0f },
    { -1.0f, 0.5f, 0.0f },
    { 1.0f, 0.5f, 1.0f },
    { -1.0f, 0.5f, 1.0f },
    { 0.0f, 0.5f, 1.0f },
    { 1.0f, 0.5f, -1.0f },
    { -1.0f, 0.5f, -1.0f },
    { 0.0f, 0.5f, -1.0f },
};

ImpactAtkSwellKind g_impact_atk_swell_kinds[5] = {
    { 0.03f, 0.58f, 0.5f, 3.0f, 255, 0, 0, 32, 32, 32 },
    { 0.1f, 4.0f, 0.1f, 6.0f, 255, 96, 0, 128, 32, 255 },
    { 0.01f, 0.58f, 0.5f, 3.0f, 255, 0, 0, 255, 0, 255 },
    { 0.03f, 2.0f, 1.8f, 2.0f, 255, 0, 0, 32, 32, 32 },
    { 0.1f, 10.0f, 0.1f, 2.0f, 255, 0, 0, 32, 32, 32 },
};

Boss3dModelAnim g_impact_atk_burst_anim = { (unsigned int)g_burst_anim_224 + ANIME_KIND_ANIME, 11, FILE_BURST };

Boss3dModelAnim g_impact_atk_spray_anim = { (unsigned int)g_spray_anim_58 + ANIME_KIND_ANIME, 15, FILE_SPRAY };

Gfx g_impact_atk_clear_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fill_sunset_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetFillColor(0x82018201),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fill_sky_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetFillColor(0x00310031),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fill_space_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetFillColor(0x42114211),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_flash_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetCombineLERP(1, 0, ENVIRONMENT, PRIMITIVE, 0, 0, 0, ENVIRONMENT, 1, 0, ENVIRONMENT, PRIMITIVE, 0, 0, 0,
                       ENVIRONMENT),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_noise_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetCombineLERP(NOISE, 0, TEXEL0, 0, 0, 0, 0, ENVIRONMENT, NOISE, 0, TEXEL0, 0, 0, 0, 0, ENVIRONMENT),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_geta_print_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetCombineMode(G_CC_PRIMITIVE, G_CC_PRIMITIVE),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_palm_print_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_tex_edge_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_gauge_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPSetCombineMode(G_CC_PRIMITIVE, G_CC_PRIMITIVE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_gauge_green_dl[] = {
    gsDPSetPrimColor(0, 0, 0, 255, 0, 255),
    gsSPDisplayList(g_impact_atk_gauge_dl),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_gauge_red_dl[] = {
    gsDPSetPrimColor(0, 0, 255, 0, 0, 255),
    gsSPDisplayList(g_impact_atk_gauge_dl),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_gauge_blue_dl[] = {
    gsDPSetPrimColor(0, 0, 128, 128, 255, 255),
    gsSPDisplayList(g_impact_atk_gauge_dl),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_gauge_yellow_dl[] = {
    gsDPSetPrimColor(0, 0, 255, 255, 0, 255),
    gsSPDisplayList(g_impact_atk_gauge_dl),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fist_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_guard_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetPrimColor(0, 0, 192, 32, 32, 160),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_scene_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_decal_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_win_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_NOISE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_debris_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineMode(G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_opa_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_SURF, G_RM_AA_ZB_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_koban_dl[] = {
    gsDPPipeSync(),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_OPA_DECAL, G_RM_AA_ZB_OPA_DECAL2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_missile_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 96),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_afterimage_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_glow_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_missile_trail_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetPrimColor(0, 0, 53, 94, 255, 128),
    gsDPSetCombineMode(G_CC_PRIMITIVE, G_CC_PRIMITIVE),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_sunset_dl[] = {
    gsSPDisplayList(g_impact_atk_fog_dl),
    gsDPSetFogColor(247, 115, 49, 0),
    gsSPFogPosition(990, 1000),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_sky_dark_dl[] = {
    gsSPDisplayList(g_impact_atk_fog_dl),
    gsDPSetFogColor(0, 0, 192, 48),
    gsSPFogPosition(960, 1000),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_sky_dl[] = {
    gsSPDisplayList(g_impact_atk_fog_dl),
    gsDPSetFogColor(0, 168, 255, 16),
    gsSPFogPosition(985, 1000),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_space_dl[] = {
    gsSPDisplayList(g_impact_atk_fog_dl),
    gsDPSetFogColor(0, 0, 0, 16),
    gsSPFogPosition(980, 1000),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_fog_space_glass_dl[] = {
    gsSPDisplayList(g_impact_atk_fog_dl),
    gsDPSetFogColor(0, 0, 0, 16),
    gsSPFogPosition(995, 1000),
    gsSPEndDisplayList(),
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(TEXEL0, K4, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0, TEXEL0, K4, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetPrimColor(0, 0, 144, 144, 144, 128),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_double_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_PCL_SURF, G_RM_AA_ZB_PCL_SURF2),
    gsDPSetAlphaCompare(G_AC_DITHER),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_aura_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0, PRIMITIVE, ENVIRONMENT,
                       TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_spray_dl[] = {
    gsSPDisplayList(g_impact_atk_aura_dl),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 0),
    gsDPSetEnvColor(32, 32, 192, 0),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_spray2_dl[] = {
    gsSPDisplayList(g_impact_atk_aura_dl),
    gsDPSetCombineMode(G_CC_BLENDPEDECALA, G_CC_BLENDPEDECALA),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 0),
    gsDPSetEnvColor(32, 32, 192, 0),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_metal_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_FOG),
    gsDPSetRenderMode(G_RM_FOG_SHADE_A, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(PRIMITIVE, TEXEL0, ENVIRONMENT, TEXEL0, 0, 0, 0, TEXEL0, COMBINED, 0, SHADE, 0, 0, 0, 0,
                       COMBINED),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_shine_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetCombineLERP(PRIMITIVE, TEXEL0, ENVIRONMENT, TEXEL0, 0, 0, 0, TEXEL0, PRIMITIVE, TEXEL0, ENVIRONMENT, TEXEL0,
                       0, 0, 0, TEXEL0),
    gsDPSetEnvColor(160, 160, 160, 0),
    gsDPSetPrimColor(0, 0, 255, 255, 255, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_shine_gold_dl[] = {
    gsSPDisplayList(g_impact_atk_shine_dl),
    gsDPSetEnvColor(192, 192, 192, 0),
    gsDPSetPrimColor(0, 0, 255, 255, 32, 255),
    gsSPEndDisplayList(),
};

Gfx g_impact_atk_shield_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsDPSetRenderMode(G_RM_AA_ZB_TEX_EDGE, G_RM_AA_ZB_TEX_EDGE2),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};
// clang-format on

int impact_atk_rush_fist_create(Task *task, int index, int kind, float scale, int yaw, int pitch)
{
    Task *shot;
    float x;
    float y;
    float z;

    if (kind == 50) {
        x = g_impact_atk_rush_points_left[index].pos.x * 1.5;
        y = g_impact_atk_rush_points_left[index].pos.y * 1.5;
        z = g_impact_atk_rush_points_left[index].pos.z * 1.5;
    } else {
        x = g_impact_atk_rush_points_right[index].pos.x * 1.5;
        y = g_impact_atk_rush_points_right[index].pos.y * 1.5;
        z = g_impact_atk_rush_points_right[index].pos.z * 1.5;
    }

    okutani_rotate_xyz(yaw, pitch - 0x100, 0, &x, &y, &z);
    shot = tsk_create_model_last(
        impact_atk_rush_fist_init, (unsigned int)g_boss3d_uni_anim_B4 + ANIME_KIND_ANIME,
        g_impact_atk_fist_dl, x, y, z, 0, 0x200, 0, scale, scale, scale * 0.8, FILE_BOSS3D_UNI, 0);
    if (shot == NULL) {
        return 0;
    }

    shot->BSrush_fist_yaw = yaw;
    shot->BSrush_fist_pitch = pitch;
    shot->BSbuf02I = 0;
    shot->BSrush_fist_owner = task;

    return 1;
}

void impact_atk_rush_fist_init(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;

    okutani_polar_to_xyz(1000.0f, task->BSrush_fist_yaw, task->BSrush_fist_pitch, &x, &y, &z);
    okutani_set_vel_to(10.0f, x, y, z, task);
    okutani_turn_solid_to(x, y, z, obj);
    task->BStimer = 0;
    obj->time = 1.0f;
    tsk_chg(impact_atk_rush_fist_fly);
}

void impact_atk_rush_fist_fly(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BStimer++ >= 4) {
        task->BSvx = -task->BSvx;
        task->BSvy = -task->BSvy;
        task->BSvz = -task->BSvz;
        impact_atk_afterimage_create(task);
        tsk_chg(impact_atk_rush_fist_back);
    }
}

void impact_atk_rush_fist_back(Task *task, ObjSolid *obj)
{
    boss3d_util_move(task);

    if (task->BStimer-- <= 0) {
        tsk_chg(impact_atk_rush_fist_end);
    }
}

void impact_atk_rush_fist_end(Task *task, ObjSolid *obj)
{
    tsk_kill_self_and_children();
}

void impact_atk_rush_arm(int side, float rise)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *arm;
    int rest;
    int yaw;
    int pitch;
    short yaw_diff;
    short pitch_diff;
    float angle;

    if (side == 50) {
        arm = work->status.left_arm;
        rest = 0x100;
    } else {
        arm = work->status.right_arm;
        rest = 0x300;
    }

    yaw = (work->status.aim_yaw + side) / 360.0f * 1024.0f;
    pitch = work->status.aim_pitch / 360.0f * 1024.0f;

    yaw_diff = yaw - rest;
    if (yaw_diff < -0x1FF) {
        yaw_diff += 0x400;
    }

    yaw_diff *= rise;
    angle = yaw_diff + rest;
    if (angle < 0.0f) {
        angle += 1024.0f;
    }
    if (angle > 1023.0f) {
        angle -= 1024.0f;
    }

    arm->ry = angle;
    pitch_diff = pitch / 2;
    if (pitch_diff < -0x1FF) {
        pitch_diff += 0x400;
    }

    pitch_diff *= rise;
    angle = -pitch_diff;
    if (angle < 0.0f) {
        angle += 1024.0f;
    }
    if (angle > 1023.0f) {
        angle -= 1024.0f;
    }

    arm->rx = angle;
}

int impact_atk_afterimage_create(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *trail;
    ObjSolid *model;
    Gfx *list;

    trail = tsk_create_model_last_from(task->BSrush_fist_owner, impact_atk_afterimage_main,
                                       (unsigned int)g_boss3d_uni_anim_B4 + ANIME_KIND_ANIME,
                                       g_impact_atk_xlu_dl, head->tx, head->ty, head->tz, head->rx,
                                       head->ry, head->rz, head->sx, head->sy, head->sz,
                                       FILE_BOSS3D_UNI, 0);
    if (trail == NULL) {
        return 0;
    }

    model = (ObjSolid *)trail->obj_head;
    model->header.pri = 6;
    model->time = 1.0f;

    trail->BStimer = 25;
    trail->BSafterimage_alpha = 0xE0;
    list = okutani_set_env_color(trail, g_impact_atk_xlu_dl, 0, 0, 0, 0xE0);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    return 1;
}

void impact_atk_afterimage_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    task->BSafterimage_alpha -= 8;

    if (task->BSafterimage_alpha <= 0) {
        task->BSafterimage_alpha = 0;
    }

    list = okutani_set_env_color(task, g_impact_atk_xlu_dl, 0, 0, 0, task->BSafterimage_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (--task->BStimer <= 0) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_rush_hit_main(Task *task, ObjSolid *obj)
{
    Task *toucher;

    if (task->hit == NULL) {
        return;
    }

    toucher = (Task *)task->hit;

    if (task->hit == boss3D_all_work->BOSS_MAIN) {
        if (--task->BStimer <= 0) {
            task->BStimer = 10;
            boss3d_util_clear_hit_2(task);
        }

        if (--task->BSrush_hit_spark_wait <= 0) {
            task->BSrush_hit_spark_wait = 7;
            task->BSrush_hit_side ^= 1;
            impact_atk_rush_sparks(task, task->BSrush_hit_side);
        }

        if (--task->BSrush_hit_sd_wait <= 0) {
            task->BSrush_hit_sd_wait = okutani_rand(600) / 100 + 6;

            if (task->BSrush_hit_sd_alt ^= 1) {
                SdSet2(0x233);
            } else {
                SdSet2(0x232);
            }
        }
    } else {
        boss3d_util_clear_hit_2(task);

        if (toucher->BSguard_flags & BOSS3D_GUARD_HIT_SE) {
            SdSet2(0x231);
        }
    }
}

Task *impact_atk_guard_create(int kind, int port, float scale)
{
    Boss3dControls *state = &boss3D_all_work->controls;
    Task *guard;
    unsigned int id;
    Gfx *list;
    unsigned char arm;
    Obj *head;

    if (kind == 50) {
        arm = 0;
        PRINTF(("GUARD COMANND 1PRESS SET\n"));
    } else {
        arm = 1;
        PRINTF(("GUARD COMANND 2PRESS SET\n"));
    }

    id = (unsigned int)g_boss3d_uni_anim_154 + ANIME_KIND_ANIME;
    list = g_impact_atk_guard_dl;
    guard = tsk_create_model_last(impact_atk_guard_raise, id, list, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                                  scale, scale, scale, FILE_BOSS3D_UNI, 0);
    if (guard != NULL) {
        guard->BSguard_port = port;
        guard->BSguard_released = 0;
        guard->BSguard_arm = arm;
        guard->BSbuf02I = 0;
        guard->BSbuf03I = 0;
        guard->BSbuf04I = 0;
        guard->BStimer = 0;
        impact_atk_guard_place(guard);

#ifdef JAPAN_0
        state->busy[IMPACT_BUSY_LEFT_ARM] = 1;
        state->busy[IMPACT_BUSY_RIGHT_ARM] = 1;
#endif

        state->busy[IMPACT_BUSY_GUARD_HIT] = 0;
        head = guard->obj_head;
        head->pri = 8;
        return guard;
    }

    return NULL;
}

void impact_atk_guard_raise(Task *task, ObjSolid *obj)
{
    float speed = 5.0f;
    float limit = 40.0f;
    Boss3dControls *state = &boss3D_all_work->controls;
    unsigned char done = 0;

    if (impact_atk_is_guard_released(task)) {
        task->BSguard_released = 1;
    }

    task->BSguard_z -= 1.0f;

    if (task->BSguard_wait <= 0) {
        task->BSguard_wait = 0;
        done++;
    }

    task->BSguard_y += speed;

    if (limit <= task->BSguard_y) {
        task->BSguard_y = limit;
        done++;
    }

    if (task->BSguard_arm == 0) {
        task->BSguard_x += speed;

        if (limit <= task->BSguard_x) {
            task->BSguard_x = limit;
            done++;
        }
    } else {
        task->BSguard_x -= speed;

        if (task->BSguard_x <= -40.0f) {
            task->BSguard_x = -40.0f;
            done++;
        }
    }

    impact_atk_guard_place(task);

    if (done == 3) {
        state->busy[IMPACT_BUSY_GUARD_HIT] = 0;
        tsk_chg(impact_atk_guard_wait);
    }
}

void impact_atk_guard_wait(Task *task, ObjSolid *obj)
{
    int timer = task->BStimer;
    Boss3dControls *state = &boss3D_all_work->controls;

    if (timer != 0) {
        task->BStimer = timer - 1;
    }
    if (impact_atk_is_guard_released(task) || boss3d_util_is_boss_hp_empty()
        || boss3d_util_is_oil_empty()) {
        task->BSguard_released = 1;
    }

    if (task->BSguard_released) {
        state->busy[IMPACT_BUSY_GUARD] = 1;
        state->busy[IMPACT_BUSY_GUARD_HIT] = 0;
        tsk_chg(impact_atk_guard_lower);
    } else if (state->busy[IMPACT_BUSY_GUARD_HIT]) {
        tsk_chg(impact_atk_guard_hold);
    }
}

void impact_atk_guard_lower(Task *task, ObjSolid *obj)
{
    Boss3dControls *state;

    if (task->BStimer != 0) {
        task->BSguard_y -= 15.0f;

        if (task->BSguard_arm == 0) {
            task->BSguard_x -= 15.0f;
        } else {
            task->BSguard_x += 15.0f;
        }

        state->time = 0;
    } else {
        task->BSguard_y -= 5.0f;

        if (task->BSguard_arm == 0) {
            task->BSguard_x -= 5.0f;
        } else {
            task->BSguard_x += 5.0f;
        }
    }

    if (task->BSguard_y <= 0.0f) {
        state = &boss3D_all_work->controls;
        state->busy[IMPACT_BUSY_GUARD] = 0;
        state->busy[IMPACT_BUSY_GUARD_HIT] = 0;

#ifdef JAPAN_0
        state->busy[IMPACT_BUSY_LEFT_ARM] = 0;
        state->busy[IMPACT_BUSY_RIGHT_ARM] = 0;
#endif

        tsk_kill_self_and_children();
    } else {
        impact_atk_guard_place(task);
    }
}

void impact_atk_guard_hold(Task *task, ObjSolid *obj)
{
    Boss3dControls *state;

    task->BSguard_z += 4.0f;

    if (10.0f <= task->BSguard_z) {
        state->busy[IMPACT_BUSY_GUARD_HIT] = 0;
        task->BStimer = 40;
        tsk_chg(impact_atk_guard_raise);
    }

    task->BSguard_y -= 5.0f;

    if (task->BSguard_y <= 30.0f) {
        task->BSguard_y = 30.0f;
    }

    if (task->BSguard_arm == 0) {
        task->BSguard_x -= 1.0f;

        if (task->BSguard_x <= 35.0f) {
            task->BSguard_x = 35.0f;
        }
    } else {
        task->BSguard_x += 1.0f;

        if (-35.0f <= task->BSguard_x) {
            task->BSguard_x = -35.0f;
        }
    }

    impact_atk_guard_place(task);
}

void impact_atk_guard_nop(void) {}

void impact_atk_guard_end(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    boss3d_util_clear_hit(task);

    if (state->busy[IMPACT_BUSY_GUARD] == 0) {
        tsk_kill_self_and_children();
    }
}

int impact_atk_is_guard_released(Task *task)
{
    if (!(g_sys->controller[task->BSguard_port].btn_held_down & (L_CBUTTONS | R_CBUTTONS))) {
        return 1;
    }

    return 0;
}

void impact_atk_guard_place(Task *task)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *impact = work->status.impact_model;
    float x;
    float y;
    float z;
    unsigned short angle;
    float degrees = work->status.aim_yaw;

    if (degrees < 0.0f) {
        degrees = work->status.aim_yaw + 360.0f;
    }

    x = task->BSguard_x + (g_impact_atk_guard_offsets + task->BSguard_arm)->x;
    y = task->BSguard_y + (g_impact_atk_guard_offsets + task->BSguard_arm)->y;
    z = task->BSguard_z + (g_impact_atk_guard_offsets + task->BSguard_arm)->z;
    angle = degrees / 360.0f * 1024.0f;
    okutani_rotate_xyz(0, angle, 0, &x, &y, &z);

    model->tx = impact->tx + x;
    model->ty = impact->ty + y;
    model->tz = impact->tz + z;
    model->rx = 0x3B0;
    model->ry = g_impact_atk_guard_angles[task->BSguard_arm] + angle + 0x200;
    model->rz = 0;
}

int impact_atk_kick_create(float size, int side)
{
    Boss3d *work = boss3D_all_work;
    Boss3dStatus *status = &boss3D_all_work->status;
    Task *grow;
    ObjSolid *solid;
    float degrees;
    float x;
    float y;
    float z;
    unsigned short angle;
    float yaw;
    float scale = size;
    unsigned int list;
    unsigned int *shape;

    degrees = status->aim_yaw;

    if (side == 0) {
        if (degrees < 0) {
            side = 1;
        } else {
            side = -1;
        }
    }

    if (side > 0) {
        degrees = status->aim_yaw + 360.0f;
        x = 15.0f;
        list = (unsigned int)g_boss3d_uni_anim_634 + ANIME_KIND_ANIME;
        shape = g_boss3d_uni_hit_1F80;
    } else {
        x = -15.0f;
        list = (unsigned int)g_boss3d_uni_anim_7D8 + ANIME_KIND_ANIME;
        shape = g_boss3d_uni_hit_20DC;
    }

    y = -30.0f;
    z = -38.0f;
    angle = degrees / 360.0f * 1024.0f;
    yaw = (angle + 0x200) - status->aim_yaw / 2;
    okutani_rotate_xyz(0, angle, 0, &x, &y, &z);

    grow = tsk_create_model_last(impact_atk_kick_main, list, g_impact_atk_decal_dl, x, y, z, 0, yaw,
                                 0, scale, scale, scale, FILE_BOSS3D_UNI, 0);
    if (grow == NULL) {
        PRINTF(("HYAKU ZAN SLD OVER\n"));
    } else {
        grow->BStimer = 0;
        grow->hit_flags = HIT_FLAG_ATK;
        grow->hit_ref = (unsigned int)shape;
        grow->hit_kind = HIT_KIND_IMPACT_KICK;
        grow->BSbuf01_fl = 0.0f;
        grow->BSkick_frame = 0.0f;

        solid = (ObjSolid *)grow->obj_head;
        vpak_set_duration(0, 3);
        PRINTF(("sld->tx = %f, sld->ty = %f, sld->tz = %f, sld->ry = %08x\n", solid->tx, solid->ty,
                solid->tz, solid->ry));
        vpak_action(0, VPAK_START, -1);

        return 1;
    }

    return 0;
}

void impact_atk_kick_main(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    float speed;

    if (boss3d_util_get_hit(task)) {
        boss3d_util_clear_hit(task);
        task->BStimer = 20;
        SdSet2(0x245);
        vpak_set_duration(0, 10);
        vpak_action(0, VPAK_START, -1);
    }

    if (task->BStimer == 0) {
        task->BSkick_frame += 0.5;
        task->hit_flags = HIT_FLAG_ATK;
    } else {
        task->hit_flags = 0;
        task->BStimer--;
        task->BSkick_frame += 0.2;
    }

    if (task->BSkick_frame <= 10.0) {
        speed = 5.0f / 11;
    } else if (task->BSkick_frame > 17.0) {
        task->hit_flags = 0;
        speed = -0.625f;
    } else {
        task->hit_flags = 0;
        speed = 0.0f;
    }

    work->status.fov_kick += speed;
    obj->ty += 5.0f;

    if (-25.0f <= obj->ty) {
        obj->ty = -25.0f;
    }

    if (25.0f <= task->BSkick_frame) {
        task->BSkick_frame = 25.0f;
        tsk_chg(impact_atk_kick_end);
    }

    if (task->BSkick_frame > 9.0 && task->BSkick_frame < 10.0) {
        obj->time = 9.0f;
    } else {
        obj->time = task->BSkick_frame;
    }
}

void impact_atk_kick_end(Task *task, ObjSolid *obj)
{
    Boss3dControls *state = &boss3D_all_work->controls;

    boss3D_all_work->status.fov_kick = 0.0f;
    state->busy[IMPACT_BUSY_KICK] = 0;
    tsk_kill_self_and_children();
}

int impact_atk_nga_hou_create(float size, int player, int hold_time)
{
    Task *blast;
    ObjSolid *head;
    Boss3d *work = boss3D_all_work;
    Task *impact = work->status.sight_task;
    ObjSolid *model;
    float z;
    float x;
    float offset_z;

    head = (ObjSolid *)impact->obj_head;
    okutani_polar_to_xy(-30.0f, head->ry - 0x100, &x, &offset_z);

    z = offset_z - 2.4;
    blast = tsk_create_model_last_from(boss3D_all_work->effect_task, impact_atk_nga_hou_launch,
                                       ANIME_MODEL(g_boss3d_uni_dl_AD60), g_impact_atk_glow_dl, x,
                                       size * -21.0, z, 0, head->ry, 0, 0.0f, 0.0f, 0.0f,
                                       FILE_BOSS3D_UNI, 0);
    if (blast != NULL) {
        blast->BSnga_hou_yaw = head->ry;
        blast->BSnga_hou_roll = 0;
        blast->BSnga_hou_stretch = 0;
        blast->BSnga_hou_size = size;
        blast->BSnga_hou_alpha = 0xFF;
        blast->BSnga_hou_pl = player;
        blast->BSnga_hou_shot = 0;
        blast->BSnga_hou_hold = hold_time;
        blast->hit_flags = 0;
        blast->hit_ref = -1;
        blast->hit_kind = HIT_KIND_IMPACT_NGA_HOU;
        blast->atk_radius = 45;
        blast->atk_offset_y = 0;
        blast->atk_offset_z = 0;

        model = (ObjSolid *)blast->obj_head;
        model->header.pri = 6;
        return 1;
    }

    return 0;
}

void impact_atk_nga_hou_launch(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Task *source;
    ObjSolid *aim;
    short t_kaku;
    short y_kaku;
    float x;
    float y;
    float z;

    if (task->BSnga_hou_pl == 0) {
        source = work->status.sight_task;
    } else {
        source = work->status.sight2_task;
    }

    aim = (ObjSolid *)source->obj_head;
    t_kaku = 0x400 - aim->rx;
    y_kaku = aim->ry - 0x100;
    okutani_polar_to_xyz(400.0f, t_kaku, y_kaku, &x, &y, &z);
    PRINTF(("NGA HOU t_kaku = %08x, y_kaku = %08x\n", t_kaku, y_kaku));
    okutani_set_vel_to(20.0f, x, y, z, task);

    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSnga_hou_roll);
    task->BStimer = 0;
    vpak_set_duration(0, 100);
    vpak_action(0, VPAK_START, 0x11111111);
    tsk_chg(impact_atk_nga_hou_charge);
}

void impact_atk_nga_hou_charge(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    AnimeLight *lights = work->lights;

    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSnga_hou_roll);

    if (task->BStimer < 0x38) {
        if (task->BStimer == 1) {
            SdSet2(0x11E);
        }

        task->BStimer++;

        if (g_sys->stage_nai_no != BOSS3D_ROOM_BALBERRA || boss3D_all_work->transformed != 0) {
            if ((lights[2].col[0] -= 4) == 0 || lights[2].col[0] > 255) {
                lights[2].col[0] = 0;
            }
            if ((lights[2].col[1] -= 4) == 0 || lights[2].col[1] == 256) {
                lights[2].col[1] = 0;
            }
            if ((lights[2].col[2] -= 4) == 0 || lights[2].col[2] == 256) {
                lights[2].col[2] = 0;
            }
        }
    } else {
        obj->sx += 0.03;
        obj->sy += 0.03;
        obj->sz += 0.03;

        if (task->BSnga_hou_size <= obj->sx) {
            obj->sx = task->BSnga_hou_size;
            obj->sy = task->BSnga_hou_size;
            obj->sz = task->BSnga_hou_size;

            impact_atk_echo_create(task);
            impact_atk_nga_hou_scale(task);
            work->status.reaction = IMPACT_REACTION_NGA_HOU_SWAY;
            task->hit_flags = HIT_FLAG_ATK;
            SdSet2(0x11F);
            state->busy[IMPACT_BUSY_NGA_HOU] = 2;
            vpak_set_duration(0, 100);
            vpak_action(0, VPAK_START, 0x33333333);
            tsk_chg(impact_atk_nga_hou_fly);
        }

        impact_atk_nga_hou_update_alpha(task, task->BSnga_hou_size);
    }
}

void impact_atk_nga_hou_fly(Task *task, ObjSolid *obj)
{
    Task *blast = task;
    ObjSolid *model = obj;
    Task *source = boss3D_all_work->status.sight2_task;
    Task *boss = blast;
    Task *header = blast;
    float dist;
    int time;
    int kind;
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &work->controls;

    boss3d_battle_add_gauge(-1);
    boss3d_util_move(boss);
    model->sy += 0.2;

    if (model->sy >= 2.8) {
        model->sy = 2.8f;
    }

    blast->BSnga_hou_roll += 0x20;
    okutani_align_solid(model, boss->BSvx, boss->BSvy, boss->BSvz, blast->BSnga_hou_roll);
    blast->BSnga_hou_stretch += 20;
    impact_atk_nga_hou_scale(blast);

    if ((kind = impact_atk_nga_hou_hit(blast)) == 1) {
        boss->BSvx = boss->BSvx / 10.0f;
        boss->BSvy = boss->BSvy / 10.0f;
        boss->BSvz = boss->BSvz / 10.0f;
#ifdef EUROPE
        boss->BStimer = 110;
#else
        boss->BStimer = 150;
#endif
        boss->BStimer2 = 0;

        state->busy[IMPACT_BUSY_NGA_HOU] = 5;
        boss3D_all_work->demo_lock = 2;
        boss3D_all_work->in_demo = 1;
        boss3D_all_work->letterbox_x0 = 10;
        boss3D_all_work->letterbox_y0 = 54;
        boss3D_all_work->letterbox_x1 = 310;
        boss3D_all_work->letterbox_y1 = 184;

        impact_atk_nga_hou_catch(blast);
        impact_atk_nga_hou_cam(blast);
        impact_atk_aura_create(header, 0.0f);

        vpak_set_duration(0, 150);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        tsk_chg(impact_atk_nga_hou_push);
    } else if ((kind = impact_atk_nga_hou_hit(blast)) == 2) {
#ifdef EUROPE
        boss->BStimer = 110;
#else
        boss->BStimer = 150;
#endif
        boss->BStimer2 = 0;
        state->busy[IMPACT_BUSY_NGA_HOU] = 5;
        impact_atk_aura_create(header, 0.0f);
        vpak_set_duration(0, 150);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        tsk_chg(impact_atk_nga_hou_held);
    } else if ((kind = impact_atk_nga_hou_hit(blast)) == 3) {
        header->hit_kind = HIT_KIND_IMPACT_NGA_HOU_BURST;
        time = blast->BSnga_hou_hold;
        if (time > 0) {
            boss->BStimer = time;
            vpak_set_duration(0, time + 50);
            vpak_action(0, VPAK_START, 0xAAAAAAAA);
        } else {
            boss->BStimer = 120;
            vpak_set_duration(0, 170);
            vpak_action(0, VPAK_START, 0xAAAAAAAA);
        }

        tsk_chg(impact_atk_nga_hou_burst);
    } else if ((kind = impact_atk_nga_hou_hit(blast)) == 4) {
        header->hit_kind = HIT_KIND_IMPACT_NGA_HOU_BURST;
#ifdef EUROPE
        boss->BStimer = 110;
#else
        boss->BStimer = 150;
#endif
        boss->BStimer2 = 0;
        state->busy[IMPACT_BUSY_NGA_HOU] = 5;
        impact_atk_aura_create(header, 0.0f);
        vpak_set_duration(0, 150);
        vpak_action(0, VPAK_START, 0xAAAAAAAA);
        tsk_chg(impact_atk_nga_hou_held);
    } else {
        boss3d_util_clear_hit(header);
        dist = okutani_task_dist(header, source);
        if (dist > 2000.0f) {
            header->hit_kind = HIT_KIND_IMPACT_NGA_HOU_BURST;
            time = blast->BSnga_hou_hold;
            if (time > 0) {
                boss->BStimer = time;
                vpak_set_duration(0, time);
                vpak_action(0, VPAK_START, 0x22222222);
            } else {
                boss->BStimer = 50;
                vpak_set_duration(0, 50);
                vpak_action(0, VPAK_START, 0x22222222);
            }

            tsk_chg(impact_atk_nga_hou_burst);
        }
    }
}

void impact_atk_nga_hou_push(Task *task, ObjSolid *obj)
{
    Task *boss = task;
    ImpactAtkNgaHouView *view;
    ObjSolid *target;

    boss3d_battle_add_gauge(-1);

    if (boss->BStimer < 31) {
        view = &g_impact_atk_nga_hou_views[task->BSnga_hou_shot];
        task->BSnga_hou_cam_dist += view->dist_speed;
        task->BSnga_hou_cam_height += view->height_speed;
        task->BSnga_hou_cam_turn += view->turn_speed;
    }

    boss3d_util_cam_follow(obj, task->BSnga_hou_cam_dist, task->BSnga_hou_cam_height,
                           task->BSnga_hou_cam_turn);
    target = (ObjSolid *)boss3D_all_work->BOSS_MAIN->obj_head;

    if (++boss->BStimer2 == 7) {
        boss->BStimer2 = 0;
        impact_atk_wake_create(boss);
    }

    if (boss->BStimer2 == 0 || boss->BStimer2 == 5) {
        impact_atk_effect_scatter_create(boss, IMPACT_ATK_SCATTER_EXPLOSION, 0.4f, 0.3f, target->tx,
                                         target->ty + 40.0f, target->tz, 80.0f, 80.0f, 80.0f);
    }

    if (boss->BStimer2 == 3) {
        impact_atk_effect_scatter_create(boss, IMPACT_ATK_SCATTER_SMOKE_DARK, 0.5f, 0.2f,
                                         target->tx, target->ty + 40.0f, target->tz, 80.0f, 80.0f,
                                         80.0f);
    }

    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, boss->BSvx, boss->BSvy, boss->BSvz, task->BSnga_hou_roll);

    if (impact_atk_nga_hou_catch(task)) {
        boss3d_util_move(boss);
        task->BSnga_hou_stretch += 2;
        impact_atk_nga_hou_scale(task);
    }

    if (--boss->BStimer <= 0) {
        boss->BStimer = 0;
        vpak_set_duration(0, 50);
        vpak_action(0, VPAK_START, 0x22222222);
        tsk_chg(impact_atk_nga_hou_burst);
    }
}

void impact_atk_nga_hou_burst(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;
    ObjSolid *target = (ObjSolid *)work->BOSS_MAIN->obj_head;

    boss3d_battle_add_gauge(-1);
    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSnga_hou_roll);

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 5) {
        task->BSnga_hou_cam_dist += g_impact_atk_nga_hou_views[task->BSnga_hou_shot].dist_speed;
        task->BSnga_hou_cam_height += g_impact_atk_nga_hou_views[task->BSnga_hou_shot].height_speed;
        task->BSnga_hou_cam_turn += g_impact_atk_nga_hou_views[task->BSnga_hou_shot].turn_speed;
        boss3d_util_cam_follow(obj, task->BSnga_hou_cam_dist, task->BSnga_hou_cam_height,
                               task->BSnga_hou_cam_turn);

        if (++task->BStimer2 == 7) {
            task->BStimer2 = 0;
            impact_atk_wake_create(task);
        }

        if (task->BStimer2 == 0 || task->BStimer2 == 5) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.4f, 0.3f,
                                             target->tx, target->ty + 40.0f, target->tz, 80.0f,
                                             80.0f, 80.0f);
        }

        if (task->BStimer2 == 3) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_DARK, 0.5f, 0.2f,
                                             target->tx, target->ty + 40.0f, target->tz, 80.0f,
                                             80.0f, 80.0f);
        }
    }

    if (task->BStimer == 0) {
        vpak_set_duration(0, 50);
        vpak_action(0, VPAK_START, 0x11111111);
    }

    if (--task->BStimer < 0) {
        if (state->busy[IMPACT_BUSY_NGA_HOU] == 5) {
            if (task->BStimer == -25) {
                impact_atk_ring_create(task, obj->tx, obj->ty, obj->tz);
            }
            if (task->BStimer == -50) {
                state->busy[IMPACT_BUSY_NGA_HOU] = 10;
            }
        } else if (state->busy[IMPACT_BUSY_NGA_HOU] == 2) {
            state->busy[IMPACT_BUSY_NGA_HOU] = 3;
        }

        obj->sx -= 0.03;
        obj->sz -= 0.03;

        if (obj->sx <= 0.0f) {
            task->BStimer = (state->busy[IMPACT_BUSY_NGA_HOU] == 10) ? 40 : 0;
            work->status.reaction = IMPACT_REACTION_NONE;
            task->BStimer2 = 7;
            obj->sx = 0.0f;
            obj->sz = 0.0f;
            tsk_chg(impact_atk_nga_hou_end);
        }

        impact_atk_nga_hou_update_alpha(task, task->BSnga_hou_size);
    }
}

void impact_atk_nga_hou_end(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    ObjSolid *target;
    Boss3dControls *state = &boss3D_all_work->controls;
    AnimeLight *lights = work->lights;
    AnimeLight *goals = work->light_goals;

    target = (ObjSolid *)work->BOSS_MAIN->obj_head;

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 10) {
        if (--task->BStimer2 == 0) {
            impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.4f, 0.3f,
                                             target->tx, target->ty + 40.0f, target->tz, 80.0f,
                                             80.0f, 80.0f);
        }

        boss3d_util_cam_follow(obj, task->BSnga_hou_cam_dist, task->BSnga_hou_cam_height,
                               task->BSnga_hou_cam_turn);
    }

    if (task->BStimer >= 0) {
        task->BStimer--;
    } else if (boss3d_util_light_color_to(2, 4)) {
        PRINTF(("blw[2].colr = %08x,blw[2].colg = %08x,blw[2].colb = %08x\n", lights[2].col[0],
                lights[2].col[1], lights[2].col[2]));
        PRINTF(("blwb[2].colr = %08x,blwb[2].colg = %08x,blwb[2].colb = %08x\n\n", goals[2].col[0],
                goals[2].col[1], goals[2].col[2]));

        if (state->busy[IMPACT_BUSY_NGA_HOU] == 10) {
            boss3D_all_work->demo_lock = 0;
            boss3D_all_work->in_demo = 0;
            state->busy[IMPACT_BUSY_NGA_HOU] = 0;
            tsk_kill_self_and_children();
        } else {
            state->busy[IMPACT_BUSY_NGA_HOU] = 0;
            tsk_kill_self_and_children();
        }
    }
}

void impact_atk_nga_hou_held(Task *task, ObjSolid *obj)
{
    boss3d_battle_add_gauge(-1);

    if (++task->BStimer2 == 7) {
        task->BStimer2 = 0;
        impact_atk_wake_create(task);
    }

    if (task->BStimer2 == 0 || task->BStimer2 == 5) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.4f, 0.3f, obj->tx,
                                         obj->ty, obj->tz, 80.0f, 80.0f, 80.0f);
    }
    if (task->BStimer2 == 3) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_DARK, 0.5f, 0.2f, obj->tx,
                                         obj->ty, obj->tz, 80.0f, 80.0f, 80.0f);
    }

    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSnga_hou_roll);

    if (--task->BStimer <= 0) {
        task->BStimer = 50;
        tsk_chg(impact_atk_nga_hou_held_burst);
    }
}

void impact_atk_nga_hou_held_burst(Task *task, ObjSolid *obj)
{
    Boss3d *work = boss3D_all_work;
    Boss3dControls *state = &boss3D_all_work->controls;

    boss3d_battle_add_gauge(-1);
    task->BSnga_hou_roll += 0x20;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BSnga_hou_roll);

    if (++task->BStimer2 == 7) {
        task->BStimer2 = 0;
        impact_atk_wake_create(task);
    }

    if (task->BStimer2 == 0 || task->BStimer2 == 5) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_EXPLOSION, 0.4f, 0.3f, obj->tx,
                                         obj->ty + 40.0f, obj->tz, 80.0f, 80.0f, 80.0f);
    }

    if (task->BStimer2 == 3) {
        impact_atk_effect_scatter_create(task, IMPACT_ATK_SCATTER_SMOKE_DARK, 0.5f, 0.2f, obj->tx,
                                         obj->ty + 40.0f, obj->tz, 80.0f, 80.0f, 80.0f);
    }

    if (state->busy[IMPACT_BUSY_NGA_HOU] == 5) {
        if (task->BStimer == -25) {
            impact_atk_ring_create(task, obj->tx, obj->ty, obj->tz);
        }
        if (task->BStimer == -50) {
            state->busy[IMPACT_BUSY_NGA_HOU] = 11;
        }
    }

    if (task->BStimer == 0) {
        vpak_set_duration(0, 50);
        vpak_action(0, VPAK_START, 0x11111111);
    }

    if (--task->BStimer < 0) {
        obj->sx -= 0.03;
        obj->sz -= 0.03;

        if (obj->sx <= 0.0f) {
            work->status.reaction = IMPACT_REACTION_NONE;
            task->BStimer2 = 7;
            obj->sx = 0.0f;
            obj->sz = 0.0f;
            tsk_chg(impact_atk_nga_hou_end);
        }

        impact_atk_nga_hou_update_alpha(task, task->BSnga_hou_size);
    }
}

unsigned short impact_atk_nga_hou_update_alpha(Task *task, float size)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Gfx *list;
    int a;
    float alpha = model->sx / size * 200.0;

    PRINTF(("PORI BAKU SIZE = %f\n", size));

    if (alpha > 255.0f) {
        alpha = 200.0f;
    }
    if (alpha < 30.0f) {
        alpha = 30.0f;
    }

    a = alpha;
    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0, 0, 0, a);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    return alpha;
}

unsigned short impact_atk_echo_update_alpha(Task *task, float size)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *second;
    Gfx *list;
    float alpha = model->sx / size * 200.0;

    if (alpha > 255.0f) {
        alpha = 200.0f;
    }
    if (alpha < 30.0f) {
        alpha = 30.0f;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0, 0, 0, alpha);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    second = (ObjSolid *)model->header.next;
    if (second != NULL) {
        list = okutani_set_env_color_2(task, g_impact_atk_double_dl, 0x7F, 0x7F, 0, alpha);
        second->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    return alpha;
}

int impact_atk_nga_hou_hit(Task *task)
{
    Task *hit;
    int result;
    ObjSolid *model;
    float x = 0;
    float y = 0;
    float z = 0;

    hit = boss3d_util_get_hit_2(task);
    model = (ObjSolid *)task->obj_head;

    if (hit == boss3D_all_work->BOSS_MAIN && !(hit->BSguard_flags & BOSS3D_GUARD_ALL)) {
        if (hit->BSguard_flags & BOSS3D_GUARD_NGA_HOU) {
            SdSet2(0x2A8);
            return 2;
        }

        SdSet2(0x120);
        return 1;
    }

    if (hit != NULL && (hit->BSguard_flags & BOSS3D_GUARD_NGA_HOU_PART)) {
        sd_location_play_solid(0x2A8, &boss3D_all_work->view, model);
        return 2;
    }

    boss3d_util_clear_hit(task);
    okutani_calc_vel_to(30.0f, task->BSvx, task->BSvy, task->BSvz, &x, &y, &z);
    x += model->tx;
    y += model->ty;
    z += model->tz;

    if (boss3d_util_check_floors_at(task, x, y, z)) {
        switch (g_sys->stage_nai_no) {
            case BOSS3D_ROOM_CONGRATULATIONS:
            case BOSS3D_ROOM_KASHIWAGI:
            case BOSS3D_ROOM_TAISANBA:
            case BOSS3D_ROOM_MOMO:
            default:
                result = 3;
                break;
            case BOSS3D_ROOM_BALBERRA:
                sd_location_play_solid(0x2A8, &boss3D_all_work->view, model);
                result = 4;
                break;
        }

        return result;
    }

    return 0;
}

int impact_atk_nga_hou_catch(Task *task)
{
    int inside = 1;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    switch (g_sys->stage_nai_no) {
        case BOSS3D_ROOM_CONGRATULATIONS:
        case BOSS3D_ROOM_BALBERRA:
        default:
            inside = 0;
            break;

        case BOSS3D_ROOM_KASHIWAGI:
            if (model->tx <= -430.0) {
                model->tx = -430.0f;
                inside = 0;
            }

            if (model->tx >= 430.0) {
                model->tx = 430.0f;
                inside = 0;
            }

            if (model->tz <= -2000.0) {
                model->tz = -2000.0f;
                inside = 0;
            }

            if (model->ty <= -130.0) {
                model->ty = -130.0f;
                inside = 0;
            }
            break;

        case BOSS3D_ROOM_TAISANBA:
            if (model->tx <= -600.0f) {
                model->tx = -600.0f;
                inside = 0;
            }

            if (model->tx >= 600.0f) {
                inside = 0;
                model->tx = 600.0f;
            }

            if (model->tz <= -2000.0f) {
                model->tz = -2000.0f;
                inside = 0;
            }
            break;

        case BOSS3D_ROOM_MOMO:
            if (model->tx <= -1000.0f) {
                model->tx = -1000.0f;
                inside = 0;
            }

            if (model->tx >= 1000.0f) {
                inside = 0;
                model->tx = 1000.0f;
            }

            if (model->tz <= -2000.0f) {
                inside = 0;
                model->tz = -2000.0f;
            }
            break;
    }

    return inside;
}

void impact_atk_nga_hou_cam(Task *task)
{
    ImpactAtkNgaHouView *view;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Task *boss = boss3D_all_work->BOSS_MAIN;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    switch (g_sys->stage_nai_no) {
        case BOSS3D_ROOM_CONGRATULATIONS:
        case BOSS3D_ROOM_KASHIWAGI:
        default:
            task->BSnga_hou_shot = okutani_rand(4);
            if (task->BSnga_hou_shot == 4) {
                task->BSnga_hou_shot = 0;
            }
            if (boss_model->tx <= -300.0) {
                task->BSnga_hou_shot = 5;
            }
            if (300.0 <= boss_model->tx) {
                task->BSnga_hou_shot = 4;
            }

            if (boss_model->tz <= -1500.0) {
                if (okutani_rand(40) > 20) {
                    task->BSnga_hou_shot = 4;
                } else {
                    task->BSnga_hou_shot = 5;
                }
            }
            break;

        case BOSS3D_ROOM_TAISANBA:
            if (taisanba_is_underwater() == 0) {
                task->BSnga_hou_shot = okutani_rand_bool();
            } else {
                task->BSnga_hou_shot = okutani_rand_bool() + 2;
            }
            break;

        case BOSS3D_ROOM_BALBERRA:
            if (okutani_rand(40) > 20) {
                task->BSnga_hou_shot = 6;
            } else {
                task->BSnga_hou_shot = 7;
            }
            break;

        case BOSS3D_ROOM_MOMO:
            task->BSnga_hou_shot = okutani_rand(4);
            if (task->BSnga_hou_shot == 4) {
                task->BSnga_hou_shot = 0;
            }
            break;
    }

    view = &g_impact_atk_nga_hou_views[task->BSnga_hou_shot];
    task->BSnga_hou_cam_dist = view->distance;
    task->BSnga_hou_cam_height = view->height;
    task->BSnga_hou_cam_turn = view->turn;
    boss3d_util_cam_follow(model, task->BSnga_hou_cam_dist, task->BSnga_hou_cam_height,
                           task->BSnga_hou_cam_turn);
}

void impact_atk_nga_hou_scale(Task *task)
{
    Task *next = task->next;
    ObjSolid *model = (ObjSolid *)next->obj_head;

    model->sy = task->BSnga_hou_stretch / 100.0;
}

int impact_atk_echo_create(Task *task)
{
    Task *echo;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *copy;
    unsigned int id = ANIME_MODEL(g_boss3d_uni_dl_AFA0);

    echo = tsk_create_model(impact_atk_echo_main, id, g_impact_atk_glow_dl, model->tx, model->ty,
                            model->tz, model->rx, model->ry, model->rz, model->sx, model->sy,
                            model->sz, FILE_BOSS3D_UNI, 0);
    if (echo != NULL) {
        echo->BSvx = task->BSvx / 5;
        echo->BSvy = task->BSvy / 5;
        echo->BSvz = task->BSvz / 5;
        echo->BSecho_source = task;
        model = (ObjSolid *)echo->obj_head;
        model->header.pri = 6;

        copy = okutani_add_solid(echo, id, g_impact_atk_double_dl, model->tx, model->ty, model->tz,
                                 model->rx, model->ry, model->rz, model->sx / 2, model->sy / 2,
                                 model->sz / 2, FILE_BOSS3D_UNI, 0);
        if (copy != NULL) {
            copy->header.pri = 6;
            return 1;
        }

        tsk_kill_with_children(echo);
        return 0;
    }

    return 0;
}

void impact_atk_echo_main(Task *task, ObjSolid *obj)
{
    Task *source = task->BSecho_source;
    ObjSolid *source_model = (ObjSolid *)source->obj_head;
    ObjSolid *copy = (ObjSolid *)obj->header.next;

    okutani_align_solid(obj, source->BSvx, source->BSvy, source->BSvz, source->BSnga_hou_roll);
    task->hit_flags = HIT_FLAG_ATK;
    task->hit_kind = HIT_KIND_IMPACT_NGA_HOU_BURST;
    boss3d_util_clear_hit_2(task);
    obj->sx = source_model->sx;
    obj->sz = source_model->sz;
    impact_atk_echo_update_alpha(task, source->BSnga_hou_size);

    if (copy != NULL) {
        okutani_copy_solid_transform(obj, copy);
        copy->sx /= 2;
        copy->sz /= 2;
    }
}

int impact_atk_hit_mark_create(Task *task, float x, float y, float z, float scale)
{
    Task *puff;
    ObjSolid *model;
    Gfx *list;

    if ((puff = tsk_create_model_from(task, impact_atk_hit_mark_main,
                                      (unsigned int)g_boss3d_uni_anim_1C50 + ANIME_KIND_ANIME, NULL,
                                      x, y, z, 0x8000, 0x8000, 0x8000, scale, scale, scale,
                                      FILE_BOSS3D_UNI, 0))
        != NULL) {
        model = (ObjSolid *)puff->obj_head;
        puff->BShit_mark_alpha = 255;
        model->header.pri = 6;
        boss3d_util_anim_set(model, &g_impact_atk_hit_mark_anim);
        list = okutani_set_env_color(puff, g_impact_atk_glow_dl, 0, 0, 0, 255);
        model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

void impact_atk_hit_mark_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    task->BShit_mark_alpha -= 6;
    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0, 0, 0, task->BShit_mark_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (boss3d_util_anim_play(obj, 40.0f) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_rush_sparks(Task *task, unsigned char side)
{
    Boss3d *work = boss3D_all_work;
    short yaw;
    short pitch;
    float x;
    float y;
    float z;
    Vec3f vel;

    yaw = (short)(work->status.aim_yaw / 360.0f * 1024.0f) + 0x100;
    yaw += okutani_rand(40) - 20;
    pitch = 0x400 - (short)(work->status.aim_pitch / 360.0f * 1024.0f);
    pitch += okutani_rand(30) - 10;
    okutani_polar_to_xyz(200.0f, pitch, yaw, &x, &y, &z);
    vel.y = okutani_rand(3) + 2.0;
    vel.x = okutani_rand(6) - 3.0;
    vel.z = 0.0f;

    if (side == 0) {
        impact_atk_explosion_fall_create(task, 0.4f, x, y, z, vel.x, vel.y, vel.z);
    } else {
        impact_atk_explosion_2_fall_create(task, 0.4f, x, y, z, vel.x, vel.y, vel.z);
    }
}

Task *impact_atk_effect_scatter_create(Task *boss, unsigned char kind, float scale,
                                       float scale_spread, float x, float y, float z,
                                       float spread_x, float spread_y, float spread_z)
{
    Task *task;

    scale += (float)(okutani_rand(ABS(scale_spread) * 1000.0) / 1000.0 - scale_spread * 0.5);
    x += (float)(okutani_rand(ABS(spread_x) * 100.0f) / 100.0 - spread_x * 0.5);
    y += (float)(okutani_rand(ABS(spread_y) * 100.0f) / 100.0 - spread_y * 0.5);
    z += (float)(okutani_rand(ABS(spread_z) * 100.0f) / 100.0 - spread_z * 0.5);

    switch (kind) {
        default:
        case IMPACT_ATK_SCATTER_EXPLOSION:
            task = impact_atk_explosion_create(boss, scale, x, y, z, 0, 0, 0);
            break;
        case IMPACT_ATK_SCATTER_SMOKE_WHITE:
            task = impact_atk_smoke_create(boss, scale, x, y, z, 0, 0, 0, 0xFF, 0xFF, 0xFF);
            break;
        case IMPACT_ATK_SCATTER_FLASH:
            task = impact_atk_flash_create(boss, scale, x, y, z, 0, 0, 0);
            break;
        case IMPACT_ATK_SCATTER_SMOKE_DARK:
            task = impact_atk_smoke_create(boss, scale, x, y, z, 0, 2, 0, 0x20, 0x20, 0x20);
            break;
        case IMPACT_ATK_SCATTER_EXPLOSION_FRONT:
            task = impact_atk_explosion_front_create(boss, scale, x, y, z, 0, 0, 0);
            break;
        case IMPACT_ATK_SCATTER_BUBBLE:
            task = impact_atk_bubble_create(boss, scale, x, y, z, boss->BSvx / 2, boss->BSvy / 2,
                                            boss->BSvz / 2);
            break;
        case IMPACT_ATK_SCATTER_SMOKE_GRAY:
            task = impact_atk_smoke_create(boss, scale, x, y, z, 0, 2, 4, 0x60, 0x60, 0x60);
            break;
        case IMPACT_ATK_SCATTER_DEBRIS:
            task = impact_atk_debris_create(boss, scale, x, y, z);
            break;
        case IMPACT_ATK_SCATTER_BUBBLE_2:
            task = impact_atk_bubble_2_create(boss, scale, x, y, z, boss->BSvx / 2, boss->BSvy / 2,
                                              boss->BSvz / 2);
            break;
        case IMPACT_ATK_SCATTER_SPARK_GATHER:
            task = (Task *)momo_objs_spark_gather_create(boss, scale, x, y, z);
            break;
        case IMPACT_ATK_SCATTER_SMOKE_SLOW:
            task = impact_atk_smoke_create(boss, scale, x, y, z, 0, 0.1f, 0, 0x40, 0x40, 0x40);
            break;
    }

    return task;
}

Task *impact_atk_effect_fly_create(Task *task, float distance, unsigned char dir,
                                   unsigned char kind, float scale, float x, float y, float z)
{
    Task *effect;
    Vec3f *direction;
    float vel_x;
    float vel_y;
    float vel_z;

    vel_x = vel_y = vel_z = 0.0f;

    if (distance != 0.0f) {
        direction = &g_impact_atk_effect_directions[dir];
        okutani_calc_vel_to(distance, direction->x, direction->y, direction->z, &vel_x, &vel_y,
                            &vel_z);
    }

    switch (kind) {
        default:
        case IMPACT_ATK_FLY_EXPLOSION:
            effect = impact_atk_explosion_create(task, scale, x, y, z, vel_x, vel_y, vel_z);
            break;
        case IMPACT_ATK_FLY_SMOKE_WHITE:
            effect = impact_atk_smoke_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0xFF, 0xFF,
                                             0xFF);
            break;
        case IMPACT_ATK_FLY_FLASH_FALL:
            effect = impact_atk_flash_fall_create(task, scale, x, y, z, vel_x, vel_y, vel_z);
            break;
        case IMPACT_ATK_FLY_SMOKE_DARK:
            effect = impact_atk_smoke_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0x20, 0x20,
                                             0x20);
            break;
        case IMPACT_ATK_FLY_SMOKE_GRAY:
            effect = impact_atk_smoke_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0x80, 0x80,
                                             0x80);
            break;
        case IMPACT_ATK_FLY_FLASH_FRONT:
            effect = impact_atk_flash_front_create(task, scale, x, y, z, vel_x, vel_y, vel_z);
            break;
        case IMPACT_ATK_FLY_DUST:
            effect = impact_atk_smoke_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0xE0, 0xD0,
                                             0xB0);
            break;
        case IMPACT_ATK_FLY_SMOKE_FRONT_DARK:
            effect = impact_atk_smoke_front_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0x30,
                                                   0x30, 0x30);
            break;
        case IMPACT_ATK_FLY_SMOKE_FRONT_LIGHT:
            effect = impact_atk_smoke_front_create(task, scale, x, y, z, vel_x, vel_y, vel_z, 0xC0,
                                                   0xC0, 0xC0);
            break;
        case IMPACT_ATK_FLY_SMOKE_BLUE:
            effect = impact_atk_smoke_speed_create(task, scale, 3, x, y, z, vel_x, vel_y, vel_z,
                                                   0x60, 0x60, 0x80);
            break;
    }

    return effect;
}

Task *impact_atk_aura_create(Task *task, float offset_y)
{
    Task *aura;
    ObjSolid *model;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    unsigned int id = ANIME_MODEL(g_boss3d_uni_dl_B3E0);

    aura = tsk_create_model_last_from(task, impact_atk_aura_grow, id, NULL, head->tx,
                                      head->ty + offset_y, head->tz, 0, 0, 0, 0.0f, 0.0f, 0.0f,
                                      FILE_BOSS3D_UNI, 0);
    if (aura != NULL) {
        model = (ObjSolid *)aura->obj_head;
        model->header.pri = 6;
        aura->BSaura_source = head;
        aura->BSaura_alpha = 255.0f;
        aura->BSaura_y = offset_y;

        if (okutani_add_solid(aura, id, g_impact_atk_double_dl, model->tx, model->ty, model->tz,
                              model->rx, model->ry, model->rz, 0.0f, 0.0f, 0.0f, FILE_BOSS3D_UNI, 0)
            == NULL) {
            tsk_kill_with_children(aura);
            return NULL;
        }
    }

    return aura;
}

void impact_atk_aura_grow(Task *task, ObjSolid *obj)
{
    ObjSolid *source;
    ObjSolid *inner;

    obj->ry += 0x10;

    if (obj->ry >= 0x400) {
        obj->ry -= 0x400;
    }

    source = task->BSaura_source;
    inner = (ObjSolid *)obj->header.next;
    obj->tx = inner->tx = source->tx;
    obj->ty = inner->ty = task->BSaura_y + source->ty;
    obj->tz = inner->tz = source->tz;
#ifdef EUROPE
    obj->sx += 0.0072;
    obj->sy += 0.0072;
    obj->sz += 0.0072;

    inner->sx += 0.0048;
    inner->sy += 0.0048;
    inner->sz += 0.0048;
#else
    obj->sx += 0.006;
    obj->sy += 0.006;
    obj->sz += 0.006;

    inner->sx += 0.004;
    inner->sy += 0.004;
    inner->sz += 0.004;
#endif
    impact_atk_aura_color(task);

    if (obj->sx >= 0.5) {
        tsk_chg(impact_atk_aura_fade);
    }
}

void impact_atk_aura_fade(Task *task, ObjSolid *obj)
{
    ObjSolid *source;
    float alpha;
    ObjSolid *inner;
    Boss3dControls *state;

    state = &boss3D_all_work->controls;
    obj->ry += 0x10;

    if (obj->ry >= 0x400) {
        obj->ry -= 0x400;
    }

    source = task->BSaura_source;
    inner = (ObjSolid *)obj->header.next;
    obj->tx = inner->tx = source->tx;
    obj->ty = inner->ty = task->BSaura_y + source->ty;
    obj->tz = inner->tz = source->tz;
    alpha = impact_atk_aura_color(task);

    if (state->busy[IMPACT_BUSY_NGA_HOU] >= 10) {
#ifdef EUROPE
        obj->sx += 0.18;
        obj->sy += 0.18;
        obj->sz += 0.18;
        inner->sx += 0.12;
        inner->sy += 0.12;
        inner->sz += 0.12;
#else
        obj->sx += 0.15;
        obj->sy += 0.15;
        obj->sz += 0.15;
        inner->sx += 0.1;
        inner->sy += 0.1;
        inner->sz += 0.1;
#endif

        if (alpha == 0.0f) {
            tsk_kill_self_and_children();
        }
    }
}

float impact_atk_aura_color(Task *task)
{
    Gfx *list;
    float alpha;
    float red;
    float green;
    float blue;
    ObjSolid *model;
    ObjSolid *inner;
    float fade;

    model = NULL;

    if (task != NULL) {
        model = (ObjSolid *)task->obj_head;
    }

    if (model != NULL) {
        inner = (ObjSolid *)model->header.next;
        blue = 255.0f;

        red = model->sx * 510.0f;
        if (red >= blue) {
            red = blue;
        }

        green = model->sx * 254.0f;
        if (green <= 80.0f) {
            green = 80.0f;
        }
        if (green >= blue) {
            green = blue;
        }

        fade = model->sx * 40.0f;
        alpha = blue - fade;

        if (fade >= blue) {
            alpha = 0.0f;
        }
        if (alpha >= 220.0f) {
            alpha = 220.0f;
        }

        list = okutani_set_env_color(task, g_impact_atk_glow_dl, red, green, blue, alpha / 1.7);

        if (model != NULL) {
            model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }

        list = okutani_set_env_color_2(task, g_impact_atk_double_dl, 255, 127, 0, alpha / 3.5);

        if (inner != NULL) {
            inner->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }

        return alpha;
    }

    return 0.0f;
}

Task *impact_atk_swell_create(unsigned char kind, float x, float y, float z)
{
    Task *swell;
    ObjSolid *model;
    unsigned int id = ANIME_MODEL(g_boss3d_uni_dl_B3E0);

    swell =
        tsk_create_model_last_from(boss3D_all_work->effect_task, impact_atk_swell_main, id, NULL, x,
                                   y, z, 0, 0, 0, 0.0f, 0.0f, 0.0f, FILE_BOSS3D_UNI, 0);
    if (swell != NULL) {
        model = (ObjSolid *)swell->obj_head;
        model->header.pri = 6;
        swell->BSswell_kind = kind;
        swell->BSswell_alpha = 255.0f;

        if (okutani_add_solid(swell, id, g_impact_atk_double_dl, x, y, z, 0, 0, 0, 0.0f, 0.0f, 0.0f,
                              FILE_BOSS3D_UNI, 0)
            == NULL) {
            tsk_kill_with_children(swell);
            return NULL;
        }
    }

    return swell;
}

void impact_atk_swell_main(Task *task, ObjSolid *obj)
{
    ObjSolid *inner;

    obj->ry += 0x10;

    if (obj->ry >= 0x400) {
        obj->ry -= 0x400;
    }

    inner = (ObjSolid *)obj->header.next;

    if (obj->sx < g_impact_atk_swell_kinds[task->BSswell_kind].max_scale) {
        obj->sx += g_impact_atk_swell_kinds[task->BSswell_kind].growth;
        obj->sy += g_impact_atk_swell_kinds[task->BSswell_kind].growth;
        obj->sz += g_impact_atk_swell_kinds[task->BSswell_kind].growth;

        if (inner != NULL) {
            inner->sx += g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
            inner->sy += g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
            inner->sz += g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
        }
    } else {
        obj->sx = g_impact_atk_swell_kinds[task->BSswell_kind].max_scale;
        obj->sy = g_impact_atk_swell_kinds[task->BSswell_kind].max_scale;
        obj->sz = g_impact_atk_swell_kinds[task->BSswell_kind].max_scale;

        if (inner != NULL) {
            inner->sx = g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
            inner->sy = g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
            inner->sz = g_impact_atk_swell_kinds[task->BSswell_kind].growth * 2 / 3;
        }
    }

    if (g_impact_atk_swell_kinds[task->BSswell_kind].fade_scale <= obj->sx) {
        task->BSswell_alpha -= g_impact_atk_swell_kinds[task->BSswell_kind].fade_speed;

        if (task->BSswell_alpha < 0.0f) {
            task->BSswell_alpha = 0.0f;
            tsk_kill_self_and_children();
            return;
        }
    }

    impact_atk_swell_color(task, g_impact_atk_swell_kinds[task->BSswell_kind].r,
                           g_impact_atk_swell_kinds[task->BSswell_kind].g,
                           g_impact_atk_swell_kinds[task->BSswell_kind].b,
                           g_impact_atk_swell_kinds[task->BSswell_kind].r2,
                           g_impact_atk_swell_kinds[task->BSswell_kind].g2,
                           g_impact_atk_swell_kinds[task->BSswell_kind].b2, task->BSswell_alpha);
}

void impact_atk_swell_color(Task *task, unsigned short r, unsigned short g, unsigned short b,
                            unsigned short r2, unsigned short g2, unsigned short b2,
                            unsigned short alpha)
{
    ObjSolid *first;
    ObjSolid *second;
    Gfx *list;
    int a;

    if (task != NULL) {
        first = (ObjSolid *)task->obj_head;
    }
    if (first != NULL) {
        second = (ObjSolid *)first->header.next;
    }

    a = alpha;
    if (a <= 0) {
        a = 0;
    }
    if (a >= 200) {
        a = 200;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, r, g, b, a);

    if (first != NULL) {
        first->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    list = okutani_set_env_color_2(task, g_impact_atk_double_dl, r2, g2, b2, a / 2);

    if (second != NULL) {
        second->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}

int impact_atk_wake_create(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    Task *wake = (Task *)tsk_create_model_last(
        impact_atk_wake_main, ANIME_MODEL(g_boss3d_uni_dl_BAB0), g_impact_atk_glow_dl, head->tx,
        head->ty, head->tz, head->rx, head->ry, head->rz, 0.0f, head->sx / 3.0f, 0.0f,
        FILE_BOSS3D_UNI, 0);
    ObjSolid *model;

    if (wake != NULL) {
        model = (ObjSolid *)wake->obj_head;
        wake->BSvx = -task->BSvx;
        wake->BSvy = -task->BSvy;
        wake->BSvz = -task->BSvz;
        wake->BSwake_alpha = 255.0f;
        model->header.pri = 6;

        return 1;
    }

    return 0;
}

void impact_atk_wake_main(Task *task, ObjSolid *obj)
{
    Gfx *list;

    task->BStimer += 12;
    okutani_align_solid(obj, task->BSvx, task->BSvy, task->BSvz, task->BStimer);
    obj->sx += obj->sy / 24.0;
    obj->sz += obj->sy / 24.0;
    task->BSwake_alpha -= 10.0;

    if (task->BSwake_alpha < 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0xFF, 0xFF, 0xB2, task->BSwake_alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

int impact_atk_ring_create(Task *task, float x, float y, float z)
{
    Task *ring = (Task *)tsk_create_model_last(
        impact_atk_ring_main, ANIME_MODEL(g_boss3d_uni_dl_B770), g_impact_atk_glow_dl, x, y, z, 0,
        0, 0, 0.0f, 1.0f, 0.0f, FILE_BOSS3D_UNI, 0);
    ObjSolid *model;

    if (ring != NULL) {
        model = (ObjSolid *)ring->obj_head;
        ring->BSring_alpha = 255.0f;
        model->header.pri = 6;
        return 1;
    }

    return 0;
}

void impact_atk_ring_main(Task *task, ObjSolid *obj)
{
    float alpha;
    Gfx *list;

    obj->sx += 0.7;
    obj->sz += 0.7;
    obj->ry += 0x10;
    task->BSring_alpha -= 12.0;

    if (task->BSring_alpha < 0.0f) {
        tsk_kill_self_and_children();
        return;
    }

    alpha = task->BSring_alpha;
    if (alpha >= 180.0f) {
        alpha = 180.0f;
    }

    list = okutani_set_env_color(task, g_impact_atk_glow_dl, 0, 0, 0, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
}

Task *impact_atk_bubble_create(Task *task, float scale, float x, float y, float z, float vel_x,
                               float vel_y, float vel_z)
{
    Task *bubble = (Task *)tsk_create_model_last_from(
        task, impact_atk_bubble_main, ANIME_MODEL(g_taisanba_dl_FBD0), g_impact_atk_fog_dl, x, y, z,
        0x8000, 0x8000, 0x8000, scale, scale, scale, FILE_TAISANBA, 0);

    if (bubble != NULL) {
        bubble->BSvx = vel_x;
        bubble->BSvy = vel_y;
        bubble->BSvz = vel_z;
        bubble->BStimer = 45;
        bubble->BSbubble_x = 0.0f;
        bubble->BSbubble_z = 0.0f;
        bubble->BSbubble_wobble = scale / 16;
    }

    return bubble;
}

Task *impact_atk_bubble_2_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                 float vel_y, float vel_z)
{
    Task *bubble = (Task *)tsk_create_model_last_from(
        task, impact_atk_bubble_main, ANIME_MODEL(g_taisanba_dl_FCB0), g_impact_atk_fog_dl, x, y, z,
        0x8000, 0x8000, 0x8000, scale, scale, scale, FILE_TAISANBA, 0);

    if (bubble != NULL) {
        bubble->BSvx = vel_x;
        bubble->BSvy = vel_y;
        bubble->BSvz = vel_z;
        bubble->BStimer = 45;
        bubble->BSbubble_x = 0.0f;
        bubble->BSbubble_z = 0.0f;
        bubble->BSbubble_wobble = scale / 16;
    }

    return bubble;
}

void impact_atk_bubble_main(Task *task, ObjSolid *obj)
{
    if (task->BSbubble_x == 0.0f) {
        if (task->BSvx > 0.2) {
            task->BSvx -= 0.1;
        } else if (task->BSvx < -0.2) {
            task->BSvx += 0.1;
        } else {
            task->BSvx = (task->BSvx >= 0.0f) ? 0.5 : -0.5;
            task->BSbubble_x = obj->tx;
        }

        boss3d_util_move_x(task);
    } else {
        boss3d_util_swing_x(task, task->BSbubble_x, 0.05f, 0.5f);
    }

    if (task->BSvy > 1.0) {
        task->BSvy -= 0.3;

        if (task->BSvy <= 1.0) {
            task->BSvy = 1.0f;
        }
    }

    if (task->BSvy < 0.9) {
        task->BSvy += 0.3;

        if (task->BSvy >= 0.9) {
            task->BSvy = 0.9f;
        }
    }

    if (task->BSvz > 0.2) {
        task->BSvz -= 0.1;
    }
    if (task->BSvz < -0.2) {
        task->BSvz += 0.1;
    }

    boss3d_util_move_y(task);
    boss3d_util_move_z(task);

    if (task->BStimer & 8) {
        obj->sx += task->BSbubble_wobble;
        obj->sy -= task->BSbubble_wobble;
    } else {
        obj->sx -= task->BSbubble_wobble;
        obj->sy += task->BSbubble_wobble;
    }

    if (--task->BStimer == 0) {
        tsk_kill_self_and_children();
    } else if (taisanba_get_water_level() <= obj->ty) {
        tsk_kill_self_and_children();
    }
}

Task *impact_atk_debris_create(Task *task, float scale, float x, float y, float z)
{
    Task *smoke = (Task *)tsk_create_model_last_from(
        task, impact_atk_debris_main, ANIME_MODEL(g_rock_dl_100), g_impact_atk_debris_dl, x, y, z,
        0, 0, 0, scale, scale, scale, FILE_ROCK, 0);

    if (smoke != NULL) {
        smoke->BSvx = 0.0f;
        smoke->BSvy = okutani_rand(20) / 40 + 1;
        smoke->BSvz = okutani_rand(20) / 40 + 1.8;
        smoke->BStimer = 40;
        smoke->BStimer2 = 30;
    }

    return smoke;
}

void impact_atk_debris_main(Task *task, ObjSolid *obj)
{
    boss3d_util_move_xz(task);
    boss3d_util_fall(task, -0.2f);

    if ((task->BStimer & 3) == 0) {
        impact_atk_smoke_create(task, obj->sx / 2, obj->tx, obj->ty, obj->tz, 0.0f, 0.0f, 0.0f,
                                0x20, 0x20, 0x20);
    }

    if (--task->BStimer == 0) {
        tsk_kill_self_and_children();
        return;
    }

    if (--task->BStimer2 == 0) {
        task->BSvx = -task->BSvx;
        task->BSvz = -task->BSvz;
    }
}

void impact_atk_effect_set_glist(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned int *images;

    model->init_glist = BOSS3D_COLORED_GLIST(task, task->BSeffect_glist, task->BSeffect_r,
                                             task->BSeffect_g, task->BSeffect_b, 255);

    if (task->BSeffect_images != NULL) {
        images = task->BSeffect_images;
        boss3d_util_task_seg_anim_reset(task, images, 0);
    }
}

Task *impact_atk_explosion_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                  float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_bspark_dl_40), NULL, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_BSPARK, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_explosion;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_explosion_front_create(Task *task, float scale, float x, float y, float z,
                                        float vel_x, float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_bspark_dl_40), NULL, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_BSPARK, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_explosion;
        effect->BSeffect_priority = 11;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_explosion_set(Task *task, float scale, float x, float y, float z, float vel_x,
                               float vel_y, float vel_z)
{
    Task *effect = task;

    obj_alloc_free_all(task);

    if (okutani_add_solid(task, ANIME_MODEL(g_bspark_dl_40), NULL, x, y, z, 0x8000, 0x8000, 0x8000,
                          scale, scale, scale, FILE_BSPARK, 0)
        != NULL) {
        task->hit_flags = 0;
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_explosion;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;

        impact_atk_effect_set_glist(effect);
        tsk_chg_for(task, impact_atk_effect_main);
        return effect;
    }

    tsk_kill_with_children(task);
    return NULL;
}

Task *impact_atk_explosion_fall_create(Task *task, float scale, float x, float y, float z,
                                       float vel_x, float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_fall_main, ANIME_MODEL(g_bspark_dl_40), NULL, x, y, z, 0x8000,
        0x8000, 0x8000, scale, scale, scale, FILE_BSPARK, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_explosion;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_explosion_2_fall_create(Task *task, float scale, float x, float y, float z,
                                         float vel_x, float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_fall_main, ANIME_MODEL(g_bspark_dl_40), NULL, x, y, z, 0x8000,
        0x8000, 0x8000, scale, scale, scale, FILE_BSPARK, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_explosion;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_double_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_smoke_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z, unsigned short r, unsigned short g,
                              unsigned short b)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_ksmoke_dl_40), NULL, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_KSMOKE, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = r;
        effect->BSeffect_g = g;
        effect->BSeffect_b = b;
        effect->BSeffect_images = g_boss3d_imgs_smoke;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_smoke_front_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                    float vel_y, float vel_z, unsigned short r, unsigned short g,
                                    unsigned short b)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_ksmoke_dl_40), NULL, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_KSMOKE, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = r;
        effect->BSeffect_g = g;
        effect->BSeffect_b = b;
        effect->BSeffect_images = g_boss3d_imgs_smoke;
        effect->BSeffect_priority = 11;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_smoke_speed_create(Task *task, float scale, unsigned char speed, float x, float y,
                                    float z, float vel_x, float vel_y, float vel_z,
                                    unsigned short r, unsigned short g, unsigned short b)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_ksmoke_dl_40), NULL, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_KSMOKE, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = r;
        effect->BSeffect_g = g;
        effect->BSeffect_b = b;
        effect->BSeffect_images = g_boss3d_imgs_smoke;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = speed;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_smoke_set(Task *task, float scale, float x, float y, float z, float vel_x,
                           float vel_y, float vel_z, unsigned short r, unsigned short g,
                           unsigned short b)
{
    Task *effect = task;

    obj_alloc_free_all(task);

    if (okutani_add_solid(task, ANIME_MODEL(g_ksmoke_dl_40), NULL, x, y, z, 0x8000, 0x8000, 0x8000,
                          scale, scale, scale, FILE_KSMOKE, 0)
        != NULL) {
        task->hit_flags = 0;
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = r;
        effect->BSeffect_g = g;
        effect->BSeffect_b = b;
        effect->BSeffect_images = g_boss3d_imgs_smoke;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;

        impact_atk_effect_set_glist(effect);
        tsk_chg_for(task, impact_atk_effect_main);
        return effect;
    }

    tsk_kill_with_children(task);
    return NULL;
}

Task *impact_atk_flash_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_boss3d_uni_dl_C2A0), NULL, x, y, z, 0x8000,
        0x8000, 0x8000, scale, scale, scale, FILE_BOSS3D_UNI, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_flash;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_flash_fall_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                   float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_fall_main, ANIME_MODEL(g_boss3d_uni_dl_C2A0), NULL, x, y, z, 0x8000,
        0x8000, 0x8000, scale, scale, scale, FILE_BOSS3D_UNI, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_flash;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_flash_front_create(Task *task, float scale, float x, float y, float z, float vel_x,
                                    float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_effect_main, ANIME_MODEL(g_boss3d_uni_dl_C2A0), NULL, x, y, z, 0x8000,
        0x8000, 0x8000, scale, scale, scale, FILE_BOSS3D_UNI, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0;
        effect->BSeffect_g = 0;
        effect->BSeffect_b = 0;
        effect->BSeffect_images = g_boss3d_imgs_flash;
        effect->BSeffect_priority = 11;
        effect->BSeffect_speed = 1;
        effect->BSeffect_glist = g_impact_atk_glow_dl;
        impact_atk_effect_set_glist(effect);
    }

    return effect;
}

Task *impact_atk_burst_create(Task *task, float scale, float x, float y, float z, float vel_x,
                              float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_anim_effect_main, 0, g_impact_atk_decal_dl, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_BOSS3D_UNI, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_priority = 5;
        effect->BSeffect_speed = 25;
        boss3d_util_task_anim_set(effect, &g_impact_atk_burst_anim);
    }

    return effect;
}

Task *impact_atk_burst_set(Task *task, float scale, float x, float y, float z)
{
    obj_alloc_free_all(task);

    if (okutani_add_solid(task, 0, g_impact_atk_decal_dl, x, y, z, 0x8000, 0x8000, 0x8000, scale,
                          scale, scale, FILE_BOSS3D_UNI, 0)
        != NULL) {
        task->hit_flags = 0;
        task->BSeffect_priority = 5;
        task->BSeffect_speed = 25;
        boss3d_util_task_anim_set(task, &g_impact_atk_burst_anim);
        tsk_chg_for(task, impact_atk_anim_effect_still_main);

        return task;
    }

    tsk_kill_self_and_children();
    return NULL;
}

Task *impact_atk_spray_create(Task *task, float scale, unsigned char speed, float x, float y,
                              float z, float vel_x, float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(task, impact_atk_fade_effect_main, 0, NULL, x,
                                                      y, z, 0x8000, 0x8000, 0x8000, scale, scale,
                                                      scale, FILE_SPRAY, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0x20;
        effect->BSeffect_g = 0x20;
        effect->BSeffect_b = 0xC0;
        effect->BSeffect_images = NULL;
        effect->BSeffect_priority = 6;
        effect->BSeffect_speed = speed;
        effect->BSeffect_glist = g_impact_atk_spray_dl;

        impact_atk_effect_set_glist(effect);
        boss3d_util_task_anim_set(effect, &g_impact_atk_spray_anim);
    }

    return effect;
}

Task *impact_atk_spray_2_create(Task *task, float scale, unsigned char speed, float x, float y,
                                float z, float vel_x, float vel_y, float vel_z)
{
    Task *effect = (Task *)tsk_create_model_last_from(
        task, impact_atk_anim_effect_main, 0, g_impact_atk_spray2_dl, x, y, z, 0x8000, 0x8000,
        0x8000, scale, scale, scale, FILE_SPRAY, 0);

    if (effect != NULL) {
        effect->BSvx = vel_x;
        effect->BSvy = vel_y;
        effect->BSvz = vel_z;
        effect->BSeffect_r = 0x60;
        effect->BSeffect_g = 0x60;
        effect->BSeffect_b = 0xC0;
        effect->BSeffect_images = NULL;
        effect->BSeffect_priority = 5;
        effect->BSeffect_speed = speed;
        boss3d_util_task_anim_set(effect, &g_impact_atk_spray_anim);
    }

    return effect;
}

void impact_atk_effect_main(Task *task, ObjSolid *obj)
{
    int alpha;
    Gfx *list;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    boss3d_util_move(task);
    alpha = 255 - obj->Oseg_index[0] * 14;
    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (!boss3d_util_seg_anim_play(obj, task->BSeffect_images, 0, task->BSeffect_speed)) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_effect_fall_main(Task *task, ObjSolid *obj)
{
    int alpha;
    Gfx *list;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    boss3d_util_fall(task, -0.2f);
    boss3d_util_move_xz(task);
    alpha = 255 - obj->Oseg_index[0] * 14;
    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (!boss3d_util_seg_anim_play(obj, task->BSeffect_images, 0, task->BSeffect_speed)) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_effect_still_main(Task *task, ObjSolid *obj)
{
    int alpha;
    Gfx *list;
    Boss3dStage *stage;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    stage = &boss3D_all_work->stage;
    obj->tz += stage->vel.z;
    alpha = 255 - obj->Oseg_index[0] * 14;
    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    if (!boss3d_util_seg_anim_play(obj, task->BSeffect_images, 0, task->BSeffect_speed)) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_anim_effect_main(Task *task, ObjSolid *obj)
{
    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    boss3d_util_move(task);

    if (boss3d_util_anim_play(obj, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_anim_effect_fall_main(Task *task, ObjSolid *obj)
{
    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    boss3d_util_fall(task, -0.2f);
    boss3d_util_move_xz(task);

    if (boss3d_util_anim_play(obj, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_anim_effect_still_main(Task *task, ObjSolid *obj)
{
    Boss3dStage *state;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    state = &boss3D_all_work->stage;
    obj->tz += state->vel.z;

    if (boss3d_util_anim_play(obj, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_fade_effect_main(Task *task, ObjSolid *obj)
{
    int alpha;
    Gfx *list;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    alpha = 255.0f - 260.0f / obj->Oseg_frames * obj->time;
    if (alpha < 0) {
        alpha = 0;
    }

    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    boss3d_util_move(task);

    if (boss3d_util_anim_play(obj, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_fade_effect_fall_main(Task *task, ObjSolid *obj)
{
    int alpha;
    Gfx *list;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    obj->header.pri = task->BSeffect_priority;
    alpha = 255.0f - 260.0f / obj->Oseg_frames * obj->time;
    if (alpha < 0) {
        alpha = 0;
    }

    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    obj->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    boss3d_util_fall(task, -0.2f);
    boss3d_util_move_xz(task);

    if (boss3d_util_anim_play(obj, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}

void impact_atk_fade_effect_still_main(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    int alpha;
    Boss3dStage *state;
    Gfx *list;

    if (obj == NULL) {
        tsk_kill_self_and_children();
        return;
    }

    state = &boss3D_all_work->stage;
    obj->header.pri = task->BSeffect_priority;

    alpha = 255.0f - 260.0f / model->Oseg_frames * model->time;
    if (alpha < 0) {
        alpha = 0;
    }

    list = okutani_set_env_color(task, task->BSeffect_glist, task->BSeffect_r, task->BSeffect_g,
                                 task->BSeffect_b, alpha);
    model->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    model->tz += state->vel.z;

    if (boss3d_util_anim_play(model, task->BSeffect_speed) == 0.0f) {
        tsk_kill_self_and_children();
    }
}
