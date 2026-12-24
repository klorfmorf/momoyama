#ifndef BOMBER_BOMBER_CAM_H
#define BOMBER_BOMBER_CAM_H

#include "common.h"
#include "task.h"

void bomber_cam_init(Task *task, ObjSolid *obj);
void bomber_cam_start(Task *task, ObjSolid *obj);
void bomber_cam_main(Task *task, ObjSolid *obj);
void bomber_cam_clip_water(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_CAM_H
