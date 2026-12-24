#ifndef ENEMY_OCS_RECORD_H
#define ENEMY_OCS_RECORD_H

#include "common.h"
#include "task.h"

typedef enum OcsBtnMode { OCS_BTN_RECORD = 0, OCS_BTN_PLAY = 1, OCS_BTN_OFF = 2 } OcsBtnMode;

void Eocs_record_button(Task *task);
unsigned short button_act_save(Task *task);
unsigned short ocs_record_btn_play(Task *task);
int ocs_record_btn_act(Task *task);
int button_player_act_sub(Task *task);
int ocs_record_btn_controller(Task *task);
int ocs_record_play_init(Task *task);
void Eocs_record_pos(Task *task, ObjSolid *obj);
void ocs_record_pos(Task *task, ObjSolid *obj);
void ocs_record_play_fly(Task *task, ObjSolid *obj);
void ocs_record_play_fly_init(Task *task, ObjSolid *obj);
void ocs_record_play_walk(Task *task, ObjSolid *obj);
void ocs_record_play_walk_init(Task *task, ObjSolid *obj);
void ocs_record_play_steered(Task *task, ObjSolid *obj);
void ocs_record_play_steered_init(Task *task, ObjSolid *obj);
void ocs_record_play_pl_main(Task *task, ObjSolid *obj);
void ocs_record_play_player(Task *task, ObjSolid *obj);
void ocs_record_print(void);
void ocs_set(Task *task, int recording);
void ocs_set_no_pos(Task *task, int recording);
void *ocs_record_get_data(void *offset, unsigned int id);

extern int g_ocs_record_btn_mode;

#endif  // ENEMY_OCS_RECORD_H
