#ifndef BOMBER_BOMBER_KIJIGURUMA_H
#define BOMBER_BOMBER_KIJIGURUMA_H

#include "common.h"
#include "task.h"

void bomber_kijiguruma_init(Task *task, ObjSolid *obj);
void bomber_kijiguruma_main(Task *task, ObjSolid *obj);
void bomber_kijiguruma_wait(Task *task, ObjSolid *obj);
void bomber_kijiguruma_coast(Task *task, ObjSolid *obj);
void bomber_kijiguruma_recharge(Task *task, ObjSolid *obj);
void bomber_kijiguruma_brake(Task *task, ObjSolid *obj);
void bomber_kijiguruma_charge(Task *task, ObjSolid *obj);
void bomber_kijiguruma_start(Task *task, unsigned char away);
void bomber_kijiguruma_stop(Task *task, unsigned char flag);
void bomber_kijiguruma_defeat(Task *task, ObjSolid *obj);

#endif  // BOMBER_BOMBER_KIJIGURUMA_H
