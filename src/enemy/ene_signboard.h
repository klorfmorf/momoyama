#ifndef ENEMY_ENE_SIGNBOARD_H
#define ENEMY_ENE_SIGNBOARD_H

#include "common.h"
#include "task.h"

void ene_signboard_sc_fovy_set(void);
void ene_signboard_init(Task *task, ObjSolid *obj);
void ene_signboard_wait(Task *task, ObjSolid *obj);
void ene_signboard_two_legs_init(Task *task, ObjSolid *obj);
void ene_signboard_stone_pillar_init(Task *task, ObjSolid *obj);
void ene_signboard_nop(Task *task, ObjSolid *obj);
void ene_signboard_nop_2(void);
int sc_pak_save(void);
void ene_signboard_shop_init(Task *task, ObjSolid *obj);
void ene_signboard_nop_3(Task *task, ObjSolid *obj);
void ene_signboard_nop_4(Task *task, ObjSolid *obj);
void ene_signboard_menu_press_b(void);
void ene_signboard_nop_5(Task *task, ObjSolid *obj);
void ene_signboard_menu_wait(Task *task, ObjSolid *obj);
void ene_signboard_nop_6(Task *task, ObjSolid *obj);
void ene_signboard_nop_7(Task *task, ObjSolid *obj);
void ene_signboard_nop_8(Task *task, ObjSolid *obj);

#endif  // ENEMY_ENE_SIGNBOARD_H
