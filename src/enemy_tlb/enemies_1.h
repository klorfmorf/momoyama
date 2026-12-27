#ifndef ENEMY_TLB_ENEMIES_1_H
#define ENEMY_TLB_ENEMIES_1_H

#include "common.h"
#include "task.h"

#define Edanser_heading           work.E.buf[0].hu0
#define Edanser_keep_range        work.E.buf[0].hu1
#define Edanser_turn              work.E.buf[1].hu0
#define Edanser_pose              work.E.buf[3].b0
#define Edanser_frames            work.E.buf[3].hu1

#define Edanser_side_parent       work.E.buf[0].task
#define Edanser_side_index        work.E.buf[1].b0

#define Esway_variant             work.E.buf[0].hu0
#define Esway_phase_x             work.E.buf[0].h0
#define Esway_phase_y             work.E.buf[0].h1
#define Esway_phase_z             work.E.buf[1].h0

#define Edaruma_san_hops          work.E.buf[0].hu0
#define Edaruma_san_visible_sound work.E.buf[1].fl

#define Etake_hebi_offset_x       work.E.buf[0].h0
#define Etake_hebi_offset_z       work.E.buf[0].h1

#define Eoba_phase                work.E.buf[0].hu0
#define Eoba_solid                work.E.buf[3].hu0

#ifndef JAPAN_0
void daruma_san_check_height(Task *task);
#endif
void daruma_san_init(Task *task, ObjSolid *obj);
void daruma_san_wait_pl(Task *task, ObjSolid *obj);
void daruma_san_tip_back(Task *task, ObjSolid *obj);
void daruma_san_hop(Task *task, ObjSolid *obj);
void daruma_san_land(Task *task, ObjSolid *obj);
void daruma_san_tip_forward(Task *task, ObjSolid *obj);
void daruma_san_resume(Task *task, ObjSolid *obj);
void daruma_san_turn_home(Task *task, ObjSolid *obj);
void daruma_san_hop_home(Task *task, ObjSolid *obj);
void oba_update(Task *task);
void oba_init(Task *task, ObjSolid *obj);
void oba_stop(Task *task, ObjSolid *obj);
void oba_drift(Task *task, ObjSolid *obj);
void oba_turn_start(Task *task, ObjSolid *obj);
void oba_turn(Task *task, ObjSolid *obj);
void oba_turn_home(Task *task, ObjSolid *obj);
void oba_kitaku(Task *task, ObjSolid *obj);
void take_hebi_init(Task *task, ObjSolid *obj);
void take_hebi_chase(Task *task, ObjSolid *obj);
void take_hebi_wander(Task *task, ObjSolid *obj);
void take_hebi_turn_home(Task *task, ObjSolid *obj);
void take_hebi_go_home(Task *task, ObjSolid *obj);
void sumotako_init(Task *task, ObjSolid *obj);
void sumotako_follow_start(Task *task, ObjSolid *obj);
void sumotako_follow(Task *task, ObjSolid *obj);
void sumotako_sway_start(Task *task, ObjSolid *obj);
void sumotako_sway(Task *task, ObjSolid *obj);
void sumotako_return_start(Task *task, ObjSolid *obj);
void sumotako_return(Task *task, ObjSolid *obj);
void hikeshi_init(Task *task, ObjSolid *obj);
void hikeshi_crouch(Task *task, ObjSolid *obj);
void hikeshi_crouch_wait(Task *task, ObjSolid *obj);
void hikeshi_rise(Task *task, ObjSolid *obj);
void hikeshi_hover(Task *task, ObjSolid *obj);
void hikeshi_sink(Task *task, ObjSolid *obj);
void hikeshi_rest(Task *task, ObjSolid *obj);
void hikeshi_drop_start(Task *task, ObjSolid *obj);
void hikeshi_drop_land(Task *task, ObjSolid *obj);
void hikeshi_resume(Task *task, ObjSolid *obj);
void hikeshi_turn_home(Task *task, ObjSolid *obj);
void hikeshi_home_crouch(Task *task, ObjSolid *obj);
void hikeshi_home_crouch_wait(Task *task, ObjSolid *obj);
void hikeshi_home_rise(Task *task, ObjSolid *obj);
void hikeshi_go_home(Task *task, ObjSolid *obj);
void danser_sound(ObjSolid *obj);
void danser_sound_every12(Task *task);
void danser_sound_every21(Task *task);
void danser_init(Task *task, ObjSolid *obj);
void danser_set_sides(Task *task, ObjSolid *obj);
void danser_hop_start(Task *task, ObjSolid *obj);
void danser_hop(Task *task, ObjSolid *obj);
void danser_turn_home(Task *task, ObjSolid *obj);
void danser_hop_home(Task *task, ObjSolid *obj);
void danser_turn_heading(Task *task, ObjSolid *obj);
void danser_walk(Task *task, ObjSolid *obj);
void danser_turn_round(Task *task, ObjSolid *obj);
void danser_walk_back(Task *task, ObjSolid *obj);
void danser_turn_round_back(Task *task, ObjSolid *obj);
void danser_turn_home_far(Task *task, ObjSolid *obj);
void danser_hop_home_far(Task *task, ObjSolid *obj);
void danser_hop_in_place(Task *task, ObjSolid *obj);
void danser_side_init(Task *task, ObjSolid *obj);
void danser_side_follow(Task *task, ObjSolid *obj);
void danser_side_leave(Task *task, ObjSolid *obj);
void misosirru_init(Task *task, ObjSolid *obj);
void misosirru_sway(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ENEMIES_1_H
