#ifndef SYS_ANIME_H
#define SYS_ANIME_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/wave_uty.h"

#define ANIME_KIND_MASK    0x70000000
#define ANIME_MODEL(list)  ((unsigned int)(list) + ANIME_KIND_MODEL)
#define ANIME_SHADOW       0x00000001
#define ANIME_REF_MASK     0x8FFFFFFE
#define ANIME_ADDR_MASK    0x8FFFFFFF
#define ANIME_GLIST_LOOKAT 0x10000000
#define ANIME_GLIST_COPY   0x20000000
#define ANIME_GLIST_RELOAD 0x40000000

#define ANIME_WRITEBACK(start, end)                                                 \
    osWritebackDCache((void *)((unsigned int)(start) & ANIME_ADDR_MASK),            \
                      (unsigned int)(end) & ANIME_ADDR_MASK - (unsigned int)(start) \
                          & ANIME_ADDR_MASK)

#define ANIME_COPY_GLIST(list, flags) ((Gfx *)((unsigned int)(list) | (flags) | ANIME_GLIST_COPY))
#define ANIME_NO_MODEL                0x0FFFFF00
#define ANIME_HDR_LOCAL(hdr)          (((hdr) / 0x80000000) & 1)
#define ANIME_HDR_CAMERAS(hdr)        (((hdr) >> 28) & 7)
#define ANIME_HDR_LIGHTS(hdr)         (((hdr) >> 24) & 0xF)
#define ANIME_HDR_ROOTS(hdr)          (((hdr) >> 8) & 0x7FFF)
#define ANIME_HDR_FRAMES(hdr)         ((hdr) & 0xFF)
#define ANIME_ROT_BILLBOARD           0x4000
#define ANIME_TRACK_MASK              0xBFFF
#define ANIME_TRACK_CONST_MIN         0xA000
#define ANIME_TRACK_CONST_BIAS        0xB000
#define ANIME_TRACK_FIXED             0x8000
#define ANIME_TRACK_IDX_MASK          0x7FFF
#define ANIME_TARGET_MASK             0xF0000000
#define ANIME_TARGET_NTH_JOINT        0xF0000000
#define ANIME_TARGET_NTH_ROOT         0xE0000000
#define ANIME_REF_SOLID(solid, v)                                                             \
    ((g_anime_cur_ref = (v))                                                                  \
         ? ((g_anime_cur_ref & K0BASE) ? g_anime_cur_ref                                      \
            : (g_anime_cur_ref > WAVE_SEGMENT_ADDR)                                           \
                ? (solid)->SegWave[((g_anime_cur_ref >> 24) & 0xF) - WAVE_SEGMENT_FIRST].data \
                      + (g_anime_cur_ref & WAVE_OFFSET_MASK)                                  \
                : (solid)->SegWave[0].data + (g_anime_cur_ref & WAVE_OFFSET_MASK))            \
         : 0)
#define ANIME_REF(v)         ANIME_REF_SOLID(g_anime_cur_solid, v)
#define ANIME_KEY(i)         (g_anime_cur_keys[i])
#define ANIME_JOINT_AT(j, i) ((AnimeJoint *)((int)(j) + (i) * 0x18))
#define ANIME_NEGATE_IF_BILLBOARD(ra, rb, c) \
    ((ra) == ANGLE_BILLBOARD || (rb) == ANGLE_BILLBOARD ? -(c) : 0.0f)

typedef enum AnimeKind {
    ANIME_KIND_DEMO = 0x00000000,
    ANIME_KIND_ANIME = 0x10000000,
    ANIME_KIND_CAMERA = 0x20000000,
    ANIME_KIND_LIGHT = 0x30000000,
    ANIME_KIND_MODEL = 0x40000000,
    ANIME_KIND_AMBIENT = 0x50000000,
    ANIME_KIND_JCHAR = 0x60000000,
    ANIME_KIND_JMODEL = 0x70000000
} AnimeKind;

typedef struct AnimeCamera {
    /* 0x00 */ Vec3f eye;
    /* 0x0C */ Vec3f at;
    /* 0x18 */ unsigned short roll;
    /* 0x1A */ unsigned short fovy;
    /* 0x1C */ float near;
    /* 0x20 */ float far;
    /* 0x24 */ float light[6];
    /* 0x3C */ unsigned char tex_w;
    /* 0x3D */ unsigned char tex_h;
    /* 0x3E */ unsigned char flags;
    /* 0x3F */ unsigned char unk_3f;
    /* 0x40 */ Vp *vp;
    /* 0x44 */ int clip;
    /* 0x48 */ short scissor0;
    /* 0x4A */ short scissor1;
    /* 0x4C */ short scissor2;
    /* 0x4E */ short scissor3;
    /* 0x50 */ float left;
    /* 0x54 */ float top;
    /* 0x58 */ float right;
    /* 0x5C */ float bottom;
} AnimeCamera;  // size = 0x60

typedef struct AnimeCameraKeys {
    /* 0x00 */ unsigned short eye[3];
    /* 0x06 */ unsigned short at[3];
    /* 0x0C */ unsigned short roll;
    /* 0x0E */ unsigned short fovy;
    /* 0x10 */ unsigned short near;
    /* 0x12 */ unsigned short far;
} AnimeCameraKeys;  // size = 0x14

typedef struct AnimeAmbient {
    /* 0x00 */ unsigned char col[3];
    /* 0x03 */ unsigned char keep;
} AnimeAmbient;  // size = 0x4

typedef struct AnimeLight {
    /* 0x00 */ signed char dir[3];
    /* 0x03 */ unsigned char col[3];
} AnimeLight;  // size = 0x6

typedef struct AnimeLightKeys {
    /* 0x00 */ unsigned short dir[3];
    /* 0x06 */ unsigned short col[3];
} AnimeLightKeys;  // size = 0xC

typedef struct AnimeJoint {
    /* 0x00 */ unsigned int model;
    /* 0x04 */ signed char child;
    /* 0x05 */ signed char sibling;
    /* 0x06 */ unsigned short sx, sy, sz;
    /* 0x0C */ unsigned short rx, ry, rz;
    /* 0x12 */ unsigned short tx, ty, tz;
} AnimeJoint;  // size = 0x18

typedef struct AnimeMtx {
    /* 0x00 */ float m[4][4];
} AnimeMtx;  // size = 0x40

#define Onode_parent  work[5].obj
#define Oshadow_dlist work[4].b3

void anime_init_frame(void);
void anime_commit_lights(void);
int anime_draw(ObjSolid *solid);
void anime_set_cam_from_keys(AnimeCameraKeys *keys, float (*mf)[4]);
void anime_set_cam(AnimeCamera *camera, float (*mf)[4]);
void anime_add_light_from_keys(AnimeLightKeys *keys);
void anime_set_ambient(AnimeAmbient *ambient);
void anime_add_light(AnimeLight *light);
void anime_draw_root(AnimeJoint *joint, unsigned int kind);
void anime_draw_joint(AnimeJoint *joint);
void anime_draw_chr_root(AnimeJoint *joint, unsigned int kind, ObjSolid *model_node);
void anime_draw_chr_joint(AnimeJoint *joint, ObjSolid *solid);
ObjSolid *anime_get_child_node(AnimeJoint *joint, ObjSolid *solid);
ObjSolid *anime_get_sibling_node(AnimeJoint *joint, ObjSolid *solid);
int anime_delete_model_node(ObjSolid *solid, unsigned int model);
int anime_delete_model_in(ObjSolid *solid, unsigned int model);
void anime_push_joint(AnimeJoint *joint, ObjSolid *solid);
void anime_mtx_set_scale(float (*mf)[4], float scale);
void anime_pop_joint(void);
void anime_draw_model(unsigned int dlist);
void anime_push_solid(ObjSolid *solid);
void anime_joint_to_mtx(float (*mf)[4], AnimeJoint *joint, ObjSolid *solid);
unsigned short anime_get_key_u16(unsigned short track);
short anime_get_key_s16(unsigned short track);
unsigned short anime_get_key_angle(unsigned short track);
void anime_get_key_rot(AnimeJoint *joint, unsigned short *rot);
unsigned short anime_decode_key(unsigned short pos, int frame_a, short *out_a, int frame_b);
float anime_get_frame_count(ObjSolid *solid);
void anime_set_default_ambient(unsigned char r, unsigned char g, unsigned char b);
void anime_set_view(AnimeCamera *camera);
int anime_spawn_parts(void *task, ObjSolid *src);
int anime_locate_joint(ObjSolid *out, ObjSolid *solid, int target);
int anime_locate_joint_at(ObjSolid *out, ObjSolid *solid, unsigned int model, float frame,
                          float blend, int target);
int anime_find_joint_path(AnimeJoint *joint, unsigned int target, int depth, ObjSolid *solid);
int anime_replace_models(ObjSolid *target_solid, unsigned int model, unsigned int *table);
int anime_replace_joint_models(AnimeJoint *joint, unsigned int *table, ObjSolid *solid);
void anime_rotate_view(ObjSolid *solid);

extern Vp g_anime_default_viewport;

#endif  // SYS_ANIME_H
