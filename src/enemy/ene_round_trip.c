/*
 * Author: Osamu Maruyama (possible)
 */

#include "enemy/ene_round_trip.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"

void ene_round_trip_init(Task *task, unsigned short angle_x, unsigned short angle_y, short dist,
                         unsigned char period)
{
    ObjSolid *model;
    float x;
    float y;
    float z;
    float length;

    PRINTF(("rx %d, ry %d  v %d  timer_m %d", angle_x, angle_y, dist, period));
    length = dist;
    x = 0.0f;
    y = 0.0f;
    z = length / 50.0;
    solid_atari_rotate(angle_x, angle_y, 0, &x, &y, &z);
    model = (ObjSolid *)task->obj_head;

    task->Eou_x = x * 10.0;
    task->Eou_y = y * 10.0;
    task->Eou_z = z * 10.0;
    task->Eou_tm = (period << 4) | 0xF;
    task->Etarget_x = model->tx;
    task->Etarget_y = model->ty;
    task->Etarget_z = model->tz;
}

void ene_round_trip_move(Task *task)
{
    unsigned short time = task->Eou_tm & g_ene_mgr.frame;
    unsigned short half = task->Eou_tm >> 1;
    int outward = time <= half;
    ObjSolid *model;
    float phase;

    model = (ObjSolid *)task->obj_head;

    if (outward) {
        phase = time;
        task->Evx = ((float)(task->Etarget_x - task->Eou_x * phase / 10.0) - model->tx) / 2;
        task->Evy = ((float)(task->Etarget_y - task->Eou_y * phase / 10.0) - model->ty) / 2;
        task->Evz = ((float)(task->Etarget_z - task->Eou_z * phase / 10.0) - model->tz) / 2;
    } else {
        phase = task->Eou_tm - time;
        task->Evx = ((float)(task->Etarget_x - task->Eou_x * phase / 10.0) - model->tx) / 2;
        task->Evy = ((float)(task->Etarget_y - task->Eou_y * phase / 10.0) - model->ty) / 2;
        task->Evz = ((float)(task->Etarget_z - task->Eou_z * phase / 10.0) - model->tz) / 2;
    }

    PRINTF(("R timerm %x Eou_tm %x\n", half, task->Eou_tm));
    PRINTF(("R tm2 %x\n", time));
    PRINTF(("Eou_x %d Eou_y %d Eou_z %d tm2 %x\n", task->Eou_x, task->Eou_y, task->Eou_z, time));
}
