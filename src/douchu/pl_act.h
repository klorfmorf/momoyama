#ifndef DOUCHU_PL_ACT_H
#define DOUCHU_PL_ACT_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "douchu/pl_change.h"
#include "sys/vram.h"

#ifdef JAPAN_0
#define PL_TAKE_HIT(task, hit) pl_act_dmg_apply(task, hit)
#else
#define PL_TAKE_HIT(task, hit) pl_act_dmg_take_hit(task, hit)
#endif

typedef enum PlState {
    PL_STATE_IDLE = 0,
    PL_STATE_LOW_HEALTH_IDLE = 1,
    PL_STATE_HOT_IDLE = 2,
    PL_STATE_COLD_IDLE = 3,
    PL_STATE_IMPATIENT_IDLE_START = 4,
    PL_STATE_IMPATIENT_IDLE_LOOP = 5,
    PL_STATE_IMPATIENT_IDLE_END = 6,
    PL_STATE_IMPATIENT_IDLE_END_2 = 7,

    PL_STATE_IMPATIENT_IDLE_START_CANCEL = 8,
    PL_STATE_IMPATIENT_IDLE_LOOP_CANCEL = 9,
    PL_STATE_IMPATIENT_IDLE_END_CANCEL = 10,
    PL_STATE_IMPATIENT_IDLE_END_2_CANCEL = 11,

    PL_STATE_TIPTOE = 12,
    PL_STATE_STROLL = 13,
    PL_STATE_WALK = 14,
    PL_STATE_RUN = 15,
    PL_STATE_STOP_START = 16,
    PL_STATE_STOP_END = 17,
    PL_STATE_STOP_TURN_AROUND = 18,
    PL_STATE_LIE_DOWN = 19,
    PL_STATE_PRONE_IDLE = 20,
    PL_STATE_CRAWL = 21,
    PL_STATE_PRONE_STAND_UP = 22,
    PL_STATE_JUMP_START = 23,
    PL_STATE_JUMP = 24,
    PL_STATE_JUMP_APEX = 25,
    PL_STATE_FALL = 26,
    PL_STATE_HARD_LANDING = 27,
    PL_STATE_SOFT_LANDING = 28,

    PL_STATE_HURT_START = 29,
    PL_STATE_HURT_LOOP = 30,
    PL_STATE_HURT_END = 31,
    PL_STATE_BURNT = 32,
    PL_STATE_BURNT_BOUNCE = 33,
    PL_STATE_BURNT_BOUNCE_2 = 34,
    PL_STATE_HURT_SWIMMING = 35,

    PL_STATE_KNOCKBACK_START = 36,
    PL_STATE_DIE = 37,
    PL_STATE_KNOCKED_FORWARD = 38,
    PL_STATE_KNOCKED_BACK = 39,
    PL_STATE_KNOCKED_FORWARD_STAND_UP = 40,
    PL_STATE_KNOCKED_FORWARD_JUMP_UP = 41,
    PL_STATE_KNOCKBACK_STAND_UP = 42,
    PL_STATE_KNOCKBACK_JUMP_UP = 43,
    PL_STATE_FAINT = 44,
    PL_STATE_FAINT_VANISH = 45,
    PL_STATE_FAINT_END = 46,
    PL_STATE_FAINT_SWIMMING_START = 47,
    PL_STATE_FAINT_SWIMMING = 48,

    PL_STATE_SLIDE_KUNG_FU = 49,
    PL_STATE_SLIDE_KUNG_FU_STAND_UP = 50,
    PL_STATE_SLIDE = 51,
    PL_STATE_SLIDE_STAND_UP = 52,
    PL_STATE_LADDER_CLIMB_UP = 53,
    PL_STATE_LADDER_CLIMB_OFF_TOP = 54,
    PL_STATE_LADDER_CLIMB_DOWN = 55,
    PL_STATE_LADDER_IDLE = 56,
    PL_STATE_LADDER_CLIMB_ONTO_TOP_START = 57,
    PL_STATE_LADDER_CLIMB_ONTO_TOP = 58,
    PL_STATE_HANG_IDLE = 59,
    PL_STATE_HANG_CLIMB_UP = 60,
    PL_STATE_HANG_CLIMB_DOWN = 61,
    PL_STATE_TEETER_FRONT = 62,
    PL_STATE_TEETER_RIGHT = 63,
    PL_STATE_TEETER_BACK = 64,
    PL_STATE_TEETER_LEFT = 65,
    PL_STATE_SWIM_IDLE = 66,
    PL_STATE_SWIM = 67,
    PL_STATE_SWIM_START = 68,
    PL_STATE_SWIM_END = 69,
    PL_STATE_PUSH_START = 70,
    PL_STATE_PUSH = 71,
    PL_STATE_PUSH_END = 72,
    PL_STATE_PULL_START = 73,
    PL_STATE_PULL = 74,
    PL_STATE_PULL_END = 75,
    PL_STATE_PUSH_TO_PULL = 76,
    PL_STATE_PULL_TO_PUSH = 77,
    PL_STATE_PICK_UP = 78,
    PL_STATE_PICK_UP_IDLE = 79,
    PL_STATE_THROW_START = 80,
    PL_STATE_THROW_END = 81,
    PL_STATE_CARRY = 82,
    PL_STATE_TALK_APPROACH = 83,
    PL_STATE_INTERACT = 84,
    PL_STATE_LOOK_UP = 85,
    PL_STATE_LOOK_AHEAD = 86,
    PL_STATE_LOOK_DOWN = 87,

    PL_STATE_WHACK_1 = 88,
    PL_STATE_WHACK_2 = 89,
    PL_STATE_WHACK_3 = 90,
    PL_STATE_WHACK_1_STOP = 91,
    PL_STATE_WHACK_2_STOP = 92,
    PL_STATE_WHACK_3_STOP = 93,
    PL_STATE_WHACK_AIR = 94,
    PL_STATE_WHACK_PRONE = 95,
    PL_STATE_LEVEL_2_WHACK_1 = 96,
    PL_STATE_LEVEL_2_WHACK_2 = 97,
    PL_STATE_LEVEL_2_WHACK_3 = 98,
    PL_STATE_LEVEL_2_WHACK_1_STOP = 99,
    PL_STATE_LEVEL_2_WHACK_2_STOP = 100,
    PL_STATE_LEVEL_2_WHACK_3_STOP = 101,
    PL_STATE_LEVEL_2_WHACK_AIR = 102,
    PL_STATE_LEVEL_2_WHACK_PRONE = 103,
    PL_STATE_LEVEL_3_WHACK_1 = 104,
    PL_STATE_LEVEL_3_WHACK_2 = 105,
    PL_STATE_LEVEL_3_WHACK_3 = 106,
    PL_STATE_LEVEL_3_WHACK_1_STOP = 107,
    PL_STATE_LEVEL_3_WHACK_2_STOP = 108,
    PL_STATE_LEVEL_3_WHACK_3_STOP = 109,
    PL_STATE_LEVEL_3_WHACK_AIR = 110,
    PL_STATE_LEVEL_3_WHACK_PRONE = 111,

    PL_STATE_CHAIN_PIPE_START = 112,
    PL_STATE_CHAIN_PIPE_REEL_OUT = 113,
    PL_STATE_CHAIN_PIPE_END = 114,
    PL_STATE_CHAIN_PIPE_PULL_IN = 115,
    PL_STATE_CHAIN_PIPE_STAND_UP = 116,
    PL_STATE_CHAIN_PIPE_START_AIR = 117,
    PL_STATE_CHAIN_PIPE_REEL_OUT_AIR = 118,
    PL_STATE_CHAIN_PIPE_START_PRONE = 119,
    PL_STATE_CHAIN_PIPE_REEL_OUT_PRONE = 120,
    PL_STATE_CHAIN_PIPE_END_PRONE = 121,
    PL_STATE_CHAIN_PIPE_PULL_IN_PRONE = 122,
    PL_STATE_CHAIN_PIPE_STAND_UP_PRONE = 123,
    PL_STATE_THROW_KOBAN = 124,
    PL_STATE_THROW_KOBAN_AIR = 125,
    PL_STATE_THROW_KOBAN_PRONE = 126,
    PL_STATE_THROW_FLAME_KOBAN = 127,
    PL_STATE_THROW_FLAME_KOBAN_AIR = 128,
    PL_STATE_THROW_FLAME_KOBAN_PRONE = 129,
    PL_STATE_SUDDEN_IMPACT_START = 130,
    PL_STATE_SUDDEN_IMPACT_END = 131,

    PL_STATE_MEAT_HAMMER_1 = 132,
    PL_STATE_MEAT_HAMMER_2 = 133,
    PL_STATE_MEAT_HAMMER_3 = 134,
    PL_STATE_MEAT_HAMMER_1_STOP = 135,
    PL_STATE_MEAT_HAMMER_2_STOP = 136,
    PL_STATE_MEAT_HAMMER_3_STOP = 137,
    PL_STATE_MEAT_HAMMER_AIR = 138,
    PL_STATE_MEAT_HAMMER_PRONE = 139,
    PL_STATE_WINDUP_CAM = 140,
    PL_STATE_WINDUP_CAM_PRONE = 141,
    PL_STATE_MINI_EBISU_START = 142,
    PL_STATE_MINI_EBISU_END = 143,

    PL_STATE_THROW_FIRECRACKER_BOMB = 144,
    PL_STATE_THROW_FIRECRACKER_BOMB_AIR = 145,
    PL_STATE_THROW_FIRECRACKER_BOMB_PRONE = 146,
    PL_STATE_THROW_ICE_KUNAI = 147,
    PL_STATE_THROW_ICE_KUNAI_END = 148,
    PL_STATE_THROW_ICE_KUNAI_AIR = 149,
    PL_STATE_THROW_ICE_KUNAI_PRONE = 150,
    PL_STATE_THROW_ICE_KUNAI_SPREAD = 151,
    PL_STATE_THROW_ICE_KUNAI_SPREAD_AIR = 152,
    PL_STATE_THROW_ICE_KUNAI_SPREAD_PRONE = 153,
    PL_STATE_TOPKNOT_ATK = 154,
    PL_STATE_FLIGHT = 155,

    PL_STATE_LEVEL_2_SWORD_SHIELD_START = 156,
    PL_STATE_LEVEL_2_SWORD_SHIELD_HOLD = 157,
    PL_STATE_LEVEL_2_SWORD_SHIELD_END = 158,
    PL_STATE_LEVEL_3_SWORD_SHIELD_START = 159,
    PL_STATE_LEVEL_3_SWORD_SHIELD_HOLD = 160,
    PL_STATE_LEVEL_3_SWORD_SHIELD_END = 161,
    PL_STATE_FLUTE = 162,
    PL_STATE_FLUTE_END = 163,
    PL_STATE_BAZOOKA = 164,
    PL_STATE_BAZOOKA_AIR = 165,
    PL_STATE_BAZOOKA_PRONE = 166,
    PL_STATE_BAZOOKA_SPREAD = 167,
    PL_STATE_BAZOOKA_SPREAD_AIR = 168,
    PL_STATE_BAZOOKA_SPREAD_PRONE = 169,
    PL_STATE_MERMAID_CHANGE_START = 170,
    PL_STATE_MERMAID_CHANGE_END = 171,
    PL_STATE_MERMAID_CHANGE_REVERT_START = 172,
    PL_STATE_MERMAID_CHANGE_REVERT_END = 173,
    PL_STATE_MERMAID_IDLE = 174,
    PL_STATE_MERMAID_SWIM_START = 175,
    PL_STATE_MERMAID_SWIM = 176,
    PL_STATE_MERMAID_SWIM_END = 177,
    PL_STATE_MERMAID_ATK_START = 178,
    PL_STATE_MERMAID_ATK = 179,
    PL_STATE_MERMAID_ATK_GLIDE = 180,
    PL_STATE_MERMAID_ATK_END = 181,
    PL_STATE_MERMAID_ATK_REPEAT_1 = 182,
    PL_STATE_MERMAID_ATK_REPEAT_2 = 183,
    PL_STATE_MERMAID_HURT = 184,
    PL_STATE_MERMAID_FAINT = 185,

    PL_STATE_CHANGE_CHR = 186,
    PL_STATE_START_AS_CHR = 187,

    PL_STATE_DEMO_IDLE = 188,
    PL_STATE_DEMO_RUN = 189,
    PL_STATE_DEMO_STOP = 190,
    PL_STATE_DEMO_LOW_HEALTH_IDLE = 191,
    PL_STATE_LOOK_LEFT_SLOWLY = 192,
    PL_STATE_DEMO_LOOK_UP = 193,
    PL_STATE_TALK_ANGRILY = 194,
    PL_STATE_DEMO_LOOK_UP_LOOP = 195,
    PL_STATE_DEMO_STAND = 196,
    PL_STATE_DEMO_PICK_UP = 197,
    PL_STATE_DEMO_PICK_UP_IDLE = 198,
    PL_STATE_DEMO_THROW_START = 199,
    PL_STATE_DEMO_THROW_END = 200,
    PL_STATE_DEMO_MERMAID_IDLE = 201,
    PL_STATE_DEMO_MERMAID_SWIM_START = 202,
    PL_STATE_DEMO_MERMAID_SWIM = 203,
    PL_STATE_DEMO_MERMAID_HURT = 204,
    PL_STATE_DEMO_MERMAID_FAINT = 205,
    PL_STATE_ITEM_GET = 206,
    PL_STATE_ITEM_GET_2 = 207,
    PL_STATE_ITEM_GET_2_LOOP = 208,
    PL_STATE_ITEM_GET_2_END = 209,
    PL_STATE_CALL_IMPACT = 210,
    PL_STATE_WEIRD_IDLE = 211,
    PL_STATE_PUMP_MUSCLES = 212,
    PL_STATE_GASP = 213,
    PL_STATE_SAD = 214,
    PL_STATE_DEMO_PICK_UP_HOLD = 215,
    PL_STATE_DEMO_JUMP_START = 216,
    PL_STATE_DEMO_JUMP = 217,
    PL_STATE_DEMO_FALL = 218,
    PL_STATE_SIT = 219,
    PL_STATE_DEMO_FAINT = 220,
    PL_STATE_DEMO_RUN_FAST = 221,
    PL_STATE_DEMO_BURNT = 222,
    PL_STATE_TALK_SLOWLY = 223,
    PL_STATE_YES = 224,
    PL_STATE_LOOK_BEHIND = 225,
    PL_STATE_DEMO_RUN_SLOW = 226,
    PL_STATE_DEMO_STOP_SLOW = 227,
    PL_STATE_TALK_PROUDLY = 228,
    PL_STATE_PANIC_RUN_START = 229,
    PL_STATE_PANIC_RUN = 230,
    PL_STATE_DEMO_GASP = 231,

    PL_STATE_COUNT = 232
} PlState;

#define Oshade_glist work[0].gfx
#define Oshade_alpha work[1].b0

unsigned short pl_act_get_edge_side(Task *task);
void pl_act_init_shadow(ObjSolid *obj);
void pl_act_sync_shadow(Task *task);
int pl_act_blink_invincible(Task *task);
int pl_act_dmg_hazard(Task *task);
int pl_act_dmg_kill_req(Task *task);
int pl_act_dmg_react(Task *task);
int pl_act_dmg_armor_block(Task *task, unsigned char kind);
#ifndef JAPAN_0
void pl_act_dmg_take_hit(Task *task, Task *hit);
#endif
void pl_act_dmg_apply(Task *player, Task *hit);
void pl_act_hurt_start(Task *task, short angle);
void pl_act_burnt_start(Task *task, short angle);
void pl_act_knock_back(Task *task, short angle);
void pl_act_knock_by_speed(Task *task, short angle, float other_speed);
void pl_act_reset(Task *task);
void pl_act_face_anim_run(Task *task);
unsigned char pl_act_set_keep_frame(Task *task, unsigned char state);
unsigned char pl_act_set_hold(Task *task, unsigned char state, float blend, int flags);
unsigned char pl_act_set(Task *task, unsigned char state);
unsigned char pl_act_set_last_frame(Task *task, unsigned char act);
unsigned char pl_act_begin(Task *task, unsigned char act_kind, float blend);
void pl_act_face_anim_start(Task *task);
void pl_act_face_anim_step(Task *task);
unsigned char pl_act_get_face_row(Task *task, int part);
void pl_act_face_anim_advance(Task *task, unsigned char frames, unsigned char *step,
                              unsigned char *start, unsigned char row, PlFaceFrame *faces,
                              unsigned char slot);
int pl_act_is_facing_point(Task *task, float x, float y, float z, unsigned short range);
int pl_act_turn_to_point(Task *task, float x, float y, float z, unsigned short step);
int pl_act_turn_toward(Task *task, unsigned short target, unsigned short step);
int pl_act_turn_to_yaw(Task *task, unsigned short target, unsigned short step);
Task *pl_act_find_aim_target(Task *task, Task *list, unsigned short kind, unsigned short arc,
                             float range);
Task *pl_act_find_near_kind(Task *player, Task *root, unsigned short kind, unsigned short arc,
                            float range, float height, float tolerance);
int pl_act_is_path_blocked(Vec3f *from, Vec3f *to, float step);
void pl_act_vec_tilt_up(Vec3f *v, Vec3f *out);
int pl_act_find_side_ground(ObjSolid *model, float side, float range, float height,
                            unsigned short flags, Vec3f *out, Vec3f *normal);
int pl_act_walk_find_ground(Vec3f *from, Vec3f *to, int unused1, int unused2, float range,
                            float height, Vec3f *out, ColHit *ray);
int pl_act_probe_gap(Vec3f *from, Vec3f *to, float range, float height, Vec3f *out);
int pl_act_get_dir_to_model(ObjSolid *obj, Vec3f *point);
int WATER_CK(Task *task);
int pl_act_charge_weapon(Task *task);
int pl_act_start_sword_shield(Task *task);
Gfx *pl_act_build_tint_dl(int prim, Gfx *gfx, Gfx *dl, int prim_r, int prim_g, int prim_b,
                          int env_r, int env_g, int env_b, int env_a);

extern PlAct *g_pl_act_chr_actions[];

#endif  // DOUCHU_PL_ACT_H
