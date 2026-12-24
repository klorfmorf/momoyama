#ifndef DOUCHU_PL_SAS_H
#define DOUCHU_PL_SAS_H

#include "common.h"
#include "task.h"

void pl_sas_level_2_whack_1(Task *task, Obj *obj);
void pl_sas_level_2_whack_2(Task *task, Obj *obj);
void pl_sas_level_2_whack_3(Task *task, ObjSolid *obj);
void pl_sas_level_3_whack_1(Task *task, Obj *obj);
void pl_sas_level_3_whack_2(Task *task, Obj *obj);
void pl_sas_level_3_whack_3(Task *task, ObjSolid *obj);
void pl_sas_level_2_whack_1_stop(Task *task, ObjSolid *obj);
void pl_sas_level_2_whack_2_stop(Task *task, ObjSolid *obj);
void pl_sas_level_2_whack_3_stop(Task *task, ObjSolid *obj);
void pl_sas_level_3_whack_1_stop(Task *task, ObjSolid *obj);
void pl_sas_level_3_whack_2_stop(Task *task, ObjSolid *obj);
void pl_sas_level_3_whack_3_stop(Task *task, ObjSolid *obj);
void pl_sas_level_2_whack_air(Task *task, ObjSolid *obj);
void pl_sas_level_3_whack_air(Task *task, ObjSolid *obj);
void pl_sas_combo_atk_step(Task *task, unsigned short kind, unsigned char first,
                           unsigned char second, int action, unsigned char weapon);
void pl_sas_finisher_atk_step(Task *task, unsigned char state, int action);
void pl_sas_air_atk_step(Task *task, int action);
void pl_sas_pose_atk_objs(Task *task, int action);
void pl_sas_throw_firecracker_bomb(Task *task, ObjSolid *obj);
void pl_sas_throw_firecracker_bomb_air(Task *task, ObjSolid *obj);
void pl_sas_throw_firecracker_bomb_prone(Task *task, Obj *obj);
void pl_sas_throw_at_frame(Task *task, unsigned char act, float frame, unsigned char kind);
void pl_sas_topknot_atk(Task *task, ObjSolid *obj);
void pl_sas_flight(Task *task, ObjSolid *obj);
void pl_sas_flight_step(Task *task);
void pl_sas_throw_ice_kunai(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_spread(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_end(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_air(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_spread_air(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_prone(Task *task, ObjSolid *obj);
void pl_sas_throw_ice_kunai_spread_prone(Task *task, ObjSolid *obj);

#endif  // DOUCHU_PL_SAS_H
