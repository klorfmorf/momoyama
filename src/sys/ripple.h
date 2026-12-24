#ifndef SYS_RIPPLE_H
#define SYS_RIPPLE_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/vram.h"

#define RIPPLE_SMOOTH         0x000001
#define RIPPLE_TEXTURED       0x000002
#define RIPPLE_MIRROR_S       0x000004
#define RIPPLE_MIRROR_T       0x000010
#define RIPPLE_XLU            0x000040
#define RIPPLE_HILITE         0x000080
#define RIPPLE_LOOKAT         0x000100
#define RIPPLE_NO_SIMULATE    0x000200
#define RIPPLE_DOUBLE_BUF     0x000400
#define RIPPLE_COPY_GLIST     0x000800
#define RIPPLE_SCROLL         0x001000
#define RIPPLE_REBUILD        0x002000
#define RIPPLE_FOG            0x004000
#define RIPPLE_STATIC_BUFFERS 0x010000
#define RIPPLE_CI4            0x100000

#define GDP_LOAD_MULTI_BLOCK_AT(pkt, timg, tmem, rtile, width, height, uls, ult, masks, maskt)     \
    {                                                                                              \
        gDPSetTextureImage(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, timg);                             \
        gDPSetTile(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE, 0,                    \
                   G_TX_WRAP | G_TX_NOMIRROR, maskt, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, masks, \
                   G_TX_NOLOD);                                                                    \
        gDPLoadSync(pkt);                                                                          \
        gDPLoadBlock(pkt, G_TX_LOADTILE, 0, 0, (width) * (height) - 1,                             \
                     CALC_DXT(width, G_IM_SIZ_16b_BYTES));                                         \
        gDPPipeSync(pkt);                                                                          \
        gDPSetTile(pkt, G_IM_FMT_RGBA, G_IM_SIZ_16b,                                               \
                   (((width) * G_IM_SIZ_16b_LINE_BYTES) + 7) >> 3, tmem, rtile, 0,                 \
                   G_TX_WRAP | G_TX_NOMIRROR, maskt, G_TX_NOLOD, G_TX_WRAP | G_TX_NOMIRROR, masks, \
                   G_TX_NOLOD);                                                                    \
        gDPSetTileSize(pkt, rtile, uls, ult, ((width) - 1) << G_TEXTURE_IMAGE_FRAC,                \
                       ((height) - 1) << G_TEXTURE_IMAGE_FRAC);                                    \
    }

typedef struct RippleSurface {
    /* 0x00 */ unsigned int flags;
    /* 0x04 */ int cols;
    /* 0x08 */ int rows;
    /* 0x0C */ int width;
    /* 0x10 */ int depth;
    /* 0x14 */ float damping;
    /* 0x18 */ float time_step;
    /* 0x1C */ TaskFunc exec;
    /* 0x20 */ void (*update)(Task *);
    /* 0x24 */ unsigned char r;
    /* 0x25 */ unsigned char g;
    /* 0x26 */ unsigned char b;
    /* 0x27 */ unsigned char a;
    /* 0x28 */ unsigned short *env_tex;
    /* 0x2C */ unsigned short *env_tex2;
    /* 0x30 */ unsigned short *texture;
    /* 0x34 */ unsigned short *palette;
    /* 0x38 */ float tex_scale_s;
    /* 0x3C */ float tex_scale_t;
    /* 0x40 */ Vtx *vertices[2];
    /* 0x48 */ unsigned char *glists[2];
    /* 0x50 */ float *accelerations;
    /* 0x54 */ float *velocities;
    /* 0x58 */ float *heights;
    /* 0x5C */ float *divisors;
    /* 0x60 */ Vec3f *normals;
    /* 0x64 */ unsigned int mesh_glists[2];
    /* 0x6C */ unsigned char pad_6c[4];
    /* 0x70 */ float scroll;
    /* 0x74 */ Gfx *tex_glists[2];
    /* 0x7C */ unsigned char pad_7c[4];
} RippleSurface;  // size = 0x80

#define RIPPLE_CELL(grid, x, y) ((x) + (y) * ((grid)->cols + 2))

#define Eripple_surface         work.E.buf[0].p
#define Eripple_vtx_size        work.E.buf[2].i
#define Eripple_end_wait        work.E.buf[3].i

void ripple_start(Task *task, Obj *obj);
RippleSurface *ripple_create_surface(void);
void ripple_init_surface(RippleSurface *surface);
void ripple_end(RippleSurface *surface);
void ripple_wait_end(Task *task, Obj *obj);
void ripple_kill(Task *task);
int ripple_build_vertices(Task *task);
int ripple_build_glist(Task *task);
void ripple_set_textured(RippleSurface *surface, Gfx **gfxp);
void ripple_set_hilite(RippleSurface *surface, Gfx **gfxp);
void ripple_set_untextured(RippleSurface *surface, Gfx **gfxp);
void ripple_set_scroll(RippleSurface *surface, Gfx **gfxp, int buf);
void ripple_set_lookat(RippleSurface *surface, Gfx **gfxp);
void ripple_main(Task *task, Obj *obj);
void ripple_simulate(Task *task);
void ripple_update_vertices(Task *task);
void ripple_update_normals(Task *task);
float ripple_check_height(ColHit *ray, Task *task);
Gfx *ripple_load_scroll_tex(Gfx *gfx, int alpha, Gfx *dl, int layers, int tmem, void *image,
                            unsigned int width, unsigned int height, int uls, int ult, int uls2,
                            int ult2, int masks, int maskt);
Vec3f *ripple_cross(Vec3f *a, Vec3f *b, Vec3f *out);
void ripple_check_killed(Task *task, Obj *obj);

#endif  // SYS_RIPPLE_H
