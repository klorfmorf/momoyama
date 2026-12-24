/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/water.h"
#include "task.h"
#include "sys/obj.h"
#include "sys/ripple.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/vram.h"

ColHit water_find_surface(float x, float y, float z)
{
    ColHit *probe;
    Task *task;
    Obj *head;
    float dist;
    float best;
    ColHit ray;
    unsigned short depth;
    ColHit probe_ray;
    int pad;

    probe = &probe_ray;
    probe->result = ray.result = 0;

    if (g_sys->stage_group >= STAGE_GROUP_BOMBER) {
        return ray;
    }
    if (g_ene_mgr.water_root == NULL) {
        return ray;
    }

    ray.x = x;
    ray.y = y;
    ray.z = z;
    ray.move_x = 0.0f;
    ray.move_y = -1.0f;
    ray.move_z = 0.0f;
    *probe = ray;

    task = g_ene_mgr.water_root;
    best = dist = 0.0f;
    depth = task->level;

    task = task->next;
    while (task != NULL && depth < task->level) {
        unsigned int flags;

        head = task->obj_head;
        if (head != NULL) {
            flags = task->Eflags_08;
            if ((flags & ENE_ATTR_WATER) && head->kind == OBJ_KIND_SOLID) {
                if (!(flags & ENE_ATTR_WATER_RIPPLE)) {
                    dist = vram_cast_task(probe, task, 0, 2000.0f);
                } else {
                    ripple_check_height(probe, task);

                    if (probe->result == COL_HIT) {
                        probe->obj = task;
                        probe->solid = (ObjSolid *)task->obj_head;
                        dist = probe->ans_y;
                    }
                }

                if (probe->result == COL_HIT && best < dist) {
                    best = dist;
                    ray = *probe;
                }
            }
        }

        task = task->next;
    }

    ray.dist_sq = best;
    return ray;
}
