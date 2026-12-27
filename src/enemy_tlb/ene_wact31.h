#ifndef ENEMY_TLB_ENE_WACT31_H
#define ENEMY_TLB_ENE_WACT31_H

#include "common.h"
#include "task.h"

#define POCKET_END 9999

typedef struct EneWact31Cloud {
    /* 0x00 */ float speed;
    /* 0x04 */ unsigned char unk_04[4];
} EneWact31Cloud;  // size = 0x8

typedef struct EneWact31SwingCamWork {
    /* 0x00 */ Task *cam;
} EneWact31SwingCamWork;  // size = 0x4

#define ENE_WACT31_SWING_CAM_WORK(task) ((EneWact31SwingCamWork *)&(task)->work.E.buf[0])

#define Edragon_part_rot_x              work.E.buf[5].hu0
#define Edragon_part_rot_y              work.E.buf[5].hu1
#define Edragon_part_rot_z              work.E.buf[6].hu0

#define Edragon_parts                   work.E.buf[0].p
#define Edragon_phase                   work.E.buf[1].hu0
#define Edragon_sway                    work.E.buf[2].hu0
#define Edragon_angle                   work.E.buf[2].hu1
#define Edragon_angle_speed             work.E.buf[3].hu0
#define Edragon_wave                    work.E.buf[3].hu1

#define Eball_index                     work.E.buf[0].hu0
#define Eball_roll                      work.E.buf[1].hu1

#define Etumble_spin_x                  work.E.buf[0].hu0
#define Etumble_spin_y                  work.E.buf[0].hu1
#define Etumble_spin_z                  work.E.buf[1].hu0
#define Etumble_target_x                work.E.buf[2].h0
#define Etumble_target_z                work.E.buf[2].h1

#define Ecloud_clouds                   work.E.buf[0].p

#define Ebilliard_balls                 work.E.buf[0].p

#define Eryuteki_dragon                 work.E.buf[0].task
#define Eryuteki_hit_timer              work.E.buf[1].hu0
#define Eryuteki_bob_angle              work.E.buf[2].h0
#define Eryuteki_spin                   work.E.buf[2].h1
#define Eryuteki_spin_add               work.E.buf[3].h0
#define Eryuteki_alpha                  work.E.buf[3].h1
#define Eryuteki_rot_y                  work.E.buf[4].hu0

#define RYU_NEXT_BALL                   g_ene_mgr.buf00.hu0
#define RYU_BALL_SPEED                  g_ene_mgr.buf00.hu1
#define RYU_ENEMY_COUNT                 g_ene_mgr.buf00.hu0
#define RYU_PHASE                       g_ene_mgr.buf00.hu1
#define RYU_HEAD                        g_ene_mgr.buf01.task
#define RYU_HEALTH                      g_ene_mgr.buf02.hu0
#define RYU_RISE                        g_ene_mgr.buf02.hu1
#define RYU_STARTED                     g_ene_mgr.buf03.hu0
#define RYU_PLAYER_X                    g_ene_mgr.buf04.fl
#define RYU_PLAYER_Z                    g_ene_mgr.buf05.fl
#define RYU_DRAGON                      g_ene_mgr.buf06.task
#define RYU_RYUTEKI                     g_ene_mgr.buf07.task

#define RYU_CAM                         g_ene_mgr.buf08.task

void birriyard_main(Task *task, ObjSolid *obj);
void birriyard_init(Task *task, ObjSolid *obj);
void birriyard_pocket_idle(Task *task, ObjSolid *obj);
void birriyard_pocket_fall(Task *task, ObjSolid *obj);
void birriyard_pocket_head(Task *task, ObjSolid *obj);
void birriyard_pocket_drop(Task *task, ObjSolid *obj);
void birriyard_ball_aim(Task *task, ObjSolid *obj);
void birriyard_ball_roll(Task *task, ObjSolid *obj);
void birriyard_ball_init(Task *task, ObjSolid *obj);
void ryu_part_idle(Task *task, ObjSolid *obj);
void ryu_part_place(Task *task, int n);
void ryu_part_carry_pl(Task *task);
void ryu_part_keep_pose(Task *task);
void ryu_check_roll(Task *task);
void ryu_sway_body(Task *task);
void ryu_roll(Task *task, ObjSolid *obj);
void ryu_roll_start(Task *task, ObjSolid *obj);
void ryu_swing_wide(Task *task, ObjSolid *obj);
void ryu_swing(Task *task, ObjSolid *obj);
void ryu_rise(Task *task, ObjSolid *obj);
void ryu_init(Task *task, ObjSolid *obj);
void kumo_body(Task *task, ObjSolid *obj);
void kumo_main(Task *task, ObjSolid *obj);
void ryuteki_hits(Task *task);
void ryuteki_hang(Task *task);
void ryuteki_init(Task *task, ObjSolid *obj);
void ryuteki1(Task *task, ObjSolid *obj);
void ryuteki_next(Task *task, ObjSolid *obj);
void ryuteki_spin_up(Task *task, ObjSolid *obj);
void ryuteki_spin(Task *task, ObjSolid *obj);
void ryuteki_spin_down(Task *task, ObjSolid *obj);
void ryuteki_rest(Task *task, ObjSolid *obj);
void ryuteki_dead(Task *task, ObjSolid *obj);
void ryuteki_dead_fade_out(Task *task, ObjSolid *obj);
void ryuteki_dead_fade_in(Task *task, ObjSolid *obj);
void ryuteki_dead_end(Task *task, ObjSolid *obj);
void ryu_gene_init(Task *task, ObjSolid *obj);
void ryu_gene_wait(Task *task, ObjSolid *obj);
void ryu_gene_main(Task *task, ObjSolid *obj);
int ryu_enemy_check_hit(Task *task);
void ryu_sisigasira_init(Task *task, ObjSolid *obj);
void ryu_sisigasira_main(Task *task, ObjSolid *obj);
void ryu_syansyan_init(Task *task, ObjSolid *obj);
void ryu_syansyan_chase(Task *task, ObjSolid *obj);
void ryu_syansyan_home(Task *task, ObjSolid *obj);
void ryu_syansyan_chase_fast(Task *task, ObjSolid *obj);
void ryuteki_bullet_init(Task *task, ObjSolid *obj);
void ryuteki_bullet_fly(Task *task, ObjSolid *obj);
void syansyan_gene_main(Task *task, ObjSolid *obj);
int syansyan_2_check_hit(Task *task);
void syansyan_2_init(Task *task, ObjSolid *obj);
void syansyan_2_chase(Task *task, ObjSolid *obj);
void syansyan_2_drift(Task *task, ObjSolid *obj);
void ryu_idle(Task *task, ObjSolid *obj);
void ryu_cam_init(Task *task, ObjSolid *obj);
void ryu_cam_main(Task *task, ObjSolid *obj);
void ryu_cam_done(Task *task, ObjSolid *obj);
void ryu_atari_idle(Task *task, ObjSolid *obj);
void ryu_atari_init(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_ENE_WACT31_H
