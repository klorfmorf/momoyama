/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/ride.h"
#include "task.h"
#include "sys/obj.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/vram.h"

void ride_cast(ColHit *ray, unsigned char nearest, float length)
{
    ColHit *probe;
    Task *task;
    unsigned short depth;
    float best;
    float dist;
    ColHit probe_ray;

    probe = &probe_ray;
    ray->result = 0;

    if (g_sys->stage_group >= STAGE_GROUP_BOMBER || g_ene_mgr.col_root == NULL) {
        return;
    }

    *probe = *ray;

    if (!nearest) {
        best = 0.0f;
    } else {
        best = 2000.0f;
    }

    task = g_ene_mgr.col_root;
    depth = task->level;

    task = task->next;
    while (task != NULL && depth < task->level) {
        if (task->obj_head != NULL && (task->Eflags_04 & ENE_FLAG_RIDEABLE)
            && task->obj_head->kind == OBJ_KIND_SOLID) {
            dist = vram_cast_task(probe, task, nearest, length);

            if (probe->result == COL_HIT) {
                if (!nearest) {
                    if (best < dist) {
                        best = dist;
                        *ray = *probe;
                    }
                } else if (dist < best) {
                    best = dist;
                    *ray = *probe;
                }
            }
        }

        task = task->next;
    }

    if (g_ene_mgr.ride_root == NULL) {
        return;
    }

    task = g_ene_mgr.ride_root;
    depth = task->level;

    task = task->next;
    while (task != NULL && depth < task->level) {
        if (task->obj_head != NULL && (task->Eflags_04 & ENE_FLAG_RIDEABLE)
            && task->obj_head->kind == OBJ_KIND_SOLID) {
            dist = vram_cast_task(probe, task, nearest, length);

            if (probe->result == COL_HIT) {
                if (!nearest) {
                    if (best < dist) {
                        best = dist;
                        *ray = *probe;
                    }
                } else if (dist < best) {
                    best = dist;
                    *ray = *probe;
                }
            }
        }

        task = task->next;
    }

    ray->dist_sq = best;
}

unsigned short ride_is_inside(float x, float y, float z)
{
    Task *task;
    unsigned short depth;

    if (g_sys->stage_group >= STAGE_GROUP_BOMBER) {
        return 0;
    }
    if (g_ene_mgr.col_root == NULL) {
        return 0;
    }

    task = g_ene_mgr.col_root;
    depth = task->level;

    task = task->next;
    while (task != NULL && depth < task->level) {
        if (task->obj_head != NULL && (task->Eflags_04 & ENE_FLAG_RIDEABLE)
            && task->obj_head->kind == OBJ_KIND_SOLID) {
            if (vram_is_inside_task(x, y, z, task) == COL_HIT) {
                return COL_HIT;
            }
        }

        task = task->next;
    }

    if (g_ene_mgr.ride_root == NULL) {
        return 0;
    }

    task = g_ene_mgr.ride_root;
    depth = task->level;

    task = task->next;
    while (task != NULL && depth < task->level) {
        if (task->obj_head != NULL && (task->Eflags_04 & ENE_FLAG_RIDEABLE)
            && task->obj_head->kind == OBJ_KIND_SOLID) {
            if (vram_is_inside_task(x, y, z, task) == COL_HIT) {
                return COL_HIT;
            }
        }

        task = task->next;
    }

    return 0;
}
