#ifndef DOUCHU_PL_EBI_H
#define DOUCHU_PL_EBI_H

#include "common.h"
#include "task.h"

void pl_ebi_meat_hammer_1(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_2(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_3(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_1_stop(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_2_stop(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_3_stop(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_air(Task *task, ObjSolid *obj);
void pl_ebi_meat_hammer_prone(Task *task, ObjSolid *obj);
void pl_ebi_windup_cam(Task *task, ObjSolid *obj);
void pl_ebi_windup_cam_prone(Task *task, ObjSolid *obj);
void pl_ebi_cam_anim_step(Task *task, unsigned char action);
void pl_ebi_mini_ebisu_start(Task *task, Obj *obj);
void pl_ebi_mini_ebisu_end(Task *task, Obj *obj);
int pl_ebi_mini_ebisu_grow_step(Task *task, float rate, float start, float scale);

#endif  // DOUCHU_PL_EBI_H
