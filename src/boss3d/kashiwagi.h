#ifndef BOSS3D_KASHIWAGI_H
#define BOSS3D_KASHIWAGI_H

#include "common.h"
#include "task.h"

#define KASHIWAGI_ATK_NONE      0
#define KASHIWAGI_ATK_UMBRELLAS 1
#define KASHIWAGI_ATK_PALM      2
#define KASHIWAGI_ATK_GETA      3
#define KASHIWAGI_ATK_FLY       4
#define KASHIWAGI_ATK_SAKURA    5
#define KASHIWAGI_ATK_JUMP      6

#define BSkashiwagi_hover       work.BS.buf08.u
#define BSintro_eye_step        work.BS.buf00.fl
#define BSintro_at_step         work.BS.buf01.fl
#define BSdefeat_cam_tilt       work.BS.buf00.fl
#define BSdefeat_cam_tilt_step  work.BS.buf01.fl
#define BSpalm_hand             work.BS.buf00.task
#define BSpalm_turn             work.BS.buf01.u
#define BSpalm_base_ry          work.BS.buf02.i
#define BSgeta_kind             work.BS.buf00.i
#define BSgeta_print_alpha      work.BS.buf00.i
#define BSgeta_base_rx          work.BS.buf00.i
#define BSgeta_lean             work.BS.buf01.i
#define BSgeta_base_ry          work.BS.buf02.i
#define BSgeta_turn             work.BS.buf03.i
#define BSfly_count             work.BS.buf00.i
#define BSfly_roll              work.BS.buf01.u
#define BSfly_side              work.BS.buf02.i
#define BSfly_turn              work.BS.buf03.i
#define BSfly_turn_step         work.BS.buf04.i
#define BSfly_start_z           work.BS.buf05.fl
#define BSsakura_alpha          work.BS.buf00.u
#define BSrushed_hurt           work.BS.buf00.i
#define BSumbrella_idx          work.BS.buf00.i
#define BSumbrella_roll         work.BS.buf01.u
#define BSpalm_print_alpha      work.BS.buf00.i
#define BSpalm_source           work.BS.buf00.task
#define BSpalm_alpha            work.BS.buf01.i
#define BSpalm_glow             work.BS.buf02.i
#define BSpetals_size           work.BS.buf00.fl
#define BSpetals_type           work.BS.buf01.i
#define BSpetals_alpha          work.BS.buf02.fl
#define BSdouble_radius         work.BS.buf00.fl
#define BSdouble_angle          work.BS.buf01.u
#define BSdouble_alpha          work.BS.buf04.fl
#define BSdouble_hurt_time      work.BS.buf05.i
#define BSdouble_fade_speed     work.BS.buf06.fl
#define BSdouble_hurt_count     work.BS.buf07.u
#define BSdouble_slaps          work.BS.buf09.i
#define BShover_normal_x        work.BS.buf00.fl
#define BShover_normal_y        work.BS.buf01.fl
#define BShover_normal_z        work.BS.buf02.fl
#define BShover_size            work.BS.buf03.fl
#define BShover_growth          work.BS.buf04.fl
#define BShover_spread          work.BS.buf05.fl
#define BShover_alpha           work.BS.buf06.i

void kashiwagi_init(Task *task, ObjSolid *obj);
void kashiwagi_wait(Task *task, ObjSolid *obj);
void kashiwagi_intro_rise(Task *task, ObjSolid *obj);
void kashiwagi_intro_pose(Task *task, ObjSolid *obj);
void kashiwagi_intro_pose_2(Task *task, ObjSolid *obj);
void kashiwagi_intro_hold(Task *task, ObjSolid *obj);
void kashiwagi_fight_start(Task *task, ObjSolid *obj);
void kashiwagi_fight_ready(Task *task, ObjSolid *obj);
void kashiwagi_defeat_wait(Task *task, ObjSolid *obj);
void kashiwagi_defeat_start(Task *task, ObjSolid *obj);
void kashiwagi_defeat_sink(Task *task, ObjSolid *obj);
void kashiwagi_defeat_burn(Task *task, ObjSolid *obj);
void kashiwagi_defeat_place(Task *task, ObjSolid *obj);
void kashiwagi_defeat_idle(Task *task, ObjSolid *obj);
void kashiwagi_victory_start(Task *task, ObjSolid *obj);
void kashiwagi_victory_return(Task *task, ObjSolid *obj);
void kashiwagi_victory_wait(Task *task, ObjSolid *obj);
void kashiwagi_victory_pose(Task *task, ObjSolid *obj);
void kashiwagi_victory_pose_2(Task *task, ObjSolid *obj);
void kashiwagi_nop(Task *task, ObjSolid *obj);
void kashiwagi_main(Task *task, ObjSolid *obj);
int kashiwagi_think(Task *task);
void kashiwagi_script_0(Task *task);
void kashiwagi_script_1(Task *task);
void kashiwagi_script_2(Task *task);
void kashiwagi_set_atk(Task *task, unsigned char attack, int delay);
void kashiwagi_to_main(Task *task);
void kashiwagi_nop_2(Task *task, ObjSolid *obj);
void kashiwagi_jump_start(Task *task, ObjSolid *obj);
void kashiwagi_jump_crouch(Task *task, ObjSolid *obj);
void kashiwagi_jump_fly(Task *task, ObjSolid *obj);
void kashiwagi_jump_land(Task *task, ObjSolid *obj);
void kashiwagi_dodge_start(Task *task, ObjSolid *obj);
void kashiwagi_dodge_turn(Task *task, ObjSolid *obj);
void kashiwagi_dodge_run(Task *task, ObjSolid *obj);
void kashiwagi_dodge_stop(Task *task, ObjSolid *obj);
void kashiwagi_brace_start(Task *task, ObjSolid *obj);
void kashiwagi_brace(Task *task, ObjSolid *obj);
void kashiwagi_brace_wait(Task *task, ObjSolid *obj);
void kashiwagi_umbrellas_start(Task *task, ObjSolid *obj);
void kashiwagi_umbrellas_back(Task *task, ObjSolid *obj);
void kashiwagi_umbrellas_fire(Task *task, ObjSolid *obj);
void kashiwagi_umbrellas_end(Task *task, ObjSolid *obj);
void kashiwagi_palm_start(Task *task, ObjSolid *obj);
void kashiwagi_palm_pose(Task *task, ObjSolid *obj);
void kashiwagi_palm_charge(Task *task, ObjSolid *obj);
void kashiwagi_palm_aim(Task *task, ObjSolid *obj);
void kashiwagi_palm_rush(Task *task, ObjSolid *obj);
void kashiwagi_palm_end(Task *task, ObjSolid *obj);
void kashiwagi_geta_start(Task *task, ObjSolid *obj);
void kashiwagi_geta_back(Task *task, ObjSolid *obj);
void kashiwagi_geta_rush(Task *task, ObjSolid *obj);
void kashiwagi_geta_1(Task *task, ObjSolid *obj);
void kashiwagi_geta_2(Task *task, ObjSolid *obj);
void kashiwagi_geta_return(Task *task, ObjSolid *obj);
void kashiwagi_geta_end(Task *task, ObjSolid *obj);
void kashiwagi_fly_start(Task *task, ObjSolid *obj);
void kashiwagi_fly_takeoff(Task *task, ObjSolid *obj);
void kashiwagi_fly_rise(Task *task, ObjSolid *obj);
void kashiwagi_fly_aside(Task *task, ObjSolid *obj);
void kashiwagi_fly_brake(Task *task, ObjSolid *obj);
void kashiwagi_fly_loop(Task *task, ObjSolid *obj);
void kashiwagi_fly_climb(Task *task, ObjSolid *obj);
void kashiwagi_fly_dive(Task *task, ObjSolid *obj);
void kashiwagi_fly_circle(Task *task, ObjSolid *obj);
void kashiwagi_fly_land(Task *task, ObjSolid *obj);
void kashiwagi_bank_to(Task *task, float x, float y, float z);
void kashiwagi_sakura_start(Task *task, ObjSolid *obj);
void kashiwagi_sakura_place(Task *task, ObjSolid *obj);
void kashiwagi_sakura_main(Task *task, ObjSolid *obj);
void kashiwagi_sakura_end(Task *task, ObjSolid *obj);
void kashiwagi_flinch_start(Task *task, ObjSolid *obj);
void kashiwagi_flinch(Task *task, ObjSolid *obj);
void kashiwagi_toss_start(Task *task, ObjSolid *obj);
void kashiwagi_toss_high_start(Task *task, ObjSolid *obj);
void kashiwagi_toss_fly(Task *task, ObjSolid *obj);
void kashiwagi_toss_bounce(Task *task, ObjSolid *obj);
void kashiwagi_toss_lie(Task *task, ObjSolid *obj);
void kashiwagi_get_up(Task *task, ObjSolid *obj);
void kashiwagi_rushed_start(Task *task, ObjSolid *obj);
void kashiwagi_rushed(Task *task, ObjSolid *obj);
void kashiwagi_rushed_end(Task *task, ObjSolid *obj);
void kashiwagi_hooked_start(Task *task, ObjSolid *obj);
void kashiwagi_hooked_pull(Task *task, ObjSolid *obj);
void kashiwagi_hooked_swing(Task *task, ObjSolid *obj);
void kashiwagi_hooked_throw(Task *task, ObjSolid *obj);
void kashiwagi_hooked_land(Task *task, ObjSolid *obj);
void kashiwagi_hooked_free(Task *task, ObjSolid *obj);
void kashiwagi_held_start(Task *task, ObjSolid *obj);
void kashiwagi_held(Task *task, ObjSolid *obj);
void kashiwagi_unhook(void);
void kashiwagi_keep_in(void);
int kashiwagi_umbrella_create(unsigned char index);
void kashiwagi_umbrella_rise(Task *task, ObjSolid *obj);
void kashiwagi_umbrella_fly(Task *task, ObjSolid *obj);
void kashiwagi_shot_hit(Task *task);
int kashiwagi_open_umbrella_create(Task *task);
void kashiwagi_open_umbrella_main(Task *task, ObjSolid *obj);
Task *kashiwagi_palm_create(Task *task);
void kashiwagi_palm_main(Task *task, ObjSolid *obj);
Task *kashiwagi_palm_glow_create(Task *task);
void kashiwagi_palm_glow_main(Task *task, ObjSolid *obj);
int kashiwagi_palm_print_create(Task *task);
void kashiwagi_palm_print_main(Task *task, ObjSolid *obj);
Task *kashiwagi_geta_create(Task *task, unsigned char variant);
void kashiwagi_geta_main(Task *task, ObjSolid *obj);
int kashiwagi_geta_print_create(Task *task, unsigned char variant);
void kashiwagi_geta_print_main(Task *task, ObjSolid *obj);
void kashiwagi_geta_print_fade(Task *task, ObjSolid *obj);
Task *kashiwagi_petals_create(Task *task, float size, unsigned char kind);
void kashiwagi_petals_grow(Task *task, ObjSolid *obj);
void kashiwagi_petals_orbit(Task *task, ObjSolid *obj);
Task *kashiwagi_sakura_ring_create(Task *task, float size);
void kashiwagi_sakura_ring_main(Task *task, ObjSolid *obj);
void kashiwagi_nop_3(void);
void kashiwagi_spin_shot_main(Task *task, ObjSolid *obj);
Task *kashiwagi_double_create(Task *task);
void kashiwagi_double_appear(Task *task, ObjSolid *obj);
void kashiwagi_double_sway(Task *task, ObjSolid *obj);
void kashiwagi_double_close(Task *task, ObjSolid *obj);
void kashiwagi_double_windup(Task *task, ObjSolid *obj);
void kashiwagi_double_slap_1(Task *task, ObjSolid *obj);
void kashiwagi_double_slap_2(Task *task, ObjSolid *obj);
void kashiwagi_double_hurt_start(Task *task, ObjSolid *obj);
void kashiwagi_double_hurt(Task *task, ObjSolid *obj);
void kashiwagi_double_fade(Task *task, ObjSolid *obj);
int kashiwagi_double_hit(Task *task);
int kashiwagi_double_check_end(Task *task);
void kashiwagi_hover_main(Task *task, ObjSolid *obj);
void kashiwagi_hover_init(Task *task, ObjSolid *obj);
void kashiwagi_hover_spread(Task *task, ObjSolid *obj);
void kashiwagi_intro_main(Task *task, ObjSolid *obj);
void kashiwagi_intro_wait(Task *task, ObjSolid *obj);
void kashiwagi_intro_pan(Task *task, ObjSolid *obj);
void kashiwagi_intro_dolly(Task *task, ObjSolid *obj);
void kashiwagi_intro_end(Task *task, ObjSolid *obj);
void kashiwagi_intro_skip(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_init(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_start(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_turn(Task *header, ObjSolid *nodes);
void kashiwagi_defeat_cam_fall(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_crash(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_flash(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_white(Task *task, ObjSolid *obj);
void kashiwagi_defeat_cam_end(Task *task, ObjSolid *obj);
void kashiwagi_defeat_smoke(Task *task);
void kashiwagi_victory_cam_main(Task *task, ObjSolid *obj);
void kashiwagi_victory_cam_wait(Task *task, ObjSolid *obj);
void kashiwagi_victory_cam_end(Task *task, ObjSolid *obj);
void kashiwagi_nop_4(Task *task, ObjSolid *obj);
Task *kashiwagi_create(void);
void kashiwagi_intro_start(void);
void kashiwagi_defeat_demo_start(void);
void kashiwagi_victory_demo_start(void);
void kashiwagi_float(Task *task);
void kashiwagi_keep_up(Task *task);
int kashiwagi_fall(Task *task);
void kashiwagi_hit_main(Task *task, ObjSolid *obj);
void kashiwagi_set_guard_normal(void);
void kashiwagi_set_guard_demo(void);
void kashiwagi_set_guard_fly(void);
void kashiwagi_set_guard_atk(void);
void kashiwagi_set_guard_hurt(void);

#endif  // BOSS3D_KASHIWAGI_H
