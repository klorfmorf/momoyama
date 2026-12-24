#ifndef ENEMY_OCS_OBJ_H
#define ENEMY_OCS_OBJ_H

#include "common.h"
#include "task.h"

int ocs_obj_turn_and_walk(Task *task);
int ocs_obj_steer(Task *task);
int ocs_obj_steered_btns(Task *task, unsigned short held, unsigned short pressed);
int ocs_obj_btns(Task *task, unsigned short held, unsigned short pressed);
void ocs_obj_set(Task *task, int recording);
int ocs_obj_run(Task *task);
void ocs_obj_set_steered(Task *task, int recording);
int ocs_obj_run_steered(Task *task);

#endif  // ENEMY_OCS_OBJ_H
