#ifndef BOSS3D_TAISANBA_OBJS_H
#define BOSS3D_TAISANBA_OBJS_H

#include "common.h"
#include "task.h"

#define BStai_hopped          work.BS.buf00.i
#define BSmarble_variant      work.BS.buf00.i
#define BSwhirlpool_size      work.BS.buf00.fl
#define BSwhirlpool_alpha     work.BS.buf01.fl
#define BSwhirlpool_spin      work.BS.buf02.i
#define BSwhirlpool_max_alpha work.BS.buf03.fl
#define BSswirl_size          work.BS.buf00.fl
#define BSswirl_alpha         work.BS.buf01.fl
#define BSswirl_spin          work.BS.buf02.fl
#define BSeye_trips           work.BS.buf00.i
#define BSintro_frames        work.BS.buf00.i
#define BSdefeat_fist_z       work.BS.buf00.fl

void taisanba_objs_tai_create(Task *task);
void taisanba_objs_tai_bounce(Task *task, ObjSolid *obj);
void taisanba_objs_tai_swim(Task *task, ObjSolid *obj);
void taisanba_objs_tai_hop(Task *task, ObjSolid *obj);
void taisanba_objs_marble_create(Task *task, unsigned char variant);
void taisanba_objs_marble_launch(Task *task, ObjSolid *obj);
void taisanba_objs_marble_fly(Task *task, ObjSolid *obj);
int taisanba_objs_whirlpool_create(Task *task, float size);
void taisanba_objs_whirlpool_grow(Task *task, ObjSolid *obj);
void taisanba_objs_whirlpool_main(Task *task, ObjSolid *obj);
int taisanba_objs_swirl_create(Task *task, float size);
void taisanba_objs_swirl_main(Task *task, ObjSolid *obj);
int taisanba_objs_swirl_ring_create(Task *task, float size);
void taisanba_objs_swirl_ring_main(Task *task, ObjSolid *obj);
Task *taisanba_objs_eye_create(Task *task);
void taisanba_objs_eye_shoot(Task *task, ObjSolid *obj);
void taisanba_objs_eye_fly(Task *task, ObjSolid *obj);
void taisanba_objs_eye_return(Task *task, ObjSolid *obj);
void taisanba_objs_eye_end(Task *task, ObjSolid *obj);
void taisanba_objs_intro_start(void);
void taisanba_objs_intro_init(Task *task, ObjSolid *obj);
void taisanba_objs_intro_main(Task *task, ObjSolid *obj);
void taisanba_objs_intro_pan(Task *task, ObjSolid *obj);
void taisanba_objs_intro_follow(Task *task, ObjSolid *obj);
void taisanba_objs_intro_cut(Task *task, ObjSolid *obj);
void taisanba_objs_intro_dolly(Task *task, ObjSolid *obj);
void taisanba_objs_intro_tilt(Task *task, ObjSolid *obj);
void taisanba_objs_intro_turn(Task *task, ObjSolid *obj);
void taisanba_objs_intro_end(Task *task, ObjSolid *obj);
void taisanba_objs_intro_skip(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_demo_start(void);
void taisanba_objs_defeat_cam_init(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_start(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_turn(Task *header, ObjSolid *nodes);
void taisanba_objs_defeat_cam_back(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_crash(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_flash(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_white(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_cam_end(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_fist_create(Task *task);
void taisanba_objs_defeat_fist_dive(Task *task, ObjSolid *obj);
void taisanba_objs_defeat_fist_sink(Task *task, ObjSolid *obj);
void taisanba_objs_victory_demo_start(void);
void taisanba_objs_victory_cam_main(Task *task, ObjSolid *obj);
void taisanba_objs_victory_cam_wait(Task *task, ObjSolid *obj);
void taisanba_objs_victory_cam_end(Task *task, ObjSolid *obj);
void taisanba_objs_nop(Task *task, ObjSolid *obj);
Task *taisanba_objs_bubble_create(Task *task);
void taisanba_objs_bubbles_for(int frames);
void taisanba_objs_bubbles_main(Task *task, ObjSolid *obj);

#endif  // BOSS3D_TAISANBA_OBJS_H
