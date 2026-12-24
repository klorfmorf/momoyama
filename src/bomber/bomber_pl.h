#ifndef BOMBER_BOMBER_PL_H
#define BOMBER_BOMBER_PL_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

#define BOMBER_PL_STATE_RUN       0
#define BOMBER_PL_STATE_JUMP      1
#define BOMBER_PL_STATE_TRIP      2
#define BOMBER_PL_STATE_BURST     3
#define BOMBER_PL_STATE_FALL      4
#define BOMBER_PL_STATE_SLOW_DOWN 5
#define BOMBER_PL_STATE_RESPAWN   6
#define BOMBER_PL_STATE_GOAL      7
#define BOMBER_PL_STATE_READY     8

#define BOMBER_PL_PIPE_START      0
#define BOMBER_PL_PIPE_SWING      1
#define BOMBER_PL_PIPE_IDLE       2

typedef struct BomberHeadWork {
    /* 0x00 */ unsigned char unk_00[0x18];
    /* 0x18 */ unsigned char button_index;
    /* 0x19 */ unsigned char unk_19;
    /* 0x1A */ short held;
    /* 0x1C */ unsigned short turn;
    /* 0x1E */ short turn_step;
    /* 0x20 */ unsigned char buttons[8][4];
} BomberHeadWork;  // size = 0x40

#define BOMBER_HEAD_WORK(task) ((BomberHeadWork *)(task)->work.words)

typedef struct BomberPieceSolidWork {
    /* 0x00 */ float vel_x;
    /* 0x04 */ float vel_y;
    /* 0x08 */ float vel_z;
    /* 0x0C */ unsigned short spin_x;
    /* 0x0E */ unsigned short spin_y;
} BomberPieceSolidWork;  // size = 0x10

#define BOMBER_PIECE_SOLID_WORK(obj) ((BomberPieceSolidWork *)(obj)->work)

void bomber_pl_init(Task *task, ObjSolid *obj);
void bomber_pl_main(Task *task, ObjSolid *obj);
void bomber_pl_run(Task *task, BomberGame *game);
void bomber_pl_run_init(Task *task, BomberGame *game);
void bomber_pl_run_step(Task *task, BomberGame *game);
int bomber_pl_run_next(Task *task, BomberGame *game);
void bomber_pl_jump(Task *task, BomberGame *game);
void bomber_pl_jump_init(Task *task, BomberGame *game);
void bomber_pl_jump_squat(Task *task, BomberGame *game);
void bomber_pl_jump_rise(Task *task, BomberGame *game);
void bomber_pl_jump_land(Task *task, BomberGame *game);
void bomber_pl_jump_end(Task *task, BomberGame *game);
int bomber_pl_jump_next(Task *task, BomberGame *game);
void bomber_pl_trip(Task *task, BomberGame *game);
void bomber_pl_trip_init(Task *task, BomberGame *game);
void bomber_pl_trip_air(Task *task, BomberGame *game);
void bomber_pl_trip_lift(Task *task, BomberGame *game);
void bomber_pl_trip_rise(Task *task, BomberGame *game);
void bomber_pl_trip_land(Task *task, BomberGame *game);
void bomber_pl_trip_spin(Task *task, BomberGame *game);
void bomber_pl_crash(Task *task, BomberGame *game);
void bomber_pl_crash_spin(Task *task, BomberGame *game);
void bomber_pl_crash_hit(Task *task, BomberGame *game);
void bomber_pl_crash_stop(Task *task, BomberGame *game);
void bomber_pl_debris(Task *task, BomberGame *game);
void bomber_pl_burst(Task *task, BomberGame *game);
void bomber_pl_burst_init(Task *task, BomberGame *game);
void bomber_pl_burst_wait(Task *task, BomberGame *game);
void bomber_pl_burst_fly(Task *task, BomberGame *game);
void bomber_pl_fall(Task *task, BomberGame *game);
void bomber_pl_fall_init(Task *task, BomberGame *game);
void bomber_pl_fall_run(Task *task, BomberGame *game);
void bomber_pl_fall_anim_1(Task *task, BomberGame *game);
void bomber_pl_fall_anim_2(Task *task, BomberGame *game);
void bomber_pl_fall_end(Task *task, BomberGame *game);
void bomber_pl_slow_down(Task *task, BomberGame *game);
void bomber_pl_slow_down_init(Task *task, BomberGame *game);
void bomber_pl_slow_down_step(Task *task, BomberGame *game);
void bomber_pl_slow_down_wait(Task *task, BomberGame *game);
void bomber_pl_respawn(Task *task, BomberGame *game);
void bomber_pl_respawn_init(Task *task, BomberGame *game);
void bomber_pl_respawn_land(Task *task, BomberGame *game);
void bomber_pl_respawn_wait(Task *task, BomberGame *game);
void bomber_pl_respawn_end(Task *task, BomberGame *game);
void bomber_pl_goal(Task *task, BomberGame *game);
void bomber_pl_goal_init(Task *task, BomberGame *game);
void bomber_pl_goal_run(Task *task, BomberGame *game);
void bomber_pl_goal_steer(Task *task, BomberGame *game);
void bomber_pl_goal_squat(Task *task, BomberGame *game);
void bomber_pl_goal_rise(Task *task, BomberGame *game);
void bomber_pl_goal_fall(Task *task, BomberGame *game);
void bomber_pl_goal_coast(Task *task, BomberGame *game);
void bomber_pl_goal_check(Task *task, BomberGame *game);
void bomber_pl_goal_count(Task *task, BomberGame *game);
void bomber_pl_goal_done(Task *task, BomberGame *game);
void bomber_pl_ready(Task *task, BomberGame *game);
void bomber_pl_pipe_start(Task *task, BomberGame *game);
int bomber_pl_pipe_start_next(Task *task, BomberGame *game);
void bomber_pl_pipe_swing(Task *task, BomberGame *game);
int bomber_pl_pipe_swing_next(Task *task, BomberGame *game);
void bomber_pl_pipe_idle(Task *task, BomberGame *game);
int bomber_pl_pipe_idle_next(Task *task, BomberGame *game);
void bomber_pl_legs_main(Task *task, ObjSolid *obj);
void bomber_pl_torso_main(Task *task, ObjSolid *obj);
void bomber_pl_head_main(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_PL_H
