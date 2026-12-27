#ifndef ENEMY_TLB_GIMMICKS_1_H
#define ENEMY_TLB_GIMMICKS_1_H

#include "common.h"
#include "task.h"

typedef struct UfoCamWork {
    /* 0x00 */ Task *cam;
    /* 0x04 */ unsigned char unk_04[8];
    /* 0x0C */ unsigned char unk_0c;
    /* 0x0D */ unsigned char unk_0d[3];
} UfoCamWork;  // size = 0x10

#define UFO_CAM_WORK(task)      ((UfoCamWork *)&(task)->work.E.buf[0])

#define UFO_ARM_X               g_ene_mgr.buf00.fl
#define UFO_ARM_Y               g_ene_mgr.buf01.fl
#define UFO_ARM_Z               g_ene_mgr.buf02.fl

#define Ecrab_type              work.E.buf[0].b0
#define Ecrab_mode              work.E.buf[0].b1
#define Ecrab_path              work.E.buf[1].hu1

#define Efollower_parent        work.E.buf[3].task

#define Escroll_kind            work.E.buf[0].b0
#define Escroll_parent          work.E.buf[3].task
#define Escroll_s               work.E.buf[4].b0
#define Escroll_t               work.E.buf[4].b1
#define Escroll_gfx             work.E.buf[5].gfx

#define Econveyor_part_conveyor work.E.buf[3].task

#define Elamp_kind              work.E.buf[0].b0
#define Elamp_alpha             work.E.buf[3].b0

#define Elift_first_wait        work.E.buf[0].b0
#define Elift_top_wait          work.E.buf[0].b1
#define Elift_mode              work.E.buf[0].b2
#define Elift_wait              work.E.buf[0].b3
#define Elift_quiet             work.E.buf[1].b0
#define Elift_top_y             work.E.slots_34[4].h0

#define Eroom_step              work.E.buf[3].fl

#define Eladder_type            work.E.buf[0].i

#define Ebox_last_x             work.E.buf[0].fl
#define Ebox_last_y             work.E.buf[1].fl
#define Ebox_last_z             work.E.buf[2].fl
#define Ebox_prev_bit5          work.E.buf[3].fl

#define Eslide_vel_x            work.E.buf[0].fl
#define Eslide_vel_z            work.E.buf[1].fl
#define Eslide_countdown        work.E.buf[3].hu0

#define Eflag_pickup_child      work.E.buf[5].task

#define Eshade_type             work.E.buf[0].b0

#define Ewait_word_go           work.E.buf[2].hu1

#define Espawn_words_word0      work.E.buf[0].i
#define Espawn_words_word1      work.E.buf[1].i

#define Eglass_kind             work.E.buf[0].b0

#define Eemitter_kind           work.E.buf[0].b0
#define Eemitter_interval       work.E.buf[0].b1
#define Eemitter_delay          work.E.buf[0].b2
#define Eemitter_speed          work.E.buf[0].b3

#define Eswitch_asiba_kind      work.E.buf[0].b0
#define Eswitch_asiba_flag      work.E.buf[1].hu0

void gimmicks_1_idle(Task *task, ObjSolid *obj);
void crab_platform_init(Task *task, ObjSolid *obj);
void crab_platform_main(Task *task, ObjSolid *obj);
void manji_block_init(Task *task, ObjSolid *obj);
void manji_block_idle(Task *task, ObjSolid *obj);
void carry_box_main(Task *task, ObjSolid *obj);
void carry_box_init(Task *task, ObjSolid *obj);
void ladder_init(Task *task, ObjSolid *obj);
void ladder_main(Task *task, ObjSolid *obj);
void ladder_mid_init(Task *task, ObjSolid *obj);
void ladder_long_init(Task *task, ObjSolid *obj);
void push_box_main(Task *task, ObjSolid *obj);
void push_box_init(Task *task, ObjSolid *obj);
void iron_box_init(Task *task, ObjSolid *obj);
void iron_box_main(Task *task, ObjSolid *obj);
void gimmicks_1_nop(void);
void daibutu_hand_init(Task *task, ObjSolid *obj);
void daibutu_hand_idle(Task *task, ObjSolid *obj);
void ufo_game_init(Task *task, ObjSolid *obj);
void ufo_game_idle(Task *task, ObjSolid *obj);
void ufo_arm_init(Task *task, ObjSolid *obj);
void ufo_arm_control(Task *task, ObjSolid *obj);
void ufo_arm_lower_start(Task *task, ObjSolid *obj);
void ufo_arm_lower(Task *task, ObjSolid *obj);
void ufo_arm_grab(Task *task, ObjSolid *obj);
void ufo_arm_raise_start(Task *task, ObjSolid *obj);
void ufo_arm_raise(Task *task, ObjSolid *obj);
void ufo_arm_carry(Task *task, ObjSolid *obj);
void ufo_arm_open_wait(Task *task, ObjSolid *obj);
void ufo_arm_release_wait(Task *task, ObjSolid *obj);
void ufo_arm_return(Task *task, ObjSolid *obj);
void ufo_arm_sink(Task *task, ObjSolid *obj);
void ufo_arm_rise(Task *task, ObjSolid *obj);
void ufo_arm_game_end(Task *task, ObjSolid *obj);
void ufo_arm_out_start(Task *task, ObjSolid *obj);
void ufo_arm_out_wait(Task *task, ObjSolid *obj);
void ufo_arm_out_lower(Task *task, ObjSolid *obj);
void ufo_arm_out_close(Task *task, ObjSolid *obj);
void ufo_arm_out_raise(Task *task, ObjSolid *obj);
void ufo_arm_out_stop(Task *task, ObjSolid *obj);
void gimmicks_1_nop_2(void);
void ufo_pole_init(Task *task, ObjSolid *obj);
void ufo_pole_follow(Task *task, ObjSolid *obj);
void ebisu_camera_init(Task *task, ObjSolid *obj);
void ebisu_camera_wait_grab(Task *task, ObjSolid *obj);
void ebisu_camera_wait_lift(Task *task, ObjSolid *obj);
void ebisu_camera_rise(Task *task, ObjSolid *obj);
void ebisu_camera_carry(Task *task, ObjSolid *obj);
void ebisu_camera_carry_wait(Task *task, ObjSolid *obj);
void ebisu_camera_wait_drop(Task *task, ObjSolid *obj);
void ebisu_camera_drop(Task *task, ObjSolid *obj);
void ebisu_camera_jump(Task *task, ObjSolid *obj);
void ebisu_camera_land(Task *task, ObjSolid *obj);
void ebisu_camera_stop(Task *task, ObjSolid *obj);
void ebisu_camera_wait_get(Task *task, ObjSolid *obj);
void ebisu_camera_get_end(Task *task, ObjSolid *obj);
void ufo_glass_init(Task *task, ObjSolid *obj);
void ufo_glass_main(Task *task, ObjSolid *obj);
void gimmicks_1_idle_2(Task *task, ObjSolid *obj);
void gimmicks_1_nop_3(void);
void ufo_belcon_scroll(Task *task, int speed);
void ufo_belcon_init(Task *task, ObjSolid *obj);
void ufo_belcon_main(Task *task, ObjSolid *obj);
void ufo_belcon_side_idle(Task *task, ObjSolid *obj);
void ufo_belcon_side_init(Task *task, ObjSolid *obj);
void ufo_power_init(Task *task, ObjSolid *obj);
void ufo_power_wait_pl(Task *task, ObjSolid *obj);
void ufo_power_on(Task *task, ObjSolid *obj);
void ufo_power_flash_start(Task *task, ObjSolid *obj);
void ufo_power_flash_in(Task *task, ObjSolid *obj);
void ufo_power_flash_out(Task *task, ObjSolid *obj);
void ufo_power_done(Task *task, ObjSolid *obj);
void gimmicks_1_nop_4(void);
void ufo_power_already_on(Task *task, ObjSolid *obj);
void gimmicks_1_idle_3(Task *task, ObjSolid *obj);
void ufo_part_idle(Task *task, ObjSolid *obj);
void gimmicks_1_word_wait(Task *task, ObjSolid *obj);
void gimmicks_1_word_wait_done(Task *task, ObjSolid *obj);
void ufo_panel_init(Task *task, ObjSolid *obj);
void ufo_panel_main(Task *task, ObjSolid *obj);
void ufo_right_switch_init(Task *task, ObjSolid *obj);
void ufo_right_switch_wait(Task *task, ObjSolid *obj);
void ufo_right_switch_press(Task *task, ObjSolid *obj);
void ufo_right_switch_wait_off(Task *task, ObjSolid *obj);
void ufo_right_switch_release(Task *task, ObjSolid *obj);
void ufo_right_switch_rearm(Task *task, ObjSolid *obj);
void ufo_back_switch_init(Task *task, ObjSolid *obj);
void ufo_back_switch_wait(Task *task, ObjSolid *obj);
void ufo_back_switch_press(Task *task, ObjSolid *obj);
void ufo_back_switch_wait_off(Task *task, ObjSolid *obj);
void ufo_back_switch_release(Task *task, ObjSolid *obj);
void ufo_back_switch_rearm(Task *task, ObjSolid *obj);
void ufo_cam_init(Task *task, ObjSolid *obj);
void ufo_cam_main(Task *task, ObjSolid *obj);
void gimmicks_1_nop_5(void);
void gimmicks_1_nop_6(void);
void gimmicks_1_nop_7(void);
void gimmicks_1_nop_8(void);
void gimmicks_1_nop_9(void);
void gimmicks_1_nop_10(void);
void gimmicks_1_nop_11(void);
void gimmicks_1_nop_12(void);
void ufo_cam_explain(Task *task, ObjSolid *obj);
void ufo_cam_explain_end(Task *task, ObjSolid *obj);
void ufo_cam_play_view(Task *task, ObjSolid *obj);
void gimmicks_1_nop_13(void);
void gimmicks_1_nop_14(void);
void gimmicks_1_nop_15(void);
void morph_asiba_init(Task *task, ObjSolid *obj);
void morph_asiba_wait_switch(Task *task, ObjSolid *obj);
void morph_asiba_move(Task *task, ObjSolid *obj);
void morph_asiba_stop(Task *task, ObjSolid *obj);
void switch_asiba_init(Task *task, ObjSolid *obj);
void switch_asiba_wait_flag(Task *task, ObjSolid *obj);
void switch_asiba_move(Task *task, ObjSolid *obj);
void switch_asiba_move_far(Task *task, ObjSolid *obj);
void switch_asiba_in_place(Task *task, ObjSolid *obj);
void glass5_init(Task *task, ObjSolid *obj);
void glass5_main(Task *task, ObjSolid *obj);
void ufo_belcon_scroll_2(Task *task, int speed);
void blade_init(Task *task, ObjSolid *obj);
void blade_delay(Task *task, ObjSolid *obj);
void blade_launch(Task *task, ObjSolid *obj);
void blade_interval(Task *task, ObjSolid *obj);
void blade_shot_init(Task *task, ObjSolid *obj);
void blade_shot_fly(Task *task, ObjSolid *obj);
void gimmicks_1_idle_4(Task *task, ObjSolid *obj);
void gimmicks_1_idle_5(Task *task, ObjSolid *obj);
void gimmicks_1_idle_6(Task *task, ObjSolid *obj);
void propeller_init(Task *task, ObjSolid *obj);
void propeller_idle(Task *task, ObjSolid *obj);
void gimmicks_1_nop_16(void);
void propeller_part_turn(Task *task, ObjSolid *obj);
void gimmicks_1_nop_17(void);
void sub_entrance_idle(Task *task, ObjSolid *obj);
void sub_entrance_init(Task *task, ObjSolid *obj);
void entrance_sign_init(Task *task, ObjSolid *obj);
void entrance_sign_red_up(Task *task, ObjSolid *obj);
void entrance_sign_red_down(Task *task, ObjSolid *obj);
void entrance_sign_blue_up(Task *task, ObjSolid *obj);
void entrance_sign_blue_down(Task *task, ObjSolid *obj);
void pillar5_init(Task *task, ObjSolid *obj);
void pillar5_wait(Task *task, ObjSolid *obj);
void pillar5_spin(Task *task, ObjSolid *obj);
void miracle_moon_init(Task *task, ObjSolid *obj);
void miracle_moon_wait_appear(Task *task, ObjSolid *obj);
void miracle_moon_wait_fall(Task *task, ObjSolid *obj);
void miracle_moon_fall(Task *task, ObjSolid *obj);
void miracle_moon_wait_get(Task *task, ObjSolid *obj);
void miracle_moon_get(Task *task, ObjSolid *obj);
void miracle_moon_get_end(Task *task, ObjSolid *obj);
void rotating_room_init(Task *task, ObjSolid *obj);
void rotating_room_spin(Task *task, ObjSolid *obj);
void rotating_room_pause(Task *task, ObjSolid *obj);
void enemy_fusuma_init(Task *task, ObjSolid *obj);
void enemy_fusuma_open(Task *task, ObjSolid *obj);
void enemy_fusuma_opened(Task *task, ObjSolid *obj);
void enemy_fusuma_spawn(Task *task, ObjSolid *obj);
void enemy_fusuma_close(Task *task, ObjSolid *obj);
void hanging_ceiling_init(Task *task, ObjSolid *obj);
void hanging_ceiling_wait(Task *task, ObjSolid *obj);
void hanging_ceiling_check_pl(Task *task, ObjSolid *obj);
void hanging_ceiling_rise_start(Task *task, ObjSolid *obj);
void hanging_ceiling_rise(Task *task, ObjSolid *obj);
void hanging_ceiling_rewait(Task *task, ObjSolid *obj);
int hanging_ceiling_is_pl_under(Task *task, int test, float range);
void wave5_scroll(Task *task, int speed);
void wave5_idle(Task *task, ObjSolid *obj);
void wave5_main(Task *task, ObjSolid *obj);
void magma5_scroll(Task *task, int speed);
void magma5_idle(Task *task, ObjSolid *obj);
void magma5_main(Task *task, ObjSolid *obj);
void belcon4_scroll(Task *task, int speed);
void belcon4_init(Task *task, ObjSolid *obj);
void belcon4_main(Task *task, ObjSolid *obj);
void belcon4_part_idle(Task *task, ObjSolid *obj);
void belcon4_part_init(Task *task, ObjSolid *obj);
void yusou_asiba_init(Task *task, ObjSolid *obj);
void yusou_asiba_wait_pl(Task *task, ObjSolid *obj);
void yusou_asiba_move_back(Task *task, ObjSolid *obj);
void yusou_asiba_return_start(Task *task, ObjSolid *obj);
void yusou_asiba_return(Task *task, ObjSolid *obj);
void yusou_asiba_rewait(Task *task, ObjSolid *obj);
void bulb_init(Task *task, ObjSolid *obj);
void bulb_slide(Task *task, ObjSolid *obj);
void bulb_bloom(Task *task, ObjSolid *obj);
void flower_open(Task *task, ObjSolid *obj);
void flower_wait(Task *task, ObjSolid *obj);
void flower_scatter(Task *task, ObjSolid *obj);
void flower_idle(Task *task, ObjSolid *obj);
void gimmicks_1_nop_18(void);
void gimmicks_1_nop_19(void);
void gimmicks_1_nop_20(void);
void meat_hammer_init(Task *task, ObjSolid *obj);
void meat_hammer_wait_get(Task *task, ObjSolid *obj);
void meat_hammer_get_end(Task *task, ObjSolid *obj);
void ebisu_camera_to_init(Task *task, ObjSolid *obj);
void ice_kunai_init(Task *task, ObjSolid *obj);
void ice_kunai_wait_get(Task *task, ObjSolid *obj);
void ice_kunai_get_end(Task *task, ObjSolid *obj);
void yae_bazooka_init(Task *task, ObjSolid *obj);
void yae_bazooka_wait_get(Task *task, ObjSolid *obj);
void yae_bazooka_get_end(Task *task, ObjSolid *obj);
void shade_init(Task *task, ObjSolid *obj);
void shade_main(Task *task, ObjSolid *obj);
void uni_spawner_init(Task *task, ObjSolid *obj);
void uni_spawner(Task *task, ObjSolid *obj);
void gimmicks_1_nop_21(void);
void gimmicks_1_nop_22(void);
void uni_init(Task *task, ObjSolid *obj);
void uni_drift(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_GIMMICKS_1_H
