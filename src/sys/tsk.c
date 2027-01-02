/*
 * Author: Makoto Yamaguchi
 */

#include "sys/tsk.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/wave_uty.h"

Task g_tsk_pool[TASK_MAX];

// clang-format off

// <<<<< data >>>>>
void *g_tsk_net_solid = NULL;

unsigned short g_tsk_default_status[2] = {
    TASK_STATUS_GAME_UPDATE | TASK_STATUS_GAME_DRAW, 0,
};

TaskList g_tsk_list = {
    g_tsk_pool, &g_tsk_pool[TASK_MAX - 1], g_tsk_pool, 0, NULL,
};

TaskList g_tsk_list_init = {
    g_tsk_pool, &g_tsk_pool[TASK_MAX - 1], g_tsk_pool, 0, NULL,
};

// <<<<< bss >>>>>
Task           g_tsk_pool[TASK_MAX];
unsigned short g_tsk_net_solid_count;
unsigned short g_tsk_net_solid_max;
Task          *g_tsk;

// clang-format on

void tsk_set_solid(ObjSolid *solid, unsigned int model, Gfx *glist, float sx, float sy, float sz,
                   float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                   unsigned short rz, unsigned short file0, unsigned short file1,
                   unsigned short file2)
{
    solid->init_glist = glist;
    solid->AModel = model;
    solid->sx = sx;
    solid->sy = sy;
    solid->sz = sz;
    solid->tx = tx;
    solid->ty = ty;
    solid->tz = tz;
    solid->rx = rx;
    solid->ry = ry;
    solid->rz = rz;
    solid->SegWave[0].file_id = file0;
    solid->SegWave[1].file_id = file1;
    solid->SegWave[2].file_id = file2;
    solid->SegWave[3].file_id = 0;
    solid->SegWave[4].file_id = 0;
    solid->SegWave[5].file_id = 0;
    wave_uty_set_solid_segments(solid);
}

void tsk_print_pal(void)
{
    Task *task = g_tsk_list.head;

    PRINTF(("\n -- Class pal --\n"));

    if (task != NULL) {
        do {
            PRINTF(("D = %4x\n", task));
            PRINTF(("palette = %x, pal_tbl = %x\n", 0, 0));
            task = task->next;
        } while (task != NULL);
    }
}

void dispatcher(void)
{
    Task *skip = NULL;
    unsigned short i;

    PRINTF(("dispatcher start:cfb pagge=[%x]\n", g_sys->cur_frame_buf));
    g_tsk = g_tsk_list.head;

    do {
        if (skip != NULL) {
            if (skip->level < g_tsk->level) {
                continue;
            }

            skip = NULL;
        }

        if ((g_tsk->status & g_sys_real.task_disabled_status) & TASK_STATUS_UPDATE_MASK) {
            skip = g_tsk;
            continue;
        }

        if (g_tsk->level == 5) {
            PRINTF(("PLAYER\n"));
        }

        i = g_tsk->level;
        while (i-- > 0) {
            PRINTF((" "));
        }

        if (g_tsk->level == 6) {
        }

        PRINTF(("LEVEL[%4x] TSK[%8x] EXEC[%8x,%8x,%8x]", g_tsk->level, g_tsk, g_tsk->exec[0],
                g_tsk->exec[1], g_tsk->exec[2]));
        PRINTF(("AMODEL[%8x] WAVE_NO[%4x]", ((ObjSolid *)g_tsk->obj_head)->AModel,
                g_tsk->file.file_id));
        wave_uty_map_task_file(g_tsk);

        if (g_tsk->exec[0] != NULL && !((unsigned int)g_tsk->exec[0] & TASK_EXEC_OFF)) {
            (*g_tsk->exec[0])(g_tsk, g_tsk->obj_head);
        }

        if (g_tsk->exec[1] != NULL && !((unsigned int)g_tsk->exec[1] & TASK_EXEC_OFF)) {
            (*g_tsk->exec[1])(g_tsk, g_tsk->obj_head);
        }

        if (g_tsk->exec[2] != NULL && !((unsigned int)g_tsk->exec[2] & TASK_EXEC_OFF)) {
            (*g_tsk->exec[2])(g_tsk, g_tsk->obj_head);
        }

        PRINTF(("\n"));
    } while ((g_tsk = g_tsk->next) != NULL);

    PRINTF(("dispatcher end\n"));
}

void tsk_init(TaskFunc exec)
{
    unsigned short i;

    g_tsk_list = g_tsk_list_init;
    g_tsk = g_tsk_list.head;
    g_tsk_default_status[0] = TASK_STATUS_GAME_UPDATE | TASK_STATUS_GAME_DRAW;

    tsk_clear(&g_tsk_pool[0]);
    g_tsk_list.free = tsk_clear(&g_tsk_pool[1]);
    g_tsk_list.count = 0;

    for (i = 1; i < TASK_MAX - 1; i++) {
        g_tsk_pool[i].next = tsk_clear(&g_tsk_pool[i + 1]);
    }

    g_tsk_pool[0].level = 0;
    g_tsk_pool[0].next = NULL;
    g_tsk_pool[0].prev = &g_tsk_pool[0];
    g_tsk_pool[0].exec[0] = NULL;
    g_tsk_pool[0].exec[2] = NULL;
    g_tsk_pool[0].status = 0;
    g_tsk_pool[0].obj_head = NULL;
    g_tsk_pool[0].obj_tail = NULL;

    g_tsk_pool[TASK_MAX - 1].level = 0;
    g_tsk_pool[TASK_MAX - 1].next = NULL;

    g_tsk_pool[0].hit_ref = 0;
    g_tsk_pool[0].width = 0;
    g_tsk_pool[0].height = 0;
    g_tsk_pool[0].offset_y = 0;
    g_tsk_pool[0].offset_z = 0;
    g_tsk_pool[0].hit_idx = 0;
    g_tsk_pool[0].hit = 0;
    g_tsk_pool[0].hit_by = 0;
    g_tsk_pool[0].hit_flags = 0;
    g_tsk_pool[0].hit_kind = HIT_KIND_NONE;
    g_tsk_pool[0].atk_radius = 0;
    g_tsk_pool[0].atk_offset_y = 0;
    g_tsk_pool[0].atk_offset_z = 0;
    g_tsk_pool[0].contact = 0;
    g_tsk_pool[0].anim_se = 0;
    g_tsk_pool[0].exec[1] = exec;

    g_tsk_net_solid = NULL;
    g_tsk_net_solid_max = g_tsk_net_solid_count = 0;
}

Task *tsk_clear(Task *task)
{
    int i;

    task->timer = 0;
    task->status = task->timer;
    task->prev = NULL;
    task->next = NULL;
    task->prev_exec = NULL;
    task->exec[2] = NULL;
    task->exec[1] = NULL;
    task->exec[0] = NULL;
    task->obj_head = NULL;
    task->obj_tail = NULL;
    task->level = 0;
    task->file.file_id = 0;
    task->file.data = 0;
    task->hit_ref = 0;
    task->width = 0;
    task->height = 0;
    task->offset_y = 0;
    task->offset_z = 0;
    task->hit_idx = 0;
    task->hit = 0;
    task->hit_by = 0;
    task->hit_flags = 0;
    task->hit_kind = HIT_KIND_NONE;
    task->atk_radius = 0;
    task->atk_offset_y = 0;
    task->atk_offset_z = 0;
    task->contact = 0;
    task->anim_se = 0;

    i = 0;

    do {
        task->work.words[i].u = 0;
        i++;
    } while (i < 37);

    return task;
}

Task *tsk_create_net_solid(Task *prev, TaskFunc exec, unsigned char count)
{
    Task *task = tsk_create_from(prev, exec, 0);

    if (task == NULL) {
        return NULL;
    }

    if (task != NULL) {
        if (obj_alloc_front(task, OBJ_KIND_SOLID, count) == NULL) {
            tsk_kill(task);
            return NULL;
        }
    }

    g_tsk_net_solid = task;
    return task;
}

// clang-format off
Task *tsk_create(TaskFunc exec, unsigned short code_file) { return tsk_create_from(g_tsk, exec, code_file); }

// clang-format on

Task *tsk_create_from(Task *prev, TaskFunc exec, unsigned short code_file)
{
    Task *next;
    Task *after;

    if (g_tsk_list.free != NULL) {
        g_tsk_list.count++;
        next = prev->next;

        if (prev->next != NULL) {
            after = prev->next;
        } else {
            after = g_tsk_list.head;
        }

        prev->next = g_tsk_list.free;
        g_tsk_list.free = g_tsk_list.free->next;

        tsk_clear(prev->next);
        prev->next->next = next;
        prev->next->prev = prev;
        after->prev = prev->next;

        prev->next->level = prev->level + 1;
        prev->next->exec[1] = exec;

        prev->next->file.file_id = code_file;
        prev->next->file.data = wave_uty_get_addr(code_file);
        prev->next->status = g_tsk_default_status[0];

        return prev->next;
    }

    return NULL;
}

Task *tsk_create_2d(TaskFunc exec, unsigned short code_file)
{
    return tsk_create_obj_from(g_tsk, exec, OBJ_KIND_2D, code_file);
}

Task *tsk_create_solid(TaskFunc exec, unsigned short code_file)
{
    return tsk_create_obj_from(g_tsk, exec, OBJ_KIND_SOLID, code_file);
}

Task *tsk_create_obj_from(Task *prev, TaskFunc exec, short kind, unsigned short code_file)
{
    Task *task = tsk_create_from(prev, exec, code_file);

    if (task == NULL) {
        return NULL;
    }

    if (task != NULL) {
        if (obj_alloc_front(task, kind, 1) == NULL) {
            tsk_kill(task);
            return NULL;
        }
    }

    return task;
}

Task *tsk_move_last(Task *task)
{
    Task *next;
    Task *last;
    Task *old_prev;
    Task *first = NULL;
    Task *before;

    if (task == NULL) {
        return NULL;
    }

    next = task->next;
    if (next != NULL && next->level >= task->level) {
        do {
            if (first == NULL && task->level == next->level) {
                first = next;
                before = next->prev;
            }

            last = next;
            next = next->next;
        } while (next != NULL && next->level >= task->level);

        if (first != NULL) {
            old_prev = task->prev;
            last->next = task;
            task->prev = last;
            before->next = next;

            if (next != NULL) {
                next->prev = before;
            }

            if (old_prev == task) {
                g_tsk_list.head = first;
                first->prev = first;
            } else {
                old_prev->next = first;
                first->prev = old_prev;
            }
        }
    }

    return task;
}

Task *tsk_create_last(TaskFunc exec, unsigned short code_file)
{
    return tsk_move_last(tsk_create(exec, code_file));
}

Task *tsk_create_last_from(Task *prev, TaskFunc exec, unsigned short code_file)
{
    return tsk_move_last(tsk_create_from(prev, exec, code_file));
}

Task *tsk_create_2d_last(TaskFunc exec, unsigned short code_file)
{
    return tsk_move_last(tsk_create_2d(exec, code_file));
}

Task *tsk_create_solid_last(TaskFunc exec, unsigned short code_file)
{
    return tsk_move_last(tsk_create_solid(exec, code_file));
}

Task *tsk_create_obj_last_from(Task *prev, TaskFunc exec, short kind, unsigned short code_file)
{
    return tsk_move_last(tsk_create_obj_from(prev, exec, kind, code_file));
}

void tsk_kill_self_and_children(void)
{
    tsk_kill_with_children(g_tsk);
}

void tsk_kill_with_children(Task *task)
{
    tsk_kill_children(task);
    tsk_kill(task);
}

void tsk_kill_own_children(void)
{
    tsk_kill_children(g_tsk);
}

void tsk_kill_children(Task *task)
{
    Task *cur;
    Task *first;
    Task *next;
    Task *after;
    unsigned short level;

    if (task->next == NULL) {
        return;
    }

    next = task->next;
    first = next;
    level = task->level;
    cur = task;

    if (level < first->level) {
        do {
            g_tsk_list.count--;
            cur = cur->next;
            tsk_reset(cur);
            cur->exec[0] = NULL;
            cur->exec[1] = tsk_nop;
            cur->exec[2] = NULL;
            cur->prev = NULL;

            next = cur->next;
            if (next != NULL) {
                after = cur->next;
            } else {
                after = g_tsk_list.head;
            }
        } while (level < after->level);

        after->prev = task;
        task->next = cur->next;
        cur->next = g_tsk_list.free;
        g_tsk_list.free = first;
    }
}

void tsk_kill_self(void)
{
    tsk_kill(g_tsk);
}

void tsk_kill(Task *task)
{
    tsk_remove(task);
}

void tsk_hide_and_kill_self(void)
{
    obj_alloc_hide_all(g_tsk);
    tsk_kill(g_tsk);
}

void tsk_hide_self_and_kill(Task *task)
{
    obj_alloc_hide_all(g_tsk);
    tsk_remove(task);
}

void tsk_remove(Task *task)
{
    Task *after;

    if (task->next != NULL) {
        after = task->next;
    } else {
        after = g_tsk_list.head;
    }

    if (task->level >= after->level) {
        tsk_reset(task);
        task->exec[0] = NULL;
        task->exec[1] = tsk_nop;
        task->exec[2] = NULL;

        after->prev = task->prev;
        task->prev->next = task->next;
        task->next = g_tsk_list.free;
        g_tsk_list.free = task;
        g_tsk_list.count--;

        if (task == g_tsk) {
            g_tsk = task->prev;
        }

        task->prev = NULL;
    } else {
        task->exec[1] = tsk_remove_main;
    }
}

void tsk_remove_main(Task *task, Obj *obj)
{
    tsk_remove(task);
}

void tsk_reset(Task *task)
{
    short i;

    obj_alloc_free_all(task);
    task->status = TASK_STATUS_GAME_UPDATE;

    for (i = 0; i < 37; i++) {
        task->work.words[i].u = 0;
    }
}

void tsk_chg_before(TaskFunc exec)
{
    g_tsk->exec[0] = exec;
}

void tsk_chg_before_for(Task *task, TaskFunc exec)
{
    task->exec[0] = exec;
}

void tsk_chg(TaskFunc exec)
{
    g_tsk->exec[1] = exec;
}

void tsk_chg_for(Task *task, TaskFunc exec)
{
    task->exec[1] = exec;
}

void tsk_chg_after(TaskFunc exec)
{
    g_tsk->exec[2] = exec;
}

void tsk_chg_after_for(Task *task, TaskFunc exec)
{
    task->exec[2] = exec;
}

void tsk_call(TaskFunc exec)
{
    g_tsk->prev_exec = g_tsk->exec[1];
    g_tsk->exec[1] = exec;
    g_tsk->exec[1](g_tsk, g_tsk->obj_head);
    g_tsk->exec[1] = g_tsk->prev_exec;
}

void tsk_call_for(Task *task, TaskFunc exec)
{
    task->prev_exec = task->exec[1];
    task->exec[1] = exec;
    exec(task, task->obj_head);
    task->exec[1] = task->prev_exec;
}

void tsk_chg_run(TaskFunc exec)
{
    tsk_chg_run_for(g_tsk, exec);
}

void tsk_chg_run_for(Task *task, TaskFunc exec)
{
    task->exec[1] = exec;
    exec(task, g_tsk->obj_head);
}

void tsk_chg_back_run(void)
{
    g_tsk->exec[1] = g_tsk->prev_exec;
    g_tsk->exec[1](g_tsk, g_tsk->obj_head);
}

void tsk_chg_back(void)
{
    g_tsk->exec[1] = g_tsk->prev_exec;
}

void tsk_chg_back_for(Task *task)
{
    task->exec[1] = task->prev_exec;
}

void tsk_set_prev(TaskFunc exec)
{
    g_tsk->prev_exec = exec;
}

void tsk_set_prev_for(Task *task, TaskFunc exec)
{
    task->prev_exec = exec;
}

void tsk_chg_wait(TaskFunc exec, short timer)
{
    tsk_chg_wait_for(g_tsk, exec, timer);
}

void tsk_chg_wait_for(Task *task, TaskFunc exec, short timer)
{
    task->timer = timer;
    tsk_set_prev_for(task, exec);
    tsk_chg_for(task, tsk_wait_timer);
}

void tsk_wait_timer(Task *task, Obj *obj)
{
    task->timer--;

    if (task->timer <= 0) {
        tsk_chg_back();
    }
}

void tsk_stop_self(void)
{
    tsk_stop(g_tsk);
}

void tsk_stop(Task *task)
{
    tsk_chg_for(task, tsk_nop);
}

void tsk_nop(Task *task, Obj *obj) {}

Task *tsk_create_model_file_last(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                                 float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                                 float sx, float sy, float sz, unsigned short file0,
                                 unsigned short file1, unsigned short code_file)
{
    return tsk_create_model_file_last_from(g_tsk, exec, model, glist, tx, ty, tz, rx, ry, rz, sx,
                                           sy, sz, file0, file1, code_file);
}

Task *tsk_create_model_file_last_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                      float tx, float ty, float tz, unsigned short rx,
                                      unsigned short ry, unsigned short rz, float sx, float sy,
                                      float sz, unsigned short file0, unsigned short file1,
                                      unsigned short code_file)
{
    Task *task = tsk_create_obj_last_from(prev, exec, OBJ_KIND_SOLID, code_file);

    tsk_set_model(task, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz, file0, file1);
    return task;
}

Task *tsk_create_model_file(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                            float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                            float sx, float sy, float sz, unsigned short file0,
                            unsigned short file1, unsigned short code_file)
{
    return tsk_create_model_file_from(g_tsk, exec, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz,
                                      file0, file1, code_file);
}

Task *tsk_create_model_file_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                 float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                                 unsigned short rz, float sx, float sy, float sz,
                                 unsigned short file0, unsigned short file1,
                                 unsigned short code_file)
{
    Task *task = tsk_create_obj_from(prev, exec, OBJ_KIND_SOLID, code_file);

    tsk_set_model(task, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz, file0, file1);
    return task;
}

Task *tsk_create_model(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                       unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                       float sz, unsigned short file0, unsigned short file1)
{
    return tsk_create_model_from(g_tsk, exec, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz,
                                 file0, file1);
}

Task *tsk_create_model_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist, float tx,
                            float ty, float tz, unsigned short rx, unsigned short ry,
                            unsigned short rz, float sx, float sy, float sz, unsigned short file0,
                            unsigned short file1)
{
    Task *task = tsk_create_obj_from(prev, exec, OBJ_KIND_SOLID, file0);

    tsk_set_model(task, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz, file0, file1);
    return task;
}

Task *tsk_create_model_last(TaskFunc exec, unsigned int model, Gfx *glist, float tx, float ty,
                            float tz, unsigned short rx, unsigned short ry, unsigned short rz,
                            float sx, float sy, float sz, unsigned short file0,
                            unsigned short file1)
{
    return tsk_create_model_last_from(g_tsk, exec, model, glist, tx, ty, tz, rx, ry, rz, sx, sy, sz,
                                      file0, file1);
}

Task *tsk_create_model_last_from(Task *prev, TaskFunc exec, unsigned int model, Gfx *glist,
                                 float tx, float ty, float tz, unsigned short rx, unsigned short ry,
                                 unsigned short rz, float sx, float sy, float sz,
                                 unsigned short file0, unsigned short file1)
{
    return tsk_move_last(tsk_create_model_from(prev, exec, model, glist, tx, ty, tz, rx, ry, rz, sx,
                                               sy, sz, file0, file1));
}

Task *tsk_set_model(Task *task, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                    unsigned short rx, unsigned short ry, unsigned short rz, float sx, float sy,
                    float sz, unsigned short file0, unsigned short file1)
{
    ObjSolid *solid;

    if (task != NULL) {
        solid = (ObjSolid *)task->obj_tail;

        if (solid != NULL) {
            solid->AModel = model;
            solid->init_glist = glist;
            solid->tx = tx;
            solid->ty = ty;
            solid->tz = tz;
            solid->rx = rx;
            solid->ry = ry;
            solid->rz = rz;
            solid->sx = sx;
            solid->sy = sy;
            solid->sz = sz;
            solid->SegWave[0].file_id = file0;
            solid->SegWave[1].file_id = file1;
            solid->SegWave[2].file_id = g_sys->common_file_id;
            solid->SegWave[3].file_id = 0;
            solid->SegWave[4].file_id = 0;
            solid->SegWave[5].file_id = 0;

            wave_uty_set_solid_segments(solid);
            solid->hidden = 0;
            solid->cull = 0;
            solid->sibling = NULL;
            solid->child = NULL;
            solid->ani_fg = 0;
            solid->ani_tm = 0;
            solid->time = 0.0f;
            solid->cull_size[0] = 0.0f;
            solid->cull_size[1] = 0.0f;
            solid->blend = 0.0f;
        }
    }

    return task;
}

Task *tsk_set_model_files(Task *task, unsigned int model, Gfx *glist, float tx, float ty, float tz,
                          unsigned short rx, unsigned short ry, unsigned short rz, float sx,
                          float sy, float sz, unsigned short file0, unsigned short file2,
                          unsigned short file1)
{
    ObjSolid *solid;

    if (task != NULL) {
        solid = (ObjSolid *)task->obj_tail;

        if (solid != NULL) {
            solid->AModel = model;
            solid->init_glist = glist;
            solid->tx = tx;
            solid->ty = ty;
            solid->tz = tz;
            solid->rx = rx;
            solid->ry = ry;
            solid->rz = rz;
            solid->sx = sx;
            solid->sy = sy;
            solid->sz = sz;
            solid->SegWave[0].file_id = file0;
            solid->SegWave[1].file_id = file1;
            solid->SegWave[2].file_id = file2;
            solid->SegWave[3].file_id = 0;
            solid->SegWave[4].file_id = 0;
            solid->SegWave[5].file_id = 0;

            wave_uty_set_solid_segments(solid);
            solid->hidden = 0;
            solid->cull = 0;
            solid->sibling = NULL;
            solid->child = NULL;
            solid->ani_fg = 0;
            solid->ani_tm = 0;
            solid->time = 0.0f;
            solid->cull_size[0] = 0.0f;
            solid->cull_size[1] = 0.0f;
            solid->blend = 0.0f;
        }
    }

    return task;
}
