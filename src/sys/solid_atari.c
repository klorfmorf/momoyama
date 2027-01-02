/*
 * Author: Koichi Yagi
 */

#include "sys/solid_atari.h"
#include "math_types.h"
#include "sys/anime.h"
#include "sys/obj.h"
#include "sys/trig.h"

// clang-format off

// <<<<< bss >>>>>
unsigned int   g_solid_atari_cur_ref;
unsigned char *g_solid_atari_tracks;
float          g_solid_atari_frame_count;
float          g_solid_atari_time;
float          g_solid_atari_cur_x;
float          g_solid_atari_cur_y;
float          g_solid_atari_cur_z;
float          g_solid_atari_cur_radius;
unsigned char  g_solid_atari_shape_id[32];

// clang-format on

int solid_atari_check_se(Task *task, unsigned char *out, float a, float b, int c)
{
    unsigned int *data;
    ObjSolid *solid;
    int count;
    unsigned short *keys;
    unsigned int header;
    int i;

    data = (unsigned int *)task->anim_se;
    if (data == NULL) {
        return 0;
    }

    solid = (ObjSolid *)task->obj_head;
    if (solid == NULL) {
        // clang-format off
        for (i = 0; i < 4; i++) { *out++ = 0; }
        // clang-format on
        return 0;
    }

    g_solid_atari_cur_ref = (unsigned int)data & ANIME_REF_MASK;
    data = (unsigned int *)SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);
    header = *data;
    if (header != 0) {
        count = ANIME_HDR_ROOTS(header);
        g_solid_atari_frame_count = ANIME_HDR_FRAMES(header);
        g_solid_atari_time = solid->time;
        data++;
        g_solid_atari_cur_ref = *data;
        g_solid_atari_tracks = (unsigned char *)SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);
        data++;
        g_solid_atari_cur_ref = *data;
        keys = (unsigned short *)SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);

        for (i = 0; i < count; i++) {
            if (!(*keys & ANIME_TRACK_FIXED)) {
                if ((unsigned int)solid_atari_check_se_track(*keys, task, out, a, b, c) < 0) {
                    PRINTF_DEAD(("TMM WORK CLEAR!!\n"));
                }
            } else {
                *out = 0;
            }

            keys++;
            out++;
        }
    }
}

unsigned char solid_atari_check_se_track(unsigned short track, Task *task, unsigned char *out,
                                         float a, float b, int c)
{
    ObjSolid *solid = (ObjSolid *)task->obj_head;
    float from_frame = (int)(solid->time - a - b);
    float now_frame = (int)solid->time;
    unsigned short value = 0;
    unsigned short v;
    int i;

#ifdef JAPAN_0
    if (ABS(solid->time - a - b) < 1e-5 || solid->time - a <= b) {
#else
    if (ABS(solid->time - a - b) < 1e-7 || solid->time - a <= b) {
#endif

        value = solid_atari_decode_key(track, -1, NULL, 0);
    } else if (now_frame == from_frame) {
        *out = 0;
        return 0;
    } else if (g_solid_atari_frame_count <= now_frame && !c) {
        value = solid_atari_decode_key(track, -1, NULL, g_solid_atari_frame_count - 1.0f);
    } else if (now_frame - from_frame == 1.0f) {
        value = solid_atari_decode_key(track, -1, NULL, now_frame);
    } else {
        if (ABS(from_frame - (solid->time - a - b)) < 1e-5) {
            i = from_frame;
        } else {
            i = (int)from_frame + 1;
        }
        for (; i <= (int)now_frame; i++) {
            v = solid_atari_decode_key(track, -1, NULL, i);
            if (v >= value) {
                value = v;
            }
        }
    }
    if (value >= 0x800) {
        *out = 1;
    } else {
        *out = 0;
    }

    return *out;
}

void solid_atari_check_hits(Task *list, Task *other)
{
    int pad[3];
    unsigned short key;
    ObjSolid *solid;
    unsigned int ref;
    unsigned int hdr;
    unsigned int shapes;
    int count;
    unsigned short i;

    key = list->level;

    while (list != NULL) {
        solid = (ObjSolid *)list->obj_head;
        if (solid != NULL && solid->header.kind == OBJ_KIND_SOLID && (ref = list->hit_ref) != 0) {
            if (ref == -1) {
                if (list->hit_by == NULL && (list->hit_flags & HIT_FLAG_ATK)) {
                    g_solid_atari_cur_radius = (unsigned int)list->atk_radius;
                    g_solid_atari_cur_x = 0.0f;
                    g_solid_atari_cur_y = list->atk_offset_y;
                    g_solid_atari_cur_z = list->atk_offset_z;
                    g_solid_atari_shape_id[0] = 1;
                    solid_atari_check_targets(solid, list, other);
                }
            } else {
                g_solid_atari_cur_ref = ref & ANIME_REF_MASK;
                ref = SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);
                if (ref < WAVE_SEGMENT_ADDR) {
                    PRINTF(("**** WARNING in solid_atari.c : solid_init error ****\n"));
                    list = list->next;
                    if (list == NULL || key >= list->level) {
                        return;
                    }
                    continue;
                }

                if (list->hit_by == NULL && (list->hit_flags & HIT_FLAG_ATK)) {
                    hdr = *(unsigned int *)ref;
                    if (hdr != 0) {
                        count = ANIME_HDR_ROOTS(hdr);
                        g_solid_atari_frame_count = ANIME_HDR_FRAMES(hdr);
                        g_solid_atari_time = solid->time;
                        g_solid_atari_cur_ref = *(unsigned int *)(ref += 4);
                        g_solid_atari_tracks =
                            (unsigned char *)SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);
                        g_solid_atari_cur_ref = *(unsigned int *)(ref += 4);
                        shapes = SOLID_WAVE_ADDR(solid, g_solid_atari_cur_ref);

                        for (i = 0; i < count; i++) {
                            solid_atari_load_shape((ColShape *)shapes);
                            g_solid_atari_shape_id[0] = i + 1;
                            solid_atari_check_targets(solid, list, other);
                            shapes += 8;
                        }
                    }
                }
            }
        }

        list = list->next;
        if (list == NULL || key >= list->level) {
            break;
        }
    }
}

void solid_atari_check_targets(ObjSolid *node, Task *self, Task *task)
{
    unsigned short depth = task->level;
    ObjSolid *other;

    while (task != NULL) {
        if (self->hit != 0) {
            return;
        }

        other = (ObjSolid *)task->obj_head;
        if (other != NULL && solid_atari_can_hit(self, task) != 0 && other != node
            && other->header.kind == OBJ_KIND_SOLID && task->hit_by == 0 && task->width != 0) {
            solid_atari_check_hit(node, other, self, task);
        }

        if (task->next == NULL || task->next->level <= depth) {
            return;
        }

        task = task->next;
    }
}

int solid_atari_can_hit(Task *self, Task *task)
{
    int kinds[4] = { HIT_KIND_PICKUP, HIT_KIND_TREASURE, HIT_KIND_FATAL, -1 };
    int found = 0;
    int i = 0;

    while (kinds[i] != -1) {
        if (self->hit_kind == (unsigned char)kinds[i++]) {
            found = 1;
            break;
        }
    }

    if (task->hit_flags & HIT_FLAG_ITEMS) {
        return found;
    }
    if (task->hit_flags & HIT_FLAG_HITTABLE) {
        return 1;
    }

    return 0;
}

void solid_atari_load_shape(ColShape *shape)
{
    g_solid_atari_cur_radius = (float)(unsigned int)solid_atari_get_key_u16(shape->size) / 256.0;
    g_solid_atari_cur_x = (float)solid_atari_get_key_s16(shape->x) / 32.0;
    g_solid_atari_cur_y = (float)solid_atari_get_key_s16(shape->y) / 32.0;
    g_solid_atari_cur_z = (float)solid_atari_get_key_s16(shape->z) / 32.0;
}

void solid_atari_check_hit(ObjSolid *src_solid, ObjSolid *dst_solid, Task *src, Task *dst)
{
    float x, y, z;

    x = src_solid->sx * g_solid_atari_cur_x;
    y = src_solid->sy * g_solid_atari_cur_y;
    z = src_solid->sz * g_solid_atari_cur_z;
    solid_atari_rotate(src_solid->rx & ANGLE_MASK, src_solid->ry & ANGLE_MASK,
                       src_solid->rz & ANGLE_MASK, &x, &y, &z);

    x += src_solid->tx;
    y += src_solid->ty;
    z += src_solid->tz;

    x -= dst_solid->tx;
    y -= dst_solid->ty;
    z -= dst_solid->tz;
    solid_atari_rotate_inverse(dst_solid->rx & ANGLE_MASK, dst_solid->ry & ANGLE_MASK,
                               dst_solid->rz & ANGLE_MASK, &x, &y, &z);

    y -= dst->offset_y * dst_solid->sy;
    z -= dst->offset_z * dst_solid->sz;

    if (solid_atari_test_cylinder((float)(unsigned int)dst->width * dst_solid->sx,
                                  (float)(unsigned int)dst->height * dst_solid->sy, x, y, z,
                                  src_solid->sx * g_solid_atari_cur_radius, src->contact,
                                  dst_solid)) {
        src->hit = dst;
        dst->hit_by = src;
        dst->hit_idx = g_solid_atari_shape_id[0];
    }
}

void solid_atari_rotate(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z, float *x,
                        float *y, float *z)
{
    float sin_x;
    float cos_x;
    float sin_y;
    float cos_y;
    float sin_z;
    float cos_z;
    float sin_xsin_y;
    float cos_xsin_y;
    float new_x;
    float new_y;
    float new_z;

    sin_x = trig_sincos(rot_x, &cos_x);
    sin_y = trig_sincos(rot_y, &cos_y);
    sin_z = trig_sincos(rot_z, &cos_z);
    sin_xsin_y = sin_x * sin_y;
    cos_xsin_y = cos_x * sin_y;
    new_x = cos_y * cos_z * *x + (sin_xsin_y * cos_z - cos_x * sin_z) * *y
          + *z * (cos_xsin_y * cos_z + sin_x * sin_z);
    new_y = cos_y * sin_z * *x + (sin_xsin_y * sin_z + cos_x * cos_z) * *y
          + *z * (cos_xsin_y * sin_z - sin_x * cos_z);
    new_z = -sin_y * *x + sin_x * cos_y * *y + *z * (cos_x * cos_y);
    *x = new_x;
    *y = new_y;
    *z = new_z;
}

void solid_atari_rotate_inverse(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z,
                                float *x, float *y, float *z)
{
    float sin_x;
    float cos_x;
    float sin_y;
    float cos_y;
    float sin_z;
    float cos_z;
    float sin_xsin_y;
    float cos_xsin_y;
    float new_x;
    float new_y;
    float new_z;

    sin_x = trig_sincos(rot_x, &cos_x);
    sin_y = trig_sincos(rot_y, &cos_y);
    sin_z = trig_sincos(rot_z, &cos_z);
    sin_xsin_y = sin_x * sin_y;
    cos_xsin_y = cos_x * sin_y;
    new_x = cos_y * cos_z * *x + cos_y * sin_z * *y + *z * -sin_y;
    new_y = (sin_xsin_y * cos_z - cos_x * sin_z) * *x + (sin_xsin_y * sin_z + cos_x * cos_z) * *y
          + *z * (sin_x * cos_y);
    new_z = (cos_xsin_y * cos_z + sin_x * sin_z) * *x + (cos_xsin_y * sin_z - sin_x * cos_z) * *y
          + *z * (cos_x * cos_y);
    *x = new_x;
    *y = new_y;
    *z = new_z;
}

int solid_atari_test_cylinder(float width, float height, float x, float y, float z, float radius,
                              float *out, ObjSolid *solid)
{
    float zero = 0.0f;

    if (height == zero) {
        if ((width + radius) * (width + radius) < x * x + y * y + z * z) {
            return 0;
        }

        solid_atari_set_contact(width, height, x, y, z, out, solid);
        return 1;
    }

    if ((width + radius) * (width + radius) < z * z + x * x) {
        return 0;
    }
    if (height < y - radius || y + radius < zero) {
        return 0;
    }

    solid_atari_set_contact(width, height, x, y, z, out, solid);
    return 1;
}

void solid_atari_clear_contact(Task *task)
{
    float *p;
    int i;

    p = task->contact;
    if (p != NULL) {
        for (i = 0; i < 3; i++) {
            *p++ = 0.0f;
        }
    }
}

void solid_atari_set_contact(float width, float height, float x, float y, float z, float *out,
                             ObjSolid *solid)
{
    float px;
    float py;
    float pz;
    float dist;
    float t;
    float lim;
    float *point = out;

    if (out != NULL) {
        if (height == 0.0f) {
            t = width / sqrtf(x * x + y * y + z * z);
            pz = t * x;
            px = t * z;
            py = t * y;
        } else {
            if (0.0f <= y || y <= height) {
                py = y;
                dist = sqrtf(z * z + x * x);
                pz = z / dist * width;
                px = x / dist * width;
            } else {
                lim = (0.0f < y) ? height : 0.0;
                t = (lim - y) / (height / 2 - y);
                pz = t * (0.0 - z) + z;
                px = t * (0.0 - x) + x;
                py = lim;
            }

            solid_atari_rotate(solid->rx & ANGLE_MASK, solid->ry & ANGLE_MASK,
                               solid->rz & ANGLE_MASK, &px, &py, &pz);
        }

        *point++ = solid->tx + px;
        *point++ = solid->ty + py;
        *point = solid->tz + pz;
    }
}

unsigned short solid_atari_get_key_u16(unsigned short track)
{
    unsigned short cur;
    unsigned short next;
    int pad;
    float frac;
    int frame;

    track &= ANIME_TRACK_MASK;

    if (track > ANIME_TRACK_CONST_MIN) {
        return track - ANIME_TRACK_CONST_BIAS;
    }

    if (track & ANIME_TRACK_FIXED) {
        track = track & ANIME_TRACK_IDX_MASK;
        frac = 0.0f;
        frame = 0;
    } else {
        frame = g_solid_atari_time;
        frac = g_solid_atari_time - frame;
    }

    if (frac == 0.0f) {
        return solid_atari_decode_key(track, -1, NULL, frame);
    }

    if (g_solid_atari_frame_count - 1.0f <= frame) {
        cur = solid_atari_decode_key(track, 0, (short *)&next, frame);
    } else {
        next = solid_atari_decode_key(track, frame, (short *)&cur, frame + 1);
    }

    return cur + (unsigned short)((next - cur) * frac);
}

short solid_atari_get_key_s16(unsigned short track)
{
    short cur;
    short next;
    int pad;
    float frac;
    int frame;

    track &= ANIME_TRACK_MASK;

    if (track > ANIME_TRACK_CONST_MIN) {
        return track - ANIME_TRACK_CONST_BIAS;
    }

    if (track & ANIME_TRACK_FIXED) {
        track = track & ANIME_TRACK_IDX_MASK;
        frac = 0.0f;
        frame = 0;
    } else {
        frame = g_solid_atari_time;
        frac = g_solid_atari_time - frame;
    }

    if (frac == 0.0f) {
        return solid_atari_decode_key(track, -1, NULL, frame);
    }

    if (g_solid_atari_frame_count - 1.0f <= frame) {
        cur = solid_atari_decode_key(track, 0, &next, frame);
    } else {
        next = solid_atari_decode_key(track, frame, &cur, frame + 1);
    }

    return cur + (short)((next - cur) * frac);
}

unsigned short solid_atari_decode_key(unsigned short pos, int frame_a, unsigned short *value_a,
                                      int frame_b)
{
    unsigned char op;
    unsigned char hi;
    unsigned short n;
    unsigned short rep;

    hi = 0;

    while (1) {
        op = g_solid_atari_tracks[pos];
        pos++;

        if (op < 0x78) {
            if (op >= 0x60) {
                hi = g_solid_atari_tracks[pos++];
            } else if (op >= 0x40) {
                hi++;
            } else if (op >= 0x20) {
                hi--;
            }

            n = op & 0x1F;

            if (frame_a >= 0) {
                if (!n || frame_a < n) {
                    *value_a = g_solid_atari_tracks[pos + frame_a] + (hi << 8);
                    frame_a = -1;
                } else {
                    frame_a -= n;
                }
            }

            if (!n || frame_b < n) {
                return g_solid_atari_tracks[pos + frame_b] + (hi << 8);
            }

            frame_b -= n;
            pos += n;
        } else if (op < 0xF0) {
            rep = op - 0x78;

            if (op >= 0xD8) {
                hi = g_solid_atari_tracks[pos++];
            } else if (op >= 0xB8) {
                hi++;
            } else if (op >= 0x98) {
                hi--;
            }

            n = rep & 0x1F;
            if (n != 0) {
                n += 2;
            }

            if (frame_a >= 0) {
                if (!n || frame_a < n) {
                    *value_a = g_solid_atari_tracks[pos] + (hi << 8);
                    frame_a = -1;
                } else {
                    frame_a -= n;
                }
            }

            if (!n || frame_b < n) {
                return g_solid_atari_tracks[pos] + (hi << 8);
            }

            frame_b -= n;
            pos++;
        } else {
            n = op & 0xF;

            if (frame_a >= 0) {
                if (!n || frame_a < n) {
                    *value_a = (g_solid_atari_tracks[pos + frame_a * 2] << 8)
                             + g_solid_atari_tracks[pos + frame_a * 2 + 1];
                    frame_a = -1;
                } else {
                    frame_a -= n;
                }
            }

            if (!n || frame_b < n) {
                return (g_solid_atari_tracks[pos + frame_b * 2] << 8)
                     + g_solid_atari_tracks[pos + frame_b * 2 + 1];
            }

            frame_b -= n;
            hi = g_solid_atari_tracks[pos + n * 2 - 2];
            pos += n * 2;
        }
    }
}

int Adm_morph(Task *task, int index, short delta, short limit)
{
    unsigned short *u = NULL;
    short *s = NULL;

    if (index < 0 || index >= 7) {
        PRINTF(("Adm_morph error\n"));
        return -1;
    }

    switch (index) {
        case 0:
            u = &task->width;
            break;
        case 1:
            u = &task->height;
            break;
        case 2:
            s = &task->offset_y;
            break;
        case 3:
            s = &task->offset_z;
            break;
        case 4:
            u = &task->atk_radius;
            break;
        case 5:
            s = &task->atk_offset_y;
            break;
        case 6:
            s = &task->atk_offset_z;
            break;
    }

    if (u != NULL) {
        *u += delta;

        if (delta > 0) {
            if (*u > limit) {
                *u = limit;
                return 1;
            }
        } else if (*u < limit) {
            *u = limit;
            return 1;
        }
    } else {
        *s += delta;

        if (delta > 0) {
            if (*s > limit) {
                *s = limit;
                return 1;
            }
        } else if (*s < limit) {
            *s = limit;
            return 1;
        }
    }

    return 0;
}
