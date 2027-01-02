#ifndef BOSS3D_BOSS3D_H
#define BOSS3D_BOSS3D_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

#define BOSS3D_GUARD_KOBAN_BOUNCE     0x0001
#define BOSS3D_GUARD_PIPE_HOOK        0x0002
#define BOSS3D_GUARD_KOBAN            0x0008
#define BOSS3D_GUARD_PIPE_HEAD        0x0010
#define BOSS3D_GUARD_OTHERS           0x0020
#define BOSS3D_GUARD_KOBAN_BURST      0x0040
#define BOSS3D_GUARD_NGA_HOU_PART     0x0080
#define BOSS3D_GUARD_NGA_HOU          0x0100
#define BOSS3D_GUARD_PUNCH_THROUGH    0x0200
#define BOSS3D_GUARD_HIT_SE           0x0400
#define BOSS3D_GUARD_ALL              0x1000

#define BOSS3D_ROOM_CONGRATULATIONS   0
#define BOSS3D_ROOM_KASHIWAGI         1
#define BOSS3D_ROOM_TAISANBA          2
#define BOSS3D_ROOM_BALBERRA          3
#define BOSS3D_ROOM_MOMO              4

#define BOSS3D_ROAD_SPEED_UP          1
#define BOSS3D_ROAD_REVERSE           2
#define BOSS3D_ROAD_STOP              11

#define BOSS_REACTION_NONE            0
#define BOSS_REACTION_FLINCH          1
#define BOSS_REACTION_TOSSED          2
#define BOSS_REACTION_RUSHED          3
#define BOSS_REACTION_HELD            4
#define BOSS_REACTION_HOOKED          5

#define IMPACT_REACTION_NONE          0
#define IMPACT_REACTION_NGA_HOU_SWAY  1
#define IMPACT_REACTION_RUSH_SWAY     2
#define IMPACT_REACTION_PUNCH         3
#define IMPACT_REACTION_KICK          4
#define IMPACT_REACTION_HEAD          5
#define IMPACT_REACTION_KOBAN         6
#define IMPACT_REACTION_NGA_HOU       7
#define IMPACT_REACTION_NGA_HOU_2     8
#define IMPACT_REACTION_GUARD         9
#define IMPACT_REACTION_SHAKE         10
#define IMPACT_REACTION_EXPLODE_START 20
#define IMPACT_REACTION_EXPLODE       21
#define IMPACT_REACTION_EXPLODE_SWAY  22
#define IMPACT_REACTION_EXPLODE_END   23

#define BOSS3D_COLORED_GLIST(task, glist, r, g, b, a)                               \
    ((Gfx *)((unsigned int)okutani_set_env_color((Task *)(task), glist, r, g, b, a) \
             | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY))

#define BOSS3D_STEP_TOWARD(value, goal, step, done) \
    if ((goal) < (value)) {                         \
        (value) -= (step);                          \
        if ((value) <= (goal)) {                    \
            (value) = (goal);                       \
            (done)++;                               \
        }                                           \
    } else if ((value) < (goal)) {                  \
        (value) += (step);                          \
        if ((value) >= (goal)) {                    \
            (value) = (goal);                       \
            (done)++;                               \
        }                                           \
    } else {                                        \
        (done)++;                                   \
    }

typedef enum ImpactBusy {
    IMPACT_BUSY_RIGHT_ARM,
    IMPACT_BUSY_LEFT_ARM,
    IMPACT_BUSY_PIPE,
    IMPACT_BUSY_KICK,
    IMPACT_BUSY_GUARD,
    IMPACT_BUSY_GUARD_HIT,
    IMPACT_BUSY_NGA_HOU,
    IMPACT_BUSY_RUSH,
    IMPACT_BUSY_MISSILES,
    IMPACT_BUSY_COUNT
} ImpactBusy;

typedef struct Boss3dControls {
    /* 0x00 */ unsigned char phase;
    /* 0x01 */ unsigned char next;
    /* 0x02 */ unsigned char command;
    /* 0x03 */ unsigned char time;
    /* 0x04 */ unsigned char sub_phase;
    /* 0x05 */ unsigned char sub_next;
    /* 0x06 */ unsigned char sub_cmd;
    /* 0x07 */ unsigned char sub_time;
    /* 0x08 */ unsigned char busy[IMPACT_BUSY_COUNT];
    /* 0x11 */ unsigned char presses;
    /* 0x12 */ unsigned char combo;
    /* 0x13 */ unsigned char nga_hou_step[2];
    /* 0x15 */ unsigned char nga_hou_ready[2];
    /* 0x17 */ unsigned char nga_hou_timer[2];
    /* 0x19 */ unsigned char nga_hou_btn[2];
    /* 0x1B */ unsigned char rush_step;
    /* 0x1C */ unsigned char rush_ready;
    /* 0x1D */ unsigned char rush_timer;
    /* 0x1E */ unsigned char kick_step;
    /* 0x1F */ unsigned char kick_ready;
    /* 0x20 */ unsigned char kick_timer;
    /* 0x21 */ unsigned char unk_21[0x3];
    /* 0x24 */ unsigned char guard_step;
    /* 0x25 */ unsigned char guard_ready;
    /* 0x26 */ unsigned char guard_timer;
    /* 0x27 */ unsigned char guard_btn;
    /* 0x28 */ unsigned char guard_hold;
    /* 0x2C */ int koban_hand;
    /* 0x30 */ unsigned char unk_30[0x4];
    /* 0x34 */ Task *hooked;
} Boss3dControls;  // size = 0x38

typedef struct Boss3dStage {
    /* 0x00 */ Vec3f vel;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ unsigned char mode;
    /* 0x1C */ int count;
    /* 0x20 */ Task *floors[3];
    /* 0x2C */ Task *ripple;
    /* 0x30 */ Task *sea_task;
    /* 0x34 */ unsigned char unk_34[0x4];
} Boss3dStage;  // size = 0x38

typedef struct Boss3dFill {
    /* 0x00 */ unsigned char set;
    /* 0x02 */ unsigned short r;
    /* 0x04 */ unsigned short g;
    /* 0x06 */ unsigned short b;
    /* 0x08 */ unsigned short a;
    /* 0x0A */ unsigned char noise;
    /* 0x0B */ unsigned char priority;
} Boss3dFill;  // size = 0xC

typedef struct Boss3dStatus {
    /* 0x00 */ Task *sight_task;
    /* 0x04 */ float aim_yaw;
    /* 0x08 */ float aim_pitch;
    /* 0x0C */ Task *sight2_task;
    /* 0x10 */ float sight2_yaw;
    /* 0x14 */ float sight2_pitch;
    /* 0x18 */ Task *impact_task;
    /* 0x1C */ ObjSolid *impact_model;
    /* 0x20 */ ObjSolid *right_arm;
    /* 0x24 */ unsigned short right_turn;
    /* 0x28 */ ObjSolid *left_arm;
    /* 0x2C */ unsigned short left_turn;
    /* 0x2E */ unsigned short reaction;
    /* 0x30 */ float sway;
    /* 0x34 */ float sway_dir;
    /* 0x38 */ float unk_38;
    /* 0x3C */ float hit_flash;
    /* 0x40 */ unsigned short reacting;
    /* 0x44 */ ObjSolid *hp_high;
    /* 0x48 */ ObjSolid *hp_low;
    /* 0x4C */ ObjSolid *money_digits;
    /* 0x50 */ ObjSolid *oil_digits;
    /* 0x54 */ ObjSolid *gauge_meter;
    /* 0x58 */ ObjSolid *radar;
    /* 0x5C */ ObjSolid *radar_blip;
    /* 0x60 */ int boss_hp;
    /* 0x64 */ int money;
    /* 0x68 */ int oil;
    /* 0x6C */ int gauge;
    /* 0x70 */ int hook_gauge;
    /* 0x74 */ float cam_yaw;
    /* 0x78 */ float cam_pitch;
    /* 0x7C */ float cam_x;
    /* 0x80 */ float cam_y;
    /* 0x84 */ float cam_z;
    /* 0x88 */ float fov;
    /* 0x8C */ float fov_kick;
    /* 0x90 */ unsigned char unk_90[0xC];
    /* 0x9C */ unsigned char light_color[3];
    /* 0x9F */ unsigned char unk_9f[0x1];
} Boss3dStatus;  // size = 0xA0

typedef struct Boss3d {
    /* 0x000 */ Boss3dStatus status;
    /* 0x0A0 */ AnimeCamera view;
    /* 0x100 */ AnimeLight lights[4];
    /* 0x118 */ AnimeLight light_goals[4];
    /* 0x130 */ AnimeAmbient ambients[2];
    /* 0x138 */ AnimeAmbient ambient_goals[2];
    /* 0x140 */ Boss3dControls controls;
    /* 0x178 */ Boss3dStage stage;
    /* 0x1B0 */ Boss3dFill fill;
    /* 0x1BC */ Task *system_task;
    /* 0x1C0 */ Task *scene_task;
    /* 0x1C4 */ Task *stage_task;
    /* 0x1C8 */ Task *effect_task;
    /* 0x1CC */ Task *impact_task;
    /* 0x1D0 */ Task *hit_task;
    /* 0x1D4 */ Task *demo_task;
    /* 0x1D8 */ Task *BOSS_MAIN;
    /* 0x1DC */ Task *bubble_task;
    /* 0x1E0 */ ObjSolid *boss_model;
    /* 0x1E4 */ int port;
    /* 0x1E8 */ int port2;
    /* 0x1EC */ unsigned int letterbox_x0;
    /* 0x1F0 */ unsigned int letterbox_y0;
    /* 0x1F4 */ unsigned int letterbox_x1;
    /* 0x1F8 */ unsigned int letterbox_y1;
    /* 0x1FC */ unsigned int letterbox_y1_limit;
    /* 0x200 */ Gfx viewport_glist[4];
    /* 0x220 */ unsigned char unk_220[0x20];
    /* 0x240 */ Gfx scissor_dl[3];
    /* 0x258 */ unsigned char unk_258[0x28];
    /* 0x280 */ Gfx scissor_glist[4];
    /* 0x2A0 */ unsigned char unk_2a0[0x20];
    /* 0x2C0 */ unsigned char demo_lock;
    /* 0x2C1 */ unsigned char demo_phase;
    /* 0x2C2 */ unsigned char in_demo;
    /* 0x2C3 */ unsigned char lights_set;
    /* 0x2C4 */ unsigned char result;
    /* 0x2C5 */ unsigned char no_damage;
    /* 0x2C6 */ unsigned char transformed;
    /* 0x2C7 */ unsigned char unk_2c7;
    /* 0x2C8 */ int frame;
    /* 0x2CC */ unsigned char unk_2cc[0x4];
} Boss3d;  // size = 0x2D0

typedef struct Boss3dModelAnim {
    /* 0x00 */ unsigned int anim;
    /* 0x04 */ unsigned char frames;
    /* 0x06 */ unsigned short wave;
} Boss3dModelAnim;  // size = 0x8

typedef struct Boss3dShotSpec {
    /* 0x00 */ Vec3f velocity;
    /* 0x0C */ short timer;
    /* 0x0E */ unsigned char unk_0e[0x2];
} Boss3dShotSpec;  // size = 0x10

#define BShooked_radius      work.BS.buf00.fl
#define BShooked_angle       work.BS.buf01.u
#define BShooked_start_angle work.BS.buf03.i
#define BShooked_swing       work.BS.buf04.fl
#define BShooked_dir         work.BS.buf02.fl
#define BSboss_phase         work.BS.buf15.i
#define AT_COUNT             work.BS.buf16.i
#define BSboss_wait          work.BS.buf17.i
#define AT_KIND              work.BS.buf18.i
#define BSboss_holder        work.BS.buf19.task
#define BSboss_reaction      work.BS.buf20.i
#define DMG_count            work.BS.buf21.i
#define BSboss_dodge_count   work.BS.buf23.i
#define BSboss_toss_count    work.BS.buf22.i
#define BSdefeat_smoke_frame work.BS.buf02.i
#define BSvictory_cam_alpha  work.BS.buf01.fl
#define BSdefeat_cam_angle   work.BS.buf00.i
#define BSdefeat_cam_radius  work.BS.buf01.fl
#define BSdefeat_cam_effect  work.BS.buf00.obj
#define BSdefeat_cam_white   work.BS.buf01.fl
#define BScircle_angle       work.BS.buf00.u
#define BScircle_turn        work.BS.buf01.u
#define BSapproach_x         work.BS.buf00.fl
#define BSapproach_z         work.BS.buf01.fl
#define BSrushed_count       work.BS.buf00.i
#define BSpart_x             work.BS.buf11.fl
#define BSpart_y             work.BS.buf12.fl
#define BSpart_z             work.BS.buf13.fl
#define BSdefeat_cam_eye_z   work.BS.buf00.fl
#define BSdefeat_cam_at_x    work.BS.buf01.fl

void boss3d_main(void);
void boss3d_init(void);
void boss3d_run(void);
void boss3d_end(void);

extern Boss3d *boss3D_all_work;

#endif  // BOSS3D_BOSS3D_H
