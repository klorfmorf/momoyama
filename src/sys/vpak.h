#ifndef SYS_VPAK_H
#define SYS_VPAK_H

#include "common.h"

typedef enum VpakAction {
    VPAK_IDLE = 0,
    VPAK_START = 1,
    VPAK_STOP = 2,
    VPAK_SHUT_DOWN = 3
} VpakAction;

typedef struct VibPak {
    /* 0x00 */ int active;
    /* 0x04 */ int duration;
    /* 0x08 */ int state;
    /* 0x0C */ int retry;
    /* 0x10 */ int status;
    /* 0x14 */ int timer;
    /* 0x18 */ int pattern;
    /* 0x1C */ int bit;
} VibPak;  // size = 0x20

void vpak_update(void);
int vpak_init(int port);
void vpak_shut_down(int port);
int vpak_init_motor(int port);
int vpak_get_status(int port);
int vpak_action(int port, int action, int pattern);
void vpak_set_duration(int port, int duration);
int motor_control(int port, int on);

#endif  // SYS_VPAK_H
