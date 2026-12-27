#ifndef ENEMY_TLB_ENEMIES_2_H
#define ENEMY_TLB_ENEMIES_2_H

#include "common.h"
#include "task.h"

#define Ehannya_stepped           work.E.buf[7].b0

#define Eyoroi_x                  work.E.buf[1].fl
#define Eyoroi_z                  work.E.buf[2].fl
#define Eyoroi_heading            work.E.buf[3].hu0
#define Eyoroi_hit_by_hammer      work.E.buf[4].hu0

#define Espot_fading_in           work.E.buf[2].b0
#define Espot_x                   work.E.buf[3].fl
#define Espot_z                   work.E.buf[4].fl
#define Espot_alpha               work.E.buf[5].fl
#define Espot_speed               work.E.buf[6].fl

#define Ewagashi_frame            work.E.buf[0].fl
#define Ewagashi_saved_anim_speed work.E.buf[1].fl
#define Ewagashi_fast             work.E.buf[2].b0
#define Ewagashi_spins            work.E.buf[2].b1
#define Ewagashi_waits            work.E.buf[2].hu1

#define Esmoke_alpha              work.E.buf[0].b0

#define Ehannya_sides             work.E.buf[0].i
#define Ehannya_heading           work.E.buf[3].hu0
#define Ehannya_legs              work.E.buf[3].hu1

#define Echirobi_owner            work.E.buf[2].task
#define Echirobi_mode             work.E.buf[3].b0

#define Eturu_bomber_bomb_spark   work.E.buf[0].task

#define Eturu_bomber_spark        work.E.buf[0].task
#define Eturu_bomber_bomb         work.E.buf[1].task
#define Eturu_bomber_speed        work.E.buf[6].fl

#define Ekani_range               work.E.buf[0].u
#define Ekani_home_x              work.E.buf[3].h0
#define Ekani_home_z              work.E.buf[3].h1

#define Ehannya_hammer_bounces    work.E.buf[7].b1

void burikin_init(Task *task, ObjSolid *obj);
void burikin_wait_pl(Task *task, ObjSolid *obj);
void burikin_swim(Task *task, ObjSolid *obj);
void burikin_return(Task *task, ObjSolid *obj);
void turu_bomber_init(Task *task, ObjSolid *obj);
void turu_bomber_chase(Task *task, ObjSolid *obj);
void turu_bomber_drop(Task *task, ObjSolid *obj);
void turu_bomber_rise(Task *task, ObjSolid *obj);
void turu_bomber_leave(Task *task, ObjSolid *obj);
void turu_bomber_bomb_init(Task *task, ObjSolid *obj);
void turu_bomber_bomb_main(Task *task, ObjSolid *obj);
void turu_bomber_explosion_init(Task *task, ObjSolid *obj);
void turu_bomber_explosion_main(Task *task, ObjSolid *obj);
void chirobi_init(Task *task, ObjSolid *obj);
void chirobi_carried(Task *task, ObjSolid *obj);
void chirobi_dropped(Task *task, ObjSolid *obj);
void hanafuda_init(Task *task, ObjSolid *obj);
void hanafuda_wait_pl(Task *task, ObjSolid *obj);
void hanafuda_move(Task *task, ObjSolid *obj);
void hanafuda_turn_back(Task *task, ObjSolid *obj);
void hanafuda_return(Task *task, ObjSolid *obj);
void yoroi_init(Task *task, ObjSolid *obj);
void yoroi_watch(Task *task, ObjSolid *obj);
void yoroi_lunge(Task *task, ObjSolid *obj);
void yoroi_return(Task *task, ObjSolid *obj);
void yoroi_on_hit(Task *task, ObjSolid *obj);
void jyoroi_dmg1(Task *task, ObjSolid *obj);
void jyoroi_dmg2(Task *task, ObjSolid *obj);
void yoroi_jump(Task *task, ObjSolid *obj);
void yoroi_jump_land(Task *task, ObjSolid *obj);
void yoroi_recover(Task *task, ObjSolid *obj);
void wagashi_init(Task *task, ObjSolid *obj);
void wagashi_wait_start(Task *task, ObjSolid *obj);
void wagashi_wait(Task *task, ObjSolid *obj);
void wagashi_wait_end(Task *task, ObjSolid *obj);
void wagashi_turn_start(Task *task, ObjSolid *obj);
void wagashi_turn(Task *task, ObjSolid *obj);
void wagashi_walk(Task *task, ObjSolid *obj);
void wagashi_spin_start(Task *task, ObjSolid *obj);
void wagashi_spin(Task *task, ObjSolid *obj);
void wagashi_spin_walk(Task *task, ObjSolid *obj);
void wagashi_anim_end(Task *task, ObjSolid *obj);
void wagashi_turn_back_start(Task *task, ObjSolid *obj);
void wagashi_turn_back(Task *task, ObjSolid *obj);
void wagashi_go_home(Task *task, ObjSolid *obj);
void wagashi_on_hit(Task *task, ObjSolid *obj);
void wagashi_hit_jump(Task *task, ObjSolid *obj);
void wagashi_tip_over(Task *task, ObjSolid *obj);
void wagashi_down(Task *task, ObjSolid *obj);
void wagashi_get_up(Task *task, ObjSolid *obj);
void wagashi_fade_in(Task *task, ObjSolid *obj);
void wagashi_target_pl(Task *task, ObjSolid *obj);
void wagashi_walk_to_spot(Task *task, ObjSolid *obj);
void wagashi_smoke_init(Task *task, ObjSolid *obj);
void enemies_2_nop(void);
void kani_init(Task *task, ObjSolid *obj);
void jkani_act1(Task *task, ObjSolid *obj);
void jkani_atk1(Task *task, ObjSolid *obj);
void kani_on_hit(Task *task, ObjSolid *obj);
void kani_damage(Task *task, ObjSolid *obj);
void kani_defeat(Task *task, ObjSolid *obj);
void kani_recover_wait(Task *task, ObjSolid *obj);
void kani_recover(Task *task, ObjSolid *obj);
void kani_smoke_init(Task *task, ObjSolid *obj);
void enemies_2_smoke_main(Task *task, ObjSolid *obj);
void kani_emit_smoke(Task *task);
void hannya_init(Task *task, ObjSolid *obj);
void hannya_turn(Task *task, ObjSolid *obj);
void hannya_throw(Task *task, ObjSolid *obj);
void hannya_throw_end(Task *task, ObjSolid *obj);
void hannya_reload(Task *task, ObjSolid *obj);
void hannya_patrol_walk(Task *task, ObjSolid *obj);
void hannya_patrol_turn(Task *task, ObjSolid *obj);
void hannya_patrol_throw(Task *task, ObjSolid *obj);
void hannya_patrol_throw_end(Task *task, ObjSolid *obj);
void hannya_patrol_next(Task *task, ObjSolid *obj);
void hannya_patrol_face(Task *task, ObjSolid *obj);
void hannya_near_init(Task *task, ObjSolid *obj);
void hannya_near_turn(Task *task, ObjSolid *obj);
void hannya_near_throw(Task *task, ObjSolid *obj);
void hannya_near_throw_end(Task *task, ObjSolid *obj);
void hannya_near_resume(Task *task, ObjSolid *obj);
void hannya_mid_init(Task *task, ObjSolid *obj);
void hannya_mid_turn(Task *task, ObjSolid *obj);
void hannya_mid_walk(Task *task, ObjSolid *obj);
void hannya_mid_throw(Task *task, ObjSolid *obj);
void hannya_mid_throw_end(Task *task, ObjSolid *obj);
void hannya_mid_resume(Task *task, ObjSolid *obj);
void hannya_far_init(Task *task, ObjSolid *obj);
void hannya_far_turn(Task *task, ObjSolid *obj);
void hannya_home_start(Task *task, ObjSolid *obj);
void hannya_turn_home(Task *task, ObjSolid *obj);
void hannya_go_home(Task *task, ObjSolid *obj);
void hannya_hammer_init(Task *task, ObjSolid *obj);
void hannya_hammer_main(Task *task, ObjSolid *obj);
unsigned short enemies_2_get_yaw_to_point(Task *task, float x, float z);
void enemies_2_face_direction(Task *task, float x, float y, float z);

#endif  // ENEMY_TLB_ENEMIES_2_H
