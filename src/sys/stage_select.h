#ifndef SYS_STAGE_SELECT_H
#define SYS_STAGE_SELECT_H

#include "common.h"

typedef struct StageSelectEntry {
    /* 0x00 */ short x;
    /* 0x02 */ short y;
    /* 0x04 */ short z;
    /* 0x06 */ unsigned short pl_yaw;
    /* 0x08 */ unsigned short cam_yaw;
} StageSelectEntry;  // size = 0xA

void stage_select_main(void);
void stage_select_init_pl(void);
void stage_select_choose_pl(void);
void stage_select_init_group(void);
void stage_select_choose_group(void);
void stage_select_choose_no(void);
void stage_select_choose_nai_no(void);
void stage_select_start(void);
void stage_select_set_save_pos(void);

#endif  // SYS_STAGE_SELECT_H
