#ifndef SHOWTITLE_SHOWTITLE_H
#define SHOWTITLE_SHOWTITLE_H

#include "common.h"
#include "task.h"

void showtitle_init(Task *task, ObjSolid *obj);
void showtitle_main(Task *task, ObjSolid *obj);
void showtitle_end(Task *task, ObjSolid *obj);
void showtitle_cam(Task *task, ObjSolid *obj);
void showtitle_cam_2(Task *task, ObjSolid *obj);
void showtitle_pri_7(Task *task, ObjSolid *obj);
void showtitle_light(Task *task, ObjSolid *obj);
void showtitle_light_2(Task *task, ObjSolid *obj);
void showtitle_blink_version(void);

#endif  // SHOWTITLE_SHOWTITLE_H
