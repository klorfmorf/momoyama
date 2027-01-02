#ifndef SYS_TSK_H
#define SYS_TSK_H

#include "common.h"
#include "task.h"

#define TASK_MAX 80

typedef struct TaskList {
    /* 0x00 */ Task *head;
    /* 0x04 */ Task *tail;
    /* 0x08 */ Task *free;
    /* 0x0C */ unsigned short count;
    /* 0x10 */ void *unk_10;
} TaskList;  // size = 0x14

void tsk_set_solid(ObjSolid *solid, unsigned int model, Gfx *glist, float sx, float sy, float sz,
                   float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                   unsigned short rz, unsigned short wave0, unsigned short wave1,
                   unsigned short wave2);
void tsk_print_pal(void);
void dispatcher(void);
void tsk_init(TaskFunc exec);
Task *tsk_clear(Task *task);
Task *tsk_create_net_solid(Task *prev, TaskFunc exec, unsigned char count);
Task *tsk_create(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_from(Task *prev, TaskFunc exec, unsigned short code_wave);
Task *tsk_create_2d(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_solid(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_obj_from(Task *prev, TaskFunc exec, short kind, unsigned short code_wave);
Task *tsk_move_last(Task *task);
Task *tsk_create_last(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_last_from(Task *prev, TaskFunc exec, unsigned short code_wave);
Task *tsk_create_2d_last(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_solid_last(TaskFunc exec, unsigned short code_wave);
Task *tsk_create_obj_last_from(Task *prev, TaskFunc exec, short kind, unsigned short code_wave);
void tsk_kill_self_and_children(void);
void tsk_kill_with_children(Task *task);
void tsk_kill_own_children(void);
void tsk_kill_children(Task *task);
void tsk_kill_self(void);
void tsk_kill(Task *task);
void tsk_hide_and_kill_self(void);
void tsk_hide_self_and_kill(Task *task);
void tsk_remove(Task *task);
void tsk_remove_main(Task *task, Obj *obj);
void tsk_reset(Task *task);
void tsk_chg_before(TaskFunc exec);
void tsk_chg_before_for(Task *task, TaskFunc exec);
void tsk_chg(TaskFunc exec);
void tsk_chg_for(Task *task, TaskFunc exec);
void tsk_chg_after(TaskFunc exec);
void tsk_chg_after_for(Task *task, TaskFunc exec);
void tsk_call(TaskFunc exec);
void tsk_call_for(Task *task, TaskFunc exec);
void tsk_chg_run(TaskFunc exec);
void tsk_chg_run_for(Task *task, TaskFunc exec);
void tsk_chg_back_run(void);
void tsk_chg_back(void);
void tsk_chg_back_for(Task *task);
void tsk_set_prev(TaskFunc exec);
void tsk_set_prev_for(Task *task, TaskFunc exec);
void tsk_chg_wait(TaskFunc exec, short timer);
void tsk_chg_wait_for(Task *task, TaskFunc exec, short timer);
void tsk_wait_timer(Task *task, Obj *obj);
void tsk_stop_self(void);
void tsk_stop(Task *task);
void tsk_nop(Task *task, Obj *obj);
Task *tsk_create_model_wave_last(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                                 float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                                 float sx, float sy, float sz, unsigned short wave0,
                                 unsigned short wave1, unsigned short code_wave);
Task *tsk_create_model_wave_last_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                      float tx, float ty, float tz, unsigned short rx,
                                      unsigned short ry, unsigned short rz, float sx, float sy,
                                      float sz, unsigned short wave0, unsigned short wave1,
                                      unsigned short code_wave);
Task *tsk_create_model_wave(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                            float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                            float sx, float sy, float sz, unsigned short wave0,
                            unsigned short wave1, unsigned short code_wave);
Task *tsk_create_model_wave_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                 float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                                 unsigned short rz, float sx, float sy, float sz,
                                 unsigned short wave0, unsigned short wave1,
                                 unsigned short code_wave);
Task *tsk_create_model(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                       unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                       float sz, unsigned short wave0, unsigned short wave1);
Task *tsk_create_model_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx,
                            float ty, float tz, unsigned short rx, unsigned short ry,
                            unsigned short rz, float sx, float sy, float sz, unsigned short wave0,
                            unsigned short wave1);
Task *tsk_create_model_last(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                            float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                            float sx, float sy, float sz, unsigned short wave0,
                            unsigned short wave1);
Task *tsk_create_model_last_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                 float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                                 unsigned short rz, float sx, float sy, float sz,
                                 unsigned short wave0, unsigned short wave1);
Task *tsk_set_model(Task *task, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                    unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                    float sz, unsigned short wave0, unsigned short wave1);
Task *tsk_set_model_waves(Task *task, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                          unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                          float sy, float sz, unsigned short wave0, unsigned short wave2,
                          unsigned short wave1);

extern void *g_tsk_net_solid;
extern unsigned short g_tsk_default_status[2];
extern TaskList g_tsk_list;
extern unsigned short g_tsk_net_solid_count;
extern unsigned short g_tsk_net_solid_max;
extern Task *g_tsk;

#endif  // SYS_TSK_H
