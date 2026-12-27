#ifndef ENEMY_ENE_CTRL_H
#define ENEMY_ENE_CTRL_H

#include "common.h"
#include "task.h"

// The comment after each operation lists its arguments ("-" is unused). Animation speeds, velocities, gravity, and the
// speeds of movements to a point are in tenths.
typedef enum EneCtrlOp {
    EC_WAIT = 0,                        // time
    EC_MOVE_POINT = 1,                  // x, -, z, speed
    EC_STEER_POINT = 3,                 // x, z, speed, turn, radius
    EC_TURN_POINT = 4,                  // x, y, z, turn
    EC_JUMP = 5,                        // anim, anim speed, vx, vy, vz, gravity (until landing)
    EC_LOOK_AROUND = 6,                 // time, anim, anim speed
    EC_GOTO = 7,                        // command index
    EC_ANIM = 8,                        // anim, anim speed
    EC_ANIM_MOVE_POINT = 9,             // anim, x, -, z, speed
    EC_ANIM_TURN_POINT = 10,            // anim, x, y, z, turn
    EC_SET_POS = 12,                    // x, y, z
    EC_END = 13,                        // result
    EC_ELLIPSE = 14,                    // radius x, radius z, speed, time, -
    EC_ANIM_SET_ANGLE = 15,             // anim, angle, anim speed
    EC_MOVE_POINT_LOCAL = 16,           // x, -, z, speed, -
    EC_TURN_MOVE_POINT_LOCAL = 17,      // anim to turn, anim, x, -, z, speed, anim speed
    EC_TURN_PLAYER = 18,                // -
    EC_RETURN = 19,                     // result (resumes after this command next time)
    EC_ELLIPSE_FROM = 20,               // angle, radius x, radius z, speed, rotation, time
    EC_SET_MODEL = 21,                  // model
    EC_TURN_MOVE_POINT_LOCAL_FLY = 22,  // x, y, z, speed, turn
    EC_STAY = 23,                       // result (remains on this command)
    EC_PLAYER_WALK = 24,                // x, y, z, speed
    EC_PLAYER_WALK_ABS = 25,            // x, y, z, speed
    EC_PLAYER_JUMP = 26,                // button hold time
    EC_PLAYER_OCS = 28,                 // player, recording
    EC_SYNC = 29,                       // number (waits for EC_SYNC_SET)
    EC_SYNC_SET = 30,                   // number
    EC_ANIM_STOP = 31,
    EC_ANIM_START = 32,
    EC_PLAYER_OCS_WAIT = 33,      // recording
    EC_ANIM_WAIT = 34,            // time, anim, anim speed
    EC_TURN_MOVE_POINT = 35,      // anim to turn, anim, x, y, z, speed, anim speed
    EC_SET_POS_ANGLE = 36,        // x, y, z, angle
    EC_TALK = 37,                 // message
    EC_ANIM_ONCE = 38,            // anim, anim speed
    EC_TURN = 39,                 // anim, anim speed, angle, turn
    EC_STEER_POINT_ABS = 40,      // x, z, speed, turn, radius
    EC_ANIM_MOVE_POINT_FLY = 41,  // anim, x, y, z, speed
    EC_PLAY_SOUND = 42,           // sound
    EC_MOVE_POINT_FLY = 43        // x, y, z, speed
} EneCtrlOp;

typedef struct EneCtrlCmd {
    /* 0x0 */ unsigned short command;
    /* 0x2 */ short args[7];
} EneCtrlCmd;  // size = 0x10

#define Ectrl_yaw    work.E.slots_4c[0].b2
#define Ectrl_target work.E.slots_34[3].task
#define Ectrl_prog   work.E.step_args[1].hu0
#define Ectrl_timer  work.E.step_args[1].hu1
#define Ectrl_step   work.E.step_args[3].b2
#define Ectrl_pos    work.E.step_args[3].b3

void ene_ctrl_set(Task *task, unsigned short program);
int enemy_control(Task *task);

#endif  // ENEMY_ENE_CTRL_H
