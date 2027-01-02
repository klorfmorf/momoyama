/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/xvram.h"
#include "sys/ride.h"
#include "sys/vram.h"

ColHit xvram_cast_stage(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                        float length)
{
    if (dir_y == 0.0f) {
        return xvram_cast_stage_horizontal(x, y, z, dir_x, dir_y, dir_z, length);
    }
    if (dir_x == 0.0f && dir_z == 0.0f) {
        return xvram_cast_stage_vertical(x, y, z, dir_x, dir_y, dir_z, length);
    }

    return xvram_cast_stage_ray(x, y, z, dir_x, dir_y, dir_z, length);
}

ColHit xvram_cast_stage_vertical(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                 float length)
{
    ColPlane *planes;
    ColNode *obj;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float cx;
    float cy;
    float cz;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float next_y;
    float sum;
    ColHit ray;
    ColHit task_ray;
    float best;

    node = 0;
    ray.result = 0;
    ray.normal.x = 0.0f;
    ray.normal.y = 0.0f;
    ray.normal.z = 0.0f;

    if (g_vram_planes == NULL) {
        return ray;
    }

    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;
    planes = g_vram_planes;
    obj = g_vram_nodes;

    while (1) {
        cx = x;
        cy = y;
        cz = z;
        next = COL_NODE_INDEX(obj[node]);

        while (obj[node + 1].x < cx || cx < obj[node + 2].x || obj[node + 1].z < cz
               || cz < obj[node + 2].z || (dir_y > 0.0f && obj[node + 1].y < cy)
               || (dir_y < 0.0f && cy < obj[node + 2].y) || cy < obj[node + 2].y - length
               || obj[node + 1].y + length < cy) {
            if (next == COL_LIST_END) {
                return ray;
            }

            node = next;
            next = COL_NODE_INDEX(obj[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(obj[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(obj[node]);
            plane = (ColPlane *)((unsigned char *)planes + index * sizeof(ColPlane));
            nx = plane->normal.x;
            ny = plane->normal.y;
            nz = plane->normal.z;
            d = plane->distance;
            flags = plane->type;

            sum = cx * nx + cy * ny + cz * nz;
            dist = sum + d;
            if (flags == 0 || dist > 0.0) {
                denom = ny * dir_y;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - sum) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0;
                        next_y = cy + dir_y;
                        dist = cx * nx + next_y * ny + cz * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                child = COL_NODE_FRONT(obj[node]);
                if (child == 0) {
                    found = COL_HIT;
                    node = tree;

                    if (best_t < length) {
                        float step;
                        float new_y;

                        move = ABS(step = dir_y * best_t);
                        if (move < 0.001 && dir_y != 0.0) {
                            step = (step >= 0.0) ? 0.001f : -0.001f;
                        }

                        new_y = step + cy;
                        cy = new_y;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen Error1 %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray.result = COL_ERROR;
                            return ray;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return ray;
                        }

                        node = next;
                        break;
                    }
                } else {
                    node = child;
                }
            } else {
                child = COL_NODE_BACK(obj[node]);
                if (child == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = 0.0f;
                        dy = cy - y;
                        dz = 0.0f;

                        dist_sq = dy * dy;
                        if (dist_sq < best) {
                            ray.result = COL_HIT;
                            best = dist_sq;
                            ray.dist_sq = best;
                            ray.ans_y = dy;
                            ray.hit_x = dx;
                            ray.hit_z = dz;
                            ray.normal.x = prev_nx;
                            ray.normal.y = prev_ny;
                            ray.normal.z = prev_nz;
                            ray.plane_dist = prev_d;
                            ray.plane_type = kind;
                            ray.group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return ray;
                    }

                    node = next;
                    break;
                } else {
                    node = child;
                }
            }
        }
    }
}

ColHit xvram_cast_stage_horizontal(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                   float length)
{
    ColPlane *planes;
    ColNode *obj;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float cx;
    float cy;
    float cz;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float next_x;
    float next_z;
    ColHit ray;
    ColHit task_ray;
    float best;

    node = 0;
    ray.result = 0;
    ray.normal.x = 0.0f;
    ray.normal.y = 0.0f;
    ray.normal.z = 0.0f;

    if (g_vram_planes == NULL) {
        return ray;
    }

    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;
    planes = g_vram_planes;
    obj = g_vram_nodes;

    for (cx = x, cy = y, cz = z;;) {
        next = COL_NODE_INDEX(obj[node]);

        while ((dir_x > 0.0f && obj[node + 1].x < cx) || (dir_x < 0.0f && cx < obj[node + 2].x)
               || cx < obj[node + 2].x - length || obj[node + 1].x + length < cx
               || cz < obj[node + 2].z - length || obj[node + 1].z + length < cz
               || (dir_z > 0 && obj[node + 1].z < cz) || (dir_z < 0 && cz < obj[node + 2].z)
               || obj[node + 1].y < y || y < obj[node + 2].y) {
            if (next == COL_LIST_END) {
                return ray;
            }

            node = next;
            next = COL_NODE_INDEX(obj[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(obj[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(obj[node]);
            plane = (ColPlane *)((unsigned char *)planes + index * sizeof(ColPlane));
            nx = plane->normal.x;
            ny = plane->normal.y;
            nz = plane->normal.z;
            d = plane->distance;
            flags = plane->type;

            dist = cx * nx + cy * ny + cz * nz + d;
            if (flags == 0 || dist > 0.0) {
                denom = nx * dir_x + nz * dir_z;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - (cx * nx + cy * ny + cz * nz)) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0;
                        next_x = cx + dir_x;
                        next_z = cz + dir_z;
                        dist = next_x * nx + cy * ny + next_z * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                child = COL_NODE_FRONT(obj[node]);
                if (child == 0) {
                    found = COL_HIT;
                    node = tree;

                    if (best_t < length) {
                        float step_x;
                        float step_z;

                        move = ABS(step_x = dir_x * best_t);
                        if (move < 0.001 && dir_x != 0.0) {
                            step_x = (step_x >= 0.0) ? 0.001f : -0.001f;
                        }

                        move = ABS(step_z = dir_z * best_t);
                        if (move < 0.001 && dir_z != 0.0) {
                            step_z = (step_z >= 0.0) ? 0.001f : -0.001f;
                        }

                        cx = step_x + cx;
                        cz = step_z + cz;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen Error2 %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray.result = COL_ERROR;
                            return ray;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return ray;
                        }

                        node = next;
                        cx = x;
                        cy = y;
                        cz = z;
                        break;
                    }
                } else {
                    node = child;
                }
            } else {
                child = COL_NODE_BACK(obj[node]);
                if (child == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = cx - x;
                        dy = 0.0f;

                        dz = cz - z;
                        dist_sq = dx * dx + dz * dz;
                        if (dist_sq < best) {
                            ray.result = COL_HIT;
                            best = dist_sq;
                            ray.dist_sq = best;
                            ray.hit_x = dx;
                            ray.ans_y = dy;
                            ray.hit_z = dz;
                            ray.normal.x = prev_nx;
                            ray.normal.y = prev_ny;
                            ray.normal.z = prev_nz;
                            ray.plane_dist = prev_d;
                            ray.plane_type = kind;
                            ray.group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return ray;
                    }

                    node = next;
                    cx = x;
                    cy = y;
                    cz = z;
                    break;
                } else {
                    node = child;
                }
            }
        }
    }
}

ColHit xvram_cast_stage_ray(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                            float length)
{
    ColPlane *planes;
    ColNode *obj;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float cx;
    float cy;
    float cz;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float sum;
    float step_z;
    ColHit ray;
    ColHit task_ray;
    float best;

    node = 0;
    ray.result = 0;
    ray.normal.x = 0;
    ray.normal.y = 0;
    ray.normal.z = 0;

    if (g_vram_planes == NULL) {
        return ray;
    }

    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;
    planes = g_vram_planes;
    obj = g_vram_nodes;

    while (1) {
        cx = x;
        cy = y;
        cz = z;
        next = COL_NODE_INDEX(obj[node]);

        while ((dir_x > 0 && obj[node + 1].x < cx) || (dir_x < 0 && cx < obj[node + 2].x)
               || cx < obj[node + 2].x - length || obj[node + 1].x + length < cx
               || (dir_z > 0 && obj[node + 1].z < cz) || (dir_z < 0 && cz < obj[node + 2].z)
               || cz < obj[node + 2].z - length || obj[node + 1].z + length < cz
               || (dir_y > 0 && obj[node + 1].y < cy) || (dir_y < 0 && cy < obj[node + 2].y)
               || cy < obj[node + 2].y - length || obj[node + 1].y + length < cy) {
            if (next == COL_LIST_END) {
                return ray;
            }

            node = next;
            next = COL_NODE_INDEX(obj[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(obj[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(obj[node]);
            plane = (ColPlane *)((unsigned char *)planes + index * sizeof(ColPlane));
            nx = plane->normal.x;
            ny = plane->normal.y;
            nz = plane->normal.z;
            d = plane->distance;
            flags = plane->type;

            sum = cx * nx + cy * ny + cz * nz;
            dist = sum + d;
            if (flags == 0 || dist > 0.0) {
                denom = nx * dir_x + ny * dir_y + nz * dir_z;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - sum) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0;
                        dist = (cx + dir_x) * nx + (cy + dir_y) * ny + (cz + dir_z) * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                child = COL_NODE_FRONT(obj[node]);
                if (child == 0) {
                    found = COL_HIT;
                    node = tree;

                    if (best_t < length) {
                        float step_x;
                        float step_y;

                        move = ABS(step_x = dir_x * best_t);
                        if (move < 0.001 && dir_x != 0.0) {
                            step_x = (step_x >= 0.0) ? 0.001f : -0.001f;
                        }

                        move = ABS(step_y = dir_y * best_t);
                        if (move < 0.001 && dir_y != 0.0) {
                            step_y = (step_y >= 0.0) ? 0.001f : -0.001f;
                        }

                        move = ABS(step_z = dir_z * best_t);
                        if (move < 0.001 && dir_z != 0.0) {
                            step_z = (step_z >= 0.0) ? 0.001f : -0.001f;
                        }

                        cx = step_x + cx;
                        cy = step_y + cy;
                        cz = step_z + cz;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen Error 3 %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray.result = COL_ERROR;
                            return ray;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return ray;
                        }

                        node = next;
                        break;
                    }
                } else {
                    node = child;
                }
            } else {
                child = COL_NODE_BACK(obj[node]);
                if (child == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = cx - x;
                        dy = cy - y;

                        dz = cz - z;
                        dist_sq = dx * dx + dy * dy + dz * dz;
                        if (dist_sq < best) {
                            ray.result = COL_HIT;
                            best = dist_sq;
                            ray.dist_sq = best;
                            ray.hit_x = dx;
                            ray.ans_y = dy;
                            ray.hit_z = dz;
                            ray.normal.x = prev_nx;
                            ray.normal.y = prev_ny;
                            ray.normal.z = prev_nz;
                            ray.plane_dist = prev_d;
                            ray.plane_type = kind;
                            ray.group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return ray;
                    }

                    node = next;
                    break;
                } else {
                    node = child;
                }
            }
        }
    }
}

ColHit xvram_cast(float x, float y, float z, float dir_x, float dir_y, float dir_z, float length)
{
    ColHit stage_ray;
    ColHit task_ray;
    unsigned short inside;

    if (dir_x == 0.0 && dir_y == 0.0 && dir_z == 0.0) {
        inside = vram_is_inside(x, y, z);
        stage_ray.result = inside;
        stage_ray.plane_type = 0;
        stage_ray.group = 0;
        stage_ray.obj = NULL;
        stage_ray.solid = NULL;
        stage_ray.hit_x = 0.0f;
        stage_ray.ans_y = 0.0f;
        stage_ray.hit_z = 0.0f;
        stage_ray.normal.x = 0.0f;
        stage_ray.normal.y = 0.0f;
        stage_ray.normal.z = 0.0f;
        stage_ray.dist_sq = 0.0f;

        return stage_ray;
    }

    stage_ray = xvram_cast_stage(x, y, z, dir_x, dir_y, dir_z, length);
    task_ray.x = x;
    task_ray.y = y;
    task_ray.z = z;
    task_ray.move_x = dir_x;
    task_ray.move_y = dir_y;
    task_ray.move_z = dir_z;

    stage_ray.obj = NULL;
    stage_ray.solid = NULL;
    ride_cast(&task_ray, 1, length);

    if (stage_ray.result == 0 && task_ray.result == 0) {
        return task_ray;
    }

    if (stage_ray.result == COL_HIT && task_ray.result == COL_HIT) {
        if (task_ray.dist_sq < stage_ray.dist_sq) {
            return task_ray;
        }

        return stage_ray;
    }

    if (stage_ray.result == COL_HIT) {
        return stage_ray;
    }

    return task_ray;
}

void xvram_cast_model(float x, float y, float z, float dir_x, float dir_y, float dir_z, float scale,
                      void *planes, ColHead *obj, ColHit *ray, float length)
{
    if (dir_y == 0.0f) {
        xvram_cast_model_horizontal(x, y, z, dir_x, dir_y, dir_z, scale, planes, obj, ray, length);
    } else if (dir_x == 0.0f && dir_z == 0.0f) {
        xvram_cast_model_vertical(x, y, z, dir_x, dir_y, dir_z, scale, planes, obj, ray, length);
    } else {
        xvram_cast_model_ray(x, y, z, dir_x, dir_y, dir_z, scale, planes, obj, ray, length);
    }
}

// Defined here to match the order of .rodata
const char g_xvram_hosen_error_text[] = "XVram Hosen Error p %f,%f,%f \n";

void xvram_cast_model_ray(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                          float scale, ColPlane *mesh_planes, ColHead *mesh_nodes, ColHit *ray,
                          float length)
{
    ColPlane *planes;
    ColNode *nodes;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float cx;
    float cy;
    float cz;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float best;

    planes = mesh_planes;
    nodes = (ColNode *)mesh_nodes;
    node = 0;
    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;

    for (cx = x, cy = y, cz = z;;) {
        next = COL_NODE_INDEX(nodes[node]);

        while ((dir_x > 0 && nodes[node + 1].x * scale < cx)
               || (dir_x < 0 && cx < nodes[node + 2].x * scale)
               || cx < nodes[node + 2].x * scale - length || nodes[node + 1].x * scale + length < cx
               || (dir_y > 0 && nodes[node + 1].y * scale < cy)
               || (dir_y < 0 && cy < nodes[node + 2].y * scale)
               || cy < nodes[node + 2].y * scale - length || nodes[node + 1].y * scale + length < cy
               || (dir_z > 0 && nodes[node + 1].z * scale < cz)
               || (dir_z < 0 && cz < nodes[node + 2].z * scale)
               || cz < nodes[node + 2].z * scale - length
               || nodes[node + 1].z * scale + length < cz) {
            if (next == COL_LIST_END) {
                return;
            }

            node = next;
            next = COL_NODE_INDEX(nodes[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(nodes[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(nodes[node]);
            nx = planes[index].normal.x;
            ny = planes[index].normal.y;
            nz = planes[index].normal.z;
            d = planes[index].distance * scale;
            flags = planes[index].type;

            dist = cx * nx + cy * ny + cz * nz + d;
            if (flags == 0 || dist > 0.0) {
                denom = nx * dir_x + ny * dir_y + nz * dir_z;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - (cx * nx + cy * ny + cz * nz)) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0;
                        dist = (cx + dir_x) * nx + (cy + dir_y) * ny + (cz + dir_z) * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                if (COL_NODE_FRONT(nodes[node]) == 0) {
                    if (best_t < 2000.0) {
                        float step_x;
                        float step_y;
                        float step_z;
                        XVRAM_STEP(step_x, move, dir_x, best_t, 0.01f)

                        XVRAM_STEP(step_y, move, dir_y, best_t, 0.001f)

                        XVRAM_STEP(step_z, move, dir_z, best_t, 0.001f)

                        found = COL_HIT;

                        cx = step_x + cx;
                        cy = step_y + cy;
                        cz = step_z + cz;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        node = tree;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen ride1 Error %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray->result = COL_ERROR;
                            return;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return;
                        }

                        node = next;
                        cx = x;
                        cy = y;
                        cz = z;
                        break;
                    }
                } else {
                    node = COL_NODE_FRONT(nodes[node]);
                }
            } else {
                if (COL_NODE_BACK(nodes[node]) == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = cx - x;
                        dy = cy - y;

                        dz = cz - z;
                        dist_sq = dx * dx + dy * dy + dz * dz;
                        if (dist_sq < best) {
                            best = dist_sq;
                            ray->dist_sq = best;
                            ray->result = COL_HIT;
                            ray->hit_x = dx;
                            ray->ans_y = dy;
                            ray->hit_z = dz;
                            ray->normal.x = prev_nx;
                            ray->normal.y = prev_ny;
                            ray->normal.z = prev_nz;
                            ray->plane_dist = prev_d;
                            ray->plane_type = kind;
                            ray->group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return;
                    }

                    node = next;
                    cx = x;
                    cy = y;
                    cz = z;
                    break;
                } else {
                    node = COL_NODE_BACK(nodes[node]);
                }
            }
        }
    }
}

void xvram_cast_model_horizontal(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                                 float scale, ColPlane *mesh_planes, ColHead *mesh_nodes,
                                 ColHit *ray, float length)
{
    ColPlane *planes;
    ColNode *nodes;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float cx;
    float cy;
    float cz;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float best;

    planes = mesh_planes;
    nodes = (ColNode *)mesh_nodes;
    node = 0;
    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;

    for (cx = x, cy = y, cz = z;;) {
        next = COL_NODE_INDEX(nodes[node]);

        while ((dir_x > 0.0f && nodes[node + 1].x * scale < cx)
               || (dir_x < 0.0f && cx < nodes[node + 2].x * scale)
               || cx < nodes[node + 2].x * scale - length || nodes[node + 1].x * scale + length < cx
               || nodes[node + 1].y * scale < y || y < nodes[node + 2].y * scale
               || (dir_z > 0.0f && nodes[node + 1].z * scale < cz)
               || (dir_z < 0.0f && cz < nodes[node + 2].z * scale)
               || cz < nodes[node + 2].z * scale - length
               || nodes[node + 1].z * scale + length < cz) {
            if (next == COL_LIST_END) {
                return;
            }

            node = next;
            next = COL_NODE_INDEX(nodes[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(nodes[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(nodes[node]);
            nx = planes[index].normal.x;
            ny = planes[index].normal.y;
            nz = planes[index].normal.z;
            d = planes[index].distance * scale;
            flags = planes[index].type;

            dist = cx * nx + cy * ny + cz * nz + d;
            if (flags == 0 || dist > 0.0) {
                denom = nx * dir_x + nz * dir_z;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - (cx * nx + cy * ny + cz * nz)) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0.0f;
                        dist = (cx + dir_x) * nx + cy * ny + (cz + dir_z) * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                if (COL_NODE_FRONT(nodes[node]) == 0) {
                    if (best_t < 2000.0) {
                        float step_x;
                        float step_z;
                        XVRAM_STEP(step_x, move, dir_x, best_t, 0.001f)

                        XVRAM_STEP(step_z, move, dir_z, best_t, 0.001f)

                        found = COL_HIT;

                        cx = step_x + cx;
                        cz = step_z + cz;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        node = tree;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen ride2 Error %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray->result = COL_ERROR;
                            return;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return;
                        }

                        node = next;
                        cx = x;
                        cy = y;
                        cz = z;
                        break;
                    }
                } else {
                    node = COL_NODE_FRONT(nodes[node]);
                }
            } else {
                if (COL_NODE_BACK(nodes[node]) == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = cx - x;
                        dy = 0.0f;

                        dz = cz - z;
                        dist_sq = dx * dx + dz * dz;
                        if (dist_sq < best) {
                            best = dist_sq;
                            ray->dist_sq = best;
                            ray->result = COL_HIT;
                            ray->hit_x = dx;
                            ray->hit_z = dz;
                            ray->ans_y = dy;
                            ray->normal.x = prev_nx;
                            ray->normal.y = prev_ny;
                            ray->normal.z = prev_nz;
                            ray->plane_dist = prev_d;
                            ray->plane_type = kind;
                            ray->group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return;
                    }

                    node = next;
                    cx = x;
                    cy = y;
                    cz = z;
                    break;
                } else {
                    node = COL_NODE_BACK(nodes[node]);
                }
            }
        }
    }
}

void xvram_cast_model_vertical(float x, float y, float z, float dir_x, float dir_y, float dir_z,
                               float scale, ColPlane *mesh_planes, ColHead *mesh_nodes, ColHit *ray,
                               float length)
{
    ColPlane *planes;
    ColNode *nodes;
    unsigned short node;
    unsigned short next;
    unsigned short tree;
    unsigned short count;
    short child;
    unsigned short found;
    unsigned char flags;
    unsigned char hit_flags;
    unsigned char kind;
    unsigned short index;
    ColPlane *plane;
    float nx;
    float ny;
    float nz;
    float d;
    float cx;
    float cy;
    float cz;
    float hit_nx;
    float hit_ny;
    float hit_nz;
    float hit_d;
    float t;
    float hit_dist;
    float prev_nx;
    float prev_ny;
    float prev_nz;
    float prev_d;
    float prev_dist;
    float dist;
    float best_t;
    float denom;
    float move;
    unsigned short group;
    float best;

    planes = mesh_planes;
    nodes = (ColNode *)mesh_nodes;
    node = 0;
    best = 20000.0f;
    prev_nx = 100000.0f;
    hit_flags = 0xFF;
    kind = 0xFF;

    while (1) {
        cx = x;
        cy = y;
        cz = z;
        next = COL_NODE_INDEX(nodes[node]);

        while (nodes[node + 1].x * scale < cx || cx < nodes[node + 2].x * scale
               || (dir_y > 0.0f && nodes[node + 1].y * scale < cy)
               || (dir_y < 0.0f && cy < nodes[node + 2].y * scale)
               || cy < nodes[node + 2].y * scale - length || nodes[node + 1].y * scale + length < cy
               || nodes[node + 1].z * scale < cz || cz < nodes[node + 2].z * scale) {
            if (next == COL_LIST_END) {
                return;
            }

            node = next;
            next = COL_NODE_INDEX(nodes[node]);
        }

        best_t = 2000.0f;
        group = COL_NODE_GROUP(nodes[node]);
        node += 3;
        tree = node;
        found = 0;
        count = 20;
        prev_dist = 1.0f;

        while (1) {
            index = COL_NODE_INDEX(nodes[node]);
            nx = planes[index].normal.x;
            ny = planes[index].normal.y;
            nz = planes[index].normal.z;
            d = planes[index].distance * scale;
            flags = planes[index].type;

            dist = cx * nx + cy * ny + cz * nz + d;
            if (flags == 0 || dist > 0.0) {
                denom = ny * dir_y;
                if (denom == 0.0) {
                    t = 2000.0f;
                } else {
                    t = (-d - (cx * nx + cy * ny + cz * nz)) / denom;
                }

                if (flags == 0) {
                    if (t < 0.01 && t > -0.01) {
                        t = 0.0f;
                        dist = cx * nx + (cy + dir_y) * ny + cz * nz + d;
                    }

                    if (found && t == 0.0 && prev_dist <= 0.0 && prev_nx == nx && prev_ny == ny
                        && prev_nz == nz && prev_d == d) {
                        dist = 1.0f;
                    }
                }

                if (t > 0.0 && t <= best_t) {
                    best_t = t;
                    hit_nx = nx;
                    hit_ny = ny;
                    hit_nz = nz;
                    hit_d = d;
                    hit_dist = dist;
                    hit_flags = flags;
                }
            }

            if (dist > 0.0) {
                if (COL_NODE_FRONT(nodes[node]) == 0) {
                    if (best_t < 2000.0) {
                        float step;
                        XVRAM_STEP(step, move, dir_y, best_t, 0.001f)

                        found = COL_HIT;

                        cy = step + cy;
                        kind = hit_flags;
                        prev_nx = hit_nx;
                        prev_ny = hit_ny;
                        prev_nz = hit_nz;
                        prev_d = hit_d;
                        prev_dist = hit_dist;
                        node = tree;
                        best_t = 2000.0f;

                        if (--count == 0) {
                            PRINTF(("XVram Hosen ride3 Error %f,%f,%f \n", dir_x, dir_y, dir_z));
                            ray->result = COL_ERROR;
                            return;
                        }
                    } else {
                        if (next == COL_LIST_END) {
                            return;
                        }

                        node = next;
                        break;
                    }
                } else {
                    node = COL_NODE_FRONT(nodes[node]);
                }
            } else {
                if (COL_NODE_BACK(nodes[node]) == 0) {
                    if (found == COL_HIT) {
                        float dx;
                        float dy;
                        float dz;
                        float dist_sq;

                        if (kind == 0) {
                            prev_nx = hit_nx;
                            kind = hit_flags;
                            prev_ny = hit_ny;
                            prev_nz = hit_nz;
                            prev_d = hit_d;
                        }

                        dx = 0.0f;
                        dy = cy - y;
                        dz = 0.0f;

                        dist_sq = dy * dy;
                        if (dist_sq < best) {
                            best = dist_sq;
                            ray->dist_sq = best;
                            ray->result = COL_HIT;
                            ray->ans_y = dy;
                            ray->hit_x = dx;
                            ray->hit_z = dz;
                            ray->normal.x = prev_nx;
                            ray->normal.y = prev_ny;
                            ray->normal.z = prev_nz;
                            ray->plane_dist = prev_d;
                            ray->plane_type = kind;
                            ray->group = group;
                        }
                    }

                    if (next == COL_LIST_END) {
                        return;
                    }

                    node = next;
                    break;
                } else {
                    node = COL_NODE_BACK(nodes[node]);
                }
            }
        }
    }
}
