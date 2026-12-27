#ifndef ENEMY_TLB_CONGO_TSURAMI_H
#define ENEMY_TLB_CONGO_TSURAMI_H

#include "common.h"
#include "task.h"

#define BOSS_CONGO            0x4000000
#define BOSS_SARA             0x8000000
#define BOSS_LIGHT            0x80000000

#define CONGO_LASER_STOP      0x80
#define CONGO_LASER_HIT       0x400
#define CONGO_LASER_HIT_2     0x800
#define CONGO_LASER_PUSH_BACK 0x1000
#define CONGO_LASER_PUSH      0x2000

#define SARA_DEAD             0x400
#define SARA_SWAY             0x400000
#define SARA_AFTERIMAGE       0x800000
#define SARA_HOVER            0x1000000

#define LASER_FRONT           0x1
#define LASER_LEFT            0x2
#define LASER_RIGHT           0x4
#define LASER_BACK            0x8
#define LASER_DECAL           0x100
#define LASER_GLOW            0x4000

#define FLAME_1               0x10
#define FLAME_2               0x20
#define FLAME_3               0x40

#define PLATE_RED             0x1
#define PLATE_BLUE            0x2
#define PLATE_GREEN           0x4
#define PLATE_YELLOW          0x8
#define PLATE_DMG             0x10
#define PLATE_HAND_2          0x40
#define PLATE_AIMED           0x200

#define PLATE_BLAST_WIDE      0x20
#define PLATE_BLAST_DMG       0x80
#define PLATE_BLAST_DMG_2     0x100

typedef struct EneCutCam {
    /* 0x00 */ Task *camera;
    /* 0x04 */ Task *light;
    /* 0x08 */ unsigned char unk_08[0x4];
    /* 0x0C */ unsigned char shot;
    /* 0x0D */ unsigned char letterbox;
} EneCutCam;  // size unknown, at least 0x0E

#define BOSS_CUT_CAM(task) ((EneCutCam *)&(task)->work.E.buf[0])

typedef struct EneGhostCam {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ unsigned short timer;
    /* 0x04 */ int letterbox;
    /* 0x08 */ Task *camera;
    /* 0x0C */ Task *light;
} EneGhostCam;  // size unknown, at least 0x10

#define BOSS_GHOST_CAM(task) ((EneGhostCam *)&(task)->work.E.buf[0])

typedef struct EneBaron {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[0xB];
    /* 0x0C */ Task *demo;
} EneBaron;  // size unknown, at least 0x10

#define BOSS_BARON(task) ((EneBaron *)&(task)->work.E.buf[0])

typedef struct EneBaronDemo {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ short timer;
    /* 0x04 */ Task *baron;
    /* 0x08 */ Task *camera;
} EneBaronDemo;  // size unknown, at least 0x0C

#define BOSS_BARON_DEMO(task) ((EneBaronDemo *)&(task)->work.E.buf[0])

#define BOSS_SPIN             g_ene_mgr.buf00.b[0]
#define BOSS_THROW_COUNT      g_ene_mgr.buf00.b[2]
#define BOSS_CAM              g_ene_mgr.buf00.p
#define BOSS_RUSH_VY          g_ene_mgr.buf01.fl
#define BOSS_TARGET_X         g_ene_mgr.buf02.fl
#define BOSS_TARGET_Y         g_ene_mgr.buf03.fl
#define BOSS_TARGET_Z         g_ene_mgr.buf04.fl
#define BOSS_TEST_ANIM        g_ene_mgr.buf07.fl

#define Eboss_flags           work.E.buf[6].u
#define Elaser_congo          work.E.buf[0].task
#define Elaser_hit_owner      work.E.buf[1].task
#define Elaser_alpha          work.E.buf[7].b0
#define Econgo_flame_boss     work.E.buf[0].task
#define Econgo_flame_alpha    work.E.buf[7].b1
#define Econgo_smoke_alpha    work.E.buf[7].b2
#define Econgo_se_wait        work.E.buf[3].fl
#define Econgo_parts_boss     work.E.buf[3].task
#define Econgo_cam            work.E.buf[0].task
#define Econgo_cam_shot       work.E.buf[3].b0
#define Econgo_cam_letterbox  work.E.buf[3].b1
#define Efire_sd_congo        work.E.buf[0].task
#define Efire_sd_task         work.E.buf[1].task
#define Epiece_alpha          work.E.buf[0].b0
#define Epiece_turn_x         work.E.buf[1].hu0
#define Epiece_turn_y         work.E.buf[1].hu1
#define Epiece_turn_z         work.E.buf[2].hu0
#define Ewall_speed           work.E.buf[0].fl
#define Esara_boss            work.E.buf[0].task
#define Esara_alpha           work.E.buf[7].b0
#define Esara_turn            work.E.buf[7].b3
#define Esara_plate_idx       work.E.buf[0].b3
#define Eafterimage_alpha     work.E.buf[0].b1
#define Eafterimage_move_x    work.E.buf[2].fl
#define Eafterimage_move_y    work.E.buf[3].fl
#define Eafterimage_move_z    work.E.buf[4].fl
#define Eafterimage_sway_x    work.E.buf[5].fl
#define Eafterimage_sway_z    work.E.buf[6].fl
#define Eplate_boss           work.E.buf[1].task
#define Eplate_blast_alpha    work.E.buf[0].b1
#define Ebaron_state          work.E.buf[0].b0

void gaze_marker_init(Task *task, ObjSolid *obj);
void congo_after(Task *task, ObjSolid *obj);
void sara_after(Task *task, ObjSolid *obj);
void boss_spin(Task *task, ObjSolid *obj);
void boss_spin_init(Task *task, ObjSolid *obj);
void congo_laser_beam_init(Task *task, ObjSolid *obj);
void congo_laser_beam_main(Task *task, ObjSolid *obj);
void congo_laser_beam_fade(Task *task, ObjSolid *obj);
void congo_laser_beam_hit_init(Task *task, ObjSolid *obj);
void congo_laser_beam_hit_end(Task *task, ObjSolid *obj);
void boss_nop(void);
void congo_flame_init(Task *task, ObjSolid *obj);
void congo_flame_drop(Task *task, ObjSolid *obj);
void congo_flame_main(Task *task, ObjSolid *obj);
void congo_smoke_init(Task *task, ObjSolid *obj);
void congo_smoke_main(Task *task, ObjSolid *obj);
void congo_piece_init(Task *task, ObjSolid *obj);
void congo_piece_main(Task *task, ObjSolid *obj);
void sara_init(Task *task, ObjSolid *obj);
void sara_wait(Task *task, ObjSolid *obj);
void sara_appear_init(Task *task, ObjSolid *obj);
void sara_appear(Task *task, ObjSolid *obj);
void sara_appear_turn(Task *task, ObjSolid *obj);
void sara_start_wait(Task *task, ObjSolid *obj);
void sara_rest_init(Task *task, ObjSolid *obj);
void sara_rest(Task *task, ObjSolid *obj);
void sara_aim(Task *task, ObjSolid *obj);
void sara_rush(Task *task, ObjSolid *obj);
void sara_rush_end(Task *task, ObjSolid *obj);
void sara_return(Task *task, ObjSolid *obj);
void sara_return_end(Task *task, ObjSolid *obj);
void sara_select_atk(Task *task, ObjSolid *obj);
void sara_plate_1_init(Task *task, ObjSolid *obj);
void sara_plate_1_turn(Task *task, ObjSolid *obj);
void sara_plate_1_throw(Task *task, ObjSolid *obj);
void sara_plate_1_next(Task *task, ObjSolid *obj);
void sara_plate_1_end(Task *task, ObjSolid *obj);
void sara_plate_2_init(Task *task, ObjSolid *obj);
void sara_plate_2_turn(Task *task, ObjSolid *obj);
void sara_plate_2_ready(Task *task, ObjSolid *obj);
void sara_plate_2_throw(Task *task, ObjSolid *obj);
void sara_plate_2_next(Task *task, ObjSolid *obj);
void sara_plate_2_end(Task *task, ObjSolid *obj);
void sara_plate_3_init(Task *task, ObjSolid *obj);
void sara_plate_3_spin_up(Task *task, ObjSolid *obj);
void sara_plate_3_throw(Task *task, ObjSolid *obj);
void sara_plate_3_spin_down(Task *task, ObjSolid *obj);
void sara_plate_3_turn(Task *task, ObjSolid *obj);
void sara_plate_3_end(Task *task, ObjSolid *obj);
void sara_atk_end_init(Task *task, ObjSolid *obj);
void sara_atk_end(Task *task, ObjSolid *obj);
void sara_dmg(Task *task, ObjSolid *obj);
void sara_dmg_init(Task *task, ObjSolid *obj);
void sara_dmg_flash_out(Task *task, ObjSolid *obj);
void sara_dmg_flash_in(Task *task, ObjSolid *obj);
void sara_dmg_anim(Task *task, ObjSolid *obj);
void sara_dmg_end(Task *task, ObjSolid *obj);
void sara_dead_init(Task *task, ObjSolid *obj);
void sara_dead_spin_up(Task *task, ObjSolid *obj);
void sara_dead_move(Task *task, ObjSolid *obj);
void sara_dead_spin_down(Task *task, ObjSolid *obj);
void sara_dead_explosion(Task *task, ObjSolid *obj);
void boss_nop_2(void);
void sara_dead_wait_init(Task *task, ObjSolid *obj);
void sara_dead_wait(Task *task, ObjSolid *obj);
void sara_dead_flash_init(Task *task, ObjSolid *obj);
void sara_dead_flash_out(Task *task, ObjSolid *obj);
void sara_dead_flash_in(Task *task, ObjSolid *obj);
void sara_dead_end(Task *task, ObjSolid *obj);
void boss_nop_3(void);
void boss_nop_4(void);
void boss_nop_5(void);
void sara_shrink(Task *task, ObjSolid *obj);
void boss_nop_6(Task *task, ObjSolid *obj);
void well_lid_init(Task *task, ObjSolid *obj);
void well_lid_fall(Task *task, ObjSolid *obj);
void well_lid_flip(Task *task, ObjSolid *obj);
void well_lid_land(Task *task, ObjSolid *obj);
void well_lid_anim(Task *task, ObjSolid *obj);
void well_lid_ready(Task *task, ObjSolid *obj);
void well_lid_wait(Task *task, ObjSolid *obj);
void sara_lid_init(Task *task, ObjSolid *obj);
void sara_lid_wait(Task *task, ObjSolid *obj);
void sara_lid_shake(Task *task, ObjSolid *obj);
void sara_lid_break(Task *task, ObjSolid *obj);
void sara_lid_shrink(Task *task, ObjSolid *obj);
void sara_body_init(Task *task, ObjSolid *obj);
void sara_body_wait(Task *task, ObjSolid *obj);
void sara_body_main(Task *task, ObjSolid *obj);
void sara_afterimage_init(Task *task, ObjSolid *obj);
void sara_afterimage_main(Task *task, ObjSolid *obj);
void sara_plate_init(Task *task, ObjSolid *obj);
void sara_plate_main(Task *task, ObjSolid *obj);
void boss_nop_7(void);
void sara_plate_blast_init(Task *task, ObjSolid *obj);
void sara_plate_blast_main(Task *task, ObjSolid *obj);
void sara_plate_dmg(Task *task, ObjSolid *obj);
void sara_plate_break(Task *task, ObjSolid *obj);
void boss_anim_test_set(Task *task, ObjSolid *obj);
void boss_anim_test(Task *task, ObjSolid *obj);
void boss_nop_8(void);
void congo_wall_init(Task *task, ObjSolid *obj);
void congo_wall_dead(Task *task, ObjSolid *obj);
void congo_wall_wait(Task *task, ObjSolid *obj);
void congo_wall_lean(Task *task, ObjSolid *obj);
void congo_wall_fall(Task *task, ObjSolid *obj);
void boss_nop_9(Task *task, ObjSolid *obj);
void congo_wall_set_down(Task *task, ObjSolid *obj);
void boss_nop_10(void);
void congo_init(Task *task, ObjSolid *obj);
void congo_raise_head_wait(Task *task, ObjSolid *obj);
void congo_raise_head(Task *task, ObjSolid *obj);
void congo_turn_wait(Task *task, ObjSolid *obj);
void congo_start_wait(Task *task, ObjSolid *obj);
void congo_start(Task *task, ObjSolid *obj);
void congo_col_main(Task *task, ObjSolid *obj);
void congo_base_init(Task *task, ObjSolid *obj);
void congo_base_main(Task *task, ObjSolid *obj);
void congo_head_init(Task *task, ObjSolid *obj);
void congo_head_main(Task *task, ObjSolid *obj);
void congo_right_eye_init(Task *task, ObjSolid *obj);
void congo_right_eye_main(Task *task, ObjSolid *obj);
void congo_nose_init(Task *task, ObjSolid *obj);
void congo_nose_main(Task *task, ObjSolid *obj);
void congo_right_ear_init(Task *task, ObjSolid *obj);
void congo_right_ear_main(Task *task, ObjSolid *obj);
void congo_left_ear_init(Task *task, ObjSolid *obj);
void congo_left_ear_main(Task *task, ObjSolid *obj);
void congo_parts_flash_init(Task *task, ObjSolid *obj);
void congo_parts_flash_out(Task *task, ObjSolid *obj);
void congo_parts_flash_in(Task *task, ObjSolid *obj);
void congo_parts_hide(Task *task, ObjSolid *obj);
void boss_nop_11(void);
void boss_nop_12(void);
void boss_nop_13(void);
void boss_nop_14(void);
void congo_turn(Task *task, ObjSolid *obj);
void congo_open_mouth(Task *task, ObjSolid *obj);
void congo_fire_ready(Task *task, ObjSolid *obj);
void congo_fire_wait(Task *task, ObjSolid *obj);
void congo_fire(Task *task, ObjSolid *obj);
void congo_fire_end(Task *task, ObjSolid *obj);
void congo_rest_init(Task *task, ObjSolid *obj);
void congo_rest(Task *task, ObjSolid *obj);
void congo_rest_end(Task *task, ObjSolid *obj);
void congo_fire_sd_init(Task *task, ObjSolid *obj);
void congo_fire_sd_main(Task *task, ObjSolid *obj);
void congo_fire_sd_end(Task *task, ObjSolid *obj);
void congo_laser_start(Task *task, ObjSolid *obj);
void congo_laser_init(Task *task, ObjSolid *obj);
void congo_laser_shout(Task *task, ObjSolid *obj);
void congo_laser_turn(Task *task, ObjSolid *obj);
void congo_laser_wait(Task *task, ObjSolid *obj);
void congo_laser_sweep(Task *task, ObjSolid *obj);
void congo_laser_stop(Task *task, ObjSolid *obj);
void congo_laser_end_init(Task *task, ObjSolid *obj);
void congo_laser_end(Task *task, ObjSolid *obj);
void congo_dead_init(Task *task, ObjSolid *obj);
void congo_dead_explosion(Task *task, ObjSolid *obj);
void congo_dead_wait(Task *task, ObjSolid *obj);
void congo_dead_flash_init(Task *task, ObjSolid *obj);
void congo_dead_flash_out(Task *task, ObjSolid *obj);
void congo_dead_flash_in(Task *task, ObjSolid *obj);
void congo_dead_end(Task *task, ObjSolid *obj);
void boss_nop_15(Task *task, ObjSolid *obj);
void boss_nop_16(void);
void boss_nop_17(void);
void congo_cam_init(Task *task, ObjSolid *obj);
void congo_cam_wait(Task *task, ObjSolid *obj);
void congo_cam_raise_head(Task *task, ObjSolid *obj);
void congo_cam_move(Task *task, ObjSolid *obj);
void congo_cam_talk(Task *task, ObjSolid *obj);
void congo_cam_look(Task *task, ObjSolid *obj);
void congo_cam_open_init(Task *task, ObjSolid *obj);
void congo_cam_open(Task *task, ObjSolid *obj);
void congo_cam_vs_init(Task *task, ObjSolid *obj);
void congo_cam_vs(Task *task, ObjSolid *obj);
void congo_cam_quake(Task *task, ObjSolid *obj);
void congo_cam_dead(Task *task, ObjSolid *obj);
void congo_cam_dead_light(Task *task, ObjSolid *obj);
void congo_cam_dead_wait(Task *task, ObjSolid *obj);
void congo_cam_dead_open(Task *task, ObjSolid *obj);
void congo_cam_dead_end(Task *task, ObjSolid *obj);
void congo_cam_exit(Task *task, ObjSolid *obj);
void congo_cam_exit_end(Task *task, ObjSolid *obj);
void sara_afterimage_move(Task *task, float top);
void congo_laser_beam_check_hit(Task *task);
void congo_laser_beam_create(Task *task);
void congo_flame_create(Task *task);
void boss_check(Task *task);
void boss_light(Task *task);
void congo_laser_beam_push(Task *task);
void congo_parts_set_anim(Task *task, int animation);
void ghost_demo_main(Task *task, ObjSolid *obj);
void baron_main(Task *task, ObjSolid *obj);
void baron_get_pos(Task *task, float *x, float *y, float *z);
void baron_set_pos(Task *task, float x, float y, float z);
void baron_leave(Task *task);
void baron_demo_main(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_CONGO_TSURAMI_H
