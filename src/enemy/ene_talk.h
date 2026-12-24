#ifndef ENEMY_ENE_TALK_H
#define ENEMY_ENE_TALK_H

#include "common.h"
#include "task.h"
#include "sys/joypad.h"

typedef struct EneBoardArea {
    /* 0x0 */ short size_x;
    /* 0x2 */ short size_y;
    /* 0x4 */ short size_z;
    /* 0x6 */ short angle;
} EneBoardArea;  // size = 0x8

typedef struct EneTalkWait {
    /* 0x0 */ int step;
    /* 0x4 */ int timer;
} EneTalkWait;  // size = 0x8

#define Earg_program    work.E.buf[0].hu1
#define Earg_msg        work.E.buf[1].i

#define Etalker         work.E.buf[7].task

#define Eboard_area     work.E.buf[0].p
#define Eboard_touch_1p work.E.buf[1].i
#define Eboard_touch_2p work.E.buf[2].i

int ene_talk_check(Task *task);
void ene_talk_save_model(Task *task);
void ene_board_talk_tsk(Task *task, ObjSolid *obj);
void shop_talk_end_tsk2(Task *task, ObjSolid *obj);
void ene_talk_end(Task *task, ObjSolid *obj);
int shopForceTalkWith(Task *task, int unused);
void ene_talk_attach(Task *task);
int ene_talk_check_locked(Task *task);
int ene_talk_sign_check(Task *task);
void ene_talk_sign_start(Task *task, ObjSolid *obj);
void ene_talk_sign_wait(Task *task, ObjSolid *obj);
int ene_talk_person_check(Task *task);
void ene_talk_person_start(Task *task, ObjSolid *obj);
void ene_talk_person_wait(Task *task, ObjSolid *obj);
void ene_talk_person_end(Task *task, ObjSolid *obj);
int shopForceTalkWith2(Task *task, TaskFunc resume);
int shopForceTalkWith2_ftw(Task *task, short message, TaskFunc resume);
void ene_talk_shop_force_start(Task *task, ObjSolid *obj);
int pseudoTalkWith(Task *task, short message, TaskFunc resume);
void ene_talk_pseudo_wait(Task *task, ObjSolid *obj);
void ene_talk_msg_wait(Task *task, ObjSolid *obj);
void ene_talk_msg_start(Task *task, ObjSolid *obj);
void ene_talk_show_place_name(Task *task, ObjSolid *obj);
void Ecastle_main(Task *task, ObjSolid *obj);
void ene_talk_show_town_name(Task *task, ObjSolid *obj);
void ene_talk_clear_flags(void);
void ene_talk_init(Task *task);
void ene_talk_person_init(Task *task);
Task *ene_talk_get_talker(Task *task);
void ene_talk_set_anim(Task *task, int index, float scale, int loop);
void ene_talk_lip_sync(Task *task);
void ene_talk_stop_enemies(void);
void ene_talk_resume_enemies(void);
void turn_to_player(Task *task, ObjSolid *obj);
void ene_talk_turn_back(Task *task, ObjSolid *obj);
void ene_talk_lock_input();
void ene_talk_unlock_input(void);
void sc_money_add(void);
void ene_talk_sc_money_get(void);
void ene_talk_sc_helmet_check(void);
void ene_talk_sc_healing_item_check(void);
void ene_talk_sc_armor_check(void);
void ene_talk_sc_helmet_set(void);
void ene_talk_sc_healing_item_set(void);
void ene_talk_sc_armor_set(void);
void ene_talk_sc_health_add(void);
void ene_talk_wait_touch_init(Task *task, ObjSolid *obj);
void ene_talk_wait_touch(Task *task, ObjSolid *obj);
void ene_talk_wait_pl_near(Task *task, ObjSolid *obj);
float ene_talk_dist(ObjSolid *a, ObjSolid *b);
int ene_talk_chance(float chance);
void ene_talk_project(float x, float y, float z, float *out_x, float *out_y);
void ene_talk_rotate_yaw_pitch(float *out, float pitch, float yaw, float *in);
void ene_talk_nop(int unused0, int unused1, int unused2, int unused3);
void ene_talk_cam_to_world(ObjSolid *obj, float x, float y, float z, float *out_x, float *out_y,
                           float *out_z);
void ene_talk_view_to_world(float x, float y, float z, float *out_x, float *out_y, float *out_z);
void ene_talk_mtx4_multiply(float out[4][4], float a[4][4], float b[4][4]);
void ene_talk_mtx3_multiply(float out[3][3], float a[3][3], float b[3][3]);
void ene_talk_mtx4_apply(float out[4], float m[4][4], float v[4]);
void ene_talk_mtx2_apply(float out[2], float m[2][2], float v[2]);
void ene_talk_rotate_xz(float x, float z, float angle, float *out_x, float *out_z);
void ene_talk_task_wait(Task *task, ObjSolid *obj);
void tsk_enemy_moveX(Task *task, ObjSolid *obj);
void ene_talk_task_jump(Task *task, ObjSolid *obj);
void ene_talk_task_hop(Task *task, ObjSolid *obj);
void ene_talk_task_turn(Task *task, ObjSolid *obj);
void ene_talk_set_anim_start(Task *task, int index, float scale, int loop);
void ene_talk_controller_init(Task *task, ObjSolid *obj);
void ene_talk_controller_main(Task *task, ObjSolid *obj);
void ene_talk_controller_end(void);
void ene_talk_controller_clear(int port);
void ene_talk_board_area_init(Task *task, ObjSolid *obj);
void ene_talk_board_area_main(Task *task, ObjSolid *obj);
int block_atari(Task *task, EneBoardArea *area, ObjSolid *obj);
int ene_talk_board_area_facing(EneBoardArea *area, ObjSolid *obj);
int ene_talk_is_pl_near(Task *task, float radius, float below, float above);
int ene_talk_is_pl_pressing_a(Task *task);
int ene_talk_move_to(Task *task, float x, float y, float z, float speed);
ObjSolid *ene_talk_add_model(Task *task, int index, float scale, int loop);

extern Controller g_ene_talk_controllers[];

#endif  // ENEMY_ENE_TALK_H
