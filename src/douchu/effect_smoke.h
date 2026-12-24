#ifndef DOUCHU_EFFECT_SMOKE_H
#define DOUCHU_EFFECT_SMOKE_H

#include "common.h"
#include "task.h"

#define PAsmoke_step   work.PA.buf[0].fl
#define PAsmoke_life   work.PA.buf[1].fl
#define PAsmoke_growth work.PA.buf[2].fl
#define PAsmoke_frames work.PA.buf[3].p
#define PAsmoke_idx    work.PA.buf[4].b[0]
#define PAsmoke_timer  work.PA.buf[4].h[1]

#define PArun_side     work.PA.buf[0].i
#define PArun_frames   work.PA.buf[1].i

Task *effect_smoke_puff_make(Task *parent, unsigned char common_model, float x, float y, float z,
                             float scale, float growth, int life, float life_div);
void effect_smoke_puff_main(Task *task, ObjSolid *obj);
void effect_smoke_run_init(Task *parent, unsigned char kind);
void effect_smoke_run_main(Task *task, ObjSolid *obj);
void effect_smoke_skid_init(Task *parent, unsigned char kind);
void effect_smoke_skid_main(Task *task, ObjSolid *obj);
void effect_smoke_slide_init(Task *parent, unsigned char kind);
void effect_smoke_slide_main(Task *task, ObjSolid *obj);
void effect_smoke_land_soft_init(Task *parent, unsigned char kind);
void effect_smoke_land_soft_main(Task *task, ObjSolid *obj);
void effect_smoke_land_hard_init(Task *parent, unsigned char kind);
void effect_smoke_land_hard_main(Task *task, ObjSolid *obj);
void effect_smoke_puff_move(Task *task, ObjSolid *obj);
void effect_smoke_puff_set_vel(Task *task, float x, float y, float z);
int effect_smoke_count_subtasks(Task *task);

#endif  // DOUCHU_EFFECT_SMOKE_H
