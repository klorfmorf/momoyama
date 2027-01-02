/*
 * Author: Noriyuki Gonda (possible)
 */

#include "sys/vpak.h"
#include "sys/demo.h"
#include "sys/joypad.h"
#include "sys/sys.h"

// clang-format off

// <<<<< bss >>>>>
VibPak g_vpak_paks[4];

// clang-format on

void vpak_update(void)
{
    VibPak *pak;
    int i;
    int state;

    if (g_sys_real.demo_mode == DEMO_MODE_OFF) {
        pak = g_vpak_paks;
        for (i = 0; i != 4; i++, pak++) {
            if (pak->active != 0 && (state = pak->state) != VPAK_IDLE) {
                switch (state) {
                    case VPAK_START:
                        if (pak->pattern & (1 << pak->bit)) {
                            motor_control(i, 1);
                        } else {
                            motor_control(i, 0);
                        }

                        if (pak->bit != 0) {
                            pak->bit = pak->bit - 1;
                        } else {
                            pak->bit = 0x1F;
                        }

                        pak->timer = pak->timer - 1;
                        if (pak->timer < 0 && pak->active != 0) {
                            pak->state = VPAK_STOP;
                        }
                        break;

                    case VPAK_SHUT_DOWN:
                        pak->active = 0;

                    case VPAK_STOP:
                        motor_control(i, 0);
                        pak->state = VPAK_IDLE;
                        break;
                }
            }
        }
    }
}

int vpak_init(int port)
{
    VibPak *pak = &g_vpak_paks[port];

    pak->status = vpak_init_motor(port);
    pak->duration = 30;
    pak->state = VPAK_IDLE;
    return pak->status;
}

void vpak_shut_down(int port)
{
    vpak_action(port, VPAK_SHUT_DOWN, 0);
}

int vpak_init_motor(int port)
{
    VibPak *pak;

    pak = &g_vpak_paks[port];
    pak->status = osMotorInit(&g_joypad_si_queue, &g_joypad_pfs[port], port);
    if (pak->status != 0) {
        pak->active = 0;
    } else {
        vpak_action(port, VPAK_STOP, 0);
        pak->active = 1;
    }

    return pak->status;
}

int vpak_get_status(int port)
{
    return g_vpak_paks[port].status;
}

int vpak_action(int port, int action, int pattern)
{
    VibPak *p;

    switch (action) {
        case VPAK_START:
            p = &g_vpak_paks[port];
            p->timer = p->duration;
            p->state = VPAK_START;
            p->pattern = pattern;
            p->bit = 31;
            break;

        case VPAK_IDLE:
        case VPAK_STOP:
        case VPAK_SHUT_DOWN:
            g_vpak_paks[port].state = action;
            break;

        default:
            PRINTF(("vpak_action: undefined action %d\n", action));
            return -1;
    }

    return 0;
}

void vpak_set_duration(int port, int duration)
{
    g_vpak_paks[port].duration = duration;
}

int motor_control(int port, int on)
{
    VibPak *pak;

    if (on) {
        pak = &g_vpak_paks[port];
        pak->status = osMotorStart(&g_joypad_pfs[port]);
    } else {
        pak = &g_vpak_paks[port];
        pak->status = osMotorStop(&g_joypad_pfs[port]);
    }

    if (pak->status == 0) {
        pak->retry = 0;
    } else if (pak->status == 4) {
        pak->retry++;
        if (pak->retry >= 5) {
            pak->retry = 0;
            vpak_shut_down(port);
        }
    } else {
        PRINTF(("motor_control: ???\n"));
    }

    return pak->status;
}
