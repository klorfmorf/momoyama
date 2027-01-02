/*
 * Author: Takayuki Inoue
 */

#include "bomber/bomber_hit.h"
#include "bomber/bomber.h"
#include "sys/math.h"
#include "sys/solid_atari.h"

// clang-format off

// <<<<< data >>>>>
unsigned char (*g_bomber_hit_tests[])(Task *, Task *) = {
    bomber_hit_pt_pt,
    bomber_hit_pt_seg,
    bomber_hit_pt_box,
    bomber_hit_seg_pt,
    bomber_hit_seg_seg,
    bomber_hit_seg_box,
    bomber_hit_box_pt,
    bomber_hit_box_seg,
    bomber_hit_box_box,
};

BomberHitFunc g_bomber_hit_sweeps[] = {
    (BomberHitFunc) bomber_hit_sweep_pt_pt,
    (BomberHitFunc) bomber_hit_sweep_pt_seg,
    bomber_hit_sweep_pt_box,
    (BomberHitFunc) bomber_hit_sweep_seg_pt,
    (BomberHitFunc) bomber_hit_sweep_seg_seg,
    bomber_hit_sweep_seg_box,
    bomber_hit_sweep_box_pt,
    bomber_hit_sweep_box_seg,
    bomber_hit_sweep_box_box,
};
// clang-format on

void bomber_hit_main(Task *task, ObjSolid *obj)
{
    BomberGame *game = BOMBER_WORK(task)->game;
    Task *target;
    unsigned char shapes;

    if (game->flags & BOMBER_GAME_PL_HITS) {
        target = game->pl;
        target = BOMBER_PL_WORK(target)->legs;
        shapes = BOMBER_WORK(target)->hit.shape;
        bomber_hit_ene(game, target, game->enes, game->ene_count, shapes);
        bomber_hit_ene(game, target, game->props, game->prop_count, shapes);
        bomber_hit_bigs(game, target, game->bigs, game->big_count, shapes);
        bomber_hit_ene(game, target, game->ball_list, game->ball_count, shapes);
    } else {
        bomber_hit_shots(game, game->enes, game->ene_count);
        bomber_hit_shots(game, game->props, game->prop_count);
        bomber_hit_shots(game, game->bigs, game->big_count);
        bomber_hit_shots(game, game->ball_list, game->ball_count);
    }
}

void bomber_hit_ene(BomberGame *game, Task *target, Task **list, unsigned char count,
                    unsigned char shapes)
{
    Task *actor;
    Task *shot;
    ObjSolid *model_a;
    ObjSolid *model_b;
    float scale_a;
    unsigned char shape;
    unsigned char pair;
    unsigned char hit;
    signed char flags;
    unsigned char shot_count = game->shot_count;
    unsigned char i;
    BomberSweepFunc test;
    float ax[4];
    float ay[4];
    float az[4];
    float bx[4];
    float by[4];
    float bz[4];
    float a_size[3];
    float size[3];
    float offset[3];
    float scale[3];
    unsigned short rot[3];
    unsigned char row = shapes * 3;

    while (count != 0) {
        count--;
        actor = list[count];
        flags = BOMBER_WORK(actor)->hit.flags;
        shape = BOMBER_WORK(actor)->hit.shape;
        hit = 0;

        if (flags & BOMBER_HIT_BY_PL) {
            hit = g_bomber_hit_tests[(unsigned char)(row + shape)](target, actor);
        }

        if (flags & BOMBER_HIT_BY_ATK) {
            if ((game->flags & BOMBER_GAME_PIPE_SWING) && !hit) {
                pair = shape;
                model_a = (ObjSolid *)target->obj_head;
                ax[0] = game->pipe_points[0].x;
                ay[0] = game->pipe_points[0].y;
                az[0] = game->pipe_points[0].z;
                scale_a = model_a->sx * 10.0;
                a_size[0] = scale_a * 30.0;
                BOMBER_SHAPE_PLACE(actor, model_b, bx[0], by[0], bz[0], scale, rot, offset);

                if (pair / 2U) {
                    size[0] = BOMBER_WORK(actor)->hit.size[0] * scale[0];
                    size[1] = BOMBER_WORK(actor)->hit.size[1] * scale[1];
                    size[2] = BOMBER_WORK(actor)->hit.size[2] * scale[2];

                    if (size[1] < 0.0f) {
                        size[1] = -size[1];
                    } else {
                        size[1] /= 2;
                        by[0] += size[1];
                    }

                    hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz, a_size,
                                                  size);
                    if (!hit) {
                        ax[0] = game->pipe_points[2].x;
                        ay[0] = game->pipe_points[2].y;
                        az[0] = game->pipe_points[2].z;
                        a_size[0] = scale_a * 15.0;

                        hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz, a_size,
                                                      size);
                        if (!hit) {
                            ax[0] = game->pipe_points[1].x;
                            ay[0] = game->pipe_points[1].y;
                            az[0] = game->pipe_points[1].z;
                            a_size[0] = scale_a * 25.5;
                            hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz,
                                                          a_size, size);
                        }
                    }
                } else {
                    if (shape) {
                        BOMBER_SHAPE_TURN(actor, rot, offset);
                        size[0] = BOMBER_WORK(actor)->hit.size[0] * scale[0];
                        size[1] = BOMBER_WORK(actor)->hit.size[1] * scale[1];
                        size[2] = BOMBER_WORK(actor)->hit.size[2] * scale[2];
                        offset[2] = 0.0f;
                        offset[0] = 0.0f;
                        offset[1] = size[0] * 0.75;

                        if (size[1] < 0.0f) {
                            offset[1] += size[1];
                            size[1] = -size[1];
                        }

                        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1],
                                           &offset[2]);
                        bx[1] = bx[0] + offset[0];
                        by[1] = by[0] + offset[1];
                        bz[1] = bz[0] + offset[2];

                        offset[0] = 0.0f;
                        offset[1] = size[1] - size[0] * 0.75;
                        offset[2] = 0.0f;
                        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1],
                                           &offset[2]);
                        bx[2] = bx[0] + offset[0];
                        by[2] = by[0] + offset[1];
                        bz[2] = bz[0] + offset[2];
                    } else {
                        size[0] = BOMBER_WORK(actor)->hit.size[0];
                        size[0] *= scale[0];
                    }

                    test = (BomberSweepFunc)g_bomber_hit_sweeps[pair];
                    hit = test(target, actor, ax, ay, az, bx, by, bz, a_size[0] + size[0]);
                    if (!hit) {
                        ax[1] = ax[0];
                        ay[1] = ay[0];
                        az[1] = az[0];
                        ax[2] = game->pipe_points[1].x;
                        ay[2] = game->pipe_points[1].y;
                        az[2] = game->pipe_points[1].z;
                        a_size[0] = scale_a * 15.0;
                        test = (BomberSweepFunc)g_bomber_hit_sweeps[(unsigned char)(pair + 3)];
                        hit = test(target, actor, ax, ay, az, bx, by, bz, a_size[0] + size[0]);
                    }
                }
            }

            if (shot_count && !hit) {
                i = shot_count;

                do {
                    i--;
                    shot = game->shot_list[i];
                    if (!(BOMBER_WORK(shot)->hit.flags & BOMBER_HIT_DONE)) {
                        hit = g_bomber_hit_tests[shape](shot, actor);
                    }
                } while (!hit && i != 0);

                if (hit) {
                    BOMBER_WORK(shot)->hit.flags = BOMBER_HIT_DONE;
                }
            }
        }

        BOMBER_WORK(actor)->hit.flags |= (hit != 0) << 7;
    }
}

void bomber_hit_bigs(BomberGame *game, Task *target, Task **list, unsigned char count,
                     unsigned char shapes)
{
    Task *actor;
    Task *shot;
    ObjSolid *model_a;
    ObjSolid *model_b;
    float scale_a;
    unsigned char shape;
    unsigned char pair;
    unsigned char hit;
    unsigned char flags;
    unsigned char shot_count = game->shot_count;
    unsigned char i;
    BomberSweepFunc test;
    float ax[4];
    float ay[4];
    float az[4];
    float bx[4];
    float by[4];
    float bz[4];
    float a_size[3];
    float size[3];
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    while (count != 0) {
        count--;
        actor = list[count];
        flags = BOMBER_WORK(actor)->hit.flags;
        if (flags & BOMBER_HIT_BY_ATK) {
            hit = 0;
            shape = BOMBER_WORK(actor)->hit.shape;

            if (game->flags & BOMBER_GAME_PIPE_SWING) {
                model_a = (ObjSolid *)target->obj_head;
                ax[0] = game->pipe_points[0].x;
                ay[0] = game->pipe_points[0].y;
                az[0] = game->pipe_points[0].z;
                scale_a = model_a->sx * 10.0;
                a_size[0] = scale_a * 30.0;
                BOMBER_SHAPE_PLACE(actor, model_b, bx[0], by[0], bz[0], scale, rot, offset);

                if (shape / 2U) {
                    size[0] = BOMBER_WORK(actor)->hit.size[0] * scale[0];
                    size[1] = BOMBER_WORK(actor)->hit.size[1] * scale[1];
                    size[2] = BOMBER_WORK(actor)->hit.size[2] * scale[2];

                    if (size[1] < 0.0f) {
                        size[1] = -size[1];
                    } else {
                        size[1] /= 2;
                        by[0] += size[1];
                    }

                    hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz, a_size,
                                                  size);
                    if (!hit) {
                        a_size[0] = scale_a * 15.0;
                        hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz, a_size,
                                                      size);
                        if (!hit) {
                            ax[0] = game->pipe_points[1].x;
                            ay[0] = game->pipe_points[1].y;
                            az[0] = game->pipe_points[1].z;
                            a_size[0] = scale_a * 25.5;
                            hit = bomber_hit_sweep_pt_box(target, actor, ax, ay, az, bx, by, bz,
                                                          a_size, size);
                        }
                    }
                } else {
                    pair = shape;

                    if (shape) {
                        BOMBER_SHAPE_TURN(actor, rot, offset);
                        size[0] = BOMBER_WORK(actor)->hit.size[0] * scale[0];
                        size[1] = BOMBER_WORK(actor)->hit.size[1] * scale[1];
                        size[2] = BOMBER_WORK(actor)->hit.size[2] * scale[2];
                        offset[2] = 0.0f;
                        offset[0] = 0.0f;
                        offset[1] = size[0] * 0.75;

                        if (size[1] < 0.0f) {
                            offset[1] += size[1];
                            size[1] = -size[1];
                        }

                        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1],
                                           &offset[2]);
                        bx[1] = bx[0] + offset[0];
                        by[1] = by[0] + offset[1];
                        bz[1] = bz[0] + offset[2];

                        offset[0] = 0.0f;
                        offset[1] = size[1] - size[0] * 0.75;
                        offset[2] = 0.0f;
                        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1],
                                           &offset[2]);
                        bx[2] = bx[0] + offset[0];
                        by[2] = by[0] + offset[1];
                        bz[2] = bz[0] + offset[2];
                    } else {
                        size[0] = BOMBER_WORK(actor)->hit.size[0];
                        size[0] *= scale[0];
                    }

                    test = (BomberSweepFunc)g_bomber_hit_sweeps[pair];
                    hit = test(target, actor, ax, ay, az, bx, by, bz, a_size[0] + size[0]);
                    if (!hit) {
                        ax[1] = ax[0];
                        ay[1] = ay[0];
                        az[1] = az[0];
                        ax[2] = game->pipe_points[1].x;
                        ay[2] = game->pipe_points[1].y;
                        az[2] = game->pipe_points[1].z;
                        a_size[0] = scale_a * 15.0;
                        test = (BomberSweepFunc)g_bomber_hit_sweeps[(unsigned char)(pair + 3)];
                        hit = test(target, actor, ax, ay, az, bx, by, bz, a_size[0] + size[0]);
                    }
                }
            }

            if (shot_count && !hit) {
                i = shot_count;

                do {
                    i--;
                    shot = game->shot_list[i];
                    if (!(BOMBER_WORK(shot)->hit.flags & BOMBER_HIT_DONE)) {
                        hit = g_bomber_hit_tests[shape](shot, actor);
                    }
                } while (!hit && i != 0);

                if (hit) {
                    BOMBER_WORK(shot)->hit.flags = BOMBER_HIT_DONE;
                }
            }

            BOMBER_WORK(actor)->hit.flags |= (hit != 0) << 7;
        }
    }
}

void bomber_hit_shots(BomberGame *game, Task **list, unsigned char count)
{
    unsigned char shot_count = game->shot_count;
    Task *actor;
    Task *shot;
    unsigned char i;
    unsigned char shape;
    unsigned char hit;
    signed char flags;

    if (shot_count == 0) {
        return;
    }

    while (count != 0) {
        count--;
        actor = list[count];
        hit = 0;
        i = shot_count;

        flags = BOMBER_WORK(actor)->hit.flags;
        if (flags & BOMBER_HIT_BY_ATK) {
            shape = BOMBER_WORK(actor)->hit.shape;

            do {
                i--;
                shot = game->shot_list[i];
                if (!(BOMBER_WORK(shot)->hit.flags & BOMBER_HIT_DONE)) {
                    hit = g_bomber_hit_tests[shape](shot, actor);
                }
            } while (!hit && i != 0);

            if (hit) {
                BOMBER_WORK(actor)->hit.flags |= BOMBER_HIT_DONE;
                BOMBER_WORK(shot)->hit.flags = BOMBER_HIT_DONE;
            }
        }
    }
}

void bomber_hit_pl(BomberGame *game, Task *task)
{
    Task *other;
    Task *part = BOMBER_PL_WORK(task)->legs;
    ObjSolid *model;
    Task **list;
    float x = BOMBER_WORK(task)->x;
    float y = BOMBER_WORK(task)->y;
    float z = BOMBER_WORK(task)->z;
    float last_x = BOMBER_WORK(task)->last.x;
    float last_y = BOMBER_WORK(task)->last.y;
    float last_z = BOMBER_WORK(task)->last.z;
    float model_x;
    float model_y;
    float model_z;
    unsigned char count;
    unsigned char shapes;
    signed char flags;
    unsigned char shape;
    unsigned char row;

    float reach;
    float width;
    float cross;
    float height;
    int dist;

    model = (ObjSolid *)part->obj_head;
    model->tx = model_x = x * 0.1;
    model->ty = model_y = y * 0.1;
    model->tz = model_z = z * 0.1;
    count = game->big_count;
    shapes = BOMBER_WORK(part)->hit.shape;
    list = game->bigs;

    while (count != 0) {
        count--;
        other = list[count];
        flags = BOMBER_WORK(other)->hit.flags;
        if (!(flags & BOMBER_HIT_BY_PL)) {
            continue;
        }

        row = shapes * 3;
        shape = BOMBER_WORK(other)->hit.shape;
        if (!g_bomber_hit_tests[(unsigned char)(row + shape)](part, other)) {
            continue;
        }

        reach = BOMBER_WORK(part)->hit.size[2];
        if (reach == 0) {
            reach = BOMBER_WORK(part)->hit.size[0];
        }

        reach += BOMBER_WORK(other)->hit.size[2];
        reach = BOMBER_WORK(other)->z - reach;

        if ((game->flags & BOMBER_GAME_PL_SAFE)
            || (BOMBER_WORK(task)->flags & BOMBER_PL_FLAG_TRIP)) {
            BOMBER_WORK(other)->hit.flags |= BOMBER_HIT_DONE;
        } else if (flags & BOMBER_HIT_WALL) {
            width = BOMBER_WORK(part)->hit.size[0];
            width += BOMBER_WORK(other)->hit.size[0];

            cross = (x - last_x) * (reach - last_z) / (z - last_z) + last_x - BOMBER_WORK(other)->x;
            if (ABS(cross) < width) {
                dist = game->distance;
                dist += game->speed;
                dist -= 3180000;
                dist -= 80000;
                z = reach;

                if (reach < dist / 1000.0f) {
                    BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_BURST;
                    BOMBER_WORK(other)->hit.flags |= BOMBER_HIT_DONE;
                }

                model_z = z * 0.1;
            } else {
                if (last_x < BOMBER_WORK(other)->x) {
                    x = BOMBER_WORK(other)->x - width;
                    model_x = x * 0.1;
                } else {
                    x = BOMBER_WORK(other)->x + width;
                    model_x = x * 0.1;
                }
            }

            model->tx = model_x;
            model->ty = model_y;
            model->tz = model_z;
        } else {
            height = BOMBER_WORK(other)->hit.size[1];
            if (height < 0) {
                height = -height * 2;
            }

            height += BOMBER_WORK(other)->y;

            if (height <= (y - last_y) * (reach - last_z) / (z - last_z) + last_y) {
                BOMBER_WORK(other)->hit.flags |= BOMBER_HIT_DONE;
            } else {
                BOMBER_WORK(task)->flags |= BOMBER_PL_FLAG_TRIP;
                BOMBER_WORK(other)->hit.flags &= ~BOMBER_HIT_BY_PL;
            }
        }
        continue;
    }

    BOMBER_WORK(task)->x = x;
    BOMBER_WORK(task)->y = y;
    BOMBER_WORK(task)->z = z;
}

unsigned char bomber_hit_pt_pt(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax;
    float ay;
    float az;
    float bx;
    float by;
    float bz;
    float range;
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax, ay, az, scale, rot, offset);
    range = BOMBER_WORK(a)->hit.size[0] * scale[0];
    BOMBER_SHAPE_PLACE(b, model_b, bx, by, bz, scale, rot, offset);
    range += BOMBER_WORK(b)->hit.size[0] * scale[0];

    return bomber_hit_sweep_pt_pt(a, b, &ax, &ay, &az, &bx, &by, &bz, range);
}

unsigned char bomber_hit_sweep_pt_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                     float *by, float *bz, float range)
{
    float dx = ax[0] - bx[0];
    float dy = ay[0] - by[0];
    float dz = az[0] - bz[0];

    return sqrtf(dx * dx + dy * dy + dz * dz) < range;
}

unsigned char bomber_hit_pt_seg(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax;
    float ay;
    float az;
    float bx[4];
    float by[4];
    float bz[4];
    float range;
    float offset[3];
    float b_size[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax, ay, az, scale, rot, offset);
    range = BOMBER_WORK(a)->hit.size[0] * scale[0];
    BOMBER_SHAPE_PLACE(b, model_b, bx[0], by[0], bz[0], scale, rot, offset);
    BOMBER_SHAPE_TURN(b, rot, offset);
    b_size[0] = BOMBER_WORK(b)->hit.size[0] * scale[0];
    b_size[1] = BOMBER_WORK(b)->hit.size[1] * scale[1];
    b_size[2] = BOMBER_WORK(b)->hit.size[2] * scale[2];

    offset[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = b_size[0] * 0.75;

    if (b_size[1] < 0.0f) {
        offset[1] += b_size[1];
        b_size[1] = -b_size[1];
    }

    solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    bx[1] = bx[0] + offset[0];
    by[1] = by[0] + offset[1];
    bz[1] = bz[0] + offset[2];
    offset[1] = b_size[1] - b_size[0] * 0.75;

    // clang-format off
    offset[2] = 0.0f; offset[0] = 0.0f; solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    // clang-format on
    bx[2] = bx[0] + offset[0];
    by[2] = by[0] + offset[1];
    bz[2] = bz[0] + offset[2];
    range += b_size[0];

    return bomber_hit_sweep_pt_seg(a, b, &ax, &ay, &az, bx, by, bz, range);
}

unsigned char bomber_hit_sweep_pt_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float range)
{
    float t1;
    float dx;
    float dy;
    float dz;
    float t2;
    float t3;
    float dist_x;
    float dist_y;
    float dist_z;
    float dist;
    int near;

    dx = bx[2] - bx[1];
    dy = by[2] - by[1];
    dz = bz[2] - bz[1];
    t1 = -((dx * (bx[1] - ax[0]) + dy * (by[1] - ay[0]) + dz * (bz[1] - az[0]))
           / (dx * dx + dy * dy + dz * dz));
    bx[3] = dx * t1 + bx[1];
    by[3] = dy * t1 + by[1];
    bz[3] = dz * t1 + bz[1];
    t2 = -((dx * (bx[2] - ax[0]) + dy * (by[2] - ay[0]) + dz * (bz[2] - az[0]))
           / (dx * dx + dy * dy + dz * dz));
    t3 = -((dx * (bx[3] - ax[0]) + dy * (by[3] - ay[0]) + dz * (bz[3] - az[0]))
           / (dx * dx + dy * dy + dz * dz));

    near = 1;

    if (t1 < t2) {
        if (t1 < t3) {
            near++;

            if (t3 < t2) {
                near++;
            }
        }
    } else if (t3 < t1) {
        near++;

        if (t2 < t3) {
            near++;
        }
    }

    dist_x = ax[0] - bx[near];
    dist_y = ay[0] - by[near];
    dist_z = az[0] - bz[near];
    dist = dist_x * dist_x + dist_y * dist_y + dist_z * dist_z;
    return sqrtf(dist) < range;
}

unsigned char bomber_hit_pt_box(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax;
    float ay;
    float az;
    float bx[2];
    float by[2];
    float bz[2];
    float a_size;
    float b_size[3];
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax, ay, az, scale, rot, offset);
    a_size = BOMBER_WORK(a)->hit.size[0] * scale[0];
    BOMBER_SHAPE_PLACE(b, model_b, bx[0], by[0], bz[0], scale, rot, offset);
    b_size[0] = BOMBER_WORK(b)->hit.size[0] * scale[0];
    b_size[1] = BOMBER_WORK(b)->hit.size[1] * scale[1];
    b_size[2] = BOMBER_WORK(b)->hit.size[2] * scale[2];

    if (b_size[1] < 0.0f) {
        b_size[1] = -b_size[1];
    } else {
        b_size[1] /= 2;
        by[0] += b_size[1];
    }

    return bomber_hit_sweep_pt_box(a, b, &ax, &ay, &az, bx, by, bz, &a_size, b_size);
}

unsigned char bomber_hit_sweep_pt_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float *a_size, float *b_size)
{
    int a_x[1];
    int a_y[1];
    int a_z[1];
    int b_x[1];
    int b_y[1];
    int b_z[1];
    int range[1];
    int b_ext[3];
    int sum;
    unsigned char inside;
    float dx;
    float dy;
    float dz;

    a_x[0] = *ax * 1000.0f;
    a_y[0] = *ay * 1000.0f;
    a_z[0] = *az * 1000.0f;
    range[0] = *a_size * 1000.0f;
    b_x[0] = *bx * 1000.0f;
    b_y[0] = *by * 1000.0f;
    b_z[0] = *bz * 1000.0f;
    b_ext[0] = b_size[0] * 1000.0f;
    b_ext[1] = b_size[1] * 1000.0f;

    b_ext[2] = b_size[2] * 1000.0f;
    sum = range[0] + b_ext[2];
    if ((unsigned int)(a_z[0] - b_z[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = range[0] + b_ext[0];
    if ((unsigned int)(a_x[0] - b_x[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = range[0] + b_ext[1];
    if ((unsigned int)(a_y[0] - b_y[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    inside = 1;
    bx[1] = ax[0];
    by[1] = ay[0];
    bz[1] = az[0];

    if ((unsigned int)(a_x[0] - b_x[0] + b_ext[0]) > (unsigned int)(b_ext[0] * 2)) {
        inside = 0;
        bx[1] = bx[0];
        bx[1] += b_size[0] * (((ax[0] > bx[0]) << 1) - 1);
    }

    if ((unsigned int)(a_y[0] - b_y[0] + b_ext[1]) > (unsigned int)(b_ext[1] * 2)) {
        inside = 0;
        by[1] = by[0];
        by[1] += b_size[1] * (((ay[0] > by[0]) << 1) - 1);
    }

    if ((unsigned int)(a_z[0] - b_z[0] + b_ext[2]) > (unsigned int)(b_ext[2] * 2)) {
        inside = 0;
        bz[1] = bz[0];
        bz[1] += b_size[2] * (((az[0] > bz[0]) << 1) - 1);
    }

    if (inside) {
        return 1;
    }

    dx = ax[0] - bx[1];
    dy = ay[0] - by[1];
    dz = az[0] - bz[1];
    return sqrtf(dx * dx + dy * dy + dz * dz) < *a_size;
}

unsigned char bomber_hit_seg_pt(Task *a, Task *b)
{
    return bomber_hit_pt_seg(b, a);
}

unsigned char bomber_hit_sweep_seg_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float range)
{
    return bomber_hit_sweep_pt_seg(a, b, bx, by, bz, ax, ay, az, range);
}

unsigned char bomber_hit_seg_seg(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax[4];
    float ay[4];
    float az[4];
    float bx[4];
    float by[4];
    float bz[4];
    float range;
    float offset[3];
    float size[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax[0], ay[0], az[0], scale, rot, offset);
    BOMBER_SHAPE_TURN(a, rot, offset);
    size[0] = BOMBER_WORK(a)->hit.size[0] * scale[0];
    size[1] = BOMBER_WORK(a)->hit.size[1] * scale[1];
    size[2] = BOMBER_WORK(a)->hit.size[2] * scale[2];

    offset[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = size[0] * 0.75;

    if (size[1] < 0.0f) {
        offset[1] += size[1];
        size[1] = -size[1];
    }

    solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    ax[1] = ax[0] + offset[0];
    ay[1] = ay[0] + offset[1];
    az[1] = az[0] + offset[2];
    offset[1] = size[1] - size[0] * 0.75;

    // clang-format off
    offset[2] = 0.0f; offset[0] = 0.0f; solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    // clang-format on
    ax[2] = ax[0] + offset[0];
    ay[2] = ay[0] + offset[1];
    az[2] = az[0] + offset[2];
    range = size[0];

    BOMBER_SHAPE_PLACE(b, model_b, bx[0], by[0], bz[0], scale, rot, offset);
    BOMBER_SHAPE_TURN(b, rot, offset);
    size[0] = BOMBER_WORK(b)->hit.size[0] * scale[0];
    size[1] = BOMBER_WORK(b)->hit.size[1] * scale[1];
    size[2] = BOMBER_WORK(b)->hit.size[2] * scale[2];

    offset[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = size[0] * 0.75;

    if (size[1] < 0.0f) {
        offset[1] += size[1];
        size[1] = -size[1];
    }

    solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    bx[1] = bx[0] + offset[0];
    by[1] = by[0] + offset[1];
    bz[1] = bz[0] + offset[2];
    offset[1] = size[1] - size[0] * 0.75;

    // clang-format off
    offset[2] = 0.0f; offset[0] = 0.0f; solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
    // clang-format on
    bx[2] = bx[0] + offset[0];
    by[2] = by[0] + offset[1];
    bz[2] = bz[0] + offset[2];
    range += size[0];

    return bomber_hit_sweep_seg_seg(a, b, ax, ay, az, bx, by, bz, range);
}

unsigned char bomber_hit_sweep_seg_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float range)
{
    float dax;
    float day;
    float daz;
    float dbx;
    float dby;
    float dbz;
    float a_t[4];
    float b_t[4];
    float sum_x;
    float sum_y;
    float sum_z;
    int near_a;
    int near_b;
    int i;
    float dist_x;
    float dist_y;
    float dist_z;
    float cosine;

    dax = ax[2] - ax[1];
    day = ay[2] - ay[1];
    daz = az[2] - az[1];
    dbx = bx[2] - bx[1];
    dby = by[2] - by[1];

    dbz = bz[2] - bz[1];
    cosine = (dax * dbx + day * dby + daz * dbz)
           / (sqrtf(dax * dax + day * day + daz * daz) * sqrtf(dbx * dbx + dby * dby + dbz * dbz));
    cosine = ABSF(ABSF(cosine) - 1.0);
    if (cosine < 1e-6) {
        i = 2;

        do {
            a_t[(i - 1) << 1] =
                -((dax * (ax[1] - bx[i]) + day * (ay[1] - by[i]) + daz * (az[1] - bz[i]))
                  / (dax * dax + day * day + daz * daz));
            b_t[(i - 1) << 1] =
                -((dbx * (bx[1] - ax[i]) + dby * (by[1] - ay[i]) + dbz * (bz[1] - az[i]))
                  / (dbx * dbx + dby * dby + dbz * dbz));
            i--;
            ax[3] = dax * a_t[i << 1] + ax[1];
            ay[3] = day * a_t[i << 1] + ay[1];
            az[3] = daz * a_t[i << 1] + az[1];
            bx[3] = dbx * b_t[i << 1] + bx[1];
            by[3] = dby * b_t[i << 1] + by[1];
            bz[3] = dbz * b_t[i << 1] + bz[1];

            near_a = 0;
            sum_x = 0.0f;
            sum_y = 0.0f;
            sum_z = 0.0f;

            if (dax != 0.0f) {
                sum_x = (ax[3] - ax[2]) / dax;
                near_a++;
            }

            if (day != 0.0f) {
                sum_y = (ay[3] - ay[2]) / day;
                near_a++;
            }

            if (daz != 0.0f) {
                sum_z = (az[3] - az[2]) / daz;
                near_a++;
            }

            a_t[(i << 1) + 1] = (sum_x + sum_y + sum_z) / near_a;

            near_b = 0;
            sum_x = 0.0f;
            sum_y = 0.0f;
            sum_z = 0.0f;

            if (dbx != 0.0f) {
                sum_x = (bx[3] - bx[2]) / dbx;
                near_b++;
            }

            if (dby != 0.0f) {
                sum_y = (by[3] - by[2]) / dby;
                near_b++;
            }

            if (dbz != 0.0f) {
                sum_z = (bz[3] - bz[2]) / dbz;
                near_b++;
            }

            b_t[(i << 1) + 1] = (sum_x + sum_y + sum_z) / near_b;
        } while (i != 0);

        near_a = 0;
        near_b = 0;

        if (a_t[0] * a_t[1] <= 0.0) {
            near_a |= 1;
        }
        if (a_t[2] * a_t[3] <= 0.0) {
            near_a |= 1;
        }
        if (b_t[0] * b_t[1] <= 0.0) {
            near_b |= 1;
        }
        if (b_t[2] * b_t[3] <= 0.0) {
            near_b |= 1;
        }

        if (near_a | near_b) {
            near_a = 3;
            near_b = 1;
        } else {
            near_a = (a_t[0] > 0.0) + 1;
            near_b = (b_t[0] > 0.0) + 1;
        }
    } else {
        a_t[1] =
            (((day * dby + daz * dbz) * dbx - (dby * dby + dbz * dbz) * dax) * (ax[1] - bx[1])
             + ((dax * dbx + daz * dbz) * dby - (dbx * dbx + dbz * dbz) * day) * (ay[1] - by[1])
             + ((dax * dbx + day * dby) * dbz - (dbx * dbx + dby * dby) * daz) * (az[1] - bz[1]))
            / (dax * dax * (dby * dby + dbz * dbz) + day * day * (dbx * dbx + dbz * dbz)
               + daz * daz * (dbx * dbx + dby * dby)
               - 2 * (dax * dbx * (day * dby + daz * dbz) + day * dby * daz * dbz));
        b_t[1] = ((dax * dbx + day * dby + daz * dbz) * a_t[1] + dbx * (ax[1] - bx[1])
                  + dby * (ay[1] - by[1]) + dbz * (az[1] - bz[1]))
               / (dbx * dbx + dby * dby + dbz * dbz);
        ax[3] = dax * a_t[1] + ax[1];
        ay[3] = day * a_t[1] + ay[1];
        az[3] = daz * a_t[1] + az[1];
        bx[3] = dbx * b_t[1] + bx[1];
        by[3] = dby * b_t[1] + by[1];
        bz[3] = dbz * b_t[1] + bz[1];

        near_a = 0;
        sum_x = 0.0f;
        sum_y = 0.0f;
        sum_z = 0.0f;

        if (dax != 0.0f) {
            sum_x = (ax[3] - ax[2]) / dax;
            near_a++;
        }

        if (day != 0.0f) {
            sum_y = (ay[3] - ay[2]) / day;
            near_a++;
        }

        if (daz != 0.0f) {
            sum_z = (az[3] - az[2]) / daz;
            near_a++;
        }

        a_t[2] = (sum_x + sum_y + sum_z) / near_a;

        near_b = 0;
        sum_x = 0.0f;
        sum_y = 0.0f;
        sum_z = 0.0f;

        if (dbx != 0.0f) {
            sum_x = (bx[3] - bx[2]) / dbx;
            near_b++;
        }

        if (dby != 0.0f) {
            sum_y = (by[3] - by[2]) / dby;
            near_b++;
        }

        if (dbz != 0.0f) {
            sum_z = (bz[3] - bz[2]) / dbz;
            near_b++;
        }

        b_t[2] = (sum_x + sum_y + sum_z) / near_b;
        near_a = 3;

        if (a_t[1] * a_t[2] > 0.0) {
            near_a--;

            if (a_t[1] <= 0.0) {
                near_a--;
            }
        }

        near_b = 3;

        if (b_t[1] * b_t[2] > 0.0) {
            near_b--;

            if (b_t[1] <= 0.0) {
                near_b--;
            }
        }

        if (near_a + near_b < 6) {
            i = near_b;

            if (near_a < 3) {
                b_t[1] = -((dbx * (bx[1] - ax[near_a]) + dby * (by[1] - ay[near_a])
                            + dbz * (bz[1] - az[near_a]))
                           / (dbx * dbx + dby * dby + dbz * dbz));
                bx[3] = dbx * b_t[1] + bx[1];
                by[3] = dby * b_t[1] + by[1];
                bz[3] = dbz * b_t[1] + bz[1];

                near_b = 0;
                sum_x = 0.0f;
                sum_y = 0.0f;
                sum_z = 0.0f;

                if (dbx != 0.0f) {
                    sum_x = (bx[3] - bx[2]) / dbx;
                    near_b++;
                }

                if (dby != 0.0f) {
                    sum_y = (by[3] - by[2]) / dby;
                    near_b++;
                }

                if (dbz != 0.0f) {
                    sum_z = (bz[3] - bz[2]) / dbz;
                    near_b++;
                }

                b_t[2] = (sum_x + sum_y + sum_z) / near_b;
                near_b = 3;

                if (b_t[1] * b_t[2] > 0.0) {
                    near_b--;

                    if (b_t[1] <= 0.0) {
                        near_b--;
                    }
                }
            }

            if (i < 3) {
                a_t[1] = -((dax * (ax[1] - bx[i]) + day * (ay[1] - by[i]) + daz * (az[1] - bz[i]))
                           / (dax * dax + day * day + daz * daz));
                ax[3] = dax * a_t[1] + ax[1];
                ay[3] = day * a_t[1] + ay[1];
                az[3] = daz * a_t[1] + az[1];

                near_a = 0;
                sum_x = 0.0f;
                sum_y = 0.0f;
                sum_z = 0.0f;

                if (dax != 0.0f) {
                    sum_x = (ax[3] - ax[2]) / dax;
                    near_a++;
                }

                if (day != 0.0f) {
                    sum_y = (ay[3] - ay[2]) / day;
                    near_a++;
                }

                if (daz != 0.0f) {
                    sum_z = (az[3] - az[2]) / daz;
                    near_a++;
                }

                a_t[2] = (sum_x + sum_y + sum_z) / near_a;
                near_a = 3;

                if (a_t[1] * a_t[2] > 0.0) {
                    near_a--;

                    if (a_t[1] <= 0.0) {
                        near_a--;
                    }
                }
            }
        }
    }

    dist_x = ax[near_a] - bx[near_b];
    dist_y = ay[near_a] - by[near_b];
    dist_z = az[near_a] - bz[near_b];
    return sqrtf(dist_x * dist_x + dist_y * dist_y + dist_z * dist_z) < range;
}

unsigned char bomber_hit_seg_box(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax[4];
    float ay[4];
    float az[4];
    float bx[4];
    float by[4];
    float bz[4];
    float a_size[3];
    float b_size[3];
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax[0], ay[0], az[0], scale, rot, offset);
    a_size[0] = BOMBER_WORK(a)->hit.size[0] * scale[0];
    a_size[1] = BOMBER_WORK(a)->hit.size[1] * scale[1];
    a_size[2] = BOMBER_WORK(a)->hit.size[2] * scale[2];

    if (a_size[1] < 0.0f) {
        a_size[1] = -a_size[1];
    } else {
        a_size[1] /= 2;
        ay[0] += a_size[1];
    }

    BOMBER_SHAPE_PLACE(b, model_b, bx[0], by[0], bz[0], scale, rot, offset);
    b_size[0] = BOMBER_WORK(b)->hit.size[0] * scale[0];
    b_size[1] = BOMBER_WORK(b)->hit.size[1] * scale[1];
    b_size[2] = BOMBER_WORK(b)->hit.size[2] * scale[2];

    if (b_size[1] < 0.0f) {
        b_size[1] = -b_size[1];
    } else {
        b_size[1] /= 2;
        by[0] += b_size[1];
    }

    return bomber_hit_sweep_seg_box(a, b, ax, ay, az, bx, by, bz, a_size, b_size);
}

unsigned char bomber_hit_sweep_seg_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size)
{
    ObjSolid *model;
    int a_x[1];
    int a_y[1];
    int a_z[1];
    int b_x[1];
    int b_y[1];
    int b_z[1];
    int a_ext[3];
    int b_ext[3];
    int sum;
    float dx;
    float dz;
    float range;
    unsigned char inside;
    unsigned short wall;
    unsigned int kind;
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    a_x[0] = *ax * 1000.0f;
    a_y[0] = *ay * 1000.0f;
    a_z[0] = *az * 1000.0f;

    a_ext[0] = a_size[0] * 1000.0f;
    a_ext[1] = a_size[1] * 1000.0f;
    a_ext[2] = a_ext[0];

    b_x[0] = *bx * 1000.0f;
    b_y[0] = *by * 1000.0f;
    b_z[0] = *bz * 1000.0f;

    b_ext[0] = b_size[0] * 1000.0f;
    b_ext[1] = b_size[1] * 1000.0f;
    b_ext[2] = b_size[2] * 1000.0f;

    model = (ObjSolid *)a->obj_head;
    if (model->rx != 0 || model->rz != 0) {
        BOMBER_SHAPE_PLACE(a, model, ax[0], ay[0], az[0], scale, rot, offset);
        BOMBER_SHAPE_TURN(a, rot, offset);
        a_size[0] = BOMBER_WORK(a)->hit.size[0] * scale[0];
        a_size[1] = BOMBER_WORK(a)->hit.size[1] * scale[1];
        a_size[2] = BOMBER_WORK(a)->hit.size[2] * scale[2];

        offset[0] = 0.0f;
        offset[1] = a_size[0] * 0.75;
        offset[2] = 0.0f;

        if (a_size[1] < 0.0f) {
            offset[1] += a_size[1];
            a_size[1] = -a_size[1];
        }

        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
        ax[1] = ax[0] + offset[0];
        ay[1] = ay[0] + offset[1];
        az[1] = az[0] + offset[2];

        offset[0] = 0.0f;
        offset[1] = a_size[1] - a_size[0] * 0.75;
        offset[2] = 0.0f;
        solid_atari_rotate(rot[0], rot[1], rot[2], &offset[0], &offset[1], &offset[2]);
        ax[2] = ax[0] + offset[0];
        ay[2] = ay[0] + offset[1];
        az[2] = az[0] + offset[2];
        wall = (unsigned char)BOMBER_WORK(b)->hit.flags;
        kind = (unsigned char)BOMBER_WORK(b)->hit.flags & BOMBER_HIT_AXIS;

        switch (kind) {
            case BOMBER_HIT_AXIS_X:
                bx[1] = bx[0] - b_size[0];
                by[1] = by[0];
                bz[1] = bz[0];
                bx[2] = bx[0] + b_size[0];
                by[2] = by[0];
                bz[2] = bz[0];

                if (wall & BOMBER_HIT_DEPTH) {
                    range = b_size[2];
                } else {
                    range = b_size[1];
                }
                break;

            case BOMBER_HIT_AXIS_Y:
            case BOMBER_HIT_AXIS_Y_SLIDE:
                bx[1] = bx[0];
                by[1] = by[0] - b_size[1];
                bz[1] = bz[0];
                bx[2] = bx[0];
                by[2] = by[0] + b_size[1];
                bz[2] = bz[0];

                if (wall & BOMBER_HIT_DEPTH) {
                    range = b_size[2];
                } else {
                    range = b_size[0];
                }

                // clang-format off
                if (kind & 0xFF) {}
                // clang-format on
                if ((kind & 0xFF) == BOMBER_HIT_AXIS_Y_SLIDE) {
                    if (range != b_size[0]) {
                        a_x[0] = ax[1] * 1000.0f;
                        sum = a_ext[0] + b_ext[0] - b_ext[2];
                        if ((unsigned int)(a_x[0] - b_x[0] + sum) <= (unsigned int)(sum * 2)) {
                            bx[1] = ax[1];
                        } else if (bx[1] < ax[1]) {
                            bx[1] += b_size[0] - b_size[2];
                        } else {
                            bx[1] -= b_size[0] - b_size[2];
                        }

                        bx[2] = bx[1];
                    }

                    if (range != b_size[2]) {
                        a_z[0] = az[1] * 1000.0f;
                        sum = a_ext[0] + b_ext[2] - b_ext[0];
                        if ((unsigned int)(a_z[0] - b_z[0] + sum) <= (unsigned int)(sum * 2)) {
                            bz[1] = az[1];
                        } else if (bz[1] < az[1]) {
                            bz[1] += b_size[2] - b_size[0];
                        } else {
                            bz[1] -= b_size[2] - b_size[0];
                        }

                        bz[2] = bz[1];
                    }
                }

                break;

            case BOMBER_HIT_AXIS_Z:
                bx[1] = bx[0];
                by[1] = by[0];
                bz[1] = bz[0] - b_size[2];
                bx[2] = bx[0];
                by[2] = by[0];
                bz[2] = bz[0] + b_size[2];

                if (wall & BOMBER_HIT_DEPTH) {
                    range = b_size[1];
                } else {
                    range = b_size[0];
                }
                break;
        }

        return bomber_hit_sweep_seg_seg(a, b, ax, ay, az, bx, by, bz, a_size[0] + range);
    }

    sum = a_ext[2] + b_ext[2];
    if ((unsigned int)(a_z[0] - b_z[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = a_ext[0] + b_ext[0];
    if ((unsigned int)(a_x[0] - b_x[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = a_ext[1] + b_ext[1];
    if ((unsigned int)(a_y[0] - b_y[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    inside = 1;
    bx[1] = ax[0];
    bz[1] = az[0];

    if ((unsigned int)(a_x[0] - b_x[0] + b_ext[0]) > (unsigned int)(b_ext[0] * 2)) {
        inside = 0;
        bx[1] = bx[0];
        bx[1] += b_size[0] * (((ax[0] > bx[0]) << 1) - 1);
    }

    if ((unsigned int)(a_z[0] - b_z[0] + b_ext[2]) > (unsigned int)(b_ext[2] * 2)) {
        inside = 0;
        bz[1] = bz[0];
        bz[1] += b_size[2] * (((az[0] > bz[0]) << 1) - 1);
    }

    if (inside) {
        return 1;
    }

    dx = ax[0] - bx[1];
    dz = az[0] - bz[1];
    return sqrtf(dx * dx + dz * dz) < *a_size;
}

unsigned char bomber_hit_box_pt(Task *a, Task *b)
{
    return bomber_hit_pt_box(b, a);
}

unsigned char bomber_hit_sweep_box_pt(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                      float *by, float *bz, float *a_size, float *b_size)
{
    return bomber_hit_sweep_pt_box(a, b, bx, by, bz, ax, ay, az, b_size, a_size);
}

unsigned char bomber_hit_box_seg(Task *a, Task *b)
{
    return bomber_hit_seg_box(b, a);
}

unsigned char bomber_hit_sweep_box_seg(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size)
{
    return bomber_hit_sweep_seg_box(a, b, bx, by, bz, ax, ay, az, b_size, a_size);
}

unsigned char bomber_hit_box_box(Task *a, Task *b)
{
    ObjSolid *model_a;
    ObjSolid *model_b;
    float ax;
    float ay;
    float az;
    int milli_ax;
    int milli_ay;
    int milli_az;
    float bx;
    float by;
    float bz;
    int milli_bx;
    int milli_by;
    int milli_bz;
    float a_size[3];
    int milli_asize[3];
    float b_size[3];
    int milli_bsize[3];
    float offset[3];
    float scale[3];
    unsigned short rot[3];

    BOMBER_SHAPE_PLACE(a, model_a, ax, ay, az, scale, rot, offset);
    a_size[0] = BOMBER_WORK(a)->hit.size[0] * scale[0];
    a_size[1] = BOMBER_WORK(a)->hit.size[1] * scale[1];
    a_size[2] = BOMBER_WORK(a)->hit.size[2] * scale[2];

    if (a_size[1] < 0.0f) {
        a_size[1] = -a_size[1];
    } else {
        a_size[1] /= 2;
        ay += a_size[1];
    }

    BOMBER_SHAPE_PLACE(b, model_b, bx, by, bz, scale, rot, offset);
    b_size[0] = BOMBER_WORK(b)->hit.size[0] * scale[0];
    b_size[1] = BOMBER_WORK(b)->hit.size[1] * scale[1];
    b_size[2] = BOMBER_WORK(b)->hit.size[2] * scale[2];

    if (b_size[1] < 0.0f) {
        b_size[1] = -b_size[1];
    } else {
        b_size[1] /= 2;
        by += b_size[1];
    }

    return bomber_hit_sweep_box_box(a, b, &ax, &ay, &az, &bx, &by, &bz, a_size, b_size);
}

unsigned char bomber_hit_sweep_box_box(Task *a, Task *b, float *ax, float *ay, float *az, float *bx,
                                       float *by, float *bz, float *a_size, float *b_size)
{
    int a_x[1];
    int a_y[1];
    int a_z[1];
    int b_x[1];
    int b_y[1];
    int b_z[1];
    int a_ext[3];
    int b_ext[3];
    int sum;

    a_x[0] = *ax * 1000.0f;
    a_y[0] = *ay * 1000.0f;
    a_z[0] = *az * 1000.0f;

    a_ext[0] = a_size[0] * 1000.0f;
    a_ext[1] = a_size[1] * 1000.0f;
    a_ext[2] = a_size[2] * 1000.0f;

    b_x[0] = *bx * 1000.0f;
    b_y[0] = *by * 1000.0f;
    b_z[0] = *bz * 1000.0f;
    b_ext[0] = b_size[0] * 1000.0f;
    b_ext[1] = b_size[1] * 1000.0f;

    b_ext[2] = b_size[2] * 1000.0f;
    sum = a_ext[2] + b_ext[2];
    if ((unsigned int)(a_z[0] - b_z[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = a_ext[0] + b_ext[0];
    if ((unsigned int)(a_x[0] - b_x[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    sum = a_ext[1] + b_ext[1];
    if ((unsigned int)(a_y[0] - b_y[0] + sum) > (unsigned int)(sum * 2)) {
        return 0;
    }

    return 1;
}

void bomber_hit_set_shape(Task *task, signed char mode, float size_x, float size_y, float size_z,
                          float offset_x, float offset_y, float offset_z, float dir_x, float dir_y,
                          float dir_z)
{
    unsigned char count;

    BOMBER_WORK(task)->hit.flags = mode;
    count = 0;

    if (size_y != 0.0f) {
        count++;

        if (size_z != 0.0f) {
            count++;
        }
    }

    BOMBER_WORK(task)->hit.shape = count;
    BOMBER_WORK(task)->hit.size[0] = size_x;
    BOMBER_WORK(task)->hit.size[1] = size_y;
    BOMBER_WORK(task)->hit.size[2] = size_z;
    BOMBER_WORK(task)->hit.offset[0] = offset_x;
    BOMBER_WORK(task)->hit.offset[1] = offset_y;
    BOMBER_WORK(task)->hit.offset[2] = offset_z;
    BOMBER_WORK(task)->hit.dir[0] = dir_x;
    BOMBER_WORK(task)->hit.dir[1] = dir_y;
    BOMBER_WORK(task)->hit.dir[2] = dir_z;
}
