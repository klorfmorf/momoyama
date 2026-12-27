#ifndef ENEMY_TLB_SWITCHES_H
#define ENEMY_TLB_SWITCHES_H

#include "common.h"
#include "task.h"

#define SWITCHES_STEP_IF(cond, step) \
    if (cond)                        \
    (*tsk_chg)(step)

#define Eswitch_flag   work.E.buf[0].hu0
#define Eswitch_time   work.E.buf[0].hu1
#define Eswitch_mode   work.E.buf[1].b0
#define Eswitch_kind   work.E.buf[1].i

#define Esparkle_alpha work.E.buf[0].b0

void switches_init(Task *task, ObjSolid *obj);
void switches_a_init(Task *task, ObjSolid *obj);
void switches_a_check_set(Task *task, ObjSolid *obj);
void switches_a_wait_hit(Task *task, ObjSolid *obj);
void switches_a_on(Task *task, ObjSolid *obj);
void switches_a_set_flag(Task *task, ObjSolid *obj);
void switches_a_done(Task *task, ObjSolid *obj);
void switches_b_init(Task *task, ObjSolid *obj);
void switches_b_wait_hit(Task *task, ObjSolid *obj);
void switches_b_on(Task *task, ObjSolid *obj);
void switches_b_release(Task *task, ObjSolid *obj);
void switches_c_init(Task *task, ObjSolid *obj);
void switches_c_wait_hit(Task *task, ObjSolid *obj);
void switches_c_on(Task *task, ObjSolid *obj);
void switches_c_set_flag(Task *task, ObjSolid *obj);
void switches_c_hold(Task *task, ObjSolid *obj);
void switches_c_wait_off(Task *task, ObjSolid *obj);
void switches_c_off(Task *task, ObjSolid *obj);
void switches_c_release(Task *task, ObjSolid *obj);
void switches_nop(void);
void switches_idle(Task *task, ObjSolid *obj);
void switches_sparkles_create(Task *task, ObjSolid *obj);
void switches_sparkle_init(Task *task, ObjSolid *obj);
void switches_sparkle_fade(Task *task, ObjSolid *obj);
void switches_sparkle_idle(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_SWITCHES_H
