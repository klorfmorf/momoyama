/*
 * Author: unknown
 */

#include "sys/ripple.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
Lights1 g_ripple_ambient_light = gdSPDefLights1(0x60, 0x60, 0x60, 0, 0, 0, 0, 0, 0);

Gfx g_ripple_textured_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_LIGHTING),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPNumLights(2),
    gsSPLight(&g_ripple_ambient_light.a, 3),
    gsSPEndDisplayList(),
};

Gfx g_ripple_hilite_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_2CYCLE),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsSPTexture(0x07C0, 0x07C0, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_ripple_lookat_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPEndDisplayList(),
};

Gfx g_ripple_empty_dl[] = {
    gsSPEndDisplayList(),
};

// clang-format on

void ripple_start(Task *task, Obj *obj)
{
    RippleSurface *surface = task->Eripple_surface;
    int cells_size;
    int i;
    int dl_size;
    int x;
    int y;

    PRINTF(("Eripple start\n"));

    if (!(surface->flags & RIPPLE_STATIC_BUFFERS)) {
        cells_size = (surface->cols + 2) * (surface->rows + 2) * sizeof(float);
        surface->accelerations = amem_alloc(g_sys->memory_blocks, cells_size);
        surface->velocities = amem_alloc(g_sys->memory_blocks, cells_size);
        surface->heights = amem_alloc(g_sys->memory_blocks, cells_size);
        surface->divisors = amem_alloc(g_sys->memory_blocks, cells_size);
        surface->normals = amem_alloc(
            g_sys->memory_blocks, (surface->cols + 1) * (surface->rows * 2 + 2) * sizeof(Vec3f));
    }

    for (i = 0; i < ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1); i++) {
        if (!(surface->flags & RIPPLE_STATIC_BUFFERS)) {
            surface->vertices[i] =
                amem_alloc(g_sys->memory_blocks, surface->cols * surface->rows * sizeof(Vtx));
        }
    }

    task->Eripple_vtx_size = ripple_build_vertices(task);

    for (i = 0; i < ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1); i++) {
        if (!(surface->flags & RIPPLE_STATIC_BUFFERS)) {
            surface->glists[i] = amem_alloc(g_sys->memory_blocks,
                                            surface->cols * surface->rows * sizeof(Gfx) + 0x100);
        }
    }

    dl_size = ripple_build_glist(task);

    for (x = 0; x < surface->cols + 2; x++) {
        for (y = 0; y < surface->rows + 2; y++) {
            surface->heights[RIPPLE_CELL(surface, x, y)] = 0.0f;
            surface->divisors[RIPPLE_CELL(surface, x, y)] = 1.0f;
            surface->accelerations[RIPPLE_CELL(surface, x, y)] = 0.0f;
            surface->velocities[RIPPLE_CELL(surface, x, y)] = 0.0f;
        }
    }

    for (y = 0; y < surface->rows * 2 + 2; y++) {
        for (x = 0; x < surface->cols + 1; x++) {
            surface->normals[x + y * (surface->cols + 1)].x = 0.0f;
            surface->normals[x + y * (surface->cols + 1)].y = 1.0f;

            surface->normals[x + y * (surface->cols + 1)].x = 0.0f;
        }
    }

    for (i = 0; i < ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1); i++) {
        osWritebackDCache(surface->vertices[i], task->Eripple_vtx_size);
        osWritebackDCache(surface->glists[i], dl_size);
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 |= ENE_ATTR_WATER_RIPPLE | ENE_ATTR_WATER;

    if (surface->exec != NULL) {
        tsk_chg(surface->exec);
    } else {
        tsk_chg(ripple_main);
    }
}

RippleSurface *ripple_create_surface(void)
{
    RippleSurface *surface = amem_alloc(g_sys->memory_blocks, sizeof(RippleSurface));

    if (surface != NULL) {
        ripple_init_surface(surface);
    }

    return surface;
}

void ripple_init_surface(RippleSurface *surface)
{
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 2000;
    surface->depth = 2000;
    surface->flags = RIPPLE_SMOOTH;
    surface->damping = 0.02f;
    surface->time_step = 0.04f;
    surface->r = 0;
    surface->g = 0;
    surface->b = 0x60;
    surface->a = 0x80;
    surface->texture = 0;
    surface->env_tex = 0;
    surface->env_tex2 = 0;
    surface->exec = 0;
    surface->update = 0;
    surface->tex_scale_s = 1.0f;
    surface->tex_scale_t = 1.0f;
}

void ripple_end(RippleSurface *surface)
{
    int i;

    PRINTF(("Eripple end\n"));
    amem_free(g_sys->memory_blocks, surface->heights);
    amem_free(g_sys->memory_blocks, surface->velocities);
    amem_free(g_sys->memory_blocks, surface->accelerations);
    amem_free(g_sys->memory_blocks, surface->divisors);
    amem_free(g_sys->memory_blocks, surface->normals);

    for (i = 0; i < ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1); i++) {
        amem_free(g_sys->memory_blocks, surface->vertices[i]);
        amem_free(g_sys->memory_blocks, surface->glists[i]);
    }
}

void ripple_wait_end(Task *task, Obj *obj)
{
    if (--task->Eripple_end_wait == 0) {
        ripple_end(task->Eripple_surface);
        PRINTF(("Eripple died\n"));
        tsk_kill_self_and_children();
    }
}

void ripple_kill(Task *task)
{
    PRINTF(("ripple_kill\n"));
    ((ObjSolid *)task->obj_head)->AModel = 0;
    task->Eripple_end_wait = 5;
    tsk_chg_for(task, ripple_wait_end);
}

int ripple_build_vertices(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    float scale_s = 31.0f / ((float)surface->width / 2) * surface->tex_scale_s;
    float scale_t = 31.0f / ((float)surface->depth / 2) * surface->tex_scale_t;
    int buf;
    Vtx *vtx;
    int x;
    int y;
    float vx;
    float vz;
    int size;

    for (buf = 0; buf < ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1); buf++) {
        vtx = surface->vertices[buf];

        for (y = 1; y < surface->rows + 1; y++) {
            vz = -(float)surface->depth / 2 + surface->depth / (surface->rows - 1.0f) * (y - 1);

            for (x = 1; x < surface->cols + 1; x++) {
                vx = -(float)surface->width / 2 + surface->width / (surface->cols - 1.0f) * (x - 1);
                vtx->v.ob[1] = 0;
                vtx->v.ob[0] = vx;

                if (x & 1) {
                    vtx->v.ob[2] = vz;
                } else {
                    vtx->v.ob[2] = surface->depth / (surface->rows - 1) / 2 + vz;
                }

                vtx->v.flag = 0;

                if (surface->flags & RIPPLE_TEXTURED) {
                    vtx->v.tc[0] = (int)(vx * scale_s) << 6;

                    if (x & 1) {
                        vtx->v.tc[1] = (int)(vz * scale_t) << 6;
                    } else {
                        vtx->v.tc[1] =
                            (int)((surface->depth / (surface->rows - 1.0f) / 2 + vz) * scale_t)
                            << 6;
                    }
                } else {
                    vtx->v.tc[0] = 0;
                    vtx->v.tc[1] = 0;
                }

                vtx->v.cn[0] = 0;
                vtx->v.cn[1] = 0x7F;
                vtx->v.cn[2] = 0;
                vtx->v.cn[3] = 0xFF;
                vtx++;
            }
        }

        size = (unsigned char *)vtx - (unsigned char *)surface->vertices[buf];
    }

    return size;
}

int ripple_build_glist(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    Task *header = task;
    Gfx **gfxp;
    int buf;
    int buf_count;
    int row;
    int col;
    int cols;
    int width;
    int index;
    int count;
    int odd;
    Lights1 *ambient;
    unsigned int id;
    Gfx *mesh;
    Gfx *end;
    Gfx *gfx;
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int size;

    gfxp = &gfx;

    for (buf = 0; buf < (buf_count = ((surface->flags & RIPPLE_DOUBLE_BUF) ? 2 : 1)); buf++) {
        gfx = (Gfx *)surface->glists[buf];
        width = surface->cols;
        gDPPipeSync(gfx++);

        if (surface->flags & RIPPLE_TEXTURED) {
            if (surface->flags & RIPPLE_SCROLL) {
                ripple_set_scroll(surface, gfxp, buf);
            } else {
                ripple_set_textured(surface, gfxp);
            }
        } else if (surface->flags & RIPPLE_HILITE) {
            ripple_set_hilite(surface, gfxp);
        } else if (surface->flags & RIPPLE_LOOKAT) {
            ripple_set_lookat(surface, gfxp);
        } else {
            ripple_set_untextured(surface, gfxp);
        }

        gSPNumLights(gfx++, NUMLIGHTS_2);
        ambient = &g_ripple_ambient_light;
        gSPLight(gfx++, ambient, 3);

        if (surface->flags & RIPPLE_COPY_GLIST) {
            if (surface->flags & (RIPPLE_HILITE | RIPPLE_LOOKAT)) {
                ((ObjSolid *)header->obj_head)->init_glist =
                    (Gfx *)((unsigned int)surface->glists[buf] | ANIME_GLIST_COPY
                            | ANIME_GLIST_LOOKAT);
            } else {
                ((ObjSolid *)header->obj_head)->init_glist =
                    (Gfx *)((unsigned int)surface->glists[buf] | ANIME_GLIST_COPY);
            }

            id = ANIME_MODEL(g_ripple_empty_dl);
            ((ObjSolid *)header->obj_head)->AModel = id;
        } else {
            gSPEndDisplayList(gfx++);

            if (surface->flags & (RIPPLE_HILITE | RIPPLE_LOOKAT)) {
                ((ObjSolid *)header->obj_head)->init_glist =
                    (Gfx *)((unsigned int)surface->glists[buf] | ANIME_GLIST_LOOKAT);
            } else {
                ((ObjSolid *)header->obj_head)->init_glist = surface->glists[buf];
            }

            id = ANIME_MODEL(gfx);
            ((ObjSolid *)header->obj_head)->AModel = id;
        }

        mesh = gfx;
        surface->mesh_glists[buf] = (unsigned int)mesh;

        for (row = 0; row < surface->rows - 1; row++) {
            index = row * width;
            count = width * 2;
            gSPVertex(gfx++, &surface->vertices[buf][index], count, 0);
            v0 = 0;
            v3 = 1;

            for (col = 0; col < (cols = width - 1); col++) {
                odd = col & 1;
                if (odd) {
                    v1 = v0 + width;
                    v2 = v1 + 1;
                    gSP2Triangles(gfx++, v0, v1, v2, 0, v0, v2, v3, 0);
                } else {
                    v4 = v0 + width;
                    v5 = v4 + 1;
                    gSP2Triangles(gfx++, v0, v4, v3, 0, v3, v4, v5, 0);
                }

                v0++;
                v3++;
            }
        }

        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
        end = gfx;
        size = (unsigned int)end - (unsigned int)surface->glists[buf];
    }

    return size;
}

void ripple_set_textured(RippleSurface *surface, Gfx **gfxp)
{
    Gfx *gfx = *gfxp;
    int mask = 6;

    gSPDisplayList(gfx++, g_ripple_textured_dl);
    gDPSetPrimColor(gfx++, 0, 0, surface->r, surface->g, surface->b, surface->a);

    if (surface->flags & RIPPLE_CI4) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTextureBlock_4b(gfx++, surface->texture, G_IM_FMT_CI, 64, 64, 0,
                               (surface->flags & RIPPLE_MIRROR_S) != 0,
                               (surface->flags & RIPPLE_MIRROR_T) != 0, mask, mask, G_TX_NOLOD,
                               G_TX_NOLOD);
        gDPLoadTLUT_pal16(gfx++, 0, surface->palette);
    } else {
        gDPLoadTextureBlock(gfx++, surface->texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0,
                            (surface->flags & RIPPLE_MIRROR_S) != 0,
                            (surface->flags & RIPPLE_MIRROR_T) != 0, mask, mask, G_TX_NOLOD,
                            G_TX_NOLOD);
    }

    if (surface->flags & RIPPLE_SMOOTH) {
        gSPSetGeometryMode(gfx++, G_SHADING_SMOOTH);
    }

    if (surface->flags & RIPPLE_XLU) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_INTER, G_RM_AA_ZB_XLU_INTER2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_INTER, G_RM_AA_ZB_OPA_INTER2);
    }

    gDPSetCombineLERP(gfx++, TEXEL0, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, SHADE, 0, 0, 0, 0,
                      PRIMITIVE);
    *gfxp = gfx;
}

void ripple_set_hilite(RippleSurface *surface, Gfx **gfxp)
{
    Gfx *gfx = *gfxp;

    gSPDisplayList(gfx++, g_ripple_hilite_dl);
    gDPSetPrimColor(gfx++, 0, 0, surface->r, surface->g, surface->b, surface->a);
    gDPSetRenderMode(gfx++, G_RM_PASS, G_RM_AA_ZB_XLU_INTER2);
    gDPLoadTextureBlock(gfx++, surface->env_tex, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD,
                        G_TX_NOLOD);

    if (surface->env_tex2 != NULL) {
        if (surface->flags & RIPPLE_XLU) {
            gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
            gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, TEXEL1,
                              SCALE, COMBINED, 0, 0, 0, COMBINED);
        } else {
            gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, 1, TEXEL0, TEXEL1, SCALE,
                              COMBINED, 0, 0, 0, COMBINED);
        }

        gDPLoadMultiBlock(gfx++, surface->env_tex2, 0x100, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32,
                          0, G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD,
                          G_TX_NOLOD);
    } else if (surface->flags & RIPPLE_XLU) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, 0, 0, 0, COMBINED, 0, 0,
                          0, COMBINED);
    } else {
        gDPSetCombineLERP(gfx++, TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, 0, 0, 0, COMBINED, 0, 0, 0,
                          COMBINED);
    }

    gDPSetHilite1Tile(gfx++, G_TX_RENDERTILE,
                      &g_sys->graphics_buf[g_sys->cur_graphics_pool].hilites[0], 32, 32);
    gDPSetHilite2Tile(gfx++, 1, &g_sys->graphics_buf[g_sys->cur_graphics_pool].hilites[0], 32, 32);
    *gfxp = gfx;
}

void ripple_set_untextured(RippleSurface *surface, Gfx **gfxp)
{
    Gfx *gfx = *gfxp;

    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPSetPrimColor(gfx++, 0, 0, surface->r, surface->g, surface->b, surface->a);
    gSPClearGeometryMode(gfx++, G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_TEXTURE_GEN
                                    | G_TEXTURE_GEN_LINEAR);

    if (surface->flags & RIPPLE_SMOOTH) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_LIGHTING);
    } else {
        gSPSetGeometryMode(gfx++, G_SHADE | G_LIGHTING);
    }

    if (surface->flags & RIPPLE_XLU) {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_INTER, G_RM_AA_ZB_XLU_INTER2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_OPA_INTER, G_RM_AA_ZB_OPA_INTER2);
    }

    gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetCombineLERP(gfx++, PRIMITIVE, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, PRIMITIVE, 0, SHADE, 0, 0,
                      0, 0, PRIMITIVE);
    *gfxp = gfx;
}

void ripple_set_scroll(RippleSurface *surface, Gfx **gfxp, int buf)
{
    Gfx *gfx = *gfxp;

    surface->tex_glists[buf] = gfx;
    gfx = ripple_load_scroll_tex(gfx, surface->a, g_gfx_data_water_dl, 2, 0x100, surface->texture,
                                 64, 32, 0, 5, 30, 0, 6, 5);

    if (surface->flags & RIPPLE_FOG) {
        gDPSetRenderMode(gfx++, G_RM_FOG_SHADE_A, G_RM_AA_ZB_XLU_INTER2);
    }

    *gfxp = gfx;
}

void ripple_set_lookat(RippleSurface *surface, Gfx **gfxp)
{
    Gfx *gfx = *gfxp;

    gSPDisplayList(gfx++, g_ripple_lookat_dl);
    gDPSetPrimColor(gfx++, 0, 0, surface->r, surface->g, surface->b, surface->a);
    gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_INTER, G_RM_AA_ZB_XLU_INTER2);
    gDPLoadTextureBlock(gfx++, surface->texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 32, 0,
                        G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 6, 5, G_TX_NOLOD,
                        G_TX_NOLOD);

    if (surface->flags & RIPPLE_XLU) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetCombineLERP(gfx++, TEXEL0, 0, SHADE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, SHADE, 0, 0, 0,
                          0, PRIMITIVE);
    } else {
        gDPSetCombineLERP(gfx++, TEXEL0, 0, SHADE, 0, 0, 0, 0, 1, TEXEL0, 0, SHADE, 0, 0, 0, 0, 1);
    }

    *gfxp = gfx;
}

void ripple_main(Task *task, Obj *obj)
{
    RippleSurface *surface = task->Eripple_surface;
    Task *header = task;
    int buf;
    int scroll;
    Gfx *gfx;
    Vtx *vtx;
    int size;

    if (surface->update != NULL) {
        surface->update(task);
    }

    if ((surface->flags & (RIPPLE_REBUILD | RIPPLE_COPY_GLIST))
        == (RIPPLE_REBUILD | RIPPLE_COPY_GLIST)) {
        ripple_build_glist(task);
    }

    if (!(surface->flags & RIPPLE_NO_SIMULATE)) {
        ripple_simulate(task);
    }

    ripple_update_vertices(task);

    if (surface->flags & RIPPLE_SMOOTH) {
        ripple_update_normals(task);
    }

    buf = (surface->flags & RIPPLE_DOUBLE_BUF) ? g_sys->cur_graphics_pool : 0;
    vtx = surface->vertices[buf];
    size = task->Eripple_vtx_size;
    osWritebackDCache(vtx, size);

    if (surface->flags & RIPPLE_SCROLL) {
        scroll = surface->scroll + 0.5;
        gfx = ripple_load_scroll_tex(surface->tex_glists[buf], surface->a, g_gfx_data_water_dl, 2,
                                     0x100, surface->texture, 64, 32, scroll, scroll + 5,
                                     30 - scroll, scroll, 6, 5);
        surface->scroll = surface->scroll + 0.5;

        ANIME_WRITEBACK(surface->tex_glists[buf], gfx);
    }

    if (surface->flags & RIPPLE_DOUBLE_BUF) {
        if (surface->flags & RIPPLE_COPY_GLIST) {
            if (surface->flags & RIPPLE_HILITE) {
                ((ObjSolid *)header->obj_head)->init_glist =
                    (Gfx *)((unsigned int)surface->glists[buf] | ANIME_GLIST_COPY
                            | ANIME_GLIST_LOOKAT);
            } else {
                ((ObjSolid *)header->obj_head)->init_glist =
                    (Gfx *)((unsigned int)surface->glists[buf] | ANIME_GLIST_COPY);
            }
        } else {
            ((ObjSolid *)header->obj_head)->AModel =
                surface->mesh_glists[g_sys->cur_graphics_pool] + ANIME_KIND_MODEL;
        }
    }
}

void ripple_simulate(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    int x;
    int y;

    for (y = 1; y < surface->rows + 1; y++) {
        for (x = 1; x < surface->cols + 1; x++) {
            surface->heights[RIPPLE_CELL(surface, x, y)] +=
                surface->velocities[RIPPLE_CELL(surface, x, y)] * surface->time_step;
        }
    }

    for (y = 1; y < surface->rows + 1; y++) {
        for (x = 1; x < surface->cols + 1; x++) {
            if (!(x & 1)) {
                surface->accelerations[RIPPLE_CELL(surface, x, y)] =
                    (surface->heights[RIPPLE_CELL(surface, x - 1, y)]
                     + surface->heights[RIPPLE_CELL(surface, x, y - 1)]
                     + surface->heights[RIPPLE_CELL(surface, x + 1, y)]
                     + surface->heights[RIPPLE_CELL(surface, x - 1, y + 1)]
                     + surface->heights[RIPPLE_CELL(surface, x, y + 1)]
                     + surface->heights[RIPPLE_CELL(surface, x + 1, y + 1)]
                     - 6.0f * surface->heights[RIPPLE_CELL(surface, x, y)])
                        / surface->divisors[RIPPLE_CELL(surface, x, y)]
                    - surface->velocities[RIPPLE_CELL(surface, x, y)] * surface->damping;
            } else {
                surface->accelerations[RIPPLE_CELL(surface, x, y)] =
                    (surface->heights[RIPPLE_CELL(surface, x - 1, y - 1)]
                     + surface->heights[RIPPLE_CELL(surface, x, y - 1)]
                     + surface->heights[RIPPLE_CELL(surface, x + 1, y - 1)]
                     + surface->heights[RIPPLE_CELL(surface, x - 1, y)]
                     + surface->heights[RIPPLE_CELL(surface, x, y + 1)]
                     + surface->heights[RIPPLE_CELL(surface, x + 1, y)]
                     - 6.0f * surface->heights[RIPPLE_CELL(surface, x, y)])
                        / surface->divisors[RIPPLE_CELL(surface, x, y)]
                    - surface->velocities[RIPPLE_CELL(surface, x, y)] * surface->damping;
            }

            surface->velocities[RIPPLE_CELL(surface, x, y)] +=
                surface->accelerations[RIPPLE_CELL(surface, x, y)] * surface->time_step;
        }
    }
}

void ripple_update_vertices(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    int buf = (surface->flags & RIPPLE_DOUBLE_BUF) ? g_sys->cur_graphics_pool : 0;
    Vtx *vtx = surface->vertices[buf];
    int x;
    int y;

    for (y = 1; y < surface->rows + 1; y++) {
        for (x = 1; x < surface->cols + 1; x++) {
            vtx->v.ob[1] = surface->heights[RIPPLE_CELL(surface, x, y)];
            vtx++;
        }
    }
}

void ripple_update_normals(Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    float step_x = surface->width / (surface->cols - 1.0f);
    float step_z = surface->depth / (surface->rows - 1.0f);
    Vec3f *normals = surface->normals;
    Vtx *vtx;
    int buf;
    int stride;
    int cell;
    float scaled_x;
    float scaled_y;
    float scaled_z;
    int top;
    int middle;
    int bottom;
    int next;
    int face_rows;
    int odd_column;
    int odd_row;
    float face_sq;
    float face_len;
    Vtx **bufs;
    int row_end;
    int odd_vertex;
    float mean_sq;
    Vec3f a;
    Vec3f b;
    Vec3f normal;
    float mean_len;
    int x;
    int y;

    for (y = 0; y < (face_rows = surface->rows * 2 + 2); y++) {
        for (x = 0; x < surface->cols + 1; x++) {
            odd_column = x & 1;
            odd_row = y & 1;

            if (!odd_column) {
                if (!odd_row) {
                    cell = y / 2;
                    next = cell + 1;
                    a.x = step_x;
                    a.y = surface->heights[RIPPLE_CELL(surface, x + 1, cell)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    a.z = -step_z / 2;

                    b.x = step_x;
                    b.y = surface->heights[RIPPLE_CELL(surface, x + 1, next)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    b.z = step_z / 2;
                } else {
                    cell = (y - 1) / 2;
                    next = cell + 1;
                    a.x = step_x;
                    a.y = surface->heights[RIPPLE_CELL(surface, x + 1, next)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    a.z = step_z / 2;

                    b.x = 0.0f;
                    b.y = surface->heights[RIPPLE_CELL(surface, x, next)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    b.z = step_z;
                }
            } else {
                if (!odd_row) {
                    cell = y / 2;
                    next = cell + 1;
                    a.x = step_x;
                    a.y = surface->heights[RIPPLE_CELL(surface, x + 1, cell)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    a.z = step_z / 2;

                    b.x = 0.0f;
                    b.y = surface->heights[RIPPLE_CELL(surface, x, next)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    b.z = step_z;
                } else {
                    cell = (y + 1) / 2;
                    next = cell - 1;
                    a.x = step_x;
                    a.y = surface->heights[RIPPLE_CELL(surface, x + 1, next)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    a.z = -step_z / 2;

                    b.x = step_x;
                    b.y = surface->heights[RIPPLE_CELL(surface, x + 1, cell)]
                        - surface->heights[RIPPLE_CELL(surface, x, cell)];
                    b.z = step_z / 2;
                }
            }

            ripple_cross(&a, &b, &normal);
            face_sq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            face_len = sqrtf(face_sq);
            scaled_x = normal.x * 127.0 / face_len;
            normals[x + y * (surface->cols + 1)].x = scaled_x;
            scaled_y = normal.y * 127.0 / face_len;
            normals[x + y * (surface->cols + 1)].y = scaled_y;
            scaled_z = normal.z * 127.0 / face_len;
            normals[x + y * (surface->cols + 1)].z = scaled_z;
        }
    }

    buf = (surface->flags & RIPPLE_DOUBLE_BUF) ? g_sys->cur_graphics_pool : 0;
    bufs = surface->vertices;
    vtx = bufs[buf];
    stride = surface->cols + 1;

    for (y = 1; y < (row_end = surface->rows + 1); y++) {
        for (x = 1; x < stride; x++) {
            odd_vertex = x & 1;
            if (odd_vertex) {
                top = y * 2 - 2;
                middle = y * 2 - 1;
                bottom = y * 2;
                normal.x = (normals[x - 1 + top * stride].x + normals[x + top * stride].x
                            + normals[x - 1 + middle * stride].x + normals[x + middle * stride].x
                            + normals[x - 1 + bottom * stride].x + normals[x + bottom * stride].x)
                         / 6.0f;
                normal.y = (normals[x - 1 + top * stride].y + normals[x + top * stride].y
                            + normals[x - 1 + middle * stride].y + normals[x + middle * stride].y
                            + normals[x - 1 + bottom * stride].y + normals[x + bottom * stride].y)
                         / 6.0f;
                normal.z = (normals[x - 1 + top * stride].z + normals[x + top * stride].z
                            + normals[x - 1 + middle * stride].z + normals[x + middle * stride].z
                            + normals[x - 1 + bottom * stride].z + normals[x + bottom * stride].z)
                         / 6.0f;
            } else {
                top = y * 2 - 1;
                middle = y * 2;
                bottom = y * 2 + 1;
                normal.x = (normals[x - 1 + top * stride].x + normals[x + top * stride].x
                            + normals[x - 1 + middle * stride].x + normals[x + middle * stride].x
                            + normals[x - 1 + bottom * stride].x + normals[x + bottom * stride].x)
                         / 6.0f;
                normal.y = (normals[x - 1 + top * stride].y + normals[x + top * stride].y
                            + normals[x - 1 + middle * stride].y + normals[x + middle * stride].y
                            + normals[x - 1 + bottom * stride].y + normals[x + bottom * stride].y)
                         / 6.0f;
                normal.z = (normals[x - 1 + top * stride].z + normals[x + top * stride].z
                            + normals[x - 1 + middle * stride].z + normals[x + middle * stride].z
                            + normals[x - 1 + bottom * stride].z + normals[x + bottom * stride].z)
                         / 6.0f;
            }

            mean_sq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            mean_len = sqrtf(mean_sq);
            vtx->v.cn[0] = normal.x * 127.0 / mean_len;
            vtx->v.cn[1] = normal.y * 127.0 / mean_len;
            vtx->v.cn[2] = normal.z * 127.0 / mean_len;
            vtx++;
        }
    }
}

float ripple_check_height(ColHit *ray, Task *task)
{
    RippleSurface *surface = task->Eripple_surface;
    Task *header = task;
    Vec3f normal;
    ObjSolid *model = (ObjSolid *)header->obj_head;
    float y;
    float x;
    float gx;
    float gz;
    int ix;
    int odd;
    int row;
    float z;
    int iz;
    int half;
    int col;
    int r2;
    float px;
    float py;
    float pz;
    float cell_w;
    float cell_h;

    x = ray->x;
    z = ray->z;
    cell_w = surface->width / 10;
    cell_h = surface->depth / 10;
    gx = x - model->tx;
    gz = z - model->tz;
    gx = gx / (cell_w / ((float)surface->cols - 1)) + ((float)surface->cols - 1) / 2;

    gz = gz / (cell_h / ((float)surface->rows - 1)) + ((float)surface->rows - 1) / 2;
    if (gx < 0.0f || gz < 0.0f || (float)surface->cols - 1 < gx) {
        ray->result = 0;
        return 0.0f;
    }

    ix = gx;
    iz = gz * 2;

    odd = ix & 1;
    if ((odd == 0 && (iz & 1) == 0) || (odd != 0 && (iz & 1) != 0)) {
        if (gz - (float)iz / 2 < (gx - ix) * 0.5) {
            row = iz - 1;
        } else {
            row = iz;
        }
    } else if (gz - (float)(iz + 1) * 0.5 < -(gx - ix) * 0.5) {
        row = iz - 1;
    } else {
        row = iz;
    }

    if (ix >= surface->cols || row >= surface->rows * 2 - 2 || row < 0) {
        ray->result = 0;
        return 0.0f;
    }

    col = ix + 1;
    r2 = row + 2;
    normal = surface->normals[ix + 1 + r2 * (surface->cols + 1)];

    if ((r2 & 1) == 0) {
        half = r2 / 2;
    } else {
        half = (r2 + 1) / 2;
    }

    px = -cell_w / 2 + cell_w / ((float)surface->cols - 1) * (col - 1);
    py = surface->heights[RIPPLE_CELL(surface, col, half)];

    if ((col & 1) == 0) {
        pz = -cell_h / 2 + cell_h / ((float)surface->rows - 1) * (float)(half - 1 + .5);
    } else {
        pz = -cell_h / 2 + cell_h / ((float)surface->rows - 1) * (half - 1);
    }

    if (normal.y != 0.0) {
        gx = (gx - ((float)surface->cols - 1) / 2) * (cell_w / (surface->cols - 1));
        gz = (gz - ((float)surface->rows - 1) / 2) * (cell_h / (surface->rows - 1));
        y = -((gx - px) * normal.x + normal.z * (gz - pz)) / normal.y * 10 + py;
    } else {
        y = 0.0f;
    }

    ray->hit_x = 0.0f;
    ray->ans_y = y / 10 - ray->y + model->ty;
    ray->hit_z = 0.0f;
    ray->normal.x = normal.x;
    ray->normal.y = normal.y;
    ray->normal.z = normal.z;

    if (ray->ans_y >= 0.0f) {
        ray->result = COL_HIT;
    } else {
        ray->result = 0;
    }

    ray->solid = (ObjSolid *)header->obj_head;
    return 0.0f;
}

Gfx *ripple_load_scroll_tex(Gfx *gfx, int alpha, Gfx *dl, int layers, int tmem, void *image,
                            unsigned int width, unsigned int height, int uls, int ult, int uls2,
                            int ult2, int masks, int maskt)
{
    Gfx *start = gfx;

    gSPDisplayList(gfx++, dl);
    gDPSetCombineLERP(gfx++, TEXEL0, 0, TEXEL1, 0, TEXEL0, 0, TEXEL1, 0, COMBINED, 0, SHADE, 0, 0,
                      0, 0, PRIMITIVE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, alpha);
    GDP_LOAD_MULTI_BLOCK_AT(gfx++, image, 0, G_TX_RENDERTILE, width, height, uls, ult, masks,
                            maskt);

    if (layers == 2) {
        GDP_LOAD_MULTI_BLOCK_AT(gfx++, image, tmem, 1, width, height, uls2, ult2, masks, maskt);
    }

    ANIME_WRITEBACK(start, gfx);
    return gfx;
}

Vec3f *ripple_cross(Vec3f *a, Vec3f *b, Vec3f *out)
{
    out->x = a->z * b->y - a->y * b->z;
    out->y = a->x * b->z - a->z * b->x;
    out->z = a->y * b->x - a->x * b->y;
    return out;
}

void ripple_check_killed(Task *task, Obj *obj)
{
    if (task == NULL) {
        PRINTF(("KILLED???\n"));
    }
}
