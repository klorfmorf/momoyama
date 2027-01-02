#ifndef BOSS3D_BOSS3D_CONGRATULATIONS_H
#define BOSS3D_BOSS3D_CONGRATULATIONS_H

#include "common.h"
#include "task.h"

void boss3d_congrats_oni_init(Task *task, ObjSolid *obj);
void boss3d_congrats_oni_main(Task *task, ObjSolid *obj);
Task *boss3d_congrats_oni_create(void);
void boss3d_congrats_start(void);
int boss3d_congrats_oni_anim(ObjSolid *obj, unsigned char index);
void boss3d_congrats_init(Task *task, ObjSolid *obj);
void boss3d_congrats_main(Task *task, ObjSolid *obj);
void boss3d_congrats_leave(Task *task, ObjSolid *obj);

#endif  // BOSS3D_BOSS3D_CONGRATULATIONS_H
