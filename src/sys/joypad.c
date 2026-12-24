/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/joypad.h"
#include "math_types.h"
#include "sys/demo.h"
#include "sys/sys.h"
#include "sys/trig.h"

// clang-format off

// <<<<< bss >>>>>
OSMesgQueue           g_si_queue;
static unsigned char  si_msg[8];
OSContStatus          g_joypad_status[4];
static OSContPad      pads[4];
unsigned short        g_btns_1p;
static unsigned short btns_2p;
unsigned char         g_demo_rec;
static unsigned char  demo_rec_on;
static unsigned char  unused;
static unsigned char  unused_2;
static DemoKeyState   demo_key_sys[4];
static DemoKey       *demo_keys[4];
OSPfs                 g_pfs[4];
unsigned char         g_pak_state[4];

// clang-format on

void joypad_clear_demo_keys(void)
{
    demo_rec_on = 0;
    g_demo_rec = 0;
    demo_keys[0] = NULL;
    demo_keys[1] = NULL;
    demo_keys[2] = NULL;
    demo_keys[3] = NULL;

    demo_key_sys[0].index = 0;
    demo_key_sys[0].demo_key_time = 0;
    demo_key_sys[1].index = 0;
    demo_key_sys[1].demo_key_time = 0;
    demo_key_sys[2].index = 0;
    demo_key_sys[2].demo_key_time = 0;
    demo_key_sys[3].index = 0;
    demo_key_sys[3].demo_key_time = 0;
}

void joypad_set_demo_keys(unsigned char port, DemoKey *keys)
{
    DemoKeyState *state;

    demo_keys[port] = keys;
    state = &demo_key_sys[port];
    state->index = 0;

    if (g_sys->demo_mode == DEMO_MODE_STAFF_ROLL) {
        state->demo_key_time = keys->time + 1;
    } else {
        state->demo_key_time = keys->time;
    }

    PRINTF(("demo_key_sys[key].demo_key_time = %d\n", state->demo_key_time));
}

int joypad_init(void)
{
    OSMesgQueue queue;
    OSMesg msg;
    short i;
    unsigned char bitpattern;

    osCreateMesgQueue(&queue, &msg, 1);
    osSetEventMesg(OS_EVENT_SI, &queue, (OSMesg)1);
    osContInit(&queue, &bitpattern, g_joypad_status);
    osCreateMesgQueue(&g_si_queue, (OSMesg *)si_msg, 1);
    osSetEventMesg(OS_EVENT_SI, &g_si_queue, 0);

    for (i = 0; i < 4; i++) {
        if ((bitpattern & (1 << i)) && !(g_joypad_status[i].errno & CONT_NO_RESPONSE_ERROR)) {
            g_sys->controller[i].status = 1;
        } else {
            g_sys->controller[i].status = 0;
        }
    }

    joypad_clear_demo_keys();
    g_btns_1p = 0;
    btns_2p = 0;
}

void joypad_update(void)
{
    short i;
    OSContPad *pad;
    Controller *ctrl;
    Controller *game;
    DemoKeyState *sys;
    DemoKey *rec;
    unsigned short buttons;

    osRecvMesg(&g_si_queue, NULL, OS_MESG_BLOCK);
    osContGetReadData(pads);

#ifndef JAPAN_0
    for (i = 0; i < 4; i++) {
        if (g_sys->controller[i].status == 0) {
            PRINTF(("OOOOOOOOOOOOOOOOFFFFFFFFFFFFF %d\n", i));
            pad = &pads[i];
            pad->button = 0;
            pad->stick_x = 0;
            pad->stick_y = 0;
        }
    }
#endif

    g_btns_1p = pads[0].button;
    ctrl = g_sys_real.controller;
    game = g_sys_real.pl_controller;
    btns_2p = pads[1].button;

    if (g_demo_rec) {
        if (!demo_rec_on) {
            PRINTF(("DEMO_KEY_START\n"));
        }

        demo_rec_on = 1;
    } else {
        if (demo_rec_on) {
            PRINTF(("DEMO_KEY_END\n"));
        }

        demo_rec_on = 0;
    }

    for (i = 0; i < 4; i++, ctrl++, game++) {
        if (i != 0) {
            pad = &pads[i];
            pad->button = 0;
            pad->stick_x = 0;
            pad->stick_y = 0;
        }

        pad = &pads[i];

        if (demo_keys[i] != NULL) {
            DemoKey *data = demo_keys[i];

            sys = &demo_key_sys[i];
            rec = &demo_keys[i][sys->index];
            pad->button = rec->button;
            pad->stick_x = rec->stick_x;
            pad->stick_y = rec->stick_y;

            if (sys->demo_key_time != 0) {
                if (--sys->demo_key_time == 0) {
                    sys->index++;
                    sys->demo_key_time = data[sys->index].time;
                }
            } else {
                demo_keys[i] = NULL;
            }
        }

        if (demo_rec_on) {
            PRINTF(("DEMO_KEY_DATA[%d] { %d, %d, %d },\n", i, pad->button, pad->stick_x,
                    pad->stick_y));
        }

        buttons = pad->button;
        ctrl->btn_pressed = (ctrl->btn_held_down ^ buttons) & buttons;
        ctrl->btn_held_down = buttons;
        ctrl->stick_raw_x = pad->stick_x;
        ctrl->stick_raw_y = pad->stick_y;

        if (ctrl->stick_raw_x < 0 ? (ctrl->stick_raw_x += 7) > 0 : (ctrl->stick_raw_x -= 7) < 0) {
            ctrl->stick_raw_x = 0;
        }
        if (ctrl->stick_raw_y < 0 ? (ctrl->stick_raw_y += 7) > 0 : (ctrl->stick_raw_y -= 7) < 0) {
            ctrl->stick_raw_y = 0;
        }

        if (ctrl->stick_raw_x == 0 && ctrl->stick_raw_y == 0) {
            ctrl->stick_x = ctrl->stick_y = ctrl->stick_magnitude = 0.0f;
        } else {
            ctrl->stick_x = trig_sin(
                ((unsigned short)(float)((float)-(ctrl->stick_raw_x - 180) * 1.42222222222222)
                 - ANGLE_QUARTER)
                & ANGLE_MASK);
            ctrl->stick_y = trig_sin(
                ((unsigned short)(float)((float)-(ctrl->stick_raw_y - 180) * 1.42222222222222)
                 - ANGLE_QUARTER)
                & ANGLE_MASK);
            ctrl->stick_magnitude =
                _nsqrtf(ctrl->stick_x * ctrl->stick_x + ctrl->stick_y * ctrl->stick_y);
        }

        if (g_sys_real.pl_input_locked == 0 && g_sys_real.event_input_locked == 0) {
            *game = *ctrl;
        } else {
            if (game->stick_raw_x < 0 ? (game->stick_raw_x += 7) > 0
                                      : (game->stick_raw_x -= 7) < 0) {
                game->stick_raw_x = 0;
            }

            if (game->stick_raw_y < 0 ? (game->stick_raw_y += 7) > 0
                                      : (game->stick_raw_y -= 7) < 0) {
                game->stick_raw_y = 0;
            }

            if (game->stick_raw_x == 0 && game->stick_raw_y == 0) {
                game->stick_x = game->stick_y = game->stick_magnitude = 0.0f;
            } else {
                game->stick_x = trig_sin(
                    ((unsigned short)(float)((float)-(game->stick_raw_x - 180) * 1.42222222222222)
                     - ANGLE_QUARTER)
                    & ANGLE_MASK);
                game->stick_y = trig_sin(
                    ((unsigned short)(float)((float)-(game->stick_raw_y - 180) * 1.42222222222222)
                     - ANGLE_QUARTER)
                    & ANGLE_MASK);
                game->stick_magnitude =
                    _nsqrtf(game->stick_x * game->stick_x + game->stick_y * game->stick_y);
            }
        }
    }

    g_sys_real.controller_copy = g_sys_real.controller[0];
}
