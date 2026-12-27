#ifndef ENEMY_TLB_SENSHA_H
#define ENEMY_TLB_SENSHA_H

#include "common.h"
#include "task.h"

#define Esensha_spawn      work.E.buf[0].i
#define Esensha_belt_move  work.E.buf[1].hu0
#define Esensha_rbelt      work.E.buf[2].task
#define Esensha_lbelt      work.E.buf[3].task
#define Esensha_word       work.E.buf[6].i
#define Esensha_count      work.E.buf[6].b0

#define Ebelt_tank         work.E.buf[0].task
#define Ebelt_flags        work.E.buf[1].hu0
#define Ebelt_gfx          work.E.buf[2].gfx
#define Ebelt_scroll_s     work.E.buf[3].b0
#define Ebelt_scroll_t     work.E.buf[3].b1

#define Eblast_alpha       work.E.buf[0].b0
#define Eblast_start_alpha work.E.buf[0].b1
#define Eblast_scale       work.E.buf[1].fl

void sensha_init(Task *task, ObjSolid *obj);
void sensha_turn_then_advance(Task *task, ObjSolid *obj);
void sensha_advance(Task *task, ObjSolid *obj);
void sensha_back_up(Task *task, ObjSolid *obj);
void sensha_rest(Task *task, ObjSolid *obj);
void sensha_aim(Task *task, ObjSolid *obj);
void sensha_aim_wait(Task *task, ObjSolid *obj);
void sensha_fire(Task *task, ObjSolid *obj);
void sensha_recoil_back(Task *task, ObjSolid *obj);
void sensha_recoil_return(Task *task, ObjSolid *obj);
void sensha_after_fire(Task *task, ObjSolid *obj);
void sensha_reload_wait(Task *task, ObjSolid *obj);
void sensha_reload_end(Task *task, ObjSolid *obj);
void sensha_idle(Task *task, ObjSolid *obj);
void sensha_look_around(Task *task, ObjSolid *obj);
void sensha_bullet_init(Task *task, ObjSolid *obj);
void sensha_bullet_fly(Task *task, ObjSolid *obj);
void sensha_blast_init(Task *task, ObjSolid *obj);
void sensha_blast_fade(Task *task, ObjSolid *obj);
void sensha_hit(Task *task, ObjSolid *obj);
void sensha_hit_shake(Task *task, ObjSolid *obj);
void sensha_rbelt_init(Task *task, ObjSolid *obj);
void sensha_rbelt_main(Task *task, ObjSolid *obj);
void sensha_lbelt_init(Task *task, ObjSolid *obj);
void sensha_lbelt_main(Task *task, ObjSolid *obj);
void sensha_belt_scroll(Task *task, int scroll);
void sensha_belt_follow(Task *task);
Task *sensha_smoke(Task *task);

#endif  // ENEMY_TLB_SENSHA_H
