#ifndef ENEMY_TLB_ENEMIES_3_H
#define ENEMY_TLB_ENEMIES_3_H

#include "common.h"
#include "task.h"
#include "enemy_tlb/congo_tsurami.h"

#define TATAMI_STARTED   g_ene_mgr.buf03.fl
#define Etatami_delay    work.E.buf[0].u
#define Etatami_trigger  work.E.buf[1].u

#define Eflame_alpha     work.E.buf[4].b0

#define Erose_wags       work.E.buf[3].b0
#define Erose_right      work.E.buf[4].b0
#define Erose_right_done work.E.buf[4].b1
#define Erose_left       work.E.buf[4].b2
#define Erose_left_done  work.E.buf[4].b3
#define Erose_offset_x   work.E.buf[5].b0
#define Erose_offset_y   work.E.buf[5].b1
#define Erose_offset_z   work.E.buf[5].b2

void kadomatu_init(Task *task, ObjSolid *obj);
void kadomatu_near(Task *task, ObjSolid *obj);
void kadomatu_shoot_1(Task *task, ObjSolid *obj);
void kadomatu_shoot_2(Task *task, ObjSolid *obj);
void kadomatu_shoot_3(Task *task, ObjSolid *obj);
void kadomatu_wait(Task *task, ObjSolid *obj);
void kadomatu_end_shoot(Task *task, ObjSolid *obj);
void kadomatu_wait_anim(Task *task, ObjSolid *obj);
void kadomatu_rest(Task *task, ObjSolid *obj);
void kadomatu_mid(Task *task, ObjSolid *obj);
void enemies_3_nop(void);
void kadomatu_far(Task *task, ObjSolid *obj);
void kadomatu_next(Task *task, ObjSolid *obj);
void kadomatu_bullet_init(Task *task, ObjSolid *obj);
void kadomatu_bullet_fly(Task *task, ObjSolid *obj);
void syouyu_uo_init(Task *task, ObjSolid *obj);
void enemies_3_nop_2(void);
void syouyu_uo_shoot(Task *task, ObjSolid *obj);
void syouyu_uo_wait_anim(Task *task, ObjSolid *obj);
void syouyu_uo_rest(Task *task, ObjSolid *obj);
void syouyu_uo_move_start(Task *task, ObjSolid *obj);
void syouyu_uo_move(Task *task, ObjSolid *obj);
void syouyu_uo_bullet_init(Task *task, ObjSolid *obj);
void syouyu_uo_bullet_fly(Task *task, ObjSolid *obj);
void hadou_ninja_init(Task *task, ObjSolid *obj);
void hadou_ninja_reload(Task *task, ObjSolid *obj);
void hadou_ninja_wait(Task *task, ObjSolid *obj);
void hadou_ninja_shoot(Task *task, ObjSolid *obj);
void hadou_ninja_wait_anim(Task *task, ObjSolid *obj);
void hadou_ninja_rest(Task *task, ObjSolid *obj);
void hadou_ninja_hit(Task *task, ObjSolid *obj);
void hadou_ninja_blink(Task *task, ObjSolid *obj);
void enemies_3_nop_3(void);
void hadou_ninja_ball_init(Task *task, ObjSolid *obj);
void hadou_ninja_ball_grow(Task *task, ObjSolid *obj);
void hadou_ninja_ball_hold(Task *task, ObjSolid *obj);
void hadou_ninja_ball_shrink(Task *task, ObjSolid *obj);
void enemies_3_nop_4(void);
void enemies_3_stretch_vanish(Task *task, ObjSolid *obj);
void tenjou_ninja_init(Task *task, ObjSolid *obj);
void tenjou_ninja_wait_near(Task *task, ObjSolid *obj);
void tenjou_ninja_ready(Task *task, ObjSolid *obj);
void tenjou_ninja_throw_1(Task *task, ObjSolid *obj);
void tenjou_ninja_wait_anim_1(Task *task, ObjSolid *obj);
void tenjou_ninja_windup_2(Task *task, ObjSolid *obj);
void tenjou_ninja_throw_2(Task *task, ObjSolid *obj);
void tenjou_ninja_wait_anim_2(Task *task, ObjSolid *obj);
void tenjou_ninja_windup_3(Task *task, ObjSolid *obj);
void tenjou_ninja_throw_3(Task *task, ObjSolid *obj);
void tenjou_ninja_wait_anim_3(Task *task, ObjSolid *obj);
void tenjou_ninja_rest(Task *task, ObjSolid *obj);
void syuriken_init(Task *task, ObjSolid *obj);
void syuriken_fly(Task *task, ObjSolid *obj);
void syuriken_stuck(Task *task, ObjSolid *obj);
void syuriken_bounce(Task *task, ObjSolid *obj);
void syuriken_fall(Task *task, ObjSolid *obj);
void syuriken_land(Task *task, ObjSolid *obj);
void tatami_init(Task *task, ObjSolid *obj);
void tatami_wait_trigger(Task *task, ObjSolid *obj);
void tatami_flip_up(Task *task, ObjSolid *obj);
void tatami_tumble(Task *task, ObjSolid *obj);
void tatami_fly(Task *task, ObjSolid *obj);
void kabukimono_init(Task *task, ObjSolid *obj);
void kabukimono_near(Task *task, ObjSolid *obj);
void kabukimono_windup(Task *task, ObjSolid *obj);
void kabukimono_blow(Task *task, ObjSolid *obj);
void kabukimono_wait_anim(Task *task, ObjSolid *obj);
void kabukimono_close(Task *task, ObjSolid *obj);
void kabukimono_wait_close(Task *task, ObjSolid *obj);
void kabukimono_rest(Task *task, ObjSolid *obj);
void kabukimono_stop(Task *task, ObjSolid *obj);
void kabukimono_wait_turn(Task *task, ObjSolid *obj);
void kabukimono_chase(Task *task, ObjSolid *obj);
void kabukimono_far_step(Task *task, ObjSolid *obj);
void kabukimono_circle(Task *task, ObjSolid *obj);
void kabukimono_flame_init(Task *task, ObjSolid *obj);
void kabukimono_flame_fly(Task *task, ObjSolid *obj);
void kabukimono_2_init(Task *task, ObjSolid *obj);
void kabukimono_2_patrol(Task *task, ObjSolid *obj);
void kabukimono_2_near(Task *task, ObjSolid *obj);
void kabukimono_2_windup(Task *task, ObjSolid *obj);
void kabukimono_2_blow(Task *task, ObjSolid *obj);
void kabukimono_2_wait_anim(Task *task, ObjSolid *obj);
void kabukimono_2_close(Task *task, ObjSolid *obj);
void kabukimono_2_wait_close(Task *task, ObjSolid *obj);
void kabukimono_2_rest(Task *task, ObjSolid *obj);
void kabukimono_2_turn_back(Task *task, ObjSolid *obj);
void musical_init(Task *task, ObjSolid *obj);
void musical_near(Task *task, ObjSolid *obj);
void musical_throw_roses(Task *task, ObjSolid *obj);
void musical_rest(Task *task, ObjSolid *obj);
void musical_mid(Task *task, ObjSolid *obj);
void musical_chase(Task *task, ObjSolid *obj);
void musical_chase_end(Task *task, ObjSolid *obj);
void musical_far(Task *task, ObjSolid *obj);
void musical_jump(Task *task, ObjSolid *obj);
void musical_land(Task *task, ObjSolid *obj);
void rose_init(Task *task, ObjSolid *obj);
void rose_fly(Task *task, ObjSolid *obj);
void rose_cling(Task *task, ObjSolid *obj);
void rose_let_go(Task *task, ObjSolid *obj);
void kitune_omen_init(Task *task, ObjSolid *obj);
void kitune_omen_near(Task *task, ObjSolid *obj);
void kitune_omen_windup(Task *task, ObjSolid *obj);
void kitune_omen_blow(Task *task, ObjSolid *obj);
void kitune_omen_wait_anim(Task *task, ObjSolid *obj);
void kitune_omen_rest(Task *task, ObjSolid *obj);
void kitune_omen_stop(Task *task, ObjSolid *obj);
void kitune_omen_wait_turn(Task *task, ObjSolid *obj);
void kitune_omen_flame_init(Task *task, ObjSolid *obj);
void kitune_omen_flame_fly(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ENEMIES_3_H
