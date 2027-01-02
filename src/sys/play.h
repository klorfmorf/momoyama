#ifndef SYS_PLAY_H
#define SYS_PLAY_H

#include "common.h"
#include "task.h"

typedef enum PauseState {
    PAUSE_FADE_OUT = 0,
    PAUSE_STOP_DRAW = 1,
    PAUSE_DELETE_TASKS = 2,
    PAUSE_LOAD_OBJ = 3,
    PAUSE_CREATE = 4,
    PAUSE_RUN = 5,
    PAUSE_CHANGE = 6,
    PAUSE_CHANGE_DELETE = 7,
    PAUSE_END = 8,
    PAUSE_END_DELETE = 9,
    PAUSE_RELOAD_OBJ = 10,
    PAUSE_RESTORE_SLOT = 11,
    PAUSE_RELOAD_WAVES = 12,
    PAUSE_FADE_IN = 13
} PauseState;

typedef enum PauseCloseState {
    PAUSE_CLOSE_NONE = 0,
    PAUSE_CLOSE_START = 1,
    PAUSE_CLOSE_DONE = 2
} PauseCloseState;

void play_main(void);
void play_init(void);
void play_run(void);
void play_end(void);
void play_pause(void);
void play_use_temp_wave_slot(int data);
void play_track_wave_clobber(void);
void play_load_overlays(unsigned short wave_0, unsigned short wave_1);
void play_start_stage(void);
void play_stop_game_update(void);
void play_stop_game_draw(void);
void play_task_nop(Task *task, Obj *obj);

#endif  // SYS_PLAY_H
