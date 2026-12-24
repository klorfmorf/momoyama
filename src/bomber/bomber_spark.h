#ifndef BOMBER_BOMBER_SPARK_H
#define BOMBER_BOMBER_SPARK_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

void bomber_spark_init(Task *task, ObjSolid *obj);
void bomber_spark_main(Task *task, ObjSolid *obj);
void bomber_spark_stay(Task *task, ObjSolid *obj);
void bomber_spark_put_fixed(Task *task, ObjSolid *obj);
void bomber_spark_follow(Task *task, ObjSolid *obj);
void bomber_spark_put_follow(Task *task, ObjSolid *obj);
Task *bomber_spark_create(Task *task, unsigned char step, float size, unsigned char period,
                          unsigned char alpha, float x, float y, float z, float offset_x,
                          float offset_y, float offset_z);
Task *bomber_spark_attach(Task *task, Task *puffs, unsigned char step);
int bomber_spark_add(Task *puffs, float size, unsigned char period, unsigned char alpha, float x,
                     float y, float z, float offset_x, float offset_y, float offset_z);
Task *bomber_spark_hold(Task *task, Task *puffs, unsigned char step);
void bomber_spark_release(Task *task);

#endif  // BOMBER_BOMBER_SPARK_H
