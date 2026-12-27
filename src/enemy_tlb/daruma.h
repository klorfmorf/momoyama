#ifndef ENEMY_TLB_DARUMA_H
#define ENEMY_TLB_DARUMA_H

#include "common.h"
#include "task.h"

#define DARUMA_FLAGS       g_ene_mgr.buf00.u
#define DARUMA_JUMP_FRAMES g_ene_mgr.buf00.hu0

#define Edaruma_walk_done  work.E.slots_34[1].b0
#define Edaruma_walk       work.E.slots_34[2].task

#define Edaruma_attack     work.E.buf[0].b0
#define Edaruma_thrown     work.E.buf[0].b2
#define Edaruma_spin       work.E.buf[1].hu0
#define Edaruma_speed      work.E.buf[2].fl
#define Edaruma_core       work.E.buf[3].task
#define Edaruma_target_x   work.E.buf[4].fl
#define Edaruma_target_z   work.E.buf[5].fl
#define Edaruma_alpha      work.E.buf[6].hu0
#define Edaruma_dist       work.E.buf[7].fl

#define Etama_dud          work.E.buf[0].b3
#define Etama_prev_x       work.E.buf[1].fl
#define Etama_speed        work.E.buf[2].fl
#define Etama_thrower      work.E.buf[3].task
#define Etama_target_x     work.E.buf[4].fl
#define Etama_target_z     work.E.buf[5].fl
#define Etama_prev_z       work.E.buf[6].fl
#define Etama_prev_y       work.E.buf[7].fl

#define Ecore_life         work.E.buf[0].b1
#define Ecore_hit_timer    work.E.buf[1].hu1
#define Ecore_beat         work.E.buf[2].hu0
#define Ecore_glow         work.E.buf[2].hu1
#define Ecore_body         work.E.buf[3].task

#define Eflash_alpha       work.E.buf[0].b0
#define Eflash_dist        work.E.buf[1].fl
#define Eflash_r           work.E.buf[2].b0
#define Eflash_g           work.E.buf[2].b1
#define Eflash_b           work.E.buf[2].b2
#define Eflash_core        work.E.buf[3].task

#define Eshard_alpha       work.E.buf[0].b0
#define Eshard_spin_x      work.E.buf[1].hu0
#define Eshard_spin_y      work.E.buf[1].hu1
#define Eshard_spin_z      work.E.buf[2].hu0
#define Eshard_core        work.E.buf[3].task

#define Ebcamera_back      work.E.buf[1].hu0
#define Ebcamera_zoom      work.E.buf[1].b2
#define Ebcamera_cut_width work.E.buf[1].b3
#define Ebcamera_shake     work.E.buf[3].fl
#define Ebcamera_light     work.E.buf[4].task
#define Ebcamera_cam       work.E.buf[5].task

#define Etrail_alpha       work.E.buf[0].b0

#define Eburst_alpha       work.E.buf[2].b1
#define Eburst_flags       work.E.buf[6].u

void Daruma_wait_pl(Task *task, ObjSolid *obj);
void Daruma_entry(Task *task, ObjSolid *obj);
void Daruma_born1(Task *task, ObjSolid *obj);
void Daruma_born2(Task *task, ObjSolid *obj);
void Daruma_born3(Task *task, ObjSolid *obj);
void Daruma_henkei1(Task *task, ObjSolid *obj);
void Daruma_henkei2(Task *task, ObjSolid *obj);
void Daruma_henkei3(Task *task, ObjSolid *obj);
void Daruma_henkei_land(Task *task, ObjSolid *obj);
void Daruma_henkei_sound(Task *task, ObjSolid *obj);
void Daruma_white_in(Task *task, ObjSolid *obj);
void Daruma_white_out(Task *task, ObjSolid *obj);
void Daruma_stand(Task *task, ObjSolid *obj);
void Daruma_stand_wait(Task *task, ObjSolid *obj);
void Daruma_choose_attack(Task *task, ObjSolid *obj);
void Daruma_jump1(Task *task, ObjSolid *obj);
void Daruma_jump2(Task *task, ObjSolid *obj);
void Daruma_jump3(Task *task, ObjSolid *obj);
void Daruma_jump4(Task *task, ObjSolid *obj);
void Daruma_jump5(Task *task, ObjSolid *obj);
void Daruma_jump_recover(Task *task, ObjSolid *obj);
void daruma_nop(void);
void Daruma_jump_end(Task *task, ObjSolid *obj);
void Daruma_attack_B1(Task *task, ObjSolid *obj);
void Daruma_attack_B2(Task *task, ObjSolid *obj);
void Daruma_attack_B3(Task *task, ObjSolid *obj);
void Daruma_attack_B4(Task *task, ObjSolid *obj);
void Daruma_attack_B_recover(Task *task, ObjSolid *obj);
void Daruma_attack_B_end(Task *task, ObjSolid *obj);
void Daruma_stab_start(Task *task, ObjSolid *obj);
void Daruma_stab_windup(Task *task, ObjSolid *obj);
void Daruma_stab_1(Task *task, ObjSolid *obj);
void Daruma_stab_1_back(Task *task, ObjSolid *obj);
void Daruma_stab_2(Task *task, ObjSolid *obj);
void Daruma_stab_2_back(Task *task, ObjSolid *obj);
void Daruma_bom00(Task *task, ObjSolid *obj);
void Daruma_bom_turn(Task *task, ObjSolid *obj);
void Daruma_bom01(Task *task, ObjSolid *obj);
void Daruma_bom02(Task *task, ObjSolid *obj);
void Daruma_bom03(Task *task, ObjSolid *obj);
void Daruma_bom_land(Task *task, ObjSolid *obj);
void Daruma_bom_throw_wait(Task *task, ObjSolid *obj);
void Daruma_bom_throw(Task *task, ObjSolid *obj);
void Daruma_bom_end(Task *task, ObjSolid *obj);
void Daruma_tama1(Task *task, ObjSolid *obj);
void Daruma_tama_fly(Task *task, ObjSolid *obj);
void Daruma_tama_dud(Task *task, ObjSolid *obj);
void Daruma_tama_eff0(Task *task, ObjSolid *obj);
void Daruma_tama_eff0_fade(Task *task, ObjSolid *obj);
void Daruma_burst_start(Task *task, ObjSolid *obj);
void Daruma_burst(Task *task, ObjSolid *obj);
void Daruma_dead_start(Task *task, ObjSolid *obj);
void Daruma_dead_debris(Task *task, ObjSolid *obj);
void Daruma_dead_flash(Task *task, ObjSolid *obj);
void Daruma_dead_erase(Task *task, ObjSolid *obj);
void Daruma_dead04(Task *task, ObjSolid *obj);
void Daruma_dead_idle(Task *task, ObjSolid *obj);
void Daruma_after(Task *task, ObjSolid *obj);
void Daruma_core_start(Task *task, ObjSolid *obj);
void Daruma_core_idle(Task *task, ObjSolid *obj);
void Daruma_core_after(Task *task, ObjSolid *obj);
void Daruma_life_cheak(Task *task);
void Daruma_color_flash_start(Task *task, ObjSolid *obj);
void Daruma_color_flash(Task *task, ObjSolid *obj);
void Daruma_flash_start(Task *task, ObjSolid *obj);
void Daruma_flash(Task *task, ObjSolid *obj);
void Daruma_shard_start(Task *task, ObjSolid *obj);
void Daruma_shard(Task *task, ObjSolid *obj);
void EBcamera_start(Task *task, ObjSolid *obj);
void EBcamera_rise(Task *task, ObjSolid *obj);
void EBcamera01(Task *task, ObjSolid *obj);
void EBcamera_wait(Task *task, ObjSolid *obj);
void EBcamera_shot1(Task *task, ObjSolid *obj);
void EBcamera_shot2(Task *task, ObjSolid *obj);
void EBcamera_shot3(Task *task, ObjSolid *obj);
void EBcamera_shot4(Task *task, ObjSolid *obj);
void EBcamera_shot5(Task *task, ObjSolid *obj);
void EBcamera_close_bars(Task *task, ObjSolid *obj);
void EBcamera_fight(Task *task, ObjSolid *obj);
void EBcamera_close_up(Task *task, ObjSolid *obj);
void EBcamera_return(Task *task, ObjSolid *obj);
void EBcamera_death(Task *task, ObjSolid *obj);
void EBcamera_death_end(Task *task, ObjSolid *obj);
void EBcamera_done(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_DARUMA_H
