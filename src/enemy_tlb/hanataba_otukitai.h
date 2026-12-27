#ifndef ENEMY_TLB_HANATABA_OTUKITAI_H
#define ENEMY_TLB_HANATABA_OTUKITAI_H

#include "common.h"
#include "task.h"

#define Ehanataba_setting  work.E.buf[6].u
#define Ehanataba_speed    work.E.buf[6].b0
#define Ehanataba_radius_x work.E.buf[6].b1
#define Ehanataba_radius_z work.E.buf[6].b2
#define Ehanataba_turn     work.E.buf[6].b3

void hanataba_otukitai_init(Task *task, ObjSolid *obj);
void hanataba_otukitai_turn_init(Task *task, ObjSolid *obj);
void hanataba_otukitai_turn(Task *task, ObjSolid *obj);
void hanataba_otukitai_dash_ready(Task *task, ObjSolid *obj);
void hanataba_otukitai_dash(Task *task, ObjSolid *obj);
void hanataba_otukitai_dash_end(Task *task, ObjSolid *obj);
void hanataba_otukitai_ellipse_init(Task *task, ObjSolid *obj);
void hanataba_otukitai_ellipse(Task *task, ObjSolid *obj);
void hanataba_otukitai_dmg(Task *task, ObjSolid *obj);
void hanataba_otukitai_fall_init(Task *task, ObjSolid *obj);
void hanataba_otukitai_fall(Task *task, ObjSolid *obj);
void hanataba_otukitai_down(Task *task, ObjSolid *obj);
void hanataba_otukitai_get_up(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_HANATABA_OTUKITAI_H
