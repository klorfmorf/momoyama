#ifndef BOSS3D_TAISANBA_H
#define BOSS3D_TAISANBA_H

#include "common.h"
#include "task.h"

#define TAISANBA_ATK_NONE          0
#define TAISANBA_ATK_MARBLE        1
#define TAISANBA_ATK_TAI           2
#define TAISANBA_ATK_CLUB          3
#define TAISANBA_ATK_HEADBUTT      4
#define TAISANBA_ATK_DEEP_MARBLE   5
#define TAISANBA_ATK_DEEP_CLUB     6
#define TAISANBA_ATK_SPIN          20
#define TAISANBA_ATK_SPIN_SLOW     21
#define TAISANBA_ATK_EYE           22
#define TAISANBA_ATK_CIRCLE_MARBLE 23

typedef struct TaisanbaWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ unsigned short bubble_sd;
    /* 0x08 */ int bubble_wait;
    /* 0x0C */ unsigned char bubbles_off;
    /* 0x0D */ unsigned char unk_0d[0x3];
} TaisanbaWork;  // size = 0x10

#define BStaisanba_atk_kind work.BS.buf18.u
#define BScircle_count      work.BS.slot_0.i
#define BSdeep_marble_idx   work.BS.slot_0.i
#define BSswim_x            work.BS.buf08.fl
#define BSswim_z            work.BS.buf10.fl
#define BSswim_y            work.BS.buf09.fl
#define BScircle_radius     work.BS.buf02.i
#define BSeye_shot          work.BS.buf03.task
#define BSspin_speed        work.BS.buf00.fl
#define BSclub_splashed     work.BS.buf00.i
#define BStai_x             work.BS.buf00.i
#define BSmarble_x          work.BS.buf00.fl
#define BSmarble_count      work.BS.buf00.i
#define BSdrift_boss        work.BS.buf00.task

void taisanba_init(Task *task, ObjSolid *obj);
void taisanba_intro_hide(Task *task, ObjSolid *obj);
void taisanba_intro_swim(Task *task, ObjSolid *obj);
void taisanba_intro_leap(Task *task, ObjSolid *obj);
void taisanba_intro_fall(Task *task, ObjSolid *obj);
void taisanba_intro_float(Task *task, ObjSolid *obj);
void taisanba_intro_roar(Task *task, ObjSolid *obj);
void taisanba_intro_end(Task *task, ObjSolid *obj);
void taisanba_fight_start(Task *task, ObjSolid *obj);
void taisanba_fight_settle(Task *task, ObjSolid *obj);
void taisanba_fight_ready(Task *task, ObjSolid *obj);
void taisanba_defeat_wait(Task *task, ObjSolid *obj);
void taisanba_defeat_start(Task *task, ObjSolid *obj);
void taisanba_defeat_sink(Task *task, ObjSolid *obj);
void taisanba_defeat_burn(Task *task, ObjSolid *obj);
void taisanba_defeat_rise(Task *task, ObjSolid *obj);
void taisanba_defeat_float(Task *task, ObjSolid *obj);
void taisanba_defeat_leap(Task *task, ObjSolid *obj);
void boss3D_TAISANBA_down1_tsk(Task *task, ObjSolid *obj);
void taisanba_victory_start(Task *task, ObjSolid *obj);
void taisanba_victory_return(Task *task, ObjSolid *obj);
void taisanba_victory_turn(Task *task, ObjSolid *obj);
void taisanba_victory_settle(Task *task, ObjSolid *obj);
void taisanba_victory_idle(Task *task, ObjSolid *obj);
void taisanba_surface_start(Task *task, ObjSolid *obj);
void taisanba_surface_settle(Task *task, ObjSolid *obj);
void taisanba_deep_start(Task *task, ObjSolid *obj);
void taisanba_deep_settle(Task *task, ObjSolid *obj);
void taisanba_to_main(Task *task);
void taisanba_unused_rise(Task *task, ObjSolid *obj);
void taisanba_unused_rise_main(Task *task, ObjSolid *obj);
void taisanba_swim_start(Task *task, int time);
void taisanba_swim(Task *task, ObjSolid *obj);
void taisanba_unused_sink(Task *task, ObjSolid *obj);
void taisanba_unused_sink_main(Task *task, ObjSolid *obj);
void taisanba_surface_main(Task *task, ObjSolid *obj);
void taisanba_flee(Task *task, ObjSolid *obj);
void taisanba_surface_dive(Task *task, ObjSolid *obj);
void taisanba_surface_dive_end(Task *task, ObjSolid *obj);
void taisanba_submerge(Task *task, ObjSolid *obj);
void taisanba_breach_start(Task *task, ObjSolid *obj);
void taisanba_breach_rise(Task *task, ObjSolid *obj);
void taisanba_breach_fall(Task *task, ObjSolid *obj);
void taisanba_breach_land(Task *task, ObjSolid *obj);
void taisanba_deep_turn(Task *task, ObjSolid *obj);
void taisanba_deep_wait(Task *task, ObjSolid *obj);
void taisanba_deep_swim_start(Task *task, int time, float speed);
void taisanba_deep_swim(Task *task, ObjSolid *obj);
void taisanba_unused_sink_2(Task *task, ObjSolid *obj);
void taisanba_unused_rise_2(Task *task, ObjSolid *obj);
void taisanba_sink_start(Task *task, ObjSolid *obj);
void taisanba_sink(Task *task, ObjSolid *obj);
void taisanba_nop(Task *task, ObjSolid *obj);
void taisanba_surface_think(Task *task);
void taisanba_deep_think(Task *task);
void taisanba_circle_think(Task *task);
void taisanba_script_demo(Task *task);
void taisanba_script_0(Task *task);
void taisanba_script_1(Task *task);
void taisanba_script_2(Task *task);
void taisanba_set_atk(Task *task, unsigned char attack, int delay);
void taisanba_club_start(Task *task, ObjSolid *obj);
void taisanba_club_approach(Task *task, ObjSolid *obj);
void taisanba_club_leap(Task *task, ObjSolid *obj);
void taisanba_club_hit(Task *task, ObjSolid *obj);
void taisanba_club_end(Task *task, ObjSolid *obj);
void taisanba_tai_start(Task *task, ObjSolid *obj);
void taisanba_tai_move(Task *task, ObjSolid *obj);
void taisanba_tai_leap(Task *task, ObjSolid *obj);
void taisanba_tai_aim(Task *task, ObjSolid *obj);
void taisanba_tai_ready(Task *task, ObjSolid *obj);
void taisanba_tai_fire(Task *task, ObjSolid *obj);
void taisanba_tai_end(Task *task, ObjSolid *obj);
void taisanba_marble_start(Task *task, ObjSolid *obj);
void taisanba_marble_move(Task *task, ObjSolid *obj);
void taisanba_marble_leap(Task *task, ObjSolid *obj);
void taisanba_marble_aim(Task *task, ObjSolid *obj);
void taisanba_marble_ready(Task *task, ObjSolid *obj);
void taisanba_marble_fire(Task *task, ObjSolid *obj);
void taisanba_marble_end(Task *task, ObjSolid *obj);
void taisanba_headbutt_start(Task *task, ObjSolid *obj);
void taisanba_headbutt_away(Task *task, ObjSolid *obj);
void taisanba_headbutt_circle(Task *task, ObjSolid *obj);
void taisanba_headbutt(Task *task, ObjSolid *obj);
void taisanba_headbutt_end(Task *task, ObjSolid *obj);
void taisanba_spin_start(Task *task, ObjSolid *obj);
void taisanba_spin_approach(Task *task, ObjSolid *obj);
void taisanba_spin_rise(Task *task, ObjSolid *obj);
void taisanba_spin_ready(Task *task, ObjSolid *obj);
void taisanba_spin(Task *task, ObjSolid *obj);
void taisanba_spin_slow(Task *task, ObjSolid *obj);
void taisanba_circle_start(Task *task, ObjSolid *obj);
void taisanba_circle(Task *task, ObjSolid *obj);
void taisanba_eye_start(Task *task, ObjSolid *obj);
void taisanba_eye_rise(Task *task, ObjSolid *obj);
void taisanba_eye_fire(Task *task, ObjSolid *obj);
void taisanba_eye_wait(Task *task, ObjSolid *obj);
void taisanba_eye_back(Task *task, ObjSolid *obj);
void taisanba_circle_marble_start(Task *task, ObjSolid *obj);
void taisanba_circle_marble_fire(Task *task, ObjSolid *obj);
void taisanba_deep_marble_start(Task *task, ObjSolid *obj);
void taisanba_deep_marble_rise(Task *task, ObjSolid *obj);
void taisanba_deep_marble_move(Task *task, ObjSolid *obj);
void taisanba_deep_marble_fire(Task *task, ObjSolid *obj);
void taisanba_deep_marble_end(Task *task, ObjSolid *obj);
void taisanba_deep_club_start(Task *task, ObjSolid *obj);
void taisanba_deep_club_approach(Task *task, ObjSolid *obj);
void taisanba_deep_club_land(Task *task, ObjSolid *obj);
void taisanba_deep_club_dash(Task *task, ObjSolid *obj);
void taisanba_deep_club_circle(Task *task, ObjSolid *obj);
void taisanba_deep_club_close(Task *task, ObjSolid *obj);
void taisanba_deep_club_swing(Task *task, ObjSolid *obj);
void taisanba_deep_club_hit(Task *task, ObjSolid *obj);
void taisanba_deep_club_end(Task *task, ObjSolid *obj);
void taisanba_flinch_hard_start(Task *task, ObjSolid *obj);
void taisanba_flinch_start(Task *task, ObjSolid *obj);
void taisanba_flinch(Task *task, ObjSolid *obj);
void taisanba_toss_start(Task *task, ObjSolid *obj);
void taisanba_toss_high_start(Task *task, ObjSolid *obj);
void taisanba_toss_fly(Task *task, ObjSolid *obj);
void taisanba_toss_splash(Task *task, ObjSolid *obj);
void taisanba_toss_float(Task *task, ObjSolid *obj);
void taisanba_toss_recover(Task *task, ObjSolid *obj);
void taisanba_deep_toss_start(Task *task, ObjSolid *obj);
void taisanba_deep_toss_high_start(Task *task, ObjSolid *obj);
void taisanba_deep_toss_fly(Task *task, ObjSolid *obj);
void taisanba_deep_toss_bounce(Task *task, ObjSolid *obj);
void taisanba_deep_toss_lie(Task *task, ObjSolid *obj);
void taisanba_deep_get_up(Task *task, ObjSolid *obj);
void taisanba_rushed_start(Task *task, ObjSolid *obj);
void taisanba_rushed(Task *task, ObjSolid *obj);
void taisanba_rushed_end(Task *task, ObjSolid *obj);
void taisanba_hooked_start(Task *task, ObjSolid *obj);
void taisanba_hooked_pull(Task *task, ObjSolid *obj);
void taisanba_hooked_swing(Task *task, ObjSolid *obj);
void taisanba_hooked_throw(Task *task, ObjSolid *obj);
void taisanba_hooked_land(Task *task, ObjSolid *obj);
void taisanba_hooked_free(Task *task, ObjSolid *obj);
void taisanba_held_start(Task *task, ObjSolid *obj);
void taisanba_held(Task *task, ObjSolid *obj);
void taisanba_keep_in(void);
void taisanba_dodge_start(Task *task, ObjSolid *obj);
void taisanba_dodge_turn(Task *task, ObjSolid *obj);
void taisanba_dodge_run(Task *task, ObjSolid *obj);
void taisanba_dodge_stop(Task *task, ObjSolid *obj);
void taisanba_hit_main(Task *task, ObjSolid *obj);
void taisanba_set_guard_normal(void);
void taisanba_set_guard_demo(void);
void taisanba_nop_2(void);
void taisanba_set_guard_atk(void);
void taisanba_nop_3(void);
void taisanba_set_guard_hurt(void);
void taisanba_set_target(Task *task);
Task *taisanba_create(void);
float taisanba_get_water_level(void);
int taisanba_is_above_water(Task *task, float offset);
int taisanba_is_underwater(void);
void taisanba_drift(Task *task);
void taisanba_drift_create(Task *task);
void taisanba_drift_main(Task *task, ObjSolid *obj);
unsigned char taisanba_float_to(Task *task, float step, float max);
int taisanba_float(Task *task);
void taisanba_splash(Task *task, float scale_a, float scale_b, float scale_c);
void taisanba_bubbles(Task *task);
void taisanba_bubble_sd(Task *task);
Task *taisanba_headbutt_create(void);
void taisanba_headbutt_main(Task *task, ObjSolid *obj);

extern TaisanbaWork *g_taisanba_work;

#endif  // BOSS3D_TAISANBA_H
