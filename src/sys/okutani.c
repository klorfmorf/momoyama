/*
 * Author: Tomoharu Okutani (likely)
 */

#include "sys/okutani.h"
#include "math_types.h"
#include "sys/anime.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/kirakira/kirakira.h"

// clang-format off

// <<<<< data >>>>>
unsigned int g_okutani_tex_segments[4] = {
    0x00000003, 0x00000004, 0x00000005, 0x00000000,
};

Gfx g_okutani_kiran_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetPrimColor(0, 0, 0xFF, 0xFF, 0xFF, 0x00),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
int g_okutani_rand_state[4];

// clang-format on

ObjSolid *okutani_add_solid(Task *task, unsigned int id, Gfx *gfx, float x, float y, float z,
                            unsigned short rot_x, unsigned short rot_y, unsigned short rot_z,
                            float scale_x, float scale_y, float scale_z, unsigned short wave0,
                            unsigned short wave1)
{
    ObjSolid *obj = (ObjSolid *)obj_alloc_back(task, OBJ_KIND_SOLID, 1);

    if (task != NULL && obj != NULL) {
        obj->AModel = id;
        obj->init_glist = gfx;
        obj->tx = x;
        obj->ty = y;
        obj->tz = z;
        obj->rx = rot_x;
        obj->ry = rot_y;
        obj->rz = rot_z;
        obj->sx = scale_x;
        obj->sy = scale_y;
        obj->sz = scale_z;
        obj->hidden = 0;
        obj->cull = 0;
        obj->sibling = NULL;
        obj->child = NULL;
        obj->ani_fg = 0;
        obj->ani_tm = 0;
        obj->time = obj->cull_size[0] = obj->cull_size[1] = obj->blend = 0.0f;
        obj->SegWave[0].wave_no = wave0;
        obj->SegWave[1].wave_no = wave1;
        obj->SegWave[2].wave_no = g_sys->common_wave_no;
        obj->SegWave[3].wave_no = 0;
        obj->SegWave[4].wave_no = 0;
        obj->SegWave[5].wave_no = 0;

        wave_uty_set_solid_segments(obj);
        return obj;
    }

    return NULL;
}

void okutani_copy_solid_transform(ObjSolid *src, ObjSolid *dst)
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
    dst->hidden = src->hidden;
}

int okutani_rand(int range)
{
    float value;

    g_okutani_rand_state[0] = (g_okutani_rand_state[0] * 23 + 2345) % 4535;
    value = 1.0 / 4536 * g_okutani_rand_state[0] * range;
    return value;
}

int okutani_rand_bool(void)
{
    if (okutani_rand(100) >= 50) {
        return 1;
    }

    return 0;
}

Gfx *okutani_set_prim_color(Task *task, Gfx *dl, int r, int g, int b, int a)
{
    Gfx *list = (Gfx *)&task->BSbuf16U;
    Gfx *gfx = list;

    gSPDisplayList(gfx++, dl);
    gDPSetPrimColor(gfx++, 0, 0, r, g, b, a);
    gSPEndDisplayList(gfx++);
    osWritebackDCache(list, (unsigned char *)gfx - (unsigned char *)list);

    return list;
}

Gfx *okutani_set_prim_color_2(Task *task, Gfx *dl, int r, int g, int b, int a)
{
    Gfx *list = (Gfx *)&task->BSbuf08U;
    Gfx *gfx = list;

    gSPDisplayList(gfx++, dl);
    gDPSetPrimColor(gfx++, 0, 0, r, g, b, a);
    gSPEndDisplayList(gfx++);
    osWritebackDCache(list, (unsigned char *)gfx - (unsigned char *)list);

    return list;
}

Gfx *okutani_set_env_color(Task *task, Gfx *dl, int r, int g, int b, int a)
{
    Gfx *list = (Gfx *)&task->BSbuf16U;
    Gfx *gfx = list;

    gSPDisplayList(gfx++, dl);
    gDPSetEnvColor(gfx++, r, g, b, a);
    gSPEndDisplayList(gfx++);
    osWritebackDCache(list, (unsigned char *)gfx - (unsigned char *)list);

    return list;
}

Gfx *okutani_set_env_color_2(Task *task, Gfx *dl, int r, int g, int b, int a)
{
    Gfx *list = (Gfx *)&task->BSbuf08U;
    Gfx *gfx = list;

    gSPDisplayList(gfx++, dl);
    gDPSetEnvColor(gfx++, r, g, b, a);
    gSPEndDisplayList(gfx++);
    osWritebackDCache(list, (unsigned char *)gfx - (unsigned char *)list);

    return list;
}

Gfx *okutani_set_prim_env_color(Task *task, Gfx *dl, int prim_r, int prim_g, int prim_b, int prim_a,
                                int env_r, int env_g, int env_b, int env_a)
{
    Gfx *list = (Gfx *)&task->BSbuf14U;
    Gfx *gfx = list;

    gSPDisplayList(gfx++, dl);
    gDPSetPrimColor(gfx++, 0, 0, prim_r, prim_g, prim_b, prim_a);
    gDPSetEnvColor(gfx++, env_r, env_g, env_b, env_a);
    gSPEndDisplayList(gfx++);
    osWritebackDCache(list, (unsigned char *)gfx - (unsigned char *)list);

    return list;
}

void okutani_set_anim(ObjSolid *obj, unsigned int id, unsigned char frame_count,
                      unsigned short wave_no)
{
    obj->AModel = id;
    obj->time = 0.0f;
    obj->Oseg_frames = frame_count;
    obj->SegWave[0].wave_no = wave_no;
    wave_uty_set_solid_segments(obj);
}

void okutani_init_tex_anim(ObjSolid *obj, unsigned int *images, int i)
{
    unsigned int image = images[0];

    obj->Oseg_timer[i] = 0;
    obj->Oseg_index[i] = 0;
    obj->SegWave[g_okutani_tex_segments[i]].data = obj->SegWave[0].data + image - WAVE_SEGMENT_ADDR;
}

int okutani_step_tex_anim(ObjSolid *obj, unsigned int *images, int i, unsigned char count,
                          unsigned char delay)
{
    int wrapped = 0;
    unsigned char frame;
    unsigned int image;

    if (++obj->Oseg_timer[i] > delay) {
        frame = ++obj->Oseg_index[i];
        if (frame >= count) {
            wrapped = 1;
            frame = obj->Oseg_index[i] = 0;
        }

        image = images[frame];
        obj->Oseg_timer[i] = 0;
        obj->SegWave[g_okutani_tex_segments[i]].data =
            obj->SegWave[0].data + image - WAVE_SEGMENT_ADDR;
    }

    return wrapped;
}

void okutani_set_tex_anim_frame(ObjSolid *obj, unsigned int *images, int i, unsigned char frame)
{
    unsigned int image;

    obj->Oseg_timer[i] = 0;
    obj->Oseg_index[i] = frame;
    image = images[obj->Oseg_index[i]];
    obj->SegWave[g_okutani_tex_segments[i]].data = obj->SegWave[0].data + image - WAVE_SEGMENT_ADDR;
}

unsigned short okutani_angle_to(float x1, float y1, float x2, float y2)
{
    return trig_atan2(y1 - y2, x1 - x2) & ANGLE_MASK;
}

int okutani_set_vel(float speed, unsigned short pitch, unsigned short yaw, Task *task)
{
    float horizontal;

    task->BSvy = ABSF(speed) * trig_sin(pitch);
    horizontal = ABSF(speed) * trig_cos(pitch);
    task->BSvx = trig_sin(yaw) * horizontal;
    task->BSvz = trig_cos(yaw) * horizontal;

    return 1;
}

int okutani_set_vel_to(float length, float x, float y, float z, Task *task)
{
    float dx;
    float dy;
    float dz;
    float dy2;
    float dz2;
    float length2;
    float dist2;
    ObjSolid *obj = (ObjSolid *)task->obj_head;

    dx = x - obj->tx;
    dy = y - obj->ty;
    dz = z - obj->tz;
    dy2 = dy * dy;
    dz2 = dz * dz;
    length2 = length * length;
    dist2 = dx * dx + dy2 + dz2;
    task->BSvx = _nsqrtf(dx * dx * length2 / dist2);

    if (dx < 0.0f) {
        task->BSvx = -task->BSvx;
    }

    task->BSvy = _nsqrtf(dy2 * length2 / dist2);

    if (dy < 0.0f) {
        task->BSvy = -task->BSvy;
    }

    task->BSvz = _nsqrtf(dz2 * length2 / dist2);

    if (dz < 0.0f) {
        task->BSvz = -task->BSvz;
    }

    return 1;
}

int okutani_calc_vel_to(float length, float x, float y, float z, float *out_x, float *out_y,
                        float *out_z)
{
    float dx = x - *out_x;
    float dy = y - *out_y;
    float dz = z - *out_z;
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float length2 = length * length;
    float dist2 = dx * dx + dy2 + dz2;

    *out_x = _nsqrtf(dx * dx * length2 / dist2);

    if (dx < 0.0f) {
        *out_x = -*out_x;
    }

    *out_y = _nsqrtf(dy2 * length2 / dist2);

    if (dy < 0.0f) {
        *out_y = -*out_y;
    }

    *out_z = _nsqrtf(dz2 * length2 / dist2);

    if (dz < 0.0f) {
        *out_z = -*out_z;
    }

    return 1;
}

int okutani_polar_to_xy(float radius, unsigned short angle, float *out_cos, float *out_sin)
{
    *out_cos = trig_cos(angle) * radius;
    *out_sin = trig_sin(angle) * radius;
    return 1;
}

int okutani_polar_to_xyz(float radius, unsigned short yaw, unsigned short pitch, float *out_x,
                         float *out_y, float *out_z)
{
    okutani_polar_to_xy(radius, yaw, out_z, out_y);
    pitch = ANGLE_FULL - (pitch & ANGLE_MASK);
    okutani_polar_to_xy(*out_z, pitch, out_x, out_z);
    return 1;
}

int okutani_set_solid_polar(float radius, unsigned short yaw, unsigned short pitch, ObjSolid *obj)
{
    okutani_polar_to_xy(radius, yaw, &obj->tz, &obj->ty);
    pitch = ANGLE_FULL - (pitch & ANGLE_MASK);
    okutani_polar_to_xy(obj->tz, pitch, &obj->tx, &obj->tz);
    return 1;
}

int okutani_rotate_xz(unsigned short angle, float x, float z, float *out_x, float *out_z)
{
    angle &= ANGLE_MASK;
    *out_x = x * trig_cos(angle) + trig_sin(angle) * z;
    *out_z = -(x * trig_sin(angle)) + trig_cos(angle) * z;
    return 1;
}

int okutani_rotate_xyz(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z, float *x,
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

    return 1;
}

unsigned short okutani_solid_pitch_to(float y, float z, ObjSolid *obj)
{
    float dy = y - obj->ty;
    float dz = z - obj->tz;

    return (ANGLE_FULL - trig_atan2(dy, dz)) & ANGLE_MASK;
}

unsigned short okutani_solid_yaw_to(float x, float z, ObjSolid *obj)
{
    float dx = x - obj->tx;
    float dz = z - obj->tz;

    return trig_atan2(dx, dz) & ANGLE_MASK;
}

unsigned short okutani_solid_roll_to(float x, float y, ObjSolid *obj)
{
    float dx = x - obj->tx;
    float dy = y - obj->ty;

    return trig_atan2(dy, dx) & ANGLE_MASK;
}

unsigned short okutani_roll_to(float x1, float y1, float x2, float y2)
{
    return trig_atan2(y1 - y2, x1 - x2) & ANGLE_MASK;
}

unsigned short okutani_pitch_to(float x1, float y1, float x2, float y2)
{
    return (ANGLE_FULL - trig_atan2(x1 - x2, y1 - y2)) & ANGLE_MASK;
}

unsigned short okutani_yaw_to(float x1, float y1, float x2, float y2)
{
    return trig_atan2(x1 - x2, y1 - y2) & ANGLE_MASK;
}

void okutani_turn_solid_to(float x, float y, float z, ObjSolid *obj)
{
    float dx = x - obj->tx;
    float dy = y - obj->ty;
    float dz = z - obj->tz;
    float dist = _nsqrtf(dx * dx + dz * dz);

    obj->rx = (ANGLE_FULL - trig_atan2(dy, ABSF(dist))) & ANGLE_MASK;
    obj->ry = trig_atan2(dx, dz);
}

void okutani_pitch_yaw_to(float x1, float y1, float z1, float x2, float y2, float z2,
                          unsigned short *pitch, unsigned short *yaw)
{
    float dx = x1 - x2;
    float dy = y1 - y2;
    float dz = z1 - z2;
    float dist = _nsqrtf(dx * dx + dz * dz);
    int angle;

    angle = trig_atan2(dy, ABSF(dist));
    *pitch = (ANGLE_FULL - angle) & ANGLE_MASK;
    *yaw = trig_atan2(dx, dz);
}

void okutani_reverse_pitch_yaw(unsigned short *pitch, unsigned short *yaw)
{
    *yaw += ANGLE_HALF;

    if (*yaw >= ANGLE_FULL) {
        *yaw -= ANGLE_FULL;
    }

    *pitch = ANGLE_FULL - *pitch;
    if (*pitch >= ANGLE_FULL) {
        *pitch -= ANGLE_FULL;
    }
}

float okutani_task_dist(Task *a, Task *b)
{
    ObjSolid *model_a = (ObjSolid *)a->obj_head;
    ObjSolid *model_b = (ObjSolid *)b->obj_head;
    float dx = model_b->tx - model_a->tx;
    float dy = model_b->ty - model_a->ty;
    float dz = model_b->tz - model_a->tz;

    return _nsqrtf(dx * dx + dy * dy + dz * dz);
}

float okutani_solid_dist(ObjSolid *a, ObjSolid *b)
{
    float dx = b->tx - a->tx;
    float dy = b->ty - a->ty;
    float dz = b->tz - a->tz;

    return _nsqrtf(dx * dx + dy * dy + dz * dz);
}

float okutani_solid_dist_xz(ObjSolid *a, ObjSolid *b)
{
    float dx = b->tx - a->tx;
    float dz = b->tz - a->tz;

    return _nsqrtf(dx * dx + dz * dz);
}

float okutani_dist(float x1, float y1, float z1, float x2, float y2, float z2)
{
    float dx = x1 - x2;
    float dy = y1 - y2;
    float dz = z1 - z2;

    return _nsqrtf(dx * dx + dy * dy + dz * dz);
}

void okutani_align_solid(ObjSolid *obj, float x, float y, float z, unsigned short roll)
{
    Vec3f dir;

    dir.x = x;
    dir.y = y;
    dir.z = z;
    math_normalize(&dir);
    math_tilt_rotation(&obj->rx, &dir, 0, roll, 0);
}

int okutani_create_kiran(Task *parent, float x, float y, float z, float growth, float scale,
                         unsigned char priority, unsigned char priority_2)
{
    Task *task;
    ObjSolid *second;
    Obj *head;

    task = tsk_create_model_last_from(
        parent, okutani_kiran_main, (unsigned int)g_kirakira_anim_48 + ANIME_KIND_ANIME,
        g_okutani_kiran_dl, x, y, z, 0, 0, 0, scale, scale, scale, WAVE_KIRAKIRA, 0);
    if (task != NULL) {
        head = task->obj_head;
        task->BSbuf00_fl = growth;
        head->pri = priority;

        second = okutani_add_solid(task, ANIME_MODEL(g_kirakira_dl_170), g_okutani_kiran_dl, x, y,
                                   z, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, scale,
                                   scale, scale, WAVE_KIRAKIRA, 0);
        if (second != NULL) {
            second->header.pri = priority_2;
        }

        okutani_set_kiran_alpha(task, 0x20);
    }
}

void okutani_kiran_main(Task *task, ObjSolid *obj)
{
    float alpha;

    obj->time += task->BSbuf00_fl;
    PRINTF(("KIRAN ANIME TIME = %f\n", obj->time));

    if (19.0f < obj->time) {
        tsk_kill_self_and_children();
    } else {
        alpha = 255.0 * trig_sin(obj->time * 25.6);
        okutani_set_kiran_alpha(task, alpha);
    }
}

void okutani_set_kiran_alpha(Task *task, unsigned char alpha)
{
    ObjSolid *first = (ObjSolid *)task->obj_head;
    ObjSolid *second = (ObjSolid *)first->header.next;
    Gfx *list;

    if (first != NULL) {
        list = okutani_set_env_color(task, g_okutani_kiran_dl, 0x20, 0x20, 0xFF, alpha);
        first->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    if (second != NULL) {
        list = okutani_set_env_color_2(task, g_okutani_kiran_dl, 0x60, 0x60, 0xFF, alpha);
        second->init_glist = (Gfx *)((unsigned int)list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }
}
