#ifndef ENEMY_TLB_PICKUPS_H
#define ENEMY_TLB_PICKUPS_H

#include "common.h"
#include "task.h"

#define Epickup_flag  work.E.buf[0].hu0
#define Epickup_child work.E.buf[5].task

void pickups_yajirushi_init(Task *task, ObjSolid *obj);
void pickups_yajirushi_wait_touch(Task *task, ObjSolid *obj);
void pickups_glow(Task *task, ObjSolid *obj);
void pickups_wait_talk(Task *task, ObjSolid *obj);
void pickups_korezou_init(Task *task, ObjSolid *obj);
void pickups_korezou_wait_touch(Task *task, ObjSolid *obj);
void pickups_dango2_init(Task *task, ObjSolid *obj);
void pickups_dango2_wait_touch(Task *task, ObjSolid *obj);
void pickups_end(Task *task, ObjSolid *obj);
void pickups_maneki_gin_init(Task *task, ObjSolid *obj);
void pickups_maneki_gin_wait_touch(Task *task, ObjSolid *obj);
void pickups_maneki_wait_talk(Task *task, ObjSolid *obj);
void pickups_maneki_kin_init(Task *task, ObjSolid *obj);
void pickups_maneki_kin_wait_touch(Task *task, ObjSolid *obj);
void pickups_ooiri_init(Task *task, ObjSolid *obj);
void pickups_ooiri_wait_touch(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_PICKUPS_H
