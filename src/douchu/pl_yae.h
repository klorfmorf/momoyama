#ifndef DOUCHU_PL_YAE_H
#define DOUCHU_PL_YAE_H

#include "common.h"
#include "task.h"

void pl_yae_flute(Task *task, ObjSolid *obj);
void pl_yae_flute_end(Task *task, ObjSolid *obj);
void pl_yae_level_2_sword_shield_start(Task *task, Obj *obj);
void pl_yae_level_2_sword_shield_hold(Task *task, Obj *obj);
void pl_yae_level_2_sword_shield_end(Task *task, Obj *obj);
void pl_yae_level_3_sword_shield_start(Task *task, Obj *obj);
void pl_yae_level_3_sword_shield_hold(Task *task, Obj *obj);
void pl_yae_level_3_sword_shield_end(Task *task, Obj *obj);
void pl_yae_sword_shield_raise(Task *task, unsigned char act, unsigned char kind);
void pl_yae_sword_shield_hold(Task *task, unsigned char act);
void pl_yae_sword_shield_lower(Task *task);
void pl_yae_bazooka(Task *task, Obj *obj);
void pl_yae_bazooka_air(Task *task, Obj *obj);
void pl_yae_bazooka_prone(Task *task, Obj *obj);
void pl_yae_bazooka_spread(Task *task, Obj *obj);
void pl_yae_bazooka_spread_air(Task *task, Obj *obj);
void pl_yae_bazooka_spread_prone(Task *task, Obj *obj);
void pl_yae_bazooka_fire(Task *task, unsigned char act, float frame, unsigned char kind);
void pl_yae_mermaid_change_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_change_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_change_revert_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_change_revert_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_idle(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_swim(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk_start(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk_glide(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk_end(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk_repeat_1(Task *task, ObjSolid *obj);
void pl_yae_mermaid_atk_repeat_2(Task *task, ObjSolid *obj);
void pl_yae_mermaid_hurt(Task *task, ObjSolid *obj);
void pl_yae_mermaid_faint(Task *task, Obj *obj);
void pl_yae_mermaid_enter(Task *task);
void pl_yae_mermaid_clear(Task *task);
void pl_yae_mermaid_stop(Task *task);
int pl_yae_mermaid_speed_at_most(Task *task, float value);
void pl_yae_mermaid_dash_atk_on(Task *task);
void pl_yae_mermaid_dash_atk_off(Task *task);
void pl_yae_nop(void);
void pl_yae_mermaid_anim_speed(Task *task, float scale);
void pl_yae_anim_end_to_idle(Task *task);

#endif  // DOUCHU_PL_YAE_H
