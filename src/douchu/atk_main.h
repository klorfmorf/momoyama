#ifndef DOUCHU_ATK_MAIN_H
#define DOUCHU_ATK_MAIN_H

#include "common.h"
#include "task.h"

typedef enum AtkKind {
    ATK_KIND_NONE = 0,
    ATK_KIND_KOBAN = 1,
    ATK_KIND_CHAIN_PIPE = 2,
    ATK_KIND_CHANGE_SMOKE = 3,
    ATK_KIND_LEVEL_2_KUNAI_1 = 4,
    ATK_KIND_LEVEL_2_KUNAI_2 = 5,
    ATK_KIND_LEVEL_2_KUNAI_3 = 6,
    ATK_KIND_LEVEL_2_KUNAI_AIR = 7,
    ATK_KIND_LEVEL_3_KUNAI_1 = 8,
    ATK_KIND_LEVEL_3_KUNAI_2 = 9,
    ATK_KIND_LEVEL_3_KUNAI_3 = 10,
    ATK_KIND_LEVEL_3_KUNAI_AIR = 11,
    ATK_KIND_WINDUP_CAM = 12,
    ATK_KIND_WINDUP_CAM_PRONE = 13,
    ATK_KIND_FIRECRACKER_BOMB = 14,
    ATK_KIND_FIRECRACKER_BOMB_AIR = 15,
    ATK_KIND_FIRECRACKER_BOMB_PRONE = 16,
    ATK_KIND_CHARGE_SPARKLE = 17,
    ATK_KIND_FLAME_KOBAN = 18,
    ATK_KIND_NOP = 19,
    ATK_KIND_LEVEL_2_SWORD_SHIELD = 20,
    ATK_KIND_LEVEL_3_SWORD_SHIELD = 21,
    ATK_KIND_BACKPACK = 22,
    ATK_KIND_BAZOOKA = 23,
    ATK_KIND_BAZOOKA_AIR = 24,
    ATK_KIND_BAZOOKA_PRONE = 25,
    ATK_KIND_ICE_KUNAI = 26,
    ATK_KIND_ICE_KUNAI_SPREAD = 27,
    ATK_KIND_LOCK_ON = 28,
    ATK_KIND_BAZOOKA_SPREAD = 29,
    ATK_KIND_BAZOOKA_SPREAD_AIR = 30,
    ATK_KIND_BAZOOKA_SPREAD_PRONE = 31,
    ATK_KIND_WATER_CROWN = 32,
    ATK_KIND_AFTERLINE = 33,
    ATK_KIND_MAGIC_SPARKLE = 34,
    ATK_KIND_MAGIC_AURA = 35,
    ATK_KIND_SMOKE_RUN = 36,
    ATK_KIND_SMOKE_SKID = 37,
    ATK_KIND_SMOKE_SLIDE = 38,
    ATK_KIND_SMOKE_LAND_SOFT = 39,
    ATK_KIND_SMOKE_LAND_HARD = 40,
    ATK_KIND_WATER_CROWN_SPLASH = 41,
    ATK_KIND_WATER_CROWN_NULL = 42
} AtkKind;

typedef struct PlAnimFrame {
    /* 0x00 */ unsigned int image;
    /* 0x04 */ unsigned char frames;
    /* 0x05 */ unsigned char pad_05[3];
} PlAnimFrame;  // size = 0x8

typedef struct PlAnim {
    /* 0x00 */ PlAnimFrame *frames;
    /* 0x04 */ unsigned char index;
    /* 0x05 */ unsigned char pad_05;
    /* 0x06 */ short timer;
} PlAnim;  // size = 0x8

#define Oframes                 work[0].p
#define Oframe_timer            work[1].h0
#define Oframe_index            work[1].b2
#define Opuff_vel_x             work[3].fl
#define Opuff_vel_y             work[4].fl
#define Opuff_vel_z             work[5].fl

#define PAkoban_dir_x           work.PA.buf[5].fl
#define PAkoban_dir_y           work.PA.buf[6].fl
#define PAkoban_dir_z           work.PA.buf[7].fl
#define PAkoban_roll            work.PA.buf[8].hu[0]
#define PAkoban_puff_timer      work.PA.buf[8].hu[1]
#define PAkoban_list            work.PA.buf[12]

#define PAshadow_thrown         work.PA.buf[5].p
#define PAshadow_rot_x          work.PA.buf[6].hu[0]
#define PAshadow_rot_y          work.PA.buf[6].hu[1]
#define PAshadow_rot_z          work.PA.buf[7].hu[0]

#define PAchain_start_x         work.PA.buf[5].fl
#define PAchain_start_y         work.PA.buf[6].fl
#define PAchain_start_z         work.PA.buf[7].fl
#define PAchain_launch_sq       work.PA.buf[8].fl
#define PAchain_launch_x        work.PA.buf[9].fl
#define PAchain_launch_y        work.PA.buf[10].fl
#define PAchain_launch_z        work.PA.buf[11].fl
#define PAchain_unk_5c          work.PA.buf[12].b[0]
#define PAchain_model2          work.PA.buf[13].p
#define PAchain_offset_x        work.PA.buf[15].fl
#define PAchain_offset_y        work.PA.buf[16].fl
#define PAchain_offset_z        work.PA.buf[17].fl
#define PAchain_unk_74          work.PA.buf[18].hu[0]
#define PAchain_unk_76          work.PA.buf[18].b[2]

#define PAlink_pipe             work.PA.buf[5].p
#define PAlink_idx              work.PA.buf[6].b[0]
#define PAlink_sag_x            work.PA.buf[7].fl
#define PAlink_sag_y            work.PA.buf[8].fl
#define PAlink_sag_z            work.PA.buf[9].fl

#define PAchange_smoke_alpha    work.PA.buf[5].b[0]
#define PAchange_smoke_shade    work.PA.buf[5].b[1]
#define PAchange_smoke_offset_x work.PA.buf[6].fl
#define PAchange_smoke_offset_y work.PA.buf[7].fl
#define PAchange_smoke_offset_z work.PA.buf[8].fl
#define PAchange_smoke_drift_x  work.PA.buf[9].fl
#define PAchange_smoke_drift_y  work.PA.buf[10].fl
#define PAchange_smoke_drift_z  work.PA.buf[11].fl
#define PAchange_smoke_list     work.PA.buf[12]

void atk_main_frames_start(ObjSolid *obj, unsigned short segment, PlAnimFrame *frames);
void atk_main_frames_step_model(ObjSolid *obj, unsigned short segment);
void atk_main_frames_step(ObjSolid *obj, unsigned short segment, PlAnimFrame *frames,
                          unsigned char *index, short *timer);
void atk_main_start(Task *task, unsigned char kind);
int atk_main_count(Task *task, unsigned char kind);
int atk_main_get_state(Task *task, unsigned char kind);
Task *atk_main_find(Task *task, unsigned char kind);
void atk_main_end_all(Task *task, int delay);
void atk_main_end_marked(Task *task, int delay);
void atk_main_hide_models(Task *task);
void atk_main_holder_main(Task *task, Obj *obj);
Task *atk_main_koban_throw(Task *task, unsigned char kind);
void atk_main_koban_setup_model(Task *task, Task *player);
void atk_main_koban_fly(Task *task, Obj *obj);
void atk_main_koban_hit_bounce(Task *task);
void atk_main_koban_hit_main(Task *task, ObjSolid *obj);
void atk_main_koban_shadow_main(Task *task, Obj *obj);
void atk_main_koban_trail_add(Task *task, ObjSolid *obj);
void atk_main_koban_trail_step(Task *task, ObjSolid *obj, int keep);
void atk_main_chain_pipe_throw(Task *task, unsigned char kind);
void atk_main_chain_pipe_setup_model(Task *attack, Task *player);
void atk_main_chain_pipe_nop(Task *task, Obj *obj);
void atk_main_chain_pipe_head_main(Task *task, Obj *obj);
void atk_main_chain_pipe_head_move(Task *attack, ObjSolid *model, ObjSolid *base, float lift);
void atk_main_chain_pipe_nop_2(Task *task, Obj *obj);
void atk_main_chain_pipe_nop_3(Task *task, Obj *obj);
void atk_main_chain_pipe_part_main(Task *task, ObjSolid *obj);
void atk_main_chain_pipe_latch(Task *pipe, Task *player, Task *target);
void atk_main_change_smoke_start(Task *task, unsigned char kind);
void atk_main_change_smoke_grow(Task *task, ObjSolid *obj);
void atk_main_change_smoke_swell(Task *task, ObjSolid *obj);
void atk_main_change_smoke_fade(Task *task, ObjSolid *obj);
void atk_main_change_smoke_end(Task *task, Obj *obj);
void atk_main_change_smoke_place(Task *task);
unsigned short atk_main_get_cam_angle(Task *task, float *x, float *y, float *z);

extern TaskFunc g_atk_main_funcs[];
extern Gfx g_atk_main_xlu_env_dl[];

#endif  // DOUCHU_ATK_MAIN_H
