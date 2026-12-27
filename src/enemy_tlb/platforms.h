#ifndef ENEMY_TLB_PLATFORMS_H
#define ENEMY_TLB_PLATFORMS_H

#include "common.h"
#include "task.h"

#define PLATFORM_FLIP         0
#define PLATFORM_TIP          1
#define PLATFORM_SPIN         2
#define PLATFORM_ROLL_Y       3
#define PLATFORM_ROLL_Z       4
#define PLATFORM_ROLL_X       5
#define PLATFORM_FLIP_2       6
#define PLATFORM_SPIN_2       7
#define PLATFORM_ZIGZAG       8
#define PLATFORM_WAVE5_SOURCE 9
#define PLATFORM_LOOP         10
#define PLATFORM_CASTELLA     11
#define PLATFORM_KAZURA       12
#define PLATFORM_CIRCLE       13

typedef struct PlatformsLiftPath {
    /* 0x00 */ short call_y;
    /* 0x02 */ unsigned char unk_02[2];
    /* 0x04 */ float up_x;
    /* 0x08 */ float up_y;
    /* 0x0C */ float up_z;
    /* 0x10 */ float down_x;
    /* 0x14 */ float down_y;
    /* 0x18 */ float down_z;
    /* 0x1C */ float size_x;
    /* 0x20 */ float size_z;
    /* 0x24 */ float speed;
    /* 0x28 */ int model;
    /* 0x2C */ int anim;
    /* 0x30 */ int mesh;
} PlatformsLiftPath;  // size = 0x34

#define Eplatform_kind      work.E.buf[0].b0
#define Eplatform_param     work.E.buf[0].b1
#define Eplatform_phase     work.E.buf[0].b2
#define Eplatform_dir       work.E.buf[1].hu0

#define Eroll_period        work.E.buf[0].h0
#define Eroll_vel_x         work.E.buf[0].h1
#define Eroll_vel_y         work.E.buf[1].h0
#define Eroll_vel_z         work.E.buf[1].h1
#define Eroll_legs          work.E.buf[2].h0
#define Eroll_spin          work.E.buf[2].h1

#define Etip_period         work.E.buf[0].b1
#define Etip_count          work.E.buf[1].h0

#define Ezigzag_length      work.E.buf[0].h0

#define Ecastella_angle     work.E.buf[2].h0

#define Ewave5_source_angle work.E.buf[2].h0

#define Ecircle_radius      work.E.buf[2].hu0
#define Ecircle_angle       work.E.buf[2].hu1

#define Ekazura_player_y    work.E.buf[3].h0

#define Eround_trip_angle_x work.E.buf[0].b0
#define Eround_trip_angle_y work.E.buf[0].b1
#define Eround_trip_dist    work.E.buf[0].b2
#define Eround_trip_period  work.E.buf[0].b3
#define Eround_trip_waits   work.E.buf[1].b0
#define Eswing_model        work.E.buf[1].b1

#define Ewave5_lane         work.E.buf[0].b0
#define Ewave5_y            work.E.buf[0].h0
#define Ewave5_angle        work.E.buf[2].hu0

#define Elift_index         work.E.buf[0].i
#define Elift_path          work.E.buf[4].p

#define Ebelcon5_kind       work.E.buf[0].b0
#define Ebelcon5_scroll_t   work.E.buf[4].b0
#define Ebelcon5_scroll_s   work.E.buf[4].b1
#define Ebelcon5_gfx        work.E.buf[5].gfx

#define Esyougi_anim        work.E.buf[0].b0
#define Esyougi_yaw         work.E.buf[4].hu0
#define Esyougi_sway        work.E.buf[5].h0

#define Estill_waits        work.E.buf[1].b0
#define Estill_model        work.E.buf[1].b1

#define Epath_x             work.E.buf[0].h0
#define Epath_y             work.E.buf[0].h1
#define Epath_z             work.E.buf[1].h0
#define Epath_speed         work.E.buf[1].h1
#define Epath_flag          work.E.buf[2].b0
#define Epath_model         work.E.buf[2].b1
#define Epath_sound         work.E.buf[2].b2

#define Efire_foot_x        work.E.buf[0].fl
#define Efire_foot_y        work.E.buf[1].fl
#define Efire_foot_z        work.E.buf[2].fl
#define Efire_foot_hit_by   work.E.buf[3].task

#define Efire_foot_path_x   work.E.buf[0].h0
#define Efire_foot_path_y   work.E.buf[0].h1
#define Efire_foot_path_z   work.E.buf[1].h0
#define Efire_foot_speed    work.E.buf[1].h1
#define Efire_foot_flags    work.E.buf[2].u
#define Efire_foot_r        work.E.buf[3].fl
#define Efire_foot_angle    work.E.buf[4].h0
#define Efire_foot_state    work.E.buf[4].hu1
#define Efire_foot_g        work.E.buf[5].fl
#define Efire_foot_away     work.E.buf[7].hu0
#define Efire_foot_timer    work.E.buf[7].hu1

#define PLATFORMS_PL_SPEED_SQ                                          \
    (g_pl_1->Pvel_x * g_pl_1->Pvel_x + g_pl_1->Pvel_y * g_pl_1->Pvel_y \
     + g_pl_1->Pvel_z * g_pl_1->Pvel_z)

void platforms_set_model(Task *task, int kind);
void platforms_nop(void);
void platforms_still_init(Task *task, ObjSolid *obj);
void platforms_round_trip_main(Task *task, ObjSolid *obj);
void platforms_round_trip_setup(Task *task, ObjSolid *obj);
void platforms_round_trip_init(Task *task, ObjSolid *obj);
void platforms_idle(Task *task, ObjSolid *obj);
void platforms_circle_main(Task *task, ObjSolid *obj);
void platforms_kazura_return(Task *task, ObjSolid *obj);
void platforms_kazura_shake(Task *task, ObjSolid *obj);
void platforms_kazura_watch(Task *task, ObjSolid *obj);
void platforms_castella_main(Task *task, ObjSolid *obj);
void platforms_castella_init(Task *task, ObjSolid *obj);
void platforms_wave5_source_main(Task *task, ObjSolid *obj);
void platforms_wave5_source_init(Task *task, ObjSolid *obj);
void platforms_loop_wait(Task *task, ObjSolid *obj);
void platforms_loop_back_z(Task *task, ObjSolid *obj);
void platforms_loop_down(Task *task, ObjSolid *obj);
void platforms_loop_fwd_z(Task *task, ObjSolid *obj);
void platforms_loop_rise(Task *task, ObjSolid *obj);
void platforms_zigzag_count_leg(Task *task, ObjSolid *obj);
void platforms_zigzag_back_x_2(Task *task, ObjSolid *obj);
void platforms_zigzag_fwd_x_back_z(Task *task, ObjSolid *obj);
void platforms_zigzag_back_x(Task *task, ObjSolid *obj);
void platforms_zigzag_init(Task *task, ObjSolid *obj);
void platforms_tip_rest(Task *task, ObjSolid *obj);
void platforms_tip_swing(Task *task, ObjSolid *obj);
void platforms_tip_init(Task *task, ObjSolid *obj);
void platforms_roll_next_leg(Task *task, ObjSolid *obj);
void platforms_roll_turn(Task *task, ObjSolid *obj);
void platforms_roll_init(Task *task, ObjSolid *obj);
void platforms_nop_2(void);
void platforms_roll_2_next_leg(Task *task, ObjSolid *obj);
void platforms_roll_2_turn(Task *task, ObjSolid *obj);
void platforms_roll_2_init(Task *task, ObjSolid *obj);
void platforms_flip_back(Task *task, ObjSolid *obj);
void platforms_flip_turn(Task *task, ObjSolid *obj);
void platforms_flip_rest(Task *task, ObjSolid *obj);
void platforms_init(Task *task, ObjSolid *obj);
void platforms_belcon5_scroll(Task *task, int speed);
void platforms_belcon5_init(Task *task, ObjSolid *obj);
void platforms_belcon5_main(Task *task, ObjSolid *obj);
void platforms_syougi_init(Task *task, ObjSolid *obj);
void platforms_syougi_main(Task *task, ObjSolid *obj);
void platforms_idle_2(Task *task, ObjSolid *obj);
void platforms_idle_3(Task *task, ObjSolid *obj);
void platforms_lift_init(Task *task, ObjSolid *obj);
void platforms_lift_rest(Task *task, ObjSolid *obj);
void platforms_lift_up(Task *task, ObjSolid *obj);
void platforms_lift_down(Task *task, ObjSolid *obj);
void platforms_lift_stop_sound(Task *task, ObjSolid *obj);
void platforms_lift_wait_clear(Task *task, ObjSolid *obj);
void platforms_drum_idle(Task *task, ObjSolid *obj);
void platforms_drum_init(Task *task, ObjSolid *obj);
void platforms_wave5_init(Task *task, ObjSolid *obj);
void platforms_wave5_float(Task *task, ObjSolid *obj);
void platforms_wave5_sink(Task *task, ObjSolid *obj);
void platforms_ukiita2_init(Task *task, ObjSolid *obj);
void platforms_ukiita2_setup(Task *task, ObjSolid *obj);
void platforms_ukiita2_go_home(Task *task, ObjSolid *obj);
void platforms_ukiita2_go_point(Task *task, ObjSolid *obj);
void fire_foot_sub1(Task *task);
void platforms_fire_foot_target_init(Task *task, ObjSolid *obj);
void platforms_fire_foot_init(Task *task, ObjSolid *obj);
void platforms_fire_foot_go_home(Task *task, ObjSolid *obj);
void platforms_fire_foot_go_point(Task *task, ObjSolid *obj);
void platforms_fire_foot_shake(Task *task, ObjSolid *obj);
void platforms_fire_foot_color_only(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_PLATFORMS_H
