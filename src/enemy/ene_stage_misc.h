#ifndef ENEMY_ENE_STAGE_MISC_H
#define ENEMY_ENE_STAGE_MISC_H

#include "common.h"
#include "task.h"
#include "sys/obj.h"

#define STAGE_CHANGE_RANGE(arg)    ((arg).sb2 & 0xF0)
#define STAGE_CHANGE_TRIGGER(arg)  ((arg).sb2 & 0xF)
#define STAGE_CHANGE_YAW_STEP(arg) ((arg).sb3)

#define Emap_kind                  work.E.buf[0].hu0
#define Emap_dimming               work.E.buf[2].i
#define Emap_step                  work.E.buf[3].u
#define Emap_marker                work.E.buf[4].sprite
#define Emap_16_color              work.E.buf[5].i
#define Emap_frame                 work.E.buf[6].sprite

void ene_stage_misc_change_point_init(Task *task, ObjSolid *obj);
void ene_stage_misc_change_point_wait(Task *task, ObjSolid *obj);
void ene_stage_misc_change_point_go(Task *task);
void ene_stage_misc_change_done(Task *task, ObjSolid *obj);
int ene_stage_misc_in_doorway(ObjSolid *from, ObjSolid *model, unsigned char range);
void ene_stage_misc_change_touch_init(Task *task, ObjSolid *obj);
void ene_stage_misc_change_touch_wait(Task *task, ObjSolid *obj);
void ene_stage_misc_nop(void);
int ene_stage_misc_in_box(ObjSolid *model, ObjSolid *center, unsigned char size);
void ene_stage_misc_set_defaults(Task *task, ObjSolid *obj);
void ene_stage_misc_add_cam_area(Task *task, ObjSolid *obj);
void ene_stage_misc_minimap_main(Task *task, ObjSprite *sprite);
void ene_stage_misc_minimap_sprite_init(ObjSprite *sprite, unsigned short scale_x,
                                        unsigned short scale_y);
void ene_stage_misc_minimap_update_marker(Task *task, ObjSprite *marker);

#endif  // ENEMY_ENE_STAGE_MISC_H
