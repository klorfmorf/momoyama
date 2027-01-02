#ifndef SYS_JOYPAD_H
#define SYS_JOYPAD_H

#include "common.h"

typedef struct Controller {
    /* 0x00 */ unsigned short status;
    /* 0x02 */ unsigned short btn_held_down;
    /* 0x04 */ unsigned short btn_pressed;
    /* 0x06 */ short stick_raw_x;
    /* 0x08 */ short stick_raw_y;
    /* 0x0C */ float stick_magnitude;
    /* 0x10 */ float stick_x;
    /* 0x14 */ float stick_y;
} Controller;  // size = 0x18

typedef struct DemoKey {
    /* 0x0 */ unsigned short button;
    /* 0x2 */ signed char stick_x;
    /* 0x3 */ signed char stick_y;
    /* 0x4 */ int time;
} DemoKey;  // size = 0x8

typedef struct DemoKeyState {
    /* 0x0 */ int index;
    /* 0x4 */ int demo_key_time;
} DemoKeyState;  // size = 0x8

void joypad_clear_demo_keys(void);
void joypad_set_demo_keys(unsigned char port, DemoKey *keys);
int joypad_init(void);
void joypad_update(void);

extern OSMesgQueue g_joypad_si_queue;
extern OSContStatus g_joypad_status[4];
extern unsigned short g_joypad_btns_1p;
extern unsigned char g_joypad_demo_rec;
extern OSPfs g_joypad_pfs[4];
extern unsigned char g_joypad_pak_state[4];

#endif  // SYS_JOYPAD_H
