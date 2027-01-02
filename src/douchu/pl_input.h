#ifndef DOUCHU_PL_INPUT_H
#define DOUCHU_PL_INPUT_H

#include "common.h"
#include "task.h"

#define ANGLE_WITHIN 0x8000

typedef enum AtkPose { ATK_POSE_STAND = 0, ATK_POSE_AIR = 1, ATK_POSE_PRONE = 2 } AtkPose;

typedef enum PlIdleType { PL_IDLE_NORMAL = 0, PL_IDLE_HOT = 1, PL_IDLE_COLD = 2 } PlIdleType;

typedef struct PlPart PlPart;

struct PlPart {
    /* 0x00 */ int id;
    /* 0x04 */ Gfx *dl;
    /* 0x08 */ unsigned int image;
};  // size = 0x0C

void pl_input_teeter(Task *task);
void pl_input_idle(Task *task);
void pl_input_talk_wait_end(Task *task);
void pl_input_start_long_idle(Task *task);
unsigned char pl_input_walk_state_for_stick(Task *task);
int pl_input_crawl(Task *task);
int pl_input_swim(Task *task);
int pl_input_carry(Task *task);
void pl_input_flight(Task *task);
int pl_input_stick_walk(Task *task, float a, float b, float c);
void pl_input_jump_start(Task *task);
void pl_input_high_jump_start(Task *task);
void pl_input_hop_start(Task *task);
void pl_input_land_soft(Task *task);
void pl_input_land_hard(Task *task);
void pl_input_sword_shield_setup(Task *task);
void pl_input_clear_forced_move(Task *task);
int pl_input_cut_jump(Task *task);
void pl_input_set_walk_anim_speed(Task *task, int level);
unsigned char pl_input_check_skid(Task *task);
int pl_input_is_turning_back(Task *task);
void pl_input_skid_start(Task *task);
void pl_input_whack_setup(Task *task, unsigned char type);
void pl_input_whack_air_setup(Task *task, unsigned char type);
void pl_input_whack_prone_setup(Task *task, unsigned char type);
void pl_input_koban_setup(Task *task);
void pl_input_koban_air_setup(Task *task);
void pl_input_koban_prone_setup(Task *task);
void pl_input_chain_pipe_setup(Task *task);
void pl_input_chain_pipe_prone_setup(Task *task);
void pl_input_chain_pipe_air_setup(Task *task);
void pl_input_meat_hammer_setup(Task *task);
void pl_input_meat_hammer_air_setup(Task *task);
void pl_input_meat_hammer_prone_setup(Task *task);
void pl_input_windup_cam_setup(Task *task);
void pl_input_windup_cam_prone_setup(Task *task);
void pl_input_windup_cam_start(Task *task, unsigned char kind);
void pl_input_level_2_kunai_setup(Task *task);
void pl_input_level_3_kunai_setup(Task *task);
void pl_input_kunai_start(Task *task, unsigned char type, unsigned char kind);
void pl_input_level_2_kunai_air_setup(Task *task);
void pl_input_level_3_kunai_air_setup(Task *task);
void pl_input_firecracker_bomb_setup(Task *task);
void pl_input_firecracker_bomb_air_setup(Task *task);
void pl_input_firecracker_bomb_prone_setup(Task *task);
void pl_input_firecracker_bomb_start(Task *task, int type);
void pl_input_ice_kunai_setup(Task *task);
void pl_input_ice_kunai_air_setup(Task *task);
void pl_input_ice_kunai_prone_setup(Task *task);
void pl_input_topknot_atk_setup(Task *task);
void pl_input_flute_setup(Task *task);
void pl_input_halt_speed_1(Task *task);
void pl_input_halt_speed_2(Task *task);
void pl_input_bazooka_setup(Task *task);
void pl_input_bazooka_air_setup(Task *task);
void pl_input_bazooka_prone_setup(Task *task);
void pl_input_stop_vel(Task *task);
void pl_input_die_start(Task *task);
void break_init(Task *task);
void MUTEKI_init(Task *task);
void pl_input_set_invincible(Task *task);
void pl_input_stand_up_start(Task *task);
void pl_input_crawl_start(Task *task);
void pl_input_swim_start(Task *task);
void pl_input_carry_start(Task *task);
void pl_input_flight_start(Task *task);
void pl_input_set_speeds(Task *task, float a, float b, float c);
void pl_input_fall_setup(Task *task);
void pl_input_hang_start(Task *task);
void pl_input_walk(Task *task);
void pl_input_talk_start(Task *player, Task *task, int mode);
void pl_input_atk_set_shape(Task *task, unsigned char type);
void pl_input_atk_wait_end(Task *task);
void pl_input_slow_down(Task *task, float step);
int pl_input_check_angle_range(unsigned short angle, unsigned short other, unsigned short range);
void pl_input_turn_to_target(Task *task, unsigned short max_step);
float pl_input_get_stick_speed(Task *task, float max, float min, float scale);
void pl_input_hurt_bounce_step(Task *task, unsigned char act, float jump_speed);
int pl_input_combo_atk_step(Task *task, unsigned char kind, unsigned char first,
                            unsigned char second);
int pl_input_finisher_atk_step(Task *task, unsigned char act);
int pl_input_air_atk_step(Task *task);
int pl_input_prone_atk_step(Task *task);
void pl_input_atk_start(Task *task, unsigned char pose);
void pl_input_whack_start(Task *task, unsigned char pose);
void pl_input_nop(Task *task, Obj *obj);
void pl_input_freeze(Task *task);
void pl_input_freeze_then_die(Task *task);
void pl_input_shrink_away(Task *task);
void pl_input_wait_then_die(Task *task);
int pl_input_use_heal_item(Task *task);
int pl_input_can_jump(Task *task);

extern unsigned char g_pl_input_teeter_states[];
extern PlPart *g_pl_input_weapon_parts[4][3];

#endif  // DOUCHU_PL_INPUT_H
