#ifndef SYS_OBJ_SORT_H
#define SYS_OBJ_SORT_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"
#include "sys/obj.h"

void obj_sort_insertion(Obj **objects, unsigned short *keys, int count);
void obj_sort_quick(Obj **objects, unsigned short *keys, int count);
int obj_sort_make_keys(ObjLayer *layer, unsigned short *keys);
void obj_sort_layer(ObjLayer *layer);
void obj_sort_collect_objs(ObjLayer *layer);
void obj_sort_clear_layers(ObjLayer *layers);
void obj_sort_zero_layers(void *dst);
void obj_sort_disable(void);
void obj_sort_cull_solids(void);
void obj_sort_cull_solid(ObjSolid *solid, AnimeCamera *camera);
unsigned char obj_sort_test_view_cone(ObjSolid *solid, AnimeCamera *camera, float dir_x,
                                      float dir_y, float dir_z, float scale, float radius);

#endif  // SYS_OBJ_SORT_H
