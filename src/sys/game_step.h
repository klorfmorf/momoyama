#ifndef SYS_GAME_STEP_H
#define SYS_GAME_STEP_H

#include "common.h"

#define GAME_STEP_KONAMI_LOGO      0x03
#define GAME_STEP_TITLE            0x05
#define GAME_STEP_TITLE_DEMO       0x06
#define GAME_STEP_DEMO             0x07
#define GAME_STEP_DIARY            0x08
#define GAME_STEP_OPENING          0x09
#define GAME_STEP_STAGE_SELECT     0x0A
#define GAME_STEP_START_SAVED      0x0B
#define GAME_STEP_START_NEXT       0x0C
#define GAME_STEP_PLAY             0x0D
#define GAME_STEP_GAME_OVER        0x0E
#define GAME_STEP_OPTIONS          0x0F
#define GAME_STEP_STAFF_ROLL_START 0x10
#define GAME_STEP_STAFF_ROLL       0x11

typedef struct GameStepTable {
    /* 0x00 */ void (*funcs[18])(void);
} GameStepTable;  // size = 0x48

void game_step_main(void);
void game_step_boot(void);
void game_step_pakfiler(void);
void game_step_pak_check(void);
void game_step_konami_logo(void);
void game_step_goemon_logo(void);
void game_step_title(void);
void game_step_title_demo(void);
void game_step_demo(void);
void game_step_diary(void);
void game_step_opening(void);
void game_step_stage_select(void);
void game_step_start_saved(void);
void game_step_start_next(void);
void game_step_play(void);
void game_step_game_over(void);
void game_step_options(void);
void game_step_staff_roll_start(void);
void game_step_staff_roll(void);
void game_step_set_pause_state(unsigned char state);
void game_step_next_pause_state(void);
void game_step_prev_pause_state(void);
void game_step_set_mode(unsigned char mode);
void game_step_next_mode(void);
void game_step_prev_mode(void);
void game_step_set_sub2(unsigned char step_sub2);
void game_step_next_sub2(void);
void game_step_prev_sub2(void);
void game_step_set_sub(unsigned char step_sub);
void game_step_next_sub(void);
void game_step_prev_sub(void);
void game_step_set(unsigned char step);
void game_step_next(void);
void game_step_prev(void);
void game_step_reset_all(void);
void game_step_reset_scene(void);
void game_step_run_until_end(void);
void game_step_run_fade_out(void);

#endif  // SYS_GAME_STEP_H
