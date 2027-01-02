/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/math.h"
#include "sys/anime.h"
#include "sys/atan2.h"
#include "sys/trig.h"

// clang-format off

// <<<<< bss >>>>>
unsigned short g_math_solid_rx;
unsigned short g_math_solid_ry;
unsigned short g_math_solid_rz;
int            g_math_rand_state;

// clang-format on

void math_copy_transform(ObjSolid *dst, ObjSolid *src)
{
    dst->tx = src->tx;
    dst->ty = src->ty;
    dst->tz = src->tz;
    dst->rx = src->rx;
    dst->ry = src->ry;
    dst->rz = src->rz;
    dst->sx = src->sx;
    dst->sy = src->sy;
    dst->sz = src->sz;
}

void math_copy_pos(ObjSolid *dst, ObjSolid *src)
{
    dst->tx = src->tx;
    dst->ty = src->ty;
    dst->tz = src->tz;
}

void math_add_pos(ObjSolid *dst, ObjSolid *src)
{
    dst->tx += src->tx;
    dst->ty += src->ty;
    dst->tz += src->tz;
}

unsigned short math_atan2(float y, float x)
{
    float angle = atan2_radian(y, x);

    while (angle < 0) {
        angle += 2 * M_PI;
    }
    while (angle > 2 * M_PI) {
        angle -= 2 * M_PI;
    }

    return (float)(angle * 512.0f / M_PI);
}

float math_project_to_view(AnimeCamera *camera, float x, float y, float z, float *view_x,
                           float *view_y)
{
    float dir[3];
    float rel[3];
    float view[3];
    float scale;

    dir[0] = camera->eye.x - camera->at.x;
    dir[1] = camera->eye.y - camera->at.y;
    dir[2] = camera->eye.z - camera->at.z;

    rel[0] = x - camera->eye.x;
    rel[1] = y - camera->eye.y;
    rel[2] = z - camera->eye.z;

    math_normalize((Vec3f *)dir);
    math_world_to_dir((Vec3f *)rel, (Vec3f *)view, (Vec3f *)dir);

    scale = -view[2] * trig_tanf(camera->fovy);
    if (scale < 0.0f) {
        return scale;
    }

    *view_x = view[0] / scale;
    *view_y = view[1] / scale;
    return scale;
}

float math_project_to_screen(AnimeCamera *camera, float x, float y, float z, float *screen_x,
                             float *screen_y)
{
    Vp *vp = &g_anime_default_viewport;
    float depth = math_project_to_view(camera, x, y, z, screen_x, screen_y);

    if (depth < 0.0f) {
        return depth;
    }
    if (camera->vp != NULL) {
        vp = camera->vp;
    }

    *screen_x = (*screen_x * vp->vp.vscale[0] * 0.75f + vp->vp.vtrans[0]) * 0.25;
    *screen_y = (-*screen_y * vp->vp.vscale[1] + vp->vp.vtrans[1]) * 0.25;
    return depth;
}

unsigned short math_slide_along(Vec3f *out, Vec3f *v, Vec3f *dir, Vec3f *target, float scale)
{
    Vec3f result;
    Vec3f target_local;
    float target_len;
    Vec3f local;
    float length;
    int v_heading;
    unsigned int heading;
    int angle;
    float sin;
    float cos;

    math_world_to_plane(v, &local, dir);
    v_heading = trig_atan2(local.z, local.x);
    local.x *= scale;

    local.z *= scale;
    length = sqrtf(local.z * local.z + local.x * local.x);
    if (ABSF(length) < 1e-05) {
        out->x = out->y = out->z = 0.0f;
        return 0;
    }

    math_world_to_plane(target, &target_local, dir);
    target_len = sqrtf(target_local.z * target_local.z + target_local.x * target_local.x);
    if (ABSF(target_len) < 1e-05) {
        out->x = out->y = out->z = 0.0f;
        return 0;
    }

    heading = trig_atan2(target_local.z, target_local.x);
    angle = (v_heading - heading) & ANGLE_MASK;
    if (angle & ANGLE_HALF) {
        if (angle & ANGLE_QUARTER) {
            angle += ANGLE_QUARTER;
        } else {
            angle = -ANGLE_QUARTER - angle;
        }

        heading -= 240;
    } else {
        if (angle & ANGLE_QUARTER) {
            angle -= ANGLE_QUARTER;
        } else {
            angle = ANGLE_QUARTER - angle;
        }

        heading += 240;
    }

    angle &= ANGLE_MASK;
    length = trig_cos(angle) * length;
    sin = trig_sincos(heading, &cos);

    result.x = length * cos;
    result.y = 0.0f;
    result.z = length * sin;

    math_plane_to_world(&result, out, dir);
    return angle | 0x400;
}

int math_move_onto_plane(Vec3f *out, Vec3f *v, Vec3f *dir, Vec3f *target, float scale)
{
    Vec3f saved;
    float scaled;
    float len_sq;
    float new_len = 0.0f;
    float length;
    Vec3f local;
    float new_len_sq;
    Vec3f turned;
    Vec3f moved;
    unsigned int zero = 0;

    saved.x = v->x;
    saved.y = v->y;
    saved.z = v->z;
    math_world_to_plane(v, &local, dir);

    len_sq = local.z * local.z + local.x * local.x;
    length = sqrtf(len_sq);
    if (ABSF(length) < 1e-05) {
        out->x = out->y = out->z = 0.0f;
        return 0;
    }

    math_world_to_plane(v, &local, target);
    local.y = 0.0f;

    new_len_sq = local.z * local.z + local.x * local.x;
    new_len = sqrtf(new_len_sq);
    if (ABSF(new_len) < 1e-05) {
        out->x = out->y = out->z = 0.0f;
        return 0;
    }

    scaled = length * scale;
    new_len = scaled / new_len;
    local.x *= new_len;
    local.z *= new_len;
    math_plane_to_world(&local, out, target);

    moved.x = out->x;
    moved.y = out->y;
    moved.z = out->z;

    math_normalize(&saved);
    math_normalize(&moved);
    math_world_to_plane(&moved, &turned, &saved);

    if (turned.z < zero) {
        out->x = out->y = out->z = 0.0f;
        return 0;
    }

    return 1;
}

int math_angle_to_point(ObjSolid *obj, Vec3f *dir, float x, float y, float z)
{
    Vec3f rel;
    Vec3f local;
    float abs_x;
    float abs_z;

    rel.x = x - obj->tx;
    rel.y = y - obj->ty;
    rel.z = z - obj->tz;
    math_world_to_plane(&rel, &local, dir);

    if ((abs_x = ABSF(local.x)) < 1e-05 && (abs_z = ABSF(local.z)) < 1e-05) {
        return 0x400;
    }

    return trig_atan2(local.x, local.z);
}

int math_tilt_vector(Vec3f *v, float x, float y, float z, unsigned short angle)
{
    Vec3f vec;
    Vec3f t;
    float len;
    unsigned short rot;

    vec.x = x;
    vec.y = y;
    vec.z = z;
    math_world_to_plane(v, &t, &vec);

    len = sqrtf(t.z * t.z + t.x * t.x);
    if (ABSF(len) < 1e-5) {
        v->x = t.x;
        v->y = t.y;
        v->z = t.z;
        return 1;
    }

    rot = trig_atan2(t.y, len);

    if (0.0f <= t.y) {
        rot = (rot + angle) & ANGLE_MASK;
        if (rot > ANGLE_QUARTER) {
            rot = ANGLE_QUARTER;
        }
    } else {
        rot = (rot - angle) & ANGLE_MASK;
        if (rot < ANGLE_FULL - ANGLE_QUARTER) {
            rot = ANGLE_FULL - ANGLE_QUARTER;
        }
    }

    len = trig_cos(rot) / len;
    t.y = trig_sin(rot);
    t.x *= len;
    t.z *= len;
    math_plane_to_world(&t, v, &vec);
    math_normalize(v);

    return 0;
}

int math_normalize(Vec3f *v)
{
    int ret = 1;
    float len = v->z * v->z + (v->x * v->x + v->y * v->y);
    int error;

    if (len != 0.0f && len != 1.0f) {
        if (len < 0.0) {
            if (v->x < 0.0 || v->x > 1.0) {
                error = 1;
            }
            if (v->y < 0.0 || v->y > 1.0) {
                error = 1;
            }
            if (v->z < 0.0 || v->z > 1.0) {
                error = 1;
            }
        }

        len = 1.0f / sqrtf(len);
        v->x *= len;
        v->y *= len;
        v->z *= len;
    }

    if (len == 0.0f) {
        return 0;
    }

    return ret;
}

int math_world_to_dir(Vec3f *in, Vec3f *out, Vec3f *dir)
{
    float rotated[3];
    float horizontal = sqrtf(dir->z * dir->z + dir->x * dir->x);

    if (ABSF(horizontal) < 1e-05) {
        out->x = in->x;

        if (dir->y > 0.0f) {
            out->y = -in->z;
            out->z = in->y;
        } else {
            out->y = in->z;
            out->z = -in->y;
        }

        return 0;
    }

    rotated[0] = (in->x * dir->z - dir->x * in->z) / horizontal;
    rotated[1] = in->y * horizontal + -(in->x * dir->x + in->z * dir->z) * dir->y / horizontal;
    rotated[2] = dir->z * in->z + (in->x * dir->x + in->y * dir->y);
    out->x = rotated[0];
    out->y = rotated[1];
    out->z = rotated[2];

    return 1;
}

int math_dir_to_world(Vec3f *in, Vec3f *out, Vec3f *dir)
{
    float rotated[3];
    float horizontal = sqrtf(dir->z * dir->z + dir->x * dir->x);

    if (ABSF(horizontal) < 1e-05) {
        out->x = in->x;

        if (dir->y > 0.0f) {
            out->y = in->z;
            out->z = -in->y;
        } else {
            out->y = -in->z;
            out->z = in->y;
        }

        return 0;
    }

    rotated[0] = dir->x * in->z + (in->x * dir->z - in->y * dir->x * dir->y) / horizontal;
    rotated[1] = dir->y * in->z + in->y * horizontal;
    rotated[2] = dir->z * in->z + -(in->x * dir->x + in->y * dir->z * dir->y) / horizontal;
    out->x = rotated[0];
    out->y = rotated[1];
    out->z = rotated[2];

    return 1;
}

int math_plane_to_world(Vec3f *in, Vec3f *out, Vec3f *dir)
{
    float length = sqrtf(dir->y * dir->y + dir->x * dir->x);
    float sign = (dir->y >= 0.0f) ? 1.0f : -1.0f;

    if (ABSF(length) < 1e-05) {
        out->x = in->x;

        if (dir->z > 0.0f) {
            out->y = -in->z;
            out->z = in->y;
        } else {
            out->y = in->z;
            out->z = -in->y;
        }

        return 0;
    }

    out->x = dir->x * in->y + (in->x * dir->y - in->z * dir->z * dir->x) / length * sign;
    out->y = dir->y * in->y + (-in->x * dir->x - in->z * dir->z * dir->y) / length * sign;
    out->z = in->z * length * sign + in->y * dir->z;
    return 1;
}

int math_world_to_plane(Vec3f *in, Vec3f *out, Vec3f *dir)
{
    float length = sqrtf(dir->y * dir->y + dir->x * dir->x);
    float sign = (dir->y >= 0.0f) ? 1.0f : -1.0f;

    if (ABSF(length) < 1e-05) {
        out->x = in->x;

        if (dir->z > 0.0f) {
            out->y = in->z;
            out->z = -in->y;
        } else {
            out->y = -in->z;
            out->z = in->y;
        }

        return 0;
    }

    out->x = (in->x * dir->y - dir->x * in->y) / length * sign;
    out->y = dir->z * in->z + (in->x * dir->x + in->y * dir->y);
    out->z =
        (in->z * length + (-in->x * dir->z * dir->x - in->y * dir->z * dir->y) / length) * sign;
    return 1;
}

unsigned short math_rand(int range)
{
    float value;

    g_math_rand_state = (g_math_rand_state * 23 + 2345) % 4535;
    value = g_math_rand_state * (1.0 / 4536) * range;
    return value;
}

void math_tilt_rotation(unsigned short *rot, Vec3f *dir, unsigned short angle_x,
                        unsigned short angle_y, unsigned short angle_z)
{
    float length;
    float sign;
    float x_sin;
    float x_cos;
    float y_sin;
    float y_cos;
    float z_sin;
    float z_cos;
    float y;
    float side_len;
    float cos_ysin_z;
    float cos_ycos_z;
    float side_sin;
    float side_cos;
    float down_y;
    float up_len;
    float neg_sin_y;
    float neg_cos_y;
    float down_len;
    unsigned short old[3];

    length = sqrtf(dir->y * dir->y + dir->x * dir->x);
    sign = (dir->y >= 0.0f) ? 1.0f : -1.0f;
    old[0] = rot[0];
    old[1] = rot[1];
    old[2] = rot[2];

    rot[0] = ANGLE_HALF;
    x_sin = trig_sincos(angle_x, &x_cos);
    y_sin = trig_sincos(angle_y, &y_cos);
    z_sin = trig_sincos(angle_z, &z_cos);

    if (ABSF(length) < 1e-05) {
        if (dir->z > 0.0f) {
            cos_ysin_z = y_cos * z_sin;
            cos_ycos_z = y_cos * z_cos;
            up_len = sqrtf(y_sin * y_sin + cos_ycos_z * cos_ycos_z);
            math_tilt_rotation_pos_z(rot, cos_ysin_z, up_len, y_sin, cos_ycos_z, x_sin, x_cos,
                                     y_sin, y_cos, z_sin, z_cos);
            math_pick_nearest_rotation(rot, rot + 1, rot + 2, old[0], old[1], old[2]);
        } else {
            cos_ycos_z = y_cos * z_cos;
            neg_sin_y = -y_sin;
            neg_cos_y = -y_cos;
            down_len = sqrtf(neg_sin_y * neg_sin_y + cos_ycos_z * cos_ycos_z);
            down_y = neg_cos_y * z_sin;
            math_tilt_rotation_neg_z(rot, down_y, down_len, neg_sin_y, cos_ycos_z, x_sin, x_cos,
                                     y_sin, y_cos, z_sin, z_cos);
            math_pick_nearest_rotation(rot, rot + 1, rot + 2, old[0], old[1], old[2]);
        }
    } else {
        cos_ysin_z = y_cos * z_sin;
        y = -(dir->z * cos_ysin_z - y_sin * length * sign);
        cos_ycos_z = y_cos * z_cos;
        side_cos =
            dir->x * cos_ysin_z + (cos_ycos_z * dir->y + y_sin * dir->z * dir->x) / length * sign;
        neg_cos_y = -y_cos;
        side_sin = dir->y * cos_ysin_z
                 + (neg_cos_y * z_cos * dir->x + y_sin * dir->z * dir->y) / length * sign;
        side_len = sqrtf(side_sin * side_sin + side_cos * side_cos);
        math_tilt_rotation_any(rot, y, side_len, side_sin, side_cos, x_sin, x_cos, y_sin, y_cos,
                               z_sin, z_cos, dir, length, sign);
        math_pick_nearest_rotation(rot, rot + 1, rot + 2, old[0], old[1], old[2]);
    }
}

void math_tilt_rotation_pos_z(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                              float sin1, float cos1, float sin2, float cos2, float sin3,
                              float cos3)
{
    rot[1] = trig_atan2(y, length);

    if (ABSF(length) < 1e-05) {
#ifdef JAPAN_0
        if (length > 0.0f || (length == 0.0f && (rot[0] & ANGLE_HALF))) {
            rot[0] = 0;
            rot[2] = trig_atan2(sin1 * sin2 * cos3 - cos1 * sin3, -sin1 * cos2);
        } else {
            rot[0] = ANGLE_HALF;
            rot[2] = trig_atan2(-(sin1 * sin2 * cos3 - cos1 * sin3), -(-sin1 * cos2));
        }
#else
        rot[0] = 0;
        rot[2] = trig_atan2(-(sin1 * sin2 * cos3 - cos1 * sin3), -sin1 * cos2);
#endif
    } else {
        rot[0] = trig_atan2((sin1 * sin2 * sin3 + cos1 * cos3) / length,
                            (cos1 * sin2 * sin3 - sin1 * cos3) / length);
        rot[2] = trig_atan2(z_sin / length, z_cos / length);
    }
}

void math_tilt_rotation_neg_z(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                              float sin1, float cos1, float sin2, float cos2, float sin3,
                              float cos3)
{
    rot[1] = trig_atan2(y, length);

    if (ABSF(length) < 1e-05) {
#ifdef JAPAN_0
        if (length > 0.0f || (length == 0.0f && (rot[0] & ANGLE_HALF))) {
            rot[0] = 0;
            rot[2] = trig_atan2(sin1 * sin2 * cos3 - cos1 * sin3, sin1 * cos2);
        } else {
            rot[0] = ANGLE_HALF;
            rot[2] = trig_atan2(-(sin1 * sin2 * cos3 - cos1 * sin3), -(sin1 * cos2));
        }
#else
        rot[0] = 0;
        rot[2] = trig_atan2(-(sin1 * sin2 * cos3 - cos1 * sin3), sin1 * cos2);
#endif
    } else {
        rot[0] = trig_atan2((-sin1 * sin2 * sin3 - cos1 * cos3) / length,
                            (-cos1 * sin2 * sin3 + sin1 * cos3) / length);
        rot[2] = trig_atan2(z_sin / length, z_cos / length);
    }
}

void math_tilt_rotation_any(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                            float sin1, float cos1, float sin2, float cos2, float sin3, float cos3,
                            Vec3f *dir, float dir_len, float sign)
{
    float sine;
    float cosine;

    rot[1] = trig_atan2(y, length);

    if (ABSF(length) < 1e-05) {
#ifdef JAPAN_0
        sine = dir->x * (sin1 * sin2 * sin3 + cos1 * cos3)
             + ((sin1 * sin2 * cos3 - cos1 * sin3) * dir->y - sin1 * cos2 * dir->z * dir->x)
                   / dir_len * sign;
#else
        length = dir->x * (sin1 * sin2 * sin3 + cos1 * cos3)
               + ((sin1 * sin2 * cos3 - cos1 * sin3) * dir->y - sin1 * cos2 * dir->z * dir->x)
                     / dir_len * sign;
#endif

        cosine = dir->y * (sin1 * sin2 * sin3 + cos1 * cos3)
               + (-(sin1 * sin2 * cos3 - cos1 * sin3) * dir->x - sin1 * cos2 * dir->z * dir->y)
                     / dir_len * sign;
#ifdef JAPAN_0
        if (length > 0.0f || (length == 0.0f && (rot[0] & ANGLE_HALF))) {
            rot[0] = 0;
            rot[2] = trig_atan2(sine, cosine);
        } else {
            rot[0] = ANGLE_HALF;
            rot[2] = trig_atan2(-sine, -cosine);
        }
#else
        rot[0] = 0;
        rot[2] = trig_atan2(-length, cosine);
#endif
    } else {
        sine = dir->z * (sin1 * sin2 * sin3 + cos1 * cos3) + sin1 * cos2 * dir_len * sign;
        cosine = dir->z * (cos1 * sin2 * sin3 - sin1 * cos3) + cos1 * cos2 * dir_len * sign;
        rot[0] = trig_atan2(sine / length, cosine / length);
        rot[2] = trig_atan2(z_sin / length, z_cos / length);
    }
}

void math_solid_to_mtx(float m[4][4], ObjSolid *obj)
{
    g_math_solid_rx = ANGLE_NO_BILLBOARD(obj->rx);
    g_math_solid_ry = ANGLE_NO_BILLBOARD(obj->ry);
    g_math_solid_rz = ANGLE_NO_BILLBOARD(obj->rz);
    math_mtx_transform(m, obj->tx, obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx, obj->sy,
                       obj->sz);
}

void math_solid_to_inverse_mtx(float m[4][4], ObjSolid *obj)
{
    math_mtx_transform_inverse(m, obj->tx, obj->ty, obj->tz, obj->rx, obj->ry, obj->rz, obj->sx,
                               obj->sy, obj->sz);
}

void math_mtx_scale(float m[4][4], float x, float y, float z)
{
    m[0][0] = x;
    m[1][1] = y;
    m[2][2] = z;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][3] = 0.0f;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

void math_mtx_translate(float m[4][4], float x, float y, float z)
{
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] = m[1][3] = m[2][0] = m[2][1] = m[2][3] = 0.0f;
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
}

void math_mtx_rotate(float (*mf)[4], unsigned short rx, unsigned short ry, unsigned short rz)
{
    float sx, cx, sy, cy, sz, cz;
    float cxsy, sxsy;
    int pad[4];

    rx = (rx == ANGLE_BILLBOARD) ? 0 : rx;
    ry = (ry == ANGLE_BILLBOARD) ? 0 : ry;
    rz = (rz == ANGLE_BILLBOARD) ? 0 : rz;
    sx = trig_sincos(rx, &cx);
    sy = trig_sincos(ry, &cy);
    sz = trig_sincos(rz, &cz);
    cxsy = cx * sy;
    sxsy = sx * sy;

    mf[0][0] = cy * cz;
    mf[0][1] = cy * sz;
    mf[0][2] = -sy;
    mf[1][0] = sxsy * cz - cx * sz;
    mf[1][1] = sxsy * sz + cx * cz;
    mf[1][2] = sx * cy;
    mf[2][0] = cxsy * cz + sx * sz;
    mf[2][1] = cxsy * sz - sx * cz;
    mf[2][2] = cx * cy;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][0] = 0.0f;
    mf[3][1] = 0.0f;
    mf[3][2] = 0.0f;
    mf[3][3] = 1.0f;
}

void math_mtx_rotate_inverse(float (*mf)[4], unsigned short rx, unsigned short ry,
                             unsigned short rz)
{
    float sx, cx, sy, cy, sz, cz;
    float cxsy, sxsy;
    int pad[4];

    rx = (rx == ANGLE_BILLBOARD) ? 0 : rx;
    ry = (ry == ANGLE_BILLBOARD) ? 0 : ry;
    rz = (rz == ANGLE_BILLBOARD) ? 0 : rz;
    sx = trig_sincos(rx, &cx);
    sy = trig_sincos(ry, &cy);
    sz = trig_sincos(rz, &cz);
    cxsy = cx * sy;
    sxsy = sx * sy;

    mf[0][0] = cy * cz;
    mf[1][0] = cy * sz;
    mf[2][0] = -sy;
    mf[0][1] = sxsy * cz - cx * sz;
    mf[1][1] = sxsy * sz + cx * cz;
    mf[2][1] = sx * cy;
    mf[0][2] = cxsy * cz + sx * sz;
    mf[1][2] = cxsy * sz - sx * cz;
    mf[2][2] = cx * cy;
    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][0] = 0.0f;
    mf[3][1] = 0.0f;
    mf[3][2] = 0.0f;
    mf[3][3] = 1.0f;
}

void math_mtx_rotate_x(float m[4][4], unsigned short angle)
{
    float sin;
    float cos;

    angle = ANGLE_NO_BILLBOARD(angle);
    sin = trig_sincos(angle, &cos);
    m[1][1] = cos;
    m[1][2] = sin;
    m[2][1] = -sin;
    m[2][2] = cos;
    m[0][1] = m[0][2] = m[1][0] = m[2][0] = m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] =
        m[3][2] = 0.0f;
    m[0][0] = m[3][3] = 1.0f;
}

void math_mtx_rotate_y(float m[4][4], unsigned short angle)
{
    float sin;
    float cos;

    angle = ANGLE_NO_BILLBOARD(angle);
    sin = trig_sincos(angle, &cos);
    m[0][0] = cos;
    m[0][2] = -sin;
    m[2][0] = sin;
    m[2][2] = cos;
    m[0][1] = m[1][0] = m[1][2] = m[2][1] = m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] =
        m[3][2] = 0.0f;
    m[1][1] = m[3][3] = 1.0f;
}

void math_mtx_rotate_z(float m[4][4], unsigned short angle)
{
    float sin;
    float cos;

    angle = ANGLE_NO_BILLBOARD(angle);
    sin = trig_sincos(angle, &cos);
    m[0][0] = cos;
    m[0][1] = sin;
    m[1][0] = -sin;
    m[1][1] = cos;
    m[0][2] = m[1][2] = m[2][0] = m[2][1] = m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] =
        m[3][2] = 0.0f;
    m[2][2] = m[3][3] = 1.0f;
}

void math_mtx_transform(float m[4][4], float x, float y, float z, unsigned short rot_x,
                        unsigned short rot_y, unsigned short rot_z, float scale_x, float scale_y,
                        float scale_z)
{
    float sin_x;
    float cos_x;
    float sin_y;
    float cos_y;
    float sin_z;
    float cos_z;
    float cos_xsin_y;
    float sin_xsin_y;

    rot_x = ANGLE_NO_BILLBOARD(rot_x);
    rot_y = ANGLE_NO_BILLBOARD(rot_y);
    rot_z = ANGLE_NO_BILLBOARD(rot_z);
    sin_x = trig_sincos(rot_x, &cos_x);
    sin_y = trig_sincos(rot_y, &cos_y);
    sin_z = trig_sincos(rot_z, &cos_z);
    cos_xsin_y = cos_x * sin_y;
    sin_xsin_y = sin_x * sin_y;

    m[0][0] = cos_y * cos_z;
    m[0][1] = cos_y * sin_z;
    m[0][2] = -sin_y;
    m[1][0] = sin_xsin_y * cos_z - cos_x * sin_z;
    m[1][1] = sin_xsin_y * sin_z + cos_x * cos_z;
    m[1][2] = sin_x * cos_y;
    m[2][0] = cos_xsin_y * cos_z + sin_x * sin_z;
    m[2][1] = cos_xsin_y * sin_z - sin_x * cos_z;
    m[2][2] = cos_x * cos_y;
    m[3][0] = x;
    m[3][1] = y;
    m[3][2] = z;
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][3] = 1.0f;

    if (scale_x != 1.0f) {
        m[0][0] *= scale_x;
        m[0][1] *= scale_x;
        m[0][2] *= scale_x;
    }

    if (scale_y != 1.0f) {
        m[1][0] *= scale_y;
        m[1][1] *= scale_y;
        m[1][2] *= scale_y;
    }

    if (scale_z != 1.0f) {
        m[2][0] *= scale_z;
        m[2][1] *= scale_z;
        m[2][2] *= scale_z;
    }
}

void math_mtx_transform_inverse(float m[4][4], float x, float y, float z, unsigned short rot_x,
                                unsigned short rot_y, unsigned short rot_z, float scale_x,
                                float scale_y, float scale_z)
{
    float sin_x;
    float cos_x;
    float sin_y;
    float cos_y;
    float sin_z;
    float cos_z;
    float cos_xsin_y;
    float sin_xsin_y;

    rot_x = (rot_x == ANGLE_BILLBOARD) ? 0 : ANGLE_FULL - rot_x;
    rot_y = (rot_y == ANGLE_BILLBOARD) ? 0 : ANGLE_FULL - rot_y;
    rot_z = (rot_z == ANGLE_BILLBOARD) ? 0 : ANGLE_FULL - rot_z;
    sin_x = trig_sincos(rot_x, &cos_x);
    sin_y = trig_sincos(rot_y, &cos_y);
    sin_z = trig_sincos(rot_z, &cos_z);
    cos_xsin_y = cos_x * sin_y;
    sin_xsin_y = sin_x * sin_y;

    m[0][0] = cos_y * cos_z;
    m[0][1] = sin_xsin_y * cos_z + cos_x * sin_z;
    m[0][2] = -cos_xsin_y * cos_z + sin_x * sin_z;
    m[1][0] = -cos_y * sin_z;
    m[1][1] = -sin_xsin_y * sin_z + cos_x * cos_z;
    m[1][2] = cos_xsin_y * sin_z + sin_x * cos_z;
    m[2][0] = sin_y;
    m[2][1] = -sin_x * cos_y;
    m[2][2] = cos_x * cos_y;
    m[3][0] = x * m[0][0] + y * m[1][0] + m[2][0] * z;
    m[3][1] = x * m[0][1] + y * m[1][1] + m[2][1] * z;
    m[3][2] = x * m[0][2] + y * m[1][2] + m[2][2] * z;
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    m[3][3] = 1.0f;

    if (scale_x != 1.0f) {
        scale_x = 1.0f / scale_x;
        m[0][0] *= scale_x;
        m[1][0] *= scale_x;
        m[2][0] *= scale_x;
        m[3][0] *= scale_x;
    }

    if (scale_y != 1.0f) {
        scale_y = 1.0f / scale_y;
        m[0][1] *= scale_y;
        m[1][1] *= scale_y;
        m[2][1] *= scale_y;
        m[3][1] *= scale_y;
    }

    if (scale_z != 1.0f) {
        scale_z = 1.0f / scale_z;
        m[0][2] *= scale_z;
        m[1][2] *= scale_z;
        m[2][2] *= scale_z;
        m[3][2] *= scale_z;
    }
}

void math_mtx_decompose(float *x, float *y, float *z, unsigned short *rot_x, unsigned short *rot_y,
                        unsigned short *rot_z, float *scale_x, float *scale_y, float *scale_z,
                        float m[4][4])
{
    float tmp_x;
    float tmp_y;
    float tmp_z;
    float tmp_scale_x;
    float tmp_scale_y;
    float tmp_scale_z;
    unsigned short tmp_rot_x;
    unsigned short tmp_rot_y;
    unsigned short tmp_rot_z;
    float length;
    unsigned short old[3];

    if (x == NULL) {
        x = &tmp_x;
    }
    if (y == NULL) {
        y = &tmp_y;
    }
    if (z == NULL) {
        z = &tmp_z;
    }
    if (rot_x == NULL) {
        rot_x = &tmp_rot_x;
    }
    if (rot_y == NULL) {
        rot_y = &tmp_rot_y;
    }
    if (rot_z == NULL) {
        rot_z = &tmp_rot_z;
    }
    if (scale_x == NULL) {
        scale_x = &tmp_scale_x;
    }
    if (scale_y == NULL) {
        scale_y = &tmp_scale_y;
    }
    if (scale_z == NULL) {
        scale_z = &tmp_scale_z;
    }

    old[0] = *rot_x;
    old[1] = *rot_y;
    old[2] = *rot_z;

    *rot_x = ANGLE_HALF;
    *x = m[3][0];
    *y = m[3][1];
    *z = m[3][2];
    *scale_x = sqrtf(m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2]);
    *scale_y = sqrtf(m[1][0] * m[1][0] + m[1][1] * m[1][1] + m[1][2] * m[1][2]);
    *scale_z = sqrtf(m[2][0] * m[2][0] + m[2][1] * m[2][1] + m[2][2] * m[2][2]);

    if (*scale_x != 0.0f) {
        m[0][0] /= *scale_x;
        m[0][1] /= *scale_x;
        m[0][2] /= *scale_x;
    }

    if (*scale_y != 0.0f) {
        m[1][0] /= *scale_y;
        m[1][1] /= *scale_y;
        m[1][2] /= *scale_y;
    }

    if (*scale_z != 0.0f) {
        m[2][0] /= *scale_z;
        m[2][1] /= *scale_z;
        m[2][2] /= *scale_z;
    }

    length = sqrtf(m[0][0] * m[0][0] + m[0][1] * m[0][1]);
    math_mtx_get_rotation(rot_x, rot_y, rot_z, length, m);
    math_pick_nearest_rotation(rot_x, rot_y, rot_z, old[0], old[1], old[2]);
}

void math_mtx_get_rotation(unsigned short *rot_x, unsigned short *rot_y, unsigned short *rot_z,
                           float length, float m[4][4])
{
    *rot_y = trig_atan2(-m[0][2], length);

    if (ABSF(length) < 1e-05) {
        if (length > 0.0f || (length == 0.0f && (*rot_x & ANGLE_HALF))) {
            *rot_x = 0;
            *rot_z = trig_atan2(-m[1][0], m[1][1]);
        } else {
            *rot_x = ANGLE_HALF;
            *rot_z = trig_atan2(m[1][0], -m[1][1]);
        }
    } else {
        *rot_x = trig_atan2(m[1][2] / length, m[2][2] / length);
        *rot_z = trig_atan2(m[0][1] / length, m[0][0] / length);
    }
}

void math_mtx_multiply(float a[4][4], float b[4][4])
{
    float m[4][4];

    m[0][0] = a[0][0] * b[0][0] + a[1][0] * b[0][1] + a[2][0] * b[0][2];
    m[0][1] = a[0][1] * b[0][0] + a[1][1] * b[0][1] + a[2][1] * b[0][2];
    m[0][2] = a[0][2] * b[0][0] + a[1][2] * b[0][1] + a[2][2] * b[0][2];
    m[1][0] = a[0][0] * b[1][0] + a[1][0] * b[1][1] + a[2][0] * b[1][2];
    m[1][1] = a[0][1] * b[1][0] + a[1][1] * b[1][1] + a[2][1] * b[1][2];
    m[1][2] = a[0][2] * b[1][0] + a[1][2] * b[1][1] + a[2][2] * b[1][2];
    m[2][0] = a[0][0] * b[2][0] + a[1][0] * b[2][1] + a[2][0] * b[2][2];
    m[2][1] = a[0][1] * b[2][0] + a[1][1] * b[2][1] + a[2][1] * b[2][2];
    m[2][2] = a[0][2] * b[2][0] + a[1][2] * b[2][1] + a[2][2] * b[2][2];
    m[3][0] = a[0][0] * b[3][0] + a[1][0] * b[3][1] + a[2][0] * b[3][2] + a[3][0] * b[3][3];
    m[3][1] = a[0][1] * b[3][0] + a[1][1] * b[3][1] + a[2][1] * b[3][2] + a[3][1] * b[3][3];
    m[3][2] = a[0][2] * b[3][0] + a[1][2] * b[3][1] + a[2][2] * b[3][2] + a[3][2] * b[3][3];

    b[0][0] = m[0][0];
    b[0][1] = m[0][1];
    b[0][2] = m[0][2];
    b[1][0] = m[1][0];
    b[1][1] = m[1][1];
    b[1][2] = m[1][2];
    b[2][0] = m[2][0];
    b[2][1] = m[2][1];
    b[2][2] = m[2][2];
    b[3][0] = m[3][0];
    b[3][1] = m[3][1];
    b[3][2] = m[3][2];
    b[0][3] = b[1][3] = b[2][3] = 0.0f;
    b[3][3] = 1.0f;
}

void math_mtx_to_fixed(float mf[4][4], Mtx *m)
{
    int i;
    int e1;
    int e2;
    long *ai;
    long *af;

    ai = &m->m[0][0];
    af = &m->m[2][0];

    for (i = 0; i < 4; i++) {
        e1 = FTOFIX32(mf[i][0]);
        e2 = FTOFIX32(mf[i][1]);
        *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
        *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        e1 = FTOFIX32(mf[i][2]);
        e2 = FTOFIX32(mf[i][3]);
        *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
        *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    }
}

void math_pick_nearest_rotation(unsigned short *x, unsigned short *y, unsigned short *z,
                                unsigned short tx, unsigned short ty, unsigned short tz)
{
    unsigned short dist;
    unsigned short alt;
    unsigned short diff;
    unsigned short alt_x;
    unsigned short alt_y;
    unsigned short alt_z;

    diff = ANGLE_DIST(*x, tx);
    dist = diff;
    diff = ANGLE_DIST(*y, ty);
    dist += diff;
    diff = ANGLE_DIST(*z, tz);
    dist += diff;
    alt_x = *x;
    alt_y = *y;
    alt_z = *z;
    math_flip_rotation(&alt_x, &alt_y, &alt_z);
    diff = ANGLE_DIST(alt_x, tx);
    alt = diff;
    diff = ANGLE_DIST(alt_y, ty);
    alt += diff;
    diff = ANGLE_DIST(alt_z, tz);
    alt += diff;

    if (alt <= dist) {
        *x = alt_x;
        *y = alt_y;
        *z = alt_z;
    }
}

void math_flip_rotation(unsigned short *x, unsigned short *y, unsigned short *z)
{
    *y = (ANGLE_HALF - *y) & ANGLE_MASK;
    *x = (*x + ANGLE_HALF) & ANGLE_MASK;
    *z = (*z + ANGLE_HALF) & ANGLE_MASK;
}
