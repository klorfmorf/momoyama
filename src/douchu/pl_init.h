#ifndef DOUCHU_PL_INIT_H
#define DOUCHU_PL_INIT_H

#include "common.h"
#include "task.h"

typedef enum Character { CHR_GOE = 0, CHR_EBI = 1, CHR_SAS = 2, CHR_YAE = 3 } Character;

#define g_pl_1            g_pl[0]
#define g_pl_2            g_pl[1]
#define g_pl_1_sld        g_pl_sld[0]
#define g_pl_2_sld        g_pl_sld[1]
#define g_pl_follow_obj   g_pl_init_follow_objs[0]
#define g_pl_follow_obj_2 g_pl_init_follow_objs[1]
#define g_pl_shadow_obj   g_pl_init_shadow_objs[0]
#define g_pl_shadow_obj_2 g_pl_init_shadow_objs[1]
#define g_atk_holder      g_pl_init_atk_holders[0]
#define g_atk_holder_2    g_pl_init_atk_holders[1]

void pl_init_rebind_files(void);
void pl_init_load_file_list(void);
void pl_init_clear_globals(void);
void pl_init_reset_to_entry(void);
void pl_init_respawn(Task *task);
void pl_init_set_body_height(Task *task);
void pl_tsk_buf_init(Task *task);
void pl_init_setup_task(Task *task);
void pl_init_clear_controls(Task *task);
void pl_init_set_col(Task *task);

extern Task *g_pl_tasks[];
extern Task *g_pl[2];
extern ObjSolid *g_pl_sld[2];
extern ObjSolid *g_pl_init_follow_objs[2];
extern ObjSolid *g_pl_init_shadow_objs[2];
extern Task *g_cam_task;
extern ObjSolid *g_cam_obj;
extern ObjSolid *g_pl_init_head_cam_objs[];
extern ObjSolid *g_pl_init_joy_cam_model;
extern Task *g_pl_init_atk_holders[2];
extern float g_pl_init_hit_vector[];
extern unsigned short g_pl_init_col_heights[4];
extern short g_pl_init_slide_heights[4];
extern unsigned short g_pl_init_height_steps[4];

#endif  // DOUCHU_PL_INIT_H
