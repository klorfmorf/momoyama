#ifndef DOUCHU_PL_MAIN_H
#define DOUCHU_PL_MAIN_H

#include "common.h"
#include "task.h"

void pl_main_field_main(void);
void pl_main_field_init(void);
void pl_main_field_run(void);
void pl_main_field_end(void);
void pl_main_root_idle(Task *task, ObjSolid *obj);
void pl_main_starter_init(Task *parent, ObjSolid *obj);
void pl_main_to_setup(Task *task, ObjSolid *obj);
void pl_main_setup(Task *task, ObjSolid *obj);
void pl_main_idle(Task *task, ObjSolid *obj);
void pl_main_starter_main(Task *task, ObjSolid *obj);
void pl_main_before(Task *task, ObjSolid *obj);
void pl_main_to_after(Task *task, ObjSolid *obj);
void pl_main_after(Task *task, ObjSolid *obj);
void pl_main_check_hang(Task *task);

#endif  // DOUCHU_PL_MAIN_H
