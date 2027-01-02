#ifndef DOUCHU_STAGE_MAIN_H
#define DOUCHU_STAGE_MAIN_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"
#include "sys/obj.h"

typedef struct StageModel {
    /* 0x00 */ unsigned int id;
    /* 0x04 */ Gfx *list;
    /* 0x08 */ unsigned int stage_wave;
    /* 0x0C */ unsigned int tex_wave;
    /* 0x10 */ unsigned int area_tex_wave;
} StageModel;  // size = 0x14

typedef struct StageExtraModel {
    /* 0x00 */ unsigned int id;
    /* 0x04 */ Gfx *list;
} StageExtraModel;  // size = 0x8

void stage_main_init_step_1(Task *task, Obj *obj);
void stage_main_init_step_2(Task *task, Obj *obj);
void stage_main_init_step_3(Task *task, Obj *obj);
void stage_main_start_stage(Task *task, Obj *obj);
void stage_main_wait_start(Task *task, Obj *obj);
void stage_main_walk_in(Task *task, Obj *obj);
void stage_main_run(Task *task, Obj *obj);
void stage_main_change_start(Task *task, Obj *obj);
void stage_main_change_fade(Task *task, Obj *obj);
void stage_main_change_clear(Task *task, Obj *obj);
void stage_main_change_stage(Task *task, Obj *obj);
void KIRIKAE4(Task *task, Obj *obj);
void stage_main_change_load(Task *task, Obj *obj);
void stage_main_change_wait(Task *task, Obj *obj);
void stage_main_change_end(Task *task, Obj *obj);
void stage_main_exit_to_start_next(Task *task, Obj *obj);
void stage_main_model_init(Task *task, ObjSolid *obj);
void stage_main_model_idle(Task *task, Obj *obj);
void stage_main_backdrop_init(Task *task, Obj *obj);
void stage_main_backdrop_main(Task *task, ObjGbg *image);
void stage_main_backdrop_scroll(ObjGbg *image, unsigned short width, unsigned short height);
void stage_main_find_wave_base(void);
int stage_main_load_waves(unsigned char poll);
void stage_main_set_vram(void);
void stage_main_clear_flags(void);
void stage_main_clear_tasks(void);
void stage_main_clear_subtasks(void);
void stage_main_set_stage(void);
void stage_main_set_table(void);
void stage_main_place_cam(void);
void stage_main_create_menu_root(void);
void stage_main_create_menu_tasks(void);
void stage_main_place_pl(void);
void DOUCHU_CAMERA_INIT(unsigned char mode);
void stage_main_set_model(Task *task, ObjSolid *obj);
void stage_main_clear_cam_areas(void);
void stage_main_run_obj_tasks(void);
void stage_main_update_cam_area(void);
void stage_main_fade_out_sounds(void);
void stage_main_play_bgm(unsigned short bgm, unsigned short prev_bgm);
void stage_main_set_bgm(void);
unsigned short stage_main_get_bgm(unsigned short last);
unsigned short stage_main_get_next_bgm(void);
void stage_main_clear_frames(void);

extern unsigned short *g_stage_main_backdrops[6];
extern AnimeCamera g_stage_main_cam;
extern AnimeLight g_stage_main_light;

#endif  // DOUCHU_STAGE_MAIN_H
