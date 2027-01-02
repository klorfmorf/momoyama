/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/obj_sort.h"
#include "math_types.h"
#include "sys/atan2.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< bss >>>>>
unsigned short g_obj_sort_keys[224];

// clang-format on

void obj_sort_insertion(Obj **objects, unsigned short *keys, int count)
{
    int i;
    int j;
    unsigned short key;
    Obj *obj;

    for (i = 1; i < count; i++) {
        key = keys[i];
        obj = objects[i];

        for (j = i - 1; j >= 0 && key < keys[j]; j--) {
            keys[j + 1] = keys[j];
            objects[j + 1] = objects[j];
        }

        keys[j + 1] = key;
        objects[j + 1] = obj;
    }
}

void obj_sort_quick(Obj **objects, unsigned short *keys, int count)
{
    int lo = 0, hi = count - 1;
    int i;
    int j;
    int sp;
    int lo_stack[32];
    int hi_stack[32];
    unsigned short pivot;
    unsigned short key;
    Obj *obj;

    sp = 0;

    for (;;) {
        if (hi - lo <= 10) {
            if (sp == 0) {
                break;
            }

            sp--;
            lo = lo_stack[sp];
            hi = hi_stack[sp];
        }

        pivot = keys[(lo + hi) / 2];
        i = lo;
        j = hi;

        for (;;) {
            while (keys[i] < pivot) {
                i++;
            }
            while (pivot < keys[j]) {
                j--;
            }

            if (i >= j) {
                break;
            }

            key = keys[i];
            keys[i] = keys[j];
            keys[j] = key;
            obj = objects[i];
            objects[i] = objects[j];
            objects[j] = obj;
            i++;
            j--;
        }

        if (hi - j < i - lo) {
            if (i - lo > 10) {
                lo_stack[sp] = lo;
                hi_stack[sp] = i - 1;
                sp++;
            }

            lo = j + 1;
        } else {
            if (hi - j > 10) {
                lo_stack[sp] = j + 1;
                hi_stack[sp] = hi;
                sp++;
            }

            hi = i - 1;
        }
    }

    obj_sort_insertion(objects, keys, count);
}

int obj_sort_make_keys(ObjLayer *layer, unsigned short *keys)
{
    short i;
    Obj *obj;
    int count;
    int size;

    for (i = 0, size = count = layer->size; i < size; i++, keys++) {
        obj = layer->objects[i];
        if (!(obj->kind & OBJ_HIDDEN)) {
            if (layer->sort_flags & LAYER_SORT_REVERSE) {
                *keys = 0xFFFF - obj->s_pri;
            } else {
                *keys = obj->s_pri;
            }

            size = count = layer->size;
        }
    }

    return count;
}

void obj_sort_layer(ObjLayer *layer)
{
    short count;

    if (layer->sort_flags & LAYER_SORT_ENABLE) {
        if ((count = obj_sort_make_keys(layer, g_obj_sort_keys)) >= 2) {
            obj_sort_quick(layer->objects, g_obj_sort_keys, count);
        }
    }
}

void obj_sort_collect_objs(ObjLayer *layer)
{
    Task *prev;
    Obj *obj;
    ObjLayer *dst;

    prev = NULL;
    g_tsk = g_tsk_list.head;
    if (g_tsk != NULL) {
        do {
            if (prev != NULL) {
                if (prev->level < g_tsk->level) {
                    continue;
                }

                prev = NULL;
            }

            if (g_tsk->status & g_sys_real.task_disabled_status & TASK_STATUS_DRAW_MASK) {
                prev = g_tsk;
                continue;
            }

            for (obj = g_tsk->obj_head; obj != NULL && obj != NULL; obj = obj->next) {
                if (!(obj->kind & OBJ_HIDDEN)) {
                    dst = &layer[obj->pri];
                    dst->objects[dst->size] = obj;
                    dst->size++;
                }
            }
        } while ((g_tsk = g_tsk->next) != NULL);
    }
}

void obj_sort_clear_layers(ObjLayer *layers)
{
    short i;

    for (i = 0; i < LAYER_MAX; i++, layers++) {
        layers->size = 0;
    }
}

void obj_sort_zero_layers(void *dst)
{
    sys_clear_mem(dst, sizeof(ObjLayer) * LAYER_MAX);
}

void obj_sort_disable(void)
{
    short i;

    for (i = 0; i < LAYER_MAX; i++) {
        g_sys_real.layers[i].sort_flags = 0;
    }
}

#ifdef JAPAN_0
void obj_sort_cull_solids(void)
{
    int i;
    int j;
    int count = 0;
    unsigned char size;
    AnimeCamera *camera;
    ObjSolid *solid;
    unsigned int kind;

    for (i = 0; i < LAYER_MAX; i++) {
        size = g_sys_real.layers[i].size;
        if (size) {
            for (j = 0; j < size; j++) {
                solid = (ObjSolid *)g_sys_real.layers[i].objects[j];
                if (solid->header.kind == OBJ_KIND_SOLID) {
                    kind = solid->AModel & ANIME_KIND_MASK;
                    switch (kind) {
                        case ANIME_KIND_CAMERA:
                            camera = (AnimeCamera *)(solid->AModel & ANIME_REF_MASK);
                            count++;
                            break;

                        case ANIME_KIND_DEMO:
                        case ANIME_KIND_ANIME:
                        case ANIME_KIND_MODEL:
                        case ANIME_KIND_JCHAR:
                        case ANIME_KIND_JMODEL:
                            if (count != 0) {
                                obj_sort_cull_solid(solid, camera);
                            }
                            break;

                        case ANIME_KIND_LIGHT:
                        case ANIME_KIND_AMBIENT:
                            break;
                    }
                }
            }
        }
    }
}
#else
void obj_sort_cull_solids(void)
{
    int i;
    int j;
    int size;
    int count;
    AnimeCamera *camera;
    ObjSolid *solid;
    int pad;

    count = 0;

    for (i = 0; i < LAYER_MAX; i++) {
        if (g_sys_real.layers[i].size != 0) {
            for (j = 0, size = g_sys_real.layers[i].size; j < size; j++) {
                solid = (ObjSolid *)g_sys_real.layers[i].objects[j];
                if (solid->header.kind == OBJ_KIND_SOLID) {
                    switch (solid->AModel & ANIME_KIND_MASK) {
                        case ANIME_KIND_CAMERA:
                            if (solid->hidden == 0) {
                                camera = (AnimeCamera *)(solid->AModel & ANIME_REF_MASK);
                                count++;
                            }
                            break;

                        case ANIME_KIND_DEMO:
                        case ANIME_KIND_ANIME:
                        case ANIME_KIND_MODEL:
                        case ANIME_KIND_JCHAR:
                        case ANIME_KIND_JMODEL:
                            if (count != 0) {
                                obj_sort_cull_solid(solid, camera);
                            }
                            break;

                        case ANIME_KIND_LIGHT:
                        case ANIME_KIND_AMBIENT:
                            break;
                    }
                }
            }
        }
    }
}
#endif

#ifdef JAPAN_0
void obj_sort_cull_solid(ObjSolid *solid, AnimeCamera *camera)
{
    float tx;
    float ty;
    float tz;
    float ex;
    float ey;
    float ez;
    float dx;
    float dy;
    float dz;
    float k;
    float dist;
    float vx;
    float vy;
    float vz;
    float len2;
    float ux;
    float uy;
    float uz;

    tx = solid->tx;
    ty = solid->ty;
    tz = solid->tz;
    ex = camera->eye.x;
    ey = camera->eye.y;
    ez = camera->eye.z;
    dx = camera->at.x - ex;
    dy = camera->at.y - ey;

    dz = camera->at.z - ez;
    dist = (dx * tx + dy * ty + dz * tz) - (dx * ex + dy * ey + dz * ez);
    if (dist < 0.0f) {
        dist = -dist;
    }

    len2 = dx * dx + dy * dy + dz * dz;
    solid->header.s_pri = (int)(dist / _nsqrtf(len2));

    if ((tx - ex) * dx + dy * (ty - ey) + dz * (tz - ez) < 0.0f) {
        solid->header.s_pri = -solid->header.s_pri;
    }

    solid->header.s_pri += 0x8000;

    if (solid->cull != 0) {
        k = -(dy / len2);
        ux = dx * k;
        uy = dy * k + 1.0f;

        uz = dz * k;
        solid->cull =
            obj_sort_test_view_cone(solid, camera, ux, uy, uz, 4.0f / 3.0f, solid->cull_size[0]);
        if (solid->cull >= 0) {
            vz = dy * ux - dx * uy;
            vx = dz * uy - dy * uz;
            vy = dx * uz - dz * ux;
            solid->cull =
                obj_sort_test_view_cone(solid, camera, vx, vy, vz, 1.0f, solid->cull_size[1]);
        }
    }
}
#else
void obj_sort_cull_solid(ObjSolid *solid, AnimeCamera *camera)
{
    float tx = solid->tx;
    float ty = solid->ty;
    float tz = solid->tz;
    float ex = camera->eye.x;
    float ey = camera->eye.y;
    float ez = camera->eye.z;
    float dx = camera->at.x - ex;
    float dy = camera->at.y - ey;
    float dz = camera->at.z - ez;
    float zero = 0.0f;
    float dist = (dx * tx + dy * ty + dz * tz) - (dx * ex + dy * ey + dz * ez);
    float len2 = dx * dx + dy * dy + dz * dz;
    float side;
    float vz;
    float k;
    float uz;
    float uy;
    float ux;

    if (dist < 0.0f) {
        dist = -dist;
    }

    if (zero != len2) {
        solid->header.s_pri = (int)(dist / _nsqrtf(len2));
    } else {
        solid->header.s_pri = 0;
    }

    side = dx * (tx - ex) + dy * (ty - ey) + dz * (tz - ez);
    if (side < 0.0f) {
        solid->header.s_pri = -solid->header.s_pri;
    }

    solid->header.s_pri += 0x8000;

    if (solid->cull != 0) {
        k = -(dy / len2);
        ux = dx * k;
        uy = dy * k + 1.0f;

        uz = dz * k;
        solid->cull =
            obj_sort_test_view_cone(solid, camera, ux, uy, uz, 4.0f / 3.0f, solid->cull_size[0]);
        if (solid->cull >= 0) {
            vz = dy * ux - dx * uy;
            solid->cull = obj_sort_test_view_cone(solid, camera, dz * uy - dy * uz,
                                                  dx * uz - dz * ux, vz, 1.0f, solid->cull_size[1]);
        }
    }
}
#endif

unsigned char obj_sort_test_view_cone(ObjSolid *solid, AnimeCamera *camera, float dir_x,
                                      float dir_y, float dir_z, float scale, float radius)
{
    float px;
    float py;
    float pz;
    float ax;
    float ay;
    float az;
    float ex;
    float ey;
    float ez;
    float t;
    float length;
    float limit;
    unsigned int half_angle;
    float sin_r;
    float cos_r;
    float angle_r;
    float sin_c;
    float cos_c;
    float angle_c;
    float dist;

    px = solid->tx;
    py = solid->ty;
    pz = solid->tz;
    ax = camera->eye.x;
    ay = camera->eye.y;
    az = camera->eye.z;
    ex = camera->at.x - ax;
    ey = camera->at.y - ay;
    ez = camera->at.z - az;

    t = ((ax - px) * dir_x + dir_y * (ay - py) + dir_z * (az - pz))
      / (dir_x * dir_x + dir_y * dir_y + dir_z * dir_z);
    sin_r = radius
          / _nsqrtf((dir_x * t + px - ax) * (dir_x * t + px - ax)
                    + (dir_y * t + py - ay) * (dir_y * t + py - ay)
                    + (dir_z * t + pz - az) * (dir_z * t + pz - az));
    if (1.0f < sin_r) {
        return 0xFF;
    }

    if (1.0f <= sin_r * sin_r) {
        cos_r = 0.0f;
    } else {
        cos_r = _nsqrtf(1.0f - sin_r * sin_r);
    }

    angle_r = atan2_radian(sin_r, cos_r);
    dist = _nsqrtf((dir_x * t + px - ax) * (dir_x * t + px - ax)
                   + (dir_y * t + py - ay) * (dir_y * t + py - ay)
                   + (dir_z * t + pz - az) * (dir_z * t + pz - az));

    length = _nsqrtf(ex * ex + ey * ey + ez * ez);
    cos_c = ((dir_x * t + px - ax) * ex + (dir_y * t + py - ay) * ey + (dir_z * t + pz - az) * ez)
          / (length * dist);
    if (1.0f < cos_c) {
        angle_c = 0.0f;
    } else {
        if (1.0f <= cos_c * cos_c) {
            sin_c = 0.0f;
        } else {
            sin_c = _nsqrtf(1.0f - cos_c * cos_c);
        }

        angle_c = atan2_radian(sin_c, cos_c);
    }

    half_angle = camera->fovy & 0xFFFF;
    limit = (float)half_angle * 2 * 3.1415 / 65536 * scale;
    if (limit < angle_c - angle_r) {
        return 0xFF;
    }

    return 1;
}
