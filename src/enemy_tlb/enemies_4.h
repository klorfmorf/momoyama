#ifndef ENEMY_TLB_ENEMIES_4_H
#define ENEMY_TLB_ENEMIES_4_H

#include "common.h"
#include "task.h"

#define Ekakasi_wait               work.E.buf[0].b0

#define Ekubideko_mode             work.E.buf[0].u

#define Esikaodori_bullet_kind     work.E.buf[6].u

#define Ehome_chase_xz             work.E.buf[1].hu0
#define Ehome_start_y              work.E.buf[4].h0

#define Eyaw_ocs                   work.E.buf[0].hu1
#define Eyaw_yaw                   work.E.buf[4].fl

#define Eocs_squad_ocs             work.E.buf[0].hu1
#define Eocs_squad_pass_through    work.E.buf[1].i

#define Eotukitai_rote_turn        work.E.buf[0].h0
#define Eotukitai_rote_ocs         work.E.buf[0].hu1
#define Eotukitai_rote_walk_frames work.E.buf[1].hu0
#define Eotukitai_rote_turned      work.E.buf[3].h0
#define Eotukitai_rote_walk_left   work.E.buf[3].hu1

void sisigasira_init(Task *task, ObjSolid *obj);
void sisigasira_check_height(Task *task, ObjSolid *obj);
void sisigasira_chase(Task *task, ObjSolid *obj);
void sisigasira_slow_down(Task *task, ObjSolid *obj);
void sisigasira_idle_start(Task *task, ObjSolid *obj);
void sisigasira_idle(Task *task, ObjSolid *obj);
void sisigasira_turn_home(Task *task, ObjSolid *obj);
void sisigasira_go_home(Task *task, ObjSolid *obj);
void sd_set(Task *task, ObjSolid *obj);
void sikaodori_stop(Task *task, ObjSolid *obj);
void sikaodori_turn(Task *task, ObjSolid *obj);
void sikaodori_shoot_start(Task *task, ObjSolid *obj);
void sikaodori_shoot(Task *task, ObjSolid *obj);
void sikaodori_shoot_rest(Task *task, ObjSolid *obj);
void sikaodori_chase_start(Task *task, ObjSolid *obj);
void sikaodori_chase(Task *task, ObjSolid *obj);
void sikaodori_wait_start(Task *task, ObjSolid *obj);
void sikaodori_wait(Task *task, ObjSolid *obj);
void sikaodori_on_hit(Task *task, ObjSolid *obj);
void sd_koke(Task *task, ObjSolid *obj);
void sikaodori_land(Task *task, ObjSolid *obj);
void sikaodori_bullet_init(Task *task, ObjSolid *obj);
void sikaodori_bullet_fly(Task *task, ObjSolid *obj);
void sikaodori_ocs_init(Task *task, ObjSolid *obj);
void sikaodori_ocs_wait(Task *task, ObjSolid *obj);
void sikaodori_ocs_turn(Task *task, ObjSolid *obj);
void sikaodori_ocs_shoot(Task *task, ObjSolid *obj);
void sikaodori_ocs_shoot_rest(Task *task, ObjSolid *obj);
void sikaodori_ocs_turn_back(Task *task, ObjSolid *obj);
int otukitai_normal_check_fall(Task *task);
void otukitai_normal_init(Task *task, ObjSolid *obj);
void otukitai_normal_idle_start(Task *task, ObjSolid *obj);
void otukitai_normal_wait_land(Task *task, ObjSolid *obj);
void otukitai_normal_spin_start(Task *task, ObjSolid *obj);
void otukitai_normal_spin(Task *task, ObjSolid *obj);
void otukitai_normal_spin_slow(Task *task, ObjSolid *obj);
void otukitai_normal_spin_rest(Task *task, ObjSolid *obj);
void otukitai_normal_chase_start(Task *task, ObjSolid *obj);
void otukitai_normal_chase_turn(Task *task, ObjSolid *obj);
void otukitai_normal_chase(Task *task, ObjSolid *obj);
void otukitai_normal_far_start(Task *task, ObjSolid *obj);
void otukitai_normal_far_move(Task *task, ObjSolid *obj);
void otukitai_normal_turn_home(Task *task, ObjSolid *obj);
void otukitai_normal_go_home(Task *task, ObjSolid *obj);
void otukitai_normal_ocs_init(Task *task, ObjSolid *obj);
void otukitai_normal_ocs_play(Task *task, ObjSolid *obj);
void otukitai_present_init(Task *task, ObjSolid *obj);
void otukitai_present_turn(Task *task, ObjSolid *obj);
void otukitai_present_shoot(Task *task, ObjSolid *obj);
void otukitai_present_shoot_end(Task *task, ObjSolid *obj);
void otukitai_present_rest(Task *task, ObjSolid *obj);
void otukitai_present_far_start(Task *task, ObjSolid *obj);
void otukitai_present_circle(Task *task, ObjSolid *obj);
void otukitai_present_bullet_init(Task *task, ObjSolid *obj);
void otukitai_present_bullet_fly(Task *task, ObjSolid *obj);
void otukitai_present_ocs_init(Task *task, ObjSolid *obj);
void otukitai_present_ocs_wait(Task *task, ObjSolid *obj);
void otukitai_present_ocs_turn(Task *task, ObjSolid *obj);
void otukitai_present_ocs_shoot(Task *task, ObjSolid *obj);
void otukitai_present_ocs_shoot_end(Task *task, ObjSolid *obj);
void otukitai_present_ocs_rest(Task *task, ObjSolid *obj);
void otukitai_present_ocs_turn_back(Task *task, ObjSolid *obj);
void otukitai_jump_init(Task *task, ObjSolid *obj);
void otukitai_jump_start(Task *task, ObjSolid *obj);
void otukitai_jump_hop_1(Task *task, ObjSolid *obj);
void otukitai_jump_hop_2(Task *task, ObjSolid *obj);
void otukitai_jump_hop_3(Task *task, ObjSolid *obj);
void otukitai_jump_land(Task *task, ObjSolid *obj);
void otukitai_jump_turn(Task *task, ObjSolid *obj);
void otukitai_jump_chase_start(Task *task, ObjSolid *obj);
void otukitai_jump_chase_turn(Task *task, ObjSolid *obj);
void otukitai_jump_chase(Task *task, ObjSolid *obj);
void otukitai_jump_far_start(Task *task, ObjSolid *obj);
void otukitai_jump_far_move(Task *task, ObjSolid *obj);
void otukitai_rote_init(Task *task, ObjSolid *obj);
void otukitai_rote_walk_start(Task *task, ObjSolid *obj);
void otukitai_rote_walk(Task *task, ObjSolid *obj);
void otukitai_rote_turn(Task *task, ObjSolid *obj);
void syansyan_init(Task *task, ObjSolid *obj);
void syansyan_hover(Task *task, ObjSolid *obj);
void syansyan_rise(Task *task, ObjSolid *obj);
void syansyan_chase(Task *task, ObjSolid *obj);
void syansyan_turn(Task *task, ObjSolid *obj);
void syansyan_rest(Task *task, ObjSolid *obj);
void syansyan_dive(Task *task, ObjSolid *obj);
void syansyan_dive_turn(Task *task, ObjSolid *obj);
void syansyan_dive_start(Task *task, ObjSolid *obj);
void syansyan_far_move(Task *task, ObjSolid *obj);
void syansyan_far_start(Task *task, ObjSolid *obj);
void syansyan_go_home(Task *task, ObjSolid *obj);
void syansyan_turn_home(Task *task, ObjSolid *obj);
void kubideko_init(Task *task, ObjSolid *obj);
void kubideko_wait_shoot(Task *task, ObjSolid *obj);
void kubideko_shot_end(Task *task, ObjSolid *obj);
void kubideko_hidden_wait(Task *task, ObjSolid *obj);
void kubideko_rise(Task *task, ObjSolid *obj);
void kubideko_up_shoot(Task *task, ObjSolid *obj);
void kubideko_up_shot_end(Task *task, ObjSolid *obj);
void kubideko_sink(Task *task, ObjSolid *obj);
void kakasi_shot_end(Task *task, ObjSolid *obj);
void kakasi_wait(Task *task, ObjSolid *obj);
void kakasi_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ENEMIES_4_H
