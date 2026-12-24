#ifndef ENEMY_OCS_PLAYER_H
#define ENEMY_OCS_PLAYER_H

#include "common.h"
#include "task.h"

#define OCS_END   0x8000
#define OCS_NEXT  0x4000
#define OCS_SPEED 0xFFF

typedef struct OCS_W {
    /* 0x0 */ short x;
    /* 0x2 */ short y;
    /* 0x4 */ short z;
    /* 0x6 */ unsigned short speed;
} OCS_W;  // size = 0x8

typedef struct OCS_BUTTON_W {
    /* 0x0 */ unsigned short held;
    /* 0x2 */ unsigned short time;
} OCS_BUTTON_W;  // size = 0x4

#define Eocs_player_id    work.E.slots_34[3].hu0
#define Eocs_done         work.E.slots_34[4].p
#define Eocs_time         work.E.ocs_time
#define Eocs_steps        work.E.step_args[0].p
#define Eocs_inputs       work.E.step_args[1].p
#define Eocs_pos_x        work.E.step_args[2].h0
#define Eocs_pos_y        work.E.step_args[2].h1
#define Eocs_pos_z        work.E.step_args[3].h0
#define Etex_count        work.E.slots_4c[0].b3
#define Etex_anim_0       work.E.slots_4c[1].b0
#define Etex_frame_0      work.E.slots_4c[1].b1
#define Etex_timer_0      work.E.slots_4c[1].b2
#define Etex_anim_1       work.E.slots_4c[2].b0
#define Etex_frame_1      work.E.slots_4c[2].b1
#define Etex_timer_1      work.E.slots_4c[2].b2
#define Etex_anim_2       work.E.slots_4c[3].b0
#define Etex_frame_2      work.E.slots_4c[3].b1
#define Etex_timer_2      work.E.slots_4c[3].b2
#define Eocs_pressed      work.E.buf[5].hu0
#define Eocs_held_ever    work.E.buf[5].hu1
#define Eocs_ground_y     work.E.buf[5].h0
#define Eocs_jumping      work.E.buf[5].h1
#define Eocs_record_speed work.E.buf[6].hu0
#define Eocs_held         work.E.buf[6].hu1
#define Eocs_angle        work.E.step_args[3].b2
#define Eocs_step         work.E.step_args[3].b3
#define Eocs_record_id    work.E.buf[7].hu0
#define Eocs_record_play  work.E.buf[7].hu1

#define Etalk_eye_open    work.E.slots_34[0].u
#define Etalk_mouth_open  work.E.slots_34[3].u
#define Etalk_eye_closed  work.E.slots_34[4].u

void ocs_player_sc_set(void);
void ocs_player_sc_set_abs(void);
Task *ocs_player_set(Task *task, int recording, unsigned char *done);
Task *ocs_player_set_abs(Task *task, int recording, unsigned char *done);
int ocs_player_step(Task *task);
int ocs_player_walk(Task *task);
void ocs_player_btns(Task *task);
int ocs_player_walk_to_start(Task *task);
void ocs_player_main(Task *task, ObjSolid *obj);
void ocs_player_go_to_start(Task *task, ObjSolid *obj);
void ocs_player_clear_controller(int player);
void ocs_player_press_btns(Task *task);
unsigned short ocs_player_get_pressed(Task *task);
void ocs_player_tex_anim_start(Task *task, int anim, float speed, int loop, unsigned char *timer,
                               unsigned char *frame, unsigned char *anim_out, int node);
void ocs_player_tex_anim_step(Task *task, unsigned char *anim, unsigned char *frame,
                              unsigned char *timer, int node);
void ocs_player_tex_anim_set(Task *task, int anim, float speed, int loop);
void ocs_player_tex_anim_set_2(Task *task, int anim, float speed, int loop);
void ocs_player_tex_anim_set_3(Task *task, int anim, float speed, int loop);
void ocs_player_tex_anim_update(Task *task);
void ocs_player_tex_set_frame(Task *task, int anim, unsigned char frame, int node);
void ocs_player_eyes_set(Task *task, unsigned int eye_open, unsigned int mouth_open,
                         unsigned int eye_closed);
void ocs_player_eyes_blink(Task *task, int segment);

#endif  // ENEMY_OCS_PLAYER_H
