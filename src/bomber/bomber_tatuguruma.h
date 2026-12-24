#ifndef BOMBER_BOMBER_TATUGURUMA_H
#define BOMBER_BOMBER_TATUGURUMA_H

#include "common.h"
#include "task.h"

void bomber_tatuguruma_init(Task *task, ObjSolid *obj);
void bomber_tatuguruma_main(Task *task, ObjSolid *obj);
void bomber_tatuguruma_wait(Task *task, ObjSolid *obj);
void bomber_tatuguruma_coast(Task *task, ObjSolid *obj);
void bomber_tatuguruma_recharge(Task *task, ObjSolid *obj);
void bomber_tatuguruma_brake(Task *task, ObjSolid *obj);
void bomber_tatuguruma_charge(Task *task, ObjSolid *obj);
void bomber_tatuguruma_aim(Task *task, ObjSolid *obj);
void bomber_tatuguruma_shoot(Task *task, ObjSolid *obj);
void bomber_tatuguruma_start(Task *task, unsigned char away);
void bomber_tatuguruma_stop(Task *task, unsigned char flag);
void bomber_tatuguruma_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_TATUGURUMA_H
