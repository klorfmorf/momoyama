#ifndef ENEMY_TLB_RIPPLE_SAMPLE_H
#define ENEMY_TLB_RIPPLE_SAMPLE_H

#include "common.h"
#include "task.h"

#define Euni_grid   work.E.buf[0].p
#define Euni_unk_04 work.E.buf[1].i
#define Euni_unk_08 work.E.buf[2].i

void ripple_sample_init(Task *task, ObjSolid *obj);
void Eripple_sample2_init(Task *task, ObjSolid *obj);
void ripple_sample_probe_pl(Task *task);
void ripple_sample_probe_init(Task *task, ObjSolid *obj);
void ripple_sample_wave_main(Task *task);
void ripple_sample_wave_init(Task *task, ObjSolid *obj);
void ripple_sample_raise_probe(Task *task);
void ripple_sample_hilite_init(Task *task, ObjSolid *obj);
void ripple_sample_sway_main(Task *task);
void ripple_sample_sway_init(Task *task, ObjSolid *obj);
void ripple_sample_plain_init(Task *task, ObjSolid *obj);
void ripple_sample_init_step(Task *task, ObjSolid *obj);
void ripple_sample_small_init(Task *task, ObjSolid *obj);
void ripple_sample_uni_ride(Task *task, ObjSolid *obj);
void ripple_sample_uni_init(Task *task, ObjSolid *obj);
unsigned short *ripple_sample_get_texture(void);

#endif  // ENEMY_TLB_RIPPLE_SAMPLE_H
