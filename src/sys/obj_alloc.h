#ifndef SYS_OBJ_ALLOC_H
#define SYS_OBJ_ALLOC_H

#include "common.h"
#include "task.h"

void obj_alloc_init(void);
void obj_alloc_init_sprites(void);
void obj_alloc_init_solids(void);
void obj_alloc_init_mojis(void);
void obj_alloc_init_gbgs(void);
void obj_alloc_nop(void);
Obj *obj_alloc_pop_free(short kind);
void *obj_alloc_front(Task *task, short kind, unsigned char count);
void *obj_alloc_back(Task *task, short kind, unsigned char count);
Obj *obj_alloc_push_free(Obj *obj);
Obj *obj_alloc_free_front(Task *task, unsigned char count);
Obj *obj_alloc_free_from(Task *task, Obj *node, unsigned char count);
int obj_alloc_free_all(Task *task);
Obj *obj_alloc_hide_all(Task *task);
void obj_alloc_reset(Obj *obj);
int obj_alloc_move_child_front(ObjSolid *solid, ObjSolid *node);
int obj_alloc_move_sibling_front(ObjSolid *solid, ObjSolid *node);
ObjSolid *Net_sld_req(ObjSolid *solid);
int obj_alloc_free_below(ObjSolid *obj);
void obj_alloc_free_solid(ObjSolid *solid);
int obj_alloc_free_child(ObjSolid *solid);
int obj_alloc_free_sibling(ObjSolid *solid);
void obj_alloc_free_net_solid(ObjSolid *solid);

#endif  // SYS_OBJ_ALLOC_H
