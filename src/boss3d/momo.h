#ifndef BOSS3D_MOMO_H
#define BOSS3D_MOMO_H

#include "common.h"
#include "math_types.h"
#include "task.h"

#define MOMO_ATK_NONE       0
#define MOMO_ATK_BARGE      1
#define MOMO_ATK_ZIGZAG     2
#define MOMO_ATK_TWIRL      3
#define MOMO_ATK_METEOR     4
#define MOMO_ATK_TAIL       5
#define MOMO_ATK_SHIELD     6
#define MOMO_ATK_BARGE_PUSH 7

typedef struct MomoPose {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ float rx;
    /* 0x10 */ float ry;
    /* 0x14 */ float rz;
    /* 0x18 */ unsigned int anim;
    /* 0x1C */ float time;
} MomoPose;  // size = 0x20

typedef struct MomoWork {
    /* 0x000 */ unsigned char unk_000[0x4];
    /* 0x004 */ unsigned char stunned;
    /* 0x005 */ unsigned char halves_open;
    /* 0x006 */ unsigned char halves_closed;
    /* 0x007 */ unsigned char main_guns_fire;
    /* 0x008 */ unsigned char main_guns_broken;
    /* 0x009 */ unsigned char left_launcher_open;
    /* 0x00A */ unsigned char left_launcher_broken;
    /* 0x00B */ unsigned char right_launcher_open;
    /* 0x00C */ unsigned char right_launcher_broken;
    /* 0x00D */ unsigned char bottom_launcher_open;
    /* 0x00E */ unsigned char bottom_launcher_broken;
    /* 0x00F */ unsigned char boss_03_MOMO_TAME_FIRE;
    /* 0x010 */ unsigned char wave_cannon_broken;
    /* 0x011 */ unsigned char small_peach_mode;
    /* 0x012 */ unsigned char small_peach_count;
    /* 0x014 */ MomoPose trail[64];
    /* 0x814 */ unsigned char trail_idx;
    /* 0x815 */ unsigned char trail_on;
    /* 0x816 */ unsigned char shield;
    /* 0x817 */ unsigned char dark_alpha;
    /* 0x818 */ unsigned char unk_818[0x4];
} MomoWork;  // size = 0x81C

#define BSdefeat_x          work.BS.buf00.fl
#define BSbarge_count       work.BS.buf00.i
#define BSbarge_away_x      work.BS.buf03.i
#define BSbarge_away_y      work.BS.buf04.i
#define BSmeteor_rock_wait  work.BS.buf00.i
#define BSmeteor_interval   work.BS.buf01.i
#define BSshield_count      work.BS.buf02.i
#define BSzigzag_shots      work.BS.slot_0.i
#define BSetoile_marble_idx work.BS.buf09.i

void momo_init(Task *task, ObjSolid *obj);
void momo_intro_wait(Task *task, ObjSolid *obj);
void momo_intro_smoke(Task *task, ObjSolid *obj);
void momo_intro_talk(Task *task, ObjSolid *obj);
void momo_intro_rise(Task *task, ObjSolid *obj);
void momo_intro_eyes(Task *task, ObjSolid *obj);
void momo_intro_idle(Task *task, ObjSolid *obj);
void momo_fight_start(Task *task, ObjSolid *obj);
void momo_defeat_wait(Task *task, ObjSolid *obj);
void momo_defeat_start(Task *task, ObjSolid *obj);
void momo_defeat_rise(Task *task, ObjSolid *obj);
void momo_defeat_burn(Task *task, ObjSolid *obj);
void momo_defeat_place(Task *task, ObjSolid *obj);
void momo_defeat_float(Task *task, ObjSolid *obj);
void momo_defeat_shake(Task *task, ObjSolid *obj);
void momo_defeat_fall(Task *task, ObjSolid *obj);
void momo_defeat_idle(Task *task, ObjSolid *obj);
void momo_victory_start(Task *task, ObjSolid *obj);
void momo_victory_turn(Task *task, ObjSolid *obj);
void momo_victory_return(Task *task, ObjSolid *obj);
void momo_victory_idle(Task *task, ObjSolid *obj);
void momo_main(Task *task, ObjSolid *obj);
void momo_think(Task *task);
void momo_script_0(Task *task);
void momo_script_1(Task *task);
void momo_script_2(Task *task);
void momo_set_atk(Task *task, unsigned char attack, int delay);
void momo_to_main(Task *task);
void momo_nop(Task *task, ObjSolid *obj);
void momo_barge_start(Task *task, ObjSolid *obj);
void momo_barge_back(Task *task, ObjSolid *obj);
void momo_barge_away(Task *task, ObjSolid *obj);
void momo_barge_charge(Task *task, ObjSolid *obj);
void momo_barge_push(Task *task, ObjSolid *obj);
void momo_barge_turn(Task *task, ObjSolid *obj);
void momo_barge_end(Task *task, ObjSolid *obj);
void momo_zigzag_start(Task *task, ObjSolid *obj);
void momo_zigzag_approach(Task *task, ObjSolid *obj);
void momo_zigzag_shoot(Task *task, ObjSolid *obj);
void momo_zigzag_move(Task *task, ObjSolid *obj);
void momo_twirl_start(Task *task, ObjSolid *obj);
void momo_twirl_approach(Task *task, ObjSolid *obj);
void momo_twirl_cross(Task *task, ObjSolid *obj);
void momo_twirl_end(Task *task, ObjSolid *obj);
void momo_meteor_start(Task *task, ObjSolid *obj);
void momo_meteor_move(Task *task, ObjSolid *obj);
void momo_meteor_fade(Task *task, ObjSolid *obj);
void momo_meteor_fire(Task *task, ObjSolid *obj);
void momo_tail_start(Task *task, ObjSolid *obj);
void momo_tail_jump(Task *task, ObjSolid *obj);
void momo_tail_circle(Task *task, ObjSolid *obj);
void momo_tail_strike(Task *task, ObjSolid *obj);
void momo_tail_end(Task *task, ObjSolid *obj);
void momo_shield_start(Task *task, ObjSolid *obj);
void momo_shield_away(Task *task, ObjSolid *obj);
void momo_shield_again(Task *task, ObjSolid *obj);
void momo_shield_circle(Task *task, ObjSolid *obj);
void momo_shield_charge(Task *task, ObjSolid *obj);
void momo_shield_stop(Task *task, ObjSolid *obj);
void momo_shield_bounced(Task *task, ObjSolid *obj);
void momo_check_shield(Task *task);
void momo_flinch_hard_start(Task *task, ObjSolid *obj);
void momo_flinch_start(Task *task, ObjSolid *obj);
void momo_flinch(Task *task, ObjSolid *obj);
void momo_toss_start(Task *task, ObjSolid *obj);
void momo_toss_high_start(Task *task, ObjSolid *obj);
void momo_toss_fly(Task *task, ObjSolid *obj);
void momo_toss_land(Task *task, ObjSolid *obj);
void momo_nop_2(Task *task, ObjSolid *obj);
void momo_rushed_start(Task *task, ObjSolid *obj);
void momo_rushed(Task *task, ObjSolid *obj);
void momo_rushed_end(Task *task, ObjSolid *obj);
void momo_hooked_start(Task *task, ObjSolid *obj);
void momo_hooked_pull(Task *task, ObjSolid *obj);
void momo_hooked_swing(Task *task, ObjSolid *obj);
void momo_hooked_throw(Task *task, ObjSolid *obj);
void momo_hooked_land(Task *task, ObjSolid *obj);
void momo_hooked_free(Task *task, ObjSolid *obj);
void momo_held_start(Task *task, ObjSolid *obj);
void momo_held(Task *task, ObjSolid *obj);
void momo_nop_3(void);
void momo_dodge_start(Task *task, ObjSolid *obj);
void momo_dodge_turn(Task *task, ObjSolid *obj);
void momo_dodge_run(Task *task, ObjSolid *obj);
void momo_dodge_stop(Task *task, ObjSolid *obj);
void momo_wince_start(Task *task, ObjSolid *obj);
void momo_wince(Task *task, ObjSolid *obj);
void momo_hit_main(Task *task, ObjSolid *obj);
void momo_set_guard_normal(void);
void momo_set_guard_demo(void);
void momo_nop_4(void);
void momo_set_guard_atk(void);
void momo_nop_5(void);
void momo_set_guard_hurt(void);
void momo_set_target(Task *task);
Task *momo_create_balberra(void);
Task *momo_create(void);
void momo_shoot_marble(Task *task, unsigned char base);
Task *momo_barge_hit_create(void);
void momo_barge_hit_main(Task *task, ObjSolid *obj);

extern MomoWork *boss_03_all_work;

#endif  // BOSS3D_MOMO_H
