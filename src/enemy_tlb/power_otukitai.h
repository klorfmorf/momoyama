#ifndef ENEMY_TLB_POWER_OTUKITAI_H
#define ENEMY_TLB_POWER_OTUKITAI_H

#include "common.h"
#include "task.h"

#define Efire_alpha   work.E.buf[7].b0
#define Efire_kind    work.E.buf[7].b1

#define Eshadow_alpha work.E.buf[7].b0
#define Eshadow_light work.E.buf[7].b1

void d_kte(Task *task, ObjSolid *obj);
void d_kte_a_ready(Task *task, ObjSolid *obj);
void d_kte_a_wait_turn(Task *task, ObjSolid *obj);
void d_kte_a_lift_off(Task *task, ObjSolid *obj);
void d_kte_a_fly_at_pl(Task *task, ObjSolid *obj);
void d_kte_a_drop(Task *task, ObjSolid *obj);
void d_kte_a_land(Task *task, ObjSolid *obj);
void d_kte_a_rest(Task *task, ObjSolid *obj);
void d_kte_a_chase_start(Task *task, ObjSolid *obj);
void d_kte_a_chase_turn(Task *task, ObjSolid *obj);
void d_kte_a_chase(Task *task, ObjSolid *obj);
void d_kte_a_far_start(Task *task, ObjSolid *obj);
void d_kte_a_far_move(Task *task, ObjSolid *obj);
void d_kte_a_return_start(Task *task, ObjSolid *obj);
void d_kte_a_turn_home(Task *task, ObjSolid *obj);
void d_kte_a_fly_home(Task *task, ObjSolid *obj);
void d_kte_a_land_home(Task *task, ObjSolid *obj);
void d_kte_a_rest_home(Task *task, ObjSolid *obj);
void d_kte_b(Task *task, ObjSolid *obj);
void d_kte_b_aim(Task *task, ObjSolid *obj);
void d_kte_b_shoot(Task *task, ObjSolid *obj);
void d_kte_b_shoot_end(Task *task, ObjSolid *obj);
void d_kte_b_rest(Task *task, ObjSolid *obj);
void d_kte_b_far_start(Task *task, ObjSolid *obj);
void d_kte_b_far_move(Task *task, ObjSolid *obj);
void d_kte_b_next(Task *task, ObjSolid *obj);
void d_kte_b_bomb(Task *task, ObjSolid *obj);
void d_kte_b_bomb_fall(Task *task, ObjSolid *obj);
void d_kte_b_bomb_explode(Task *task, ObjSolid *obj);
void d_kte_nop(void);
void d_kte_b_bomb_idle(Task *task, ObjSolid *obj);
void d_kte_b_fire_init(Task *task, ObjSolid *obj);
void d_kte_b_fire_fade(Task *task, ObjSolid *obj);
void d_kte_b_ocs_init(Task *task, ObjSolid *obj);
void d_kte_b_ocs_patrol(Task *task, ObjSolid *obj);
void d_kte_b_ocs_aim(Task *task, ObjSolid *obj);
void d_kte_b_ocs_shoot(Task *task, ObjSolid *obj);
void d_kte_b_ocs_shoot_end(Task *task, ObjSolid *obj);
void d_kte_b_ocs_rest(Task *task, ObjSolid *obj);
void d_kte_b_ocs_turn_back(Task *task, ObjSolid *obj);
void d_kte_c(Task *task, ObjSolid *obj);
void d_kte_c_near(Task *task, ObjSolid *obj);
void d_kte_c_ready(Task *task, ObjSolid *obj);
void d_kte_c_aim(Task *task, ObjSolid *obj);
void d_kte_c_charge(Task *task, ObjSolid *obj);
void d_kte_c_dash(Task *task, ObjSolid *obj);
void d_kte_c_brake(Task *task, ObjSolid *obj);
void d_kte_c_recover(Task *task, ObjSolid *obj);
void d_kte_c_chase_start(Task *task, ObjSolid *obj);
void d_kte_c_chase_turn(Task *task, ObjSolid *obj);
void d_kte_c_chase(Task *task, ObjSolid *obj);
void d_kte_c_far_start(Task *task, ObjSolid *obj);
void d_kte_c_far_move(Task *task, ObjSolid *obj);
void d_kte_c_go_home(Task *task, ObjSolid *obj);
void d_kte_c_turn_home(Task *task, ObjSolid *obj);
void d_kte_c_walk_home(Task *task, ObjSolid *obj);
void d_kte_c_idle(Task *task, ObjSolid *obj);
void d_kte_c_shadow(Task *task, ObjSolid *obj);
void d_kte_c_shadow_fade(Task *task, ObjSolid *obj);
void d_kte_d(Task *task, ObjSolid *obj);
void d_kte_d_near(Task *task, ObjSolid *obj);
void d_kte_d_wait_turn(Task *task, ObjSolid *obj);
void d_kte_d_stretch(Task *task, ObjSolid *obj);
void d_kte_d_flatten(Task *task, ObjSolid *obj);
void d_kte_d_vanish(Task *task, ObjSolid *obj);
void d_kte_d_reappear(Task *task, ObjSolid *obj);
void d_kte_d_spin(Task *task, ObjSolid *obj);
void d_kte_d_land(Task *task, ObjSolid *obj);
void d_kte_d_rest(Task *task, ObjSolid *obj);
void d_kte_d_chase_start(Task *task, ObjSolid *obj);
void d_kte_d_chase_turn(Task *task, ObjSolid *obj);
void d_kte_d_chase(Task *task, ObjSolid *obj);
void d_kte_d_far_start(Task *task, ObjSolid *obj);
void d_kte_d_far_move(Task *task, ObjSolid *obj);
void d_kte_d_turn_home(Task *task, ObjSolid *obj);
void d_kte_d_walk_home(Task *task, ObjSolid *obj);
void d_kte_on_hit(Task *task, ObjSolid *obj);
void d_kte_knockback_start(Task *task, ObjSolid *obj);
void d_kte_knockback(Task *task, ObjSolid *obj);
void d_kte_recover(Task *task, ObjSolid *obj);
void d_kte_nop_2(void);
void d_kte_puff(Task *task, int low);

#endif  // ENEMY_TLB_POWER_OTUKITAI_H
