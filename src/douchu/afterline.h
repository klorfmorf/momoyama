#ifndef DOUCHU_AFTERLINE_H
#define DOUCHU_AFTERLINE_H

#include "common.h"
#include "task.h"

#define VTX_AT(vtx, i)    ((Vtx *)((unsigned char *)(vtx) + (i) * sizeof(Vtx)))

#define PAafterline_angle work.PA.buf[6].hu[0]
#define PAafterline_count work.PA.buf[7].b[2]
#define PAafterline_model work.PA.buf[8].u

void afterline_init(Task *player, unsigned char kind);
void afterline_main(Task *task, ObjSolid *obj);
int afterline_build(Task *task, ObjSolid *solid, Vtx *vtx, unsigned char pairs, ObjSolid *pose,
                    unsigned char first_joint, unsigned char second_joint);

#endif  // DOUCHU_AFTERLINE_H
