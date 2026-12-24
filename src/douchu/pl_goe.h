#ifndef DOUCHU_PL_GOE_H
#define DOUCHU_PL_GOE_H

#include "common.h"
#include "task.h"

void pl_goe_chain_pipe_start(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_reel_out(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_end(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_pull_in(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_stand_up(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_start_prone(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_reel_out_prone(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_end_prone(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_pull_in_prone(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_stand_up_prone(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_start_air(Task *task, ObjSolid *obj);
void pl_goe_chain_pipe_reel_out_air(Task *task, ObjSolid *obj);
int pl_goe_chain_pipe_aim(Task *task, unsigned char state);
void pl_goe_chain_pipe_hold(Task *task, unsigned char state_a, unsigned char state_b);
void pl_goe_wait_anim_or_btn(Task *task, unsigned short pose, unsigned char state);
void pl_goe_chain_pipe_pull(Task *task, unsigned char state);
int pl_goe_is_wall_ahead(ObjSolid *solid);
void pl_goe_land_step(Task *task, unsigned char state);
void pl_goe_throw_koban(Task *task, ObjSolid *obj);
void pl_goe_throw_koban_prone(Task *task, ObjSolid *obj);
void pl_goe_throw_koban_air(Task *task, ObjSolid *obj);
void pl_goe_throw_flame_koban(Task *task, ObjSolid *obj);
void pl_goe_throw_flame_koban_prone(Task *task, ObjSolid *obj);
void pl_goe_throw_flame_koban_air(Task *task, ObjSolid *obj);
void pl_goe_atk_at_frame(Task *task, unsigned char kind, unsigned char state, float time);
void pl_goe_atk_then_fall(Task *task, unsigned char kind, float time);
void pl_goe_sudden_impact_start(Task *task, ObjSolid *obj);
void pl_goe_sudden_impact_end(Task *task, ObjSolid *obj);
void pl_goe_end_anim_to_idle(Task *task);

#endif  // DOUCHU_PL_GOE_H
