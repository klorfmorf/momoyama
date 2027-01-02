#ifndef PL_WORK_H
#define PL_WORK_H

#include "common.h"
#include "math_types.h"
#include "obj_types.h"

#define PL_GRAVITY         0.6666666f
#define PL_GROUND_NORMAL_Y 0.260794117
#define PL_MAGIC_UNTIMED   0xFFFF

typedef enum PlUpMode {
    PL_UP_STRAIGHT = 0,
    PL_UP_STRAIGHTEN = 1,
    PL_UP_TO_GROUND = 2,
    PL_UP_GROUND = 3,
    PL_UP_KEEP = 4
} PlUpMode;

typedef struct PlCtrl {
    /* 0x00 */ unsigned short forced_move;
    /* 0x02 */ unsigned short forced_angle;
    /* 0x04 */ float forced_speed;
    /* 0x08 */ unsigned short input_angle;
    /* 0x0A */ unsigned short contact_flags;
    /* 0x0C */ float raw_vel_x;
    /* 0x10 */ float raw_vel_y;
    /* 0x14 */ float raw_vel_z;
    /* 0x18 */ unsigned char slide_flags;
    /* 0x19 */ unsigned char wall_push_flags;
    /* 0x1A */ unsigned short angle;
    /* 0x1C */ float tm_axc;
    /* 0x20 */ float speed;
    /* 0x24 */ float speed_prev;
    /* 0x28 */ float speed_prev2;
    /* 0x2C */ unsigned char state_step;
    /* 0x2D */ unsigned char input_frames;
    /* 0x2E */ unsigned char jump_cut;
    /* 0x2F */ unsigned char up_mode;
    /* 0x30 */ unsigned short state_timer;
    /* 0x32 */ short jump_start_y;
    /* 0x34 */ unsigned short aim_angle;
    /* 0x36 */ unsigned short charge_frames;
    /* 0x38 */ ObjSolid *interact_solid;
    /* 0x3C */ Vec3f up;
    /* 0x48 */ float gravity;
    /* 0x4C */ Task *water_task;
    /* 0x50 */ float buoyancy;
    /* 0x54 */ float water_height;
    /* 0x58 */ unsigned char body_height;
    /* 0x59 */ unsigned char water_kind;
    /* 0x5A */ unsigned char pad_5a[2];
    /* 0x5C */ float contact_x;
    /* 0x60 */ float contact_y;
    /* 0x64 */ float contact_z;
    /* 0x68 */ unsigned char charge_level;
    /* 0x69 */ unsigned char changing_chr;
    /* 0x6A */ unsigned short held_stick_angle;
    /* 0x6C */ Vec3f held_dir;
    /* 0x78 */ unsigned char held_dir_frames;
    /* 0x79 */ unsigned char pad_79[3];
    /* 0x7C */ Task *wall_task;
    /* 0x80 */ Task *floor_task;
    /* 0x84 */ unsigned char model_swap;
    /* 0x85 */ unsigned char walk_frames;
    /* 0x86 */ unsigned short jyutu_time;
    /* 0x88 */ Task *ene_D;
    /* 0x8C */ Task *held_task;
    /* 0x90 */ Task *push_task;
    /* 0x94 */ Task *ladder_task;
    /* 0x98 */ Task *effect_tasks[3];
    /* 0xA4 */ unsigned short swim_yaw;
    /* 0xA6 */ unsigned short swim_pitch;
    /* 0xA8 */ unsigned short swim_turn;
    /* 0xAA */ unsigned char water_hit;
    /* 0xAB */ unsigned char pad_ab;
    /* 0xAC */ float swim_speed;
    /* 0xB0 */ float vel_len;
    /* 0xB4 */ Task *weapon_trail;
    /* 0xB8 */ float water_normal[3];
} PlCtrl;  // size = 0xC4

typedef struct PlWork {
    /* 0x00 */ PlCtrl *control;
    /* 0x04 */ unsigned char character;
    /* 0x05 */ unsigned char mermaid;
    /* 0x06 */ unsigned char pushed;
    /* 0x07 */ unsigned char kill_req;
    /* 0x08 */ Task *camera;
    /* 0x0C */ float vel_x;
    /* 0x10 */ float vel_y;

    /* 0x14 */ float vel_z;
    /* 0x18 */ float accel_x;
    /* 0x1C */ float accel_y;
    /* 0x20 */ float accel_z;
    /* 0x24 */ unsigned short act_timer;
    /* 0x26 */ unsigned short unk_26;
    /* 0x28 */ Vec3f ground_normal;
    /* 0x34 */ unsigned char joypad;
    /* 0x35 */ unsigned char probe_height;
    /* 0x36 */ unsigned char box_probe_height;
    /* 0x37 */ unsigned char pad_37;
    /* 0x38 */ unsigned short angle;
    /* 0x3A */ unsigned short wall_group;
    /* 0x3C */ unsigned short ground_kind;
    /* 0x3E */ unsigned short ledge_kind;
    /* 0x40 */ ObjSolid *wall_solid;
    /* 0x44 */ ObjSolid *floor_solid;
    /* 0x48 */ float vertical_speed;
    /* 0x4C */ Vec3f wall_normal;
    /* 0x58 */ Vec3f floor_normal;
    /* 0x64 */ float push_x;
    /* 0x68 */ float push_y;
    /* 0x6C */ float push_z;
    /* 0x70 */ WorkBuf slot_70;
    /* 0x74 */ float tm_inc;
    /* 0x78 */ unsigned char invincible_frames;
    /* 0x79 */ unsigned char face_anim[6];
    /* 0x7F */ unsigned char anim_mode;
    /* 0x80 */ Task *attack;
    /* 0x84 */ Task *interact_task;
    /* 0x88 */ float max_speed;
    /* 0x8C */ float move_accel;
    /* 0x90 */ unsigned char unk_90;
    /* 0x91 */ unsigned char joy_cam_req;
    /* 0x92 */ unsigned short idle_frames;
} PlWork;  // size = 0x94

#define Pcontrol              work.P.control
#define Pcharacter            work.P.character
#define Pmermaid              work.P.mermaid
#define Ppushed               work.P.pushed
#define Pkill_req             work.P.kill_req
#define Pcamera               work.P.camera
#define Pvel_x                work.P.vel_x
#define Pvel_y                work.P.vel_y
#define Pvel_z                work.P.vel_z
#define Paccel_x              work.P.accel_x
#define Paccel_y              work.P.accel_y
#define Paccel_z              work.P.accel_z
#define Pact_timer            work.P.act_timer
#define Punk_26               work.P.unk_26
#define Pground_normal        work.P.ground_normal
#define Pjoypad               work.P.joypad
#define Pprobe_height         work.P.probe_height
#define Pbox_probe_height     work.P.box_probe_height
#define Pangle                work.P.angle
#define Pwall_group           work.P.wall_group
#define Pground_kind          work.P.ground_kind
#define Pledge_kind           work.P.ledge_kind
#define Pwall_solid           work.P.wall_solid
#define Pfloor_solid          work.P.floor_solid
#define Pvertical_speed       work.P.vertical_speed
#define Pwall_normal          work.P.wall_normal
#define Pfloor_normal         work.P.floor_normal
#define Ppush_x               work.P.push_x
#define Ppush_y               work.P.push_y
#define Ppush_z               work.P.push_z
#define Pstate                work.P.slot_70.b[0]
#define Ptalk_D               hit_by
#define Ptalk_fg              work.P.slot_70.b[1]
#define Pfacing_override      work.P.slot_70.hu[1]
#define Ptm_inc               work.P.tm_inc
#define Pinvincible_frames    work.P.invincible_frames
#define Pface_anim            work.P.face_anim
#define Panim_mode            work.P.anim_mode
#define Pattack               work.P.attack
#define Pinteract_task        work.P.interact_task
#define Pmax_speed            work.P.max_speed
#define Pmove_accel           work.P.move_accel
#define Pweapon_switch_locked work.P.unk_90
#define Pjoy_cam_req          work.P.joy_cam_req
#define Pidle_frames          work.P.idle_frames

#define PL_STOP(task)         ((task)->Pmax_speed = 0.0f, (task)->Pmove_accel = 1.0f)

#endif  // PL_WORK_H
