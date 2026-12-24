#ifndef ATK_WORK_H
#define ATK_WORK_H

#include "common.h"
#include "math_types.h"
#include "obj_types.h"

typedef struct PlAtkWork {
    /* 0x00 */ Task *player;
    /* 0x04 */ unsigned char state;
    /* 0x05 */ unsigned char index;
    /* 0x06 */ unsigned short count;
    /* 0x08 */ unsigned char kind;
    /* 0x09 */ unsigned char quit;
    /* 0x0A */ unsigned char quit_delay;
    /* 0x0B */ unsigned char homing_state;
    /* 0x0C */ unsigned short spawn_timer;
    /* 0x0E */ unsigned char pad_0e[2];
    /* 0x10 */ Vec3f vel;
    /* 0x1C */ Vec3f accel;
    /* 0x28 */ Task *holder;
    /* 0x2C */ WorkBuf buf[26];
} PlAtkWork;  // size = 0x94

#define PAplayer       work.PA.player
#define PAstate        work.PA.state
#define PAindex        work.PA.index
#define PAcount        work.PA.count
#define PAkind         work.PA.kind
#define PAquit         work.PA.quit
#define PAquit_delay   work.PA.quit_delay
#define PAhoming_state work.PA.homing_state
#define PAspawn_timer  work.PA.spawn_timer
#define PAvel          work.PA.vel
#define PAaccel        work.PA.accel
#define PAholder       work.PA.holder

#endif  // ATK_WORK_H
