#ifndef SYS_DEMO_H
#define SYS_DEMO_H

#include "common.h"

#define DEMO_ID_MOVIE_NEXT 0x8000
#define DEMO_ID_MASK       0x7FFF

typedef enum DemoMode { DEMO_MODE_OFF = 0, DEMO_MODE_PLAY = 1, DEMO_MODE_STAFF_ROLL = 2 } DemoMode;

typedef struct DemoStart {
    /* 0x00 */ unsigned short stage_no;
    /* 0x02 */ unsigned short cam_yaw_step;
    /* 0x04 */ short x;
    /* 0x06 */ short y;
    /* 0x08 */ short z;
    /* 0x0A */ unsigned short angle;
    /* 0x0C */ unsigned short end_frame;
    /* 0x0E */ unsigned short keys_file;
    /* 0x10 */ int keys_addr;
} DemoStart;  // size = 0x14

void demo_main(void);
void demo_start(void);
void demo_play(void);
void demo_start_staff_roll(unsigned short stage, short x, short y, short z, unsigned short angle,
                           unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr);
void demo_set_start(unsigned short stage, short x, short y, short z, unsigned short angle,
                    unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr);
void demo_change_stage(unsigned short stage, short x, short y, short z, unsigned short angle,
                       unsigned short cam_yaw_step, unsigned short keys_file, int keys_addr);
void demo_warp_to_bomber(unsigned char index, unsigned short keys_file, int keys_addr);
void demo_warp_to_boss3d(unsigned char index, unsigned short keys_file, int keys_addr);
void demo_start_boss3d(unsigned char index, unsigned short keys_file, int keys_addr);
void demo_set_keys(unsigned short keys_file, int keys_addr);
void demo_load_keys(void);
int demo_is_staff_roll(void);

#endif  // SYS_DEMO_H
