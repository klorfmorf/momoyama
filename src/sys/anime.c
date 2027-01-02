/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/anime.h"
#include "gbi.h"
#include "douchu/pl_init.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "waves/enums.h"
#include "gfx/ebisumaru/ebisumaru.h"
#include "gfx/effect_uni/effect_uni.h"
#include "gfx/goemon/goemon.h"
#include "gfx/opening_ebisumaru/opening_ebisumaru.h"
#include "gfx/sasuke/sasuke.h"
#include "gfx/yae/yae.h"

// clang-format off

// <<<<< data >>>>>
Vp g_anime_default_viewport = { { { 640, 480, G_MAXZ / 2, 0 }, { 640, 480, G_MAXZ / 2, 0 } } };

AnimeCamera g_anime_default_cam = {
    { 0.0f, 0.0f, 400.0f },
    { 0.0f, 0.0f, 0.0f },
    0,
    0x80,
    100.0f,
    5000.0f,
    { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0,
    &g_anime_default_viewport,
    3,
    0, 0, 320, 240,
    -160.0f, -120.0f, 160.0f, 120.0f
};

Gfx    *g_anime_shadow_dls[] = { g_effect_uni_shadow_dl, NULL };
Lights7 g_anime_default_lights = { 0 };
Gfx     g_anime_gfx_end        = gsSPEndDisplayList();
Gfx     g_anime_gfx_branch     = gsSPBranchList(NULL);

// <<<<< bss >>>>>
ObjSolid      *g_anime_cur_solid;
AnimeCamera    *g_anime_cam;
Lights7       *g_anime_lights;
int            g_anime_unused;
float          g_anime_cur_mtx[4][4];
unsigned int   g_anime_cur_ref;
unsigned char  g_anime_viewport_count;
int            g_anime_light_next;
int            g_anime_light_count;
Vp            *g_anime_viewport_pool;
Mtx           *g_anime_mtx_pool;
LookAt        *g_anime_lookat_pool;
Hilite        *g_anime_hilite_pool;
float          g_anime_cur_frame;
float          g_anime_cur_blend;
float          g_anime_frame_total;
int            g_anime_local;
unsigned char *g_anime_cur_keys;
int            g_anime_solid_ready;
Gfx           *g_anime_init_glist;
unsigned char  g_anime_shadow;
unsigned char  g_anime_rsp_mtx;
float (*g_anime_mtx_top)[4][4];
int            g_anime_unused_2;
float          g_anime_mtx_stack[16][4][4];
float          g_anime_world_mtx[4][4];
Mtx           *g_anime_shadow_mtx;
ObjSolid      *g_anime_found_solid;
float          g_anime_view_x;
float          g_anime_view_y;
float          g_anime_view_z;
unsigned short g_anime_view_roll;
AnimeJoint     *g_anime_path_joint[10];
ObjSolid      *g_anime_path_solids[10];
int            g_anime_root_countdown;
int            g_anime_joint_countdown;

// clang-format on

void anime_init_frame(void)
{
    g_sys->clear_depth_buf = 1;
    g_anime_light_count = g_anime_light_next = 0;
    g_anime_init_glist = NULL;
    g_anime_cam = NULL;
    g_anime_viewport_count = 0;
    g_anime_mtx_pool = g_sys->graphics_buf[g_sys->cur_graphics_pool].matrices;
    g_anime_viewport_pool = g_sys->graphics_buf[g_sys->cur_graphics_pool].viewports;
    g_anime_lights = g_sys->graphics_buf[g_sys->cur_graphics_pool].lights;
    g_anime_lookat_pool = g_sys->graphics_buf[g_sys->cur_graphics_pool].look_ats;
    g_anime_hilite_pool = g_sys->graphics_buf[g_sys->cur_graphics_pool].hilites;
    *g_anime_lights = g_anime_default_lights;
}

void anime_commit_lights(void)
{
    int i;

    if (g_anime_cam == NULL) {
        math_mtx_translate(g_anime_cur_mtx, 0, 0, 0);
        anime_set_cam(&g_anime_default_cam, g_anime_cur_mtx);
    }

    if (g_anime_light_next >= 0) {
        if (g_anime_light_next == 0) {
            g_anime_light_next++;
        }

        g_anime_light_count = g_anime_light_next;

        gDPPipeSync(g_glistp++);
        gSPSetGeometryMode(g_glistp++, G_LIGHTING);
        gSPNumLights(g_glistp++, g_anime_light_count);

        for (i = 0; i < g_anime_light_count; i++) {
            gSPLight(g_glistp++, &g_anime_lights->l[i], i + 1);
        }

        gSPLight(g_glistp++, &g_anime_lights->a, g_anime_light_count + 1);
    }

    g_anime_light_next = -1;
}

int anime_draw(ObjSolid *solid)
{
    unsigned int script;
    unsigned int hdr;
    unsigned int kind;
    unsigned int cam_keys;
    unsigned int light_keys;
    unsigned int root;
    unsigned int chr_root;
    unsigned int cameras_left;
    unsigned int lights_left;
    unsigned int roots_left;
    unsigned int cam_count;

    if (solid->hidden & 1) {
        return 0;
    }

    if (solid->cull < 0) {
        return 0;
    }

    g_anime_cur_solid = solid;

    if (solid->rx != ANGLE_BILLBOARD) {
        solid->rx &= ANGLE_MASK;
    }

    if (solid->ry != ANGLE_BILLBOARD) {
        solid->ry &= ANGLE_MASK;
    }

    if (solid->rz != ANGLE_BILLBOARD) {
        solid->rz &= ANGLE_MASK;
    }

    script = g_anime_cur_solid->AModel;

    if (script == 0 || (script & ANIME_REF_MASK) == 0) {
        if (g_anime_cur_solid->sibling != NULL || g_anime_cur_solid->child != NULL) {
            obj_alloc_free_below(g_anime_cur_solid);
        }

        return 0;
    }

    kind = script & ANIME_KIND_MASK;

    g_anime_rsp_mtx = 1;
    g_anime_solid_ready = 0;
    g_anime_shadow = script & ANIME_SHADOW;

    if (g_anime_shadow) {
        g_anime_rsp_mtx = 0;
    }

    switch (kind) {
        case ANIME_KIND_DEMO:
        case ANIME_KIND_ANIME:
            script = ANIME_REF(script & ANIME_REF_MASK);

            hdr = *(unsigned int *)script;

            if (hdr == 0) {
                return 0;
            }

            script += 4;

            g_anime_local = ANIME_HDR_LOCAL(hdr);
            g_anime_frame_total = ANIME_HDR_FRAMES(hdr);
            g_anime_cur_frame = g_anime_cur_solid->time;
            g_anime_cur_keys = (unsigned char *)ANIME_REF(*(unsigned int *)script);

            script += 4;

            cam_count = ANIME_HDR_CAMERAS(hdr);

            if (cam_count != 0) {
                math_solid_to_inverse_mtx(g_anime_cur_mtx, g_anime_cur_solid);

                for (cameras_left = cam_count; cameras_left--;) {
                    cam_keys = ANIME_REF(*(unsigned int *)script);
                    script += 4;

                    if (cam_keys == 0) {
                        return 0;
                    }

                    anime_set_cam_from_keys((AnimeCameraKeys *)cam_keys, g_anime_cur_mtx);
                }
            }

            if (ANIME_HDR_LIGHTS(hdr)) {
                for (lights_left = ANIME_HDR_LIGHTS(hdr); lights_left--;) {
                    light_keys = ANIME_REF(*(unsigned int *)script);
                    script += 4;

                    if (light_keys == 0) {
                        return 0;
                    }

                    anime_add_light_from_keys((AnimeLightKeys *)light_keys);
                }
            }

            if (ANIME_HDR_ROOTS(hdr)) {
                anime_commit_lights();
                anime_push_solid(g_anime_cur_solid);

                for (roots_left = ANIME_HDR_ROOTS(hdr); roots_left--;) {
                    root = ANIME_REF(*(unsigned int *)script);
                    script += 4;

                    if (root != 0) {
                        anime_draw_root((AnimeJoint *)root, kind);
                    }
                }

                gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
            }

            break;

        case ANIME_KIND_CAMERA:
            math_solid_to_inverse_mtx(g_anime_cur_mtx, g_anime_cur_solid);
            anime_set_cam((AnimeCamera *)(script & ANIME_REF_MASK), g_anime_cur_mtx);
            anime_set_view((AnimeCamera *)ANIME_REF(script & ANIME_REF_MASK));
            break;

        case ANIME_KIND_AMBIENT:
            anime_set_ambient((AnimeAmbient *)ANIME_REF(script & ANIME_REF_MASK));
            break;

        case ANIME_KIND_LIGHT:
            anime_add_light((AnimeLight *)ANIME_REF(script & ANIME_REF_MASK));
            break;

        case ANIME_KIND_MODEL:
            anime_commit_lights();
            anime_push_solid(g_anime_cur_solid);
            anime_draw_model(g_anime_cur_solid->AModel & ANIME_REF_MASK);
            gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
            break;

        case ANIME_KIND_JCHAR:
            script = ANIME_REF(script & ANIME_REF_MASK);
            hdr = *(unsigned int *)script;

            if (hdr == 0) {
                return 0;
            }

            script += 4;

            g_anime_local = ANIME_HDR_LOCAL(hdr);
            g_anime_frame_total = ANIME_HDR_FRAMES(hdr);
            g_anime_cur_frame = g_anime_cur_solid->time;
            g_anime_cur_blend = g_anime_cur_solid->blend;

            script += 4;

            g_anime_cur_keys = (unsigned char *)ANIME_REF(((unsigned int *)script)[-1]);

            anime_commit_lights();
            anime_push_solid(g_anime_cur_solid);

            if (g_anime_local != 0) {
                chr_root = ANIME_REF(*(unsigned int *)script);
                anime_draw_chr_root((AnimeJoint *)chr_root, kind, g_anime_cur_solid->child);
            } else {
                PRINTF(("anime.c: This isn't Local Model!!\n"));
            }

            if (g_anime_cur_solid->blend != 0.0f) {
                g_anime_cur_solid->blend -= 1.0f;
            }

            gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
            break;

        case ANIME_KIND_JMODEL:
            break;
    }

    return 1;
}

void anime_set_cam_from_keys(AnimeCameraKeys *keys, float (*mf)[4])
{
    unsigned short roll;
    unsigned short persp_norm;
    Mtx *projection;
    Mtx *look;
    Mtx *ident;
    Mtx *world;

    projection = g_anime_mtx_pool++;
    look = g_anime_mtx_pool++;
    ident = g_anime_mtx_pool++;
    world = g_anime_mtx_pool++;

    roll = anime_get_key_angle(keys->roll);

    if (g_anime_cam == NULL) {
        g_anime_cam = &g_anime_default_cam;
    }

    if (g_anime_cam->vp != NULL) {
        g_anime_viewport_pool[g_anime_viewport_count] = *g_anime_cam->vp;
        gSPViewport(g_glistp++, &g_anime_viewport_pool[g_anime_viewport_count]);
        g_anime_viewport_count++;

        if (g_anime_viewport_count >= 5) {
            PRINTF(("ERROR!! out of buffer Tvp in lt_sys.h\n"));
        }
    } else {
        gSPViewport(g_glistp++, &g_anime_default_viewport);
    }

    if (!(g_anime_cam->flags & 1)) {
        guPerspective(projection, &persp_norm,
                      (2 * (float)(unsigned int)anime_get_key_angle(keys->fovy) * 180.0f)
                          / 32768.0f,
                      4.0f / 3, (float)(unsigned int)anime_get_key_u16(keys->near),
                      (float)(unsigned int)anime_get_key_u16(keys->far), 1.0f);
        gSPPerspNormalize(g_glistp++, persp_norm);
    } else {
        guOrtho(projection, g_anime_cam->left, g_anime_cam->right, g_anime_cam->bottom,
                g_anime_cam->top, g_anime_cam->near, g_anime_cam->far, 1.0f);
    }

    gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(projection),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

    if (!(g_anime_cam->flags & 1)) {
        guLookAtHilite(look, g_anime_lookat_pool++, g_anime_hilite_pool++,
                       (float)anime_get_key_s16(keys->eye[0]) / 32.0,
                       (float)anime_get_key_s16(keys->eye[1]) / 32.0,
                       (float)anime_get_key_s16(keys->eye[2]) / 32.0,
                       (float)anime_get_key_s16(keys->at[0]) / 32.0,
                       (float)anime_get_key_s16(keys->at[1]) / 32.0,
                       (float)anime_get_key_s16(keys->at[2]) / 32.0, trig_sin(roll), trig_cos(roll),
                       0.0f, g_anime_cam->light[0], g_anime_cam->light[1], g_anime_cam->light[2],
                       g_anime_cam->light[3], g_anime_cam->light[4], g_anime_cam->light[5],
                       (signed char)g_anime_cam->tex_w, (signed char)g_anime_cam->tex_h);
        gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(look), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    }

    guMtxF2L(mf, world);
    gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(world), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

    guMtxIdent(ident);
    gSPMatrix(g_glistp++, K0_TO_PHYS(ident), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (g_anime_cam->clip != 0) {
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RNX, g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RNY, g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RPX, 0x10000 - g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RPY, 0x10000 - g_anime_cam->clip);
    }

    if (g_anime_cam->scissor0 | g_anime_cam->scissor1 | g_anime_cam->scissor2
        | g_anime_cam->scissor3) {
        gDPSetScissor(g_glistp++, G_SC_NON_INTERLACE, g_anime_cam->scissor0, g_anime_cam->scissor1,
                      g_anime_cam->scissor2, g_anime_cam->scissor3);
    }
}

void anime_set_cam(AnimeCamera *camera, float (*mf)[4])
{
    unsigned short roll;
    unsigned short persp_norm;
    Mtx *projection;
    Mtx *look;
    Mtx *ident;
    Mtx *world;

    projection = g_anime_mtx_pool++;
    look = g_anime_mtx_pool++;
    ident = g_anime_mtx_pool++;
    world = g_anime_mtx_pool++;

    roll = camera->roll;

    g_anime_cam = camera;

    anime_draw_model(0);

    if (g_anime_cam->vp != NULL) {
        g_anime_viewport_pool[g_anime_viewport_count] = *g_anime_cam->vp;
        gSPViewport(g_glistp++, &g_anime_viewport_pool[g_anime_viewport_count]);
        g_anime_viewport_count++;

        if (g_anime_viewport_count >= 5) {
            PRINTF(("ERROR!! out of buffer Tvp in lt_sys.h\n"));
        }
    } else {
        gSPViewport(g_glistp++, &g_anime_default_viewport);
    }

    if (!(g_anime_cam->flags & 1)) {
        guPerspective(projection, &persp_norm, (2 * (float)g_anime_cam->fovy * 180.0f) / 32768.0f,
                      4.0f / 3, g_anime_cam->near, g_anime_cam->far, 1.0f);
        gSPPerspNormalize(g_glistp++, persp_norm);
    } else {
        guOrtho(projection, g_anime_cam->left, g_anime_cam->right, g_anime_cam->bottom,
                g_anime_cam->top, g_anime_cam->near, g_anime_cam->far, 1.0f);
    }

    gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(projection),
              G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);

    if (!(g_anime_cam->flags & 1)) {
        guLookAtHilite(look, g_anime_lookat_pool++, g_anime_hilite_pool++, g_anime_cam->eye.x,
                       g_anime_cam->eye.y, g_anime_cam->eye.z, g_anime_cam->at.x, g_anime_cam->at.y,
                       g_anime_cam->at.z, trig_sin(roll), trig_cos(roll), 0.0f,
                       g_anime_cam->light[0], g_anime_cam->light[1], g_anime_cam->light[2],
                       g_anime_cam->light[3], g_anime_cam->light[4], g_anime_cam->light[5],
                       (signed char)g_anime_cam->tex_w, (signed char)g_anime_cam->tex_h);
        gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(look), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
    }

    guMtxF2L(mf, world);
    gSPMatrix(g_glistp++, OS_K0_TO_PHYSICAL(world), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);

    guMtxIdent(ident);
    gSPMatrix(g_glistp++, K0_TO_PHYS(ident), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (g_anime_cam->clip != 0) {
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RNX, g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RNY, g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RPX, 0x10000 - g_anime_cam->clip);
        gMoveWd(g_glistp++, G_MW_CLIP, G_MWO_CLIP_RPY, 0x10000 - g_anime_cam->clip);
    }

    if (g_anime_cam->scissor0 | g_anime_cam->scissor1 | g_anime_cam->scissor2
        | g_anime_cam->scissor3) {
        gDPSetScissor(g_glistp++, G_SC_NON_INTERLACE, g_anime_cam->scissor0, g_anime_cam->scissor1,
                      g_anime_cam->scissor2, g_anime_cam->scissor3);
    }
}

void anime_add_light_from_keys(AnimeLightKeys *keys)
{
    g_anime_lights->l[g_anime_light_next].l.col[0] = anime_get_key_s16(keys->col[0]);
    g_anime_lights->l[g_anime_light_next].l.col[1] = anime_get_key_s16(keys->col[1]);
    g_anime_lights->l[g_anime_light_next].l.col[2] = anime_get_key_s16(keys->col[2]);
    g_anime_lights->l[g_anime_light_next].l.pad1 = 0;
    g_anime_lights->l[g_anime_light_next].l.colc[0] =
        g_anime_lights->l[g_anime_light_next].l.col[0];
    g_anime_lights->l[g_anime_light_next].l.colc[1] =
        g_anime_lights->l[g_anime_light_next].l.col[1];
    g_anime_lights->l[g_anime_light_next].l.colc[2] =
        g_anime_lights->l[g_anime_light_next].l.col[2];
    g_anime_lights->l[g_anime_light_next].l.pad2 = 0;
    g_anime_lights->l[g_anime_light_next].l.dir[0] =
        (signed char)(int)(trig_cos(anime_get_key_angle(keys->dir[0])) * 127.0f);
    g_anime_lights->l[g_anime_light_next].l.dir[1] =
        (signed char)(int)(trig_cos(anime_get_key_angle(keys->dir[1])) * 127.0f);
    g_anime_lights->l[g_anime_light_next].l.dir[2] =
        (signed char)(int)(trig_cos(anime_get_key_angle(keys->dir[2])) * 127.0f);
    g_anime_lights->l[g_anime_light_next].l.pad3 = 0;
    g_anime_light_next++;
}

void anime_set_ambient(AnimeAmbient *ambient)
{
    if (g_anime_light_next < 0) {
        if (ambient->keep == 0) {
            g_anime_lights[1] = g_anime_lights[0];
            g_anime_light_next = g_anime_light_count;
        } else {
            g_anime_lights[1] = g_anime_default_lights;
            g_anime_light_next = 0;
        }

        g_anime_lights++;
    }

    g_anime_lights->a.l.col[0] = g_anime_lights->a.l.colc[0] = ambient->col[0];
    g_anime_lights->a.l.col[1] = g_anime_lights->a.l.colc[1] = ambient->col[1];
    g_anime_lights->a.l.col[2] = g_anime_lights->a.l.colc[2] = ambient->col[2];

    anime_draw_model(0);
}

void anime_add_light(AnimeLight *light)
{
    g_anime_lights->l[g_anime_light_next].l.col[0] = light->col[0];
    g_anime_lights->l[g_anime_light_next].l.col[1] = light->col[1];
    g_anime_lights->l[g_anime_light_next].l.col[2] = light->col[2];
    g_anime_lights->l[g_anime_light_next].l.pad1 = 0;
    g_anime_lights->l[g_anime_light_next].l.colc[0] =
        g_anime_lights->l[g_anime_light_next].l.col[0];
    g_anime_lights->l[g_anime_light_next].l.colc[1] =
        g_anime_lights->l[g_anime_light_next].l.col[1];
    g_anime_lights->l[g_anime_light_next].l.colc[2] =
        g_anime_lights->l[g_anime_light_next].l.col[2];
    g_anime_lights->l[g_anime_light_next].l.pad2 = 0;
    g_anime_lights->l[g_anime_light_next].l.dir[0] = light->dir[0];
    g_anime_lights->l[g_anime_light_next].l.dir[1] = light->dir[1];
    g_anime_lights->l[g_anime_light_next].l.dir[2] = light->dir[2];
    g_anime_lights->l[g_anime_light_next].l.pad3 = 0;
    g_anime_light_next++;

    anime_draw_model(0);
}

void anime_draw_root(AnimeJoint *joint, unsigned int kind)
{
    AnimeJoint *subtree;
    unsigned int ref;

    if (kind == ANIME_KIND_DEMO) {
        anime_push_joint(joint, NULL);
    }

    if (!(joint->model & ANIME_KIND_ANIME)) {
        if (joint->model & ANIME_ADDR_MASK) {
            ref = joint->model & ANIME_ADDR_MASK;
            anime_draw_model(ref);
        }
    } else {
        ref = ANIME_REF(joint->model);
        subtree = (AnimeJoint *)(ref & ANIME_ADDR_MASK);

        if (subtree->model != 0) {
            anime_draw_model(subtree->model);
            anime_pop_joint();
        }

        if (subtree->child != 0) {
            anime_draw_joint(ANIME_JOINT_AT(subtree, subtree->child));
        }

        if (subtree->sibling != 0) {
            anime_draw_joint(ANIME_JOINT_AT(subtree, subtree->sibling));
        }
    }

    if (kind == ANIME_KIND_DEMO && ((joint->rx | joint->ry | joint->rz) & ANIME_ROT_BILLBOARD)) {
        anime_pop_joint();
    }

    if (joint->child) {
        anime_draw_joint(ANIME_JOINT_AT(joint, joint->child));
    }

    if (joint->sibling) {
        anime_draw_joint(ANIME_JOINT_AT(joint, joint->sibling));
    }

    if (kind == ANIME_KIND_DEMO) {
        anime_pop_joint();
    }
}

void anime_draw_joint(AnimeJoint *joint)
{
    unsigned int model;
    int ref;
    AnimeJoint *subtree;

    anime_push_joint(joint, NULL);

    model = joint->model;

    if (!(model & ANIME_KIND_ANIME)) {
        if (model & ANIME_ADDR_MASK) {
            ref = model & ANIME_ADDR_MASK;
            anime_draw_model(ref);
        }
    } else {
        ref = ANIME_REF(model);
        subtree = (AnimeJoint *)(ref & ANIME_ADDR_MASK);

        if (subtree->model != 0) {
            anime_draw_model(subtree->model);
        }

        if (subtree->child != 0) {
            anime_draw_joint(ANIME_JOINT_AT(subtree, subtree->child));
        }

        if (subtree->sibling != 0) {
            anime_draw_joint(ANIME_JOINT_AT(subtree, subtree->sibling));
        }
    }

    if ((joint->rx | joint->ry | joint->rz) & ANIME_ROT_BILLBOARD) {
        anime_pop_joint();
    }

    if (g_anime_local != 0) {
        if (joint->child != 0) {
            anime_draw_joint(ANIME_JOINT_AT(joint, joint->child));
        }

        anime_pop_joint();
    } else {
        anime_pop_joint();

        if (joint->child != 0) {
            anime_draw_joint(ANIME_JOINT_AT(joint, joint->child));
        }
    }

    if (joint->sibling != 0) {
        anime_draw_joint(ANIME_JOINT_AT(joint, joint->sibling));
    }
}

void anime_draw_chr_root(AnimeJoint *joint, unsigned int kind, ObjSolid *model_node)
{
    ObjSolid *next;
    unsigned int model;

    if (model_node == NULL) {
        model_node = Net_sld_req(g_anime_cur_solid);
        model_node->Onode_parent = NULL;
        g_anime_cur_solid->child = model_node;
    } else if ((joint->model != model_node->AModel) & ANIME_REF_MASK) {
        obj_alloc_free_below(g_anime_cur_solid);
        model_node = Net_sld_req(g_anime_cur_solid);
        model_node->Onode_parent = NULL;
        g_anime_cur_solid->child = model_node;
    }

    model = joint->model;
    model_node->AModel = model;

    if (model != 0) {
        anime_draw_model(joint->model);
    }

    if (joint->child != 0) {
        next = anime_get_child_node(joint, model_node);

        if (next != NULL) {
            anime_draw_chr_joint(ANIME_JOINT_AT(joint, joint->child), next);
        }
    } else {
        next = model_node->child;

        if (next != NULL) {
            obj_alloc_free_child(model_node);
        }
    }

    if (joint->sibling != 0) {
        next = anime_get_sibling_node(joint, model_node);

        if (next != NULL) {
            anime_draw_chr_joint(ANIME_JOINT_AT(joint, joint->sibling), next);
        }
    } else {
        next = model_node->sibling;

        if (next != NULL) {
            obj_alloc_free_sibling(model_node);
        }
    }
}

void anime_draw_chr_joint(AnimeJoint *joint, ObjSolid *solid)
{
    ObjSolid *saved_solid;
    ObjSolid *node;
    ObjSolid *sibling;
    unsigned int model;
    int ref;
    AnimeJoint *subtree;

    saved_solid = g_anime_cur_solid;

    if (solid->init_glist != NULL) {
        g_anime_solid_ready = 0;
        g_anime_cur_solid = solid;
    }

    anime_push_joint(joint, solid);

    model = joint->model;

    if (!(model & ANIME_KIND_ANIME)) {
        if (model & ANIME_ADDR_MASK) {
            ref = model & ANIME_ADDR_MASK;
            anime_draw_model(ref);
        }
    } else {
        ref = ANIME_REF(model);
        subtree = (AnimeJoint *)(ref & ANIME_ADDR_MASK);

        if (subtree->model != 0) {
            anime_draw_model(subtree->model);
        }

        if (subtree->child != 0) {
            anime_draw_chr_joint(ANIME_JOINT_AT(subtree, subtree->child), solid);
        }

        if (subtree->sibling != 0) {
            anime_draw_chr_joint(ANIME_JOINT_AT(subtree, subtree->sibling), solid);
        }
    }

    if ((joint->rx | joint->ry | joint->rz) & ANIME_ROT_BILLBOARD) {
        anime_pop_joint();
    }

    if (saved_solid != g_anime_cur_solid) {
        g_anime_solid_ready = 0;
        g_anime_cur_solid = saved_solid;
    }

    if (joint->child != 0) {
        node = anime_get_child_node(joint, solid);

        if (node != NULL) {
            anime_draw_chr_joint(ANIME_JOINT_AT(joint, joint->child), node);
        }
    } else {
        node = solid->child;

        if (node != NULL) {
            obj_alloc_free_child(solid);
        }
    }

    anime_pop_joint();

    if (joint->sibling != 0) {
        node = anime_get_sibling_node(joint, solid);

        if (node != NULL) {
            anime_draw_chr_joint(ANIME_JOINT_AT(joint, joint->sibling), node);
        }
    } else {
        sibling = solid->sibling;

        if (sibling != NULL) {
            obj_alloc_free_sibling(solid);
        }
    }
}

ObjSolid *anime_get_child_node(AnimeJoint *joint, ObjSolid *solid)
{
    unsigned int model;
    ObjSolid *node;
    ObjSolid *first;

    node = solid->child;
    model = joint[joint->child].model & ANIME_ADDR_MASK;

    if (node == NULL || model != (node->AModel & ANIME_REF_MASK)) {
        first = node;

        if (node != NULL) {
            node = node->sibling;

            while (node != NULL && model != (node->AModel & ANIME_REF_MASK)) {
                node = node->sibling;
            }
        }

        if (node != NULL) {
            obj_alloc_move_child_front(solid, node);
        } else {
            anime_delete_model_node(solid, model + ANIME_KIND_JMODEL);
            node = Net_sld_req(solid);
            node->Onode_parent = solid;
            node->AModel = model + ANIME_KIND_JMODEL;
            solid->child = node;

            if (first != NULL) {
                node->sibling = first;
            }
        }
    }

    return node;
}

ObjSolid *anime_get_sibling_node(AnimeJoint *joint, ObjSolid *solid)
{
    unsigned int model;
    ObjSolid *node;
    ObjSolid *first;

    node = solid->sibling;
    model = joint[joint->sibling].model & ANIME_ADDR_MASK;

    if (node == NULL || model != (node->AModel & ANIME_REF_MASK)) {
        first = node;

        if (node != NULL) {
            node = node->sibling;

            while (node != NULL && model != (node->AModel & ANIME_REF_MASK)) {
                node = node->sibling;
            }
        }

        if (node != NULL) {
            obj_alloc_move_sibling_front(solid, node);
        } else {
            anime_delete_model_node(solid->Onode_parent, model + ANIME_KIND_JMODEL);
            node = Net_sld_req(solid);
            node->Onode_parent = solid->Onode_parent;
            node->AModel = model + ANIME_KIND_JMODEL;
            solid->sibling = node;

            if (first != NULL) {
                node->sibling = first;
            }
        }
    }

    return node;
}

int anime_delete_model_node(ObjSolid *solid, unsigned int model)
{
    ObjSolid *parent;
    ObjSolid *sibling;

    for (;;) {
        parent = solid->Onode_parent;

        if (parent == NULL) {
            return 0;
        }

        sibling = solid->sibling;

        if (sibling != NULL && anime_delete_model_in(sibling, model)) {
            return 1;
        }

        solid = parent;
    }
}

int anime_delete_model_in(ObjSolid *solid, unsigned int model)
{
    ObjSolid *prev = solid->Onode_parent;
    ObjSolid *first;
    ObjSolid *next;
    ObjSolid *node;

    if (prev == NULL) {
        return 0;
    }

    if (model == solid->AModel) {
        obj_alloc_free_child(solid);

        node = solid->sibling;

        if (node != NULL) {
            first = prev->child;

            if (solid == first) {
                prev->child = node;
            } else {
                next = first->sibling;
                prev = first;

                while (solid != next) {
                    prev = next;
                    next = next->sibling;
                }

                prev->sibling = node;
            }
        } else {
            prev->child = NULL;
        }

        obj_alloc_free_net_solid(solid);
        return 1;
    }

    node = solid->child;

    if (node != NULL && anime_delete_model_in(node, model)) {
        return 1;
    }

    node = solid->sibling;

    if (node != NULL && anime_delete_model_in(node, model)) {
        return 1;
    }

    return 0;
}

void anime_push_joint(AnimeJoint *joint, ObjSolid *solid)
{
    Mtx *joint_mtx;
    Mtx *billboard_mtx;
    Mtx *align_mtx;

    float (*parent)[4][4];
    float (*cur)[4][4];
    float (*billboard)[4][4];
    float align_mf[4][4];

    if (g_anime_mtx_top > g_anime_mtx_stack) {
        parent = g_anime_mtx_top - 1;
    } else {
        parent = NULL;
    }

    cur = g_anime_mtx_top++;

    anime_joint_to_mtx(*cur, joint, solid);

    if (g_anime_rsp_mtx) {
        joint_mtx = g_anime_mtx_pool++;
        math_mtx_to_fixed(*cur, joint_mtx);
        gSPMatrix(g_glistp++, K0_TO_PHYS(joint_mtx), G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    } else {
        if (parent != NULL) {
            math_mtx_multiply(*parent, *cur);
        }

        *(AnimeMtx *)g_anime_world_mtx = *(AnimeMtx *)cur;
    }

    if ((joint->rx | joint->ry | joint->rz) & ANIME_ROT_BILLBOARD) {
        billboard = g_anime_mtx_top++;

        math_mtx_rotate_inverse(*billboard, (joint->rx & ANIME_ROT_BILLBOARD) ? g_math_solid_rx : 0,
                                (joint->ry & ANIME_ROT_BILLBOARD) ? g_math_solid_ry : 0,
                                (joint->rz & ANIME_ROT_BILLBOARD) ? g_math_solid_rz : 0);

        guAlignF(align_mf, 0,
                 ((joint->ry & ANIME_ROT_BILLBOARD) || (joint->rz & ANIME_ROT_BILLBOARD))
                     ? -g_anime_view_x
                     : 0.0f,
                 ((joint->rz & ANIME_ROT_BILLBOARD) || (joint->rx & ANIME_ROT_BILLBOARD))
                     ? -g_anime_view_y
                     : 0.0f,
                 ((joint->rx & ANIME_ROT_BILLBOARD) || (joint->ry & ANIME_ROT_BILLBOARD))
                     ? -g_anime_view_z
                     : 0.0f);

        if (g_anime_rsp_mtx) {
            billboard_mtx = g_anime_mtx_pool++;
            math_mtx_to_fixed(*billboard, billboard_mtx);
            gSPMatrix(g_glistp++, K0_TO_PHYS(billboard_mtx),
                      G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

            align_mtx = g_anime_mtx_pool++;
            math_mtx_to_fixed(align_mf, align_mtx);
            gSPMatrix(g_glistp++, K0_TO_PHYS(align_mtx),
                      G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
            return;
        }

        math_mtx_multiply(*cur, *billboard);
        math_mtx_multiply(*billboard, align_mf);
        *(AnimeMtx *)g_anime_world_mtx = *(AnimeMtx *)align_mf;
    }
}

void anime_mtx_set_scale(float (*mf)[4], float scale)
{
    mf[0][1] = mf[0][2] = mf[0][3] = mf[1][0] = mf[1][2] = mf[1][3] = mf[2][0] = mf[2][1] =
        mf[2][3] = 0.0f;
    mf[0][0] = mf[1][1] = mf[2][2] = scale;
    mf[3][3] = 1.0f;
}

void anime_pop_joint(void)
{
    g_anime_mtx_top--;

    if (g_anime_rsp_mtx) {
        gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
    }
}

void anime_draw_model(unsigned int dlist)
{
    Gfx end = g_anime_gfx_end;
    Gfx branch = g_anime_gfx_branch;
    unsigned int start = 0;
    unsigned int stop = 0;
    Gfx *patch = NULL;
    Gfx *copy = NULL;
    int seg;
    float scale;

    if ((dlist & ANIME_NO_MODEL) == ANIME_NO_MODEL) {
        return;
    }

    seg = -1;

    if (g_anime_solid_ready == 0) {
        while (++seg < WAVE_SEGMENT_COUNT) {
            if (g_anime_cur_solid->SegWave[seg].data != 0) {
                gSPSegment(g_glistp++, seg + WAVE_SEGMENT_FIRST,
                           OS_K0_TO_PHYSICAL(g_anime_cur_solid->SegWave[seg].data));
            }
        }

        if (((unsigned int)g_anime_cur_solid->init_glist & ANIME_GLIST_RELOAD)
            || ((unsigned int)g_anime_cur_solid->init_glist & ANIME_ADDR_MASK)
                   != (unsigned int)g_anime_init_glist) {
            if (((unsigned int)g_anime_cur_solid->init_glist & ANIME_ADDR_MASK) != 0) {
                g_anime_init_glist =
                    (Gfx *)((unsigned int)g_anime_cur_solid->init_glist & ANIME_ADDR_MASK);

                if ((unsigned int)g_anime_cur_solid->init_glist & ANIME_GLIST_COPY) {
                    for (; end.force_structure_alignment
                           != g_anime_init_glist->force_structure_alignment;
                         g_glistp++, g_anime_init_glist++) {
                        *g_glistp = *g_anime_init_glist;

                        if (branch.words.w0 == g_anime_init_glist->words.w0) {
                            start = (unsigned int)g_anime_init_glist;
                            patch = g_glistp;
                            stop = g_anime_init_glist->words.w1;
                        }

                        if (stop != 0 && stop == (unsigned int)g_anime_init_glist) {
                            copy = g_glistp;
                            gSPBranchList(patch, g_glistp);
                        }

                        if (copy != NULL && *(signed char *)g_anime_init_glist == G_VTX) {
                            if (g_anime_init_glist->words.w1 >= start
                                && g_anime_init_glist->words.w1 < stop) {
                                g_glistp->words.w1 =
                                    g_glistp->words.w1 + (unsigned int)patch - start;
                            }
                        }
                    }
                } else {
                    gSPDisplayList(g_glistp++, g_anime_init_glist);
                }
            } else {
                gDPPipeSync(g_glistp++);
            }
        } else {
            gDPPipeSync(g_glistp++);
        }

        if ((unsigned int)g_anime_cur_solid->init_glist & ANIME_GLIST_LOOKAT) {
            gSPLookAtX(g_glistp++, g_anime_lookat_pool - 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
            gSPLookAtY(g_glistp++, (char *)g_anime_lookat_pool + 0xF);
#else
            gSPLookAtY(g_glistp++, (char *)g_anime_lookat_pool - 0x10);
#endif
        }
    } else {
        gDPPipeSync(g_glistp++);
    }

    if (dlist == 0) {
        return;
    }

    g_anime_solid_ready = 1;

    if (g_anime_rsp_mtx) {
        gSPDisplayList(g_glistp++, dlist);
    } else if (g_anime_mtx_top > g_anime_mtx_stack) {
        scale = 1.0f;

        if ((g_pl_shadow_obj == g_anime_cur_solid && g_pl_1 != NULL
             && ((g_pl_1->Pcharacter == CHR_GOE && dlist == (unsigned int)g_goemon_head_dl)
                 || (g_pl_1->Pcharacter == CHR_EBI && dlist == (unsigned int)g_ebisumaru_head_dl)
                 || (g_pl_1->Pcharacter == CHR_SAS && dlist == (unsigned int)g_sasuke_head_dl)
                 || (g_pl_1->Pcharacter == CHR_YAE && dlist == (unsigned int)g_yae_head_dl)))
            || (g_anime_cur_solid->SegWave[0].wave_no == WAVE_OPENING_EBISUMARU
                && dlist == (unsigned int)g_opening_ebisumaru_head_dl)
            || dlist == (unsigned int)g_gfx_data_joy_cam_part_0_dl) {
            scale = 2.5f;
        } else if ((g_pl_shadow_obj == g_anime_cur_solid && g_pl_1 != NULL
                    && g_pl_1->Pcharacter == CHR_YAE && dlist == (unsigned int)g_yae_head_6_dl)
                   || dlist == (unsigned int)g_gfx_data_joy_cam_part_5_dl) {
            scale = 2.0f;
        }

        g_anime_shadow_mtx = g_anime_mtx_pool++;

        if (g_anime_shadow) {
            anime_mtx_set_scale(g_anime_world_mtx, scale);
        }

        math_mtx_to_fixed(g_anime_world_mtx, g_anime_shadow_mtx);
        gSPMatrix(g_glistp++, K0_TO_PHYS(g_anime_shadow_mtx),
                  G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
        gSPDisplayList(g_glistp++, g_anime_shadow_dls[g_anime_cur_solid->Oshadow_dlist]);
        gSPPopMatrix(g_glistp++, G_MTX_MODELVIEW);
    } else {
        gSPDisplayList(g_glistp++, g_anime_shadow_dls[g_anime_cur_solid->Oshadow_dlist]);
    }

    if ((unsigned int)g_anime_cur_solid->init_glist & ANIME_GLIST_RELOAD) {
        gSPNumLights(g_glistp++, g_anime_light_count);
        gSPLight(g_glistp++, &g_anime_lights->a, g_anime_light_count + 1);
    }
}

void anime_push_solid(ObjSolid *solid)
{
    float mf[4][4];
    Mtx *mtx;

    math_solid_to_mtx(mf, solid);

    mtx = g_anime_mtx_pool++;
    math_mtx_to_fixed(mf, mtx);
    gSPMatrix(g_glistp++, K0_TO_PHYS(mtx), G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);

    if (solid->rx == ANGLE_BILLBOARD || solid->ry == ANGLE_BILLBOARD
        || solid->rz == ANGLE_BILLBOARD) {
        mtx = g_anime_mtx_pool++;

        guAlign(mtx, 0, ANIME_NEGATE_IF_BILLBOARD(solid->ry, solid->rz, g_anime_view_x),
                ANIME_NEGATE_IF_BILLBOARD(solid->rx, solid->rz, g_anime_view_y),
                ANIME_NEGATE_IF_BILLBOARD(solid->rx, solid->ry, g_anime_view_z));
        gSPMatrix(g_glistp++, K0_TO_PHYS(mtx), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
    }

    g_anime_mtx_top = g_anime_mtx_stack;
}

void anime_joint_to_mtx(float (*mf)[4], AnimeJoint *joint, ObjSolid *solid)
{
    float sin_x, cos_x;
    float sin_y, cos_y;
    float sin_z, cos_z;
    float step;
    unsigned short delta;
    float sx, sy, sz;
    unsigned short rot[3];
    float sinxsiny;
    float cosxsiny;

    mf[0][3] = 0.0f;
    mf[1][3] = 0.0f;
    mf[2][3] = 0.0f;
    mf[3][3] = 1.0f;
    mf[3][0] = (float)anime_get_key_s16(joint->tx) / 32.0;
    mf[3][1] = (float)anime_get_key_s16(joint->ty) / 32.0;
    mf[3][2] = (float)anime_get_key_s16(joint->tz) / 32.0;

    anime_get_key_rot(joint, rot);

    sx = (float)(unsigned int)anime_get_key_u16(joint->sx) / 256.0;
    sy = (float)(unsigned int)anime_get_key_u16(joint->sy) / 256.0;
    sz = (float)(unsigned int)anime_get_key_u16(joint->sz) / 256.0;

    if (solid != NULL) {
        if (g_anime_cur_blend > 0.0f) {
            delta = (rot[0] - solid->rx) & ANGLE_MASK;
            if (delta > 408 && delta < 616) {
                math_flip_rotation(&solid->rx, &solid->ry, &solid->rz);
                delta = rot[0] - solid->rx;
            }

            if (!(delta & ANGLE_HALF)) {
                step = (delta & ANGLE_MASK) / (g_anime_cur_blend + 1.0f);
            } else {
                step = (unsigned short)(ANGLE_FULL
                                        - (unsigned short)(((ANGLE_FULL - delta) & ANGLE_MASK)
                                                           / (g_anime_cur_blend + 1.0f)))
                     & ANGLE_MASK;
            }

            rot[0] = (unsigned short)step + solid->rx;

            if (!((rot[1] - solid->ry) & ANGLE_HALF)) {
                step = ((rot[1] - solid->ry) & ANGLE_MASK) / (g_anime_cur_blend + 1.0f);
            } else {
                step = (unsigned short)(ANGLE_FULL
                                        - (unsigned short)(((solid->ry - rot[1]) & ANGLE_MASK)
                                                           / (g_anime_cur_blend + 1.0f)))
                     & ANGLE_MASK;
            }

            rot[1] = (unsigned short)step + solid->ry;

            if (!((rot[2] - solid->rz) & ANGLE_HALF)) {
                step = ((rot[2] - solid->rz) & ANGLE_MASK) / (g_anime_cur_blend + 1.0f);
            } else {
                step = (unsigned short)(ANGLE_FULL
                                        - (unsigned short)(((solid->rz - rot[2]) & ANGLE_MASK)
                                                           / (g_anime_cur_blend + 1.0f)))
                     & ANGLE_MASK;
            }

            rot[2] = (unsigned short)step + solid->rz;

            // clang-format off
            rot[0] &= ANGLE_MASK; rot[1] &= ANGLE_MASK; rot[2] &= ANGLE_MASK;
            // clang-format on

            mf[3][0] = (mf[3][0] - solid->tx) / (g_anime_cur_blend + 1.0f) + solid->tx;
            mf[3][1] = (mf[3][1] - solid->ty) / (g_anime_cur_blend + 1.0f) + solid->ty;
            mf[3][2] = (mf[3][2] - solid->tz) / (g_anime_cur_blend + 1.0f) + solid->tz;

            sx = solid->sx + (sx - solid->sx) / (g_anime_cur_blend + 1.0f);
            sy = solid->sy + (sy - solid->sy) / (g_anime_cur_blend + 1.0f);
            sz = solid->sz + (sz - solid->sz) / (g_anime_cur_blend + 1.0f);
        }

        sin_x = trig_sincos(rot[0], &cos_x);
        sin_y = trig_sincos(rot[1], &cos_y);
        sin_z = trig_sincos(rot[2], &cos_z);
        sinxsiny = sin_x * sin_y;
        cosxsiny = cos_x * sin_y;

        mf[0][0] = cos_y * cos_z;
        mf[0][1] = cos_y * sin_z;
        mf[0][2] = -sin_y;
        mf[1][0] = sinxsiny * cos_z - cos_x * sin_z;
        mf[1][1] = sinxsiny * sin_z + cos_x * cos_z;
        mf[1][2] = sin_x * cos_y;
        mf[2][0] = cosxsiny * cos_z + sin_x * sin_z;
        mf[2][1] = cosxsiny * sin_z - sin_x * cos_z;
        mf[2][2] = cos_x * cos_y;

        solid->rx = rot[0];
        solid->ry = rot[1];
        solid->rz = rot[2];
        solid->sx = sx;
        solid->sy = sy;
        solid->sz = sz;
        solid->tx = mf[3][0];
        solid->ty = mf[3][1];
        solid->tz = mf[3][2];
    } else {
        sin_x = trig_sincos(rot[0], &cos_x);
        sin_y = trig_sincos(rot[1], &cos_y);
        sin_z = trig_sincos(rot[2], &cos_z);
        sinxsiny = sin_x * sin_y;
        cosxsiny = cos_x * sin_y;

        mf[0][0] = cos_y * cos_z;
        mf[0][1] = cos_y * sin_z;
        mf[0][2] = -sin_y;
        mf[1][0] = sinxsiny * cos_z - cos_x * sin_z;
        mf[1][1] = sinxsiny * sin_z + cos_x * cos_z;
        mf[1][2] = sin_x * cos_y;
        mf[2][0] = cosxsiny * cos_z + sin_x * sin_z;
        mf[2][1] = cosxsiny * sin_z - sin_x * cos_z;
        mf[2][2] = cos_x * cos_y;
    }

    if (sx != 1.0) {
        mf[0][0] *= sx;
        mf[0][1] *= sx;
        mf[0][2] *= sx;
    }

    if (sy != 1.0) {
        mf[1][0] *= sy;
        mf[1][1] *= sy;
        mf[1][2] *= sy;
    }

    if (sz != 1.0) {
        mf[2][0] *= sz;
        mf[2][1] *= sz;
        mf[2][2] *= sz;
    }
}

unsigned short anime_get_key_u16(unsigned short track)
{
    unsigned short cur;
    unsigned short next;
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
        frame = g_anime_cur_frame;
        frac = g_anime_cur_frame - frame;
    }

    if (frac == 0.0f) {
        return anime_decode_key(track, -1, NULL, frame);
    }

    if (g_anime_frame_total - 1.0f <= frame) {
        cur = anime_decode_key(track, 0, (short *)&next, frame);
    } else {
        next = anime_decode_key(track, frame, (short *)&cur, frame + 1);
    }

    return cur + (unsigned short)((next - cur) * frac);
}

short anime_get_key_s16(unsigned short track)
{
    short cur;
    short next;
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
        frame = g_anime_cur_frame;
        frac = g_anime_cur_frame - frame;
    }

    if (frac == 0.0f) {
        return anime_decode_key(track, -1, NULL, frame);
    }

    if (g_anime_frame_total - 1.0f <= frame) {
        cur = anime_decode_key(track, 0, &next, frame);
    } else {
        next = anime_decode_key(track, frame, &cur, frame + 1);
    }

    return cur + (short)((next - cur) * frac);
}

unsigned short anime_get_key_angle(unsigned short track)
{
    unsigned short cur;
    unsigned short next;
    short delta;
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
        frame = g_anime_cur_frame;
        frac = g_anime_cur_frame - frame;
    }

    if (frac == 0.0f) {
        return anime_decode_key(track, -1, NULL, frame);
    }

    if (g_anime_frame_total - 1.0f <= frame) {
        cur = anime_decode_key(track, 0, (short *)&next, frame);
    } else {
        next = anime_decode_key(track, frame, (short *)&cur, frame + 1);
    }

    delta = (unsigned short)((next - cur) & ANGLE_MASK);

    while (delta > ANGLE_HALF) {
        delta -= ANGLE_FULL;
    }

    return (short)((short)cur + (short)(delta * frac)) & ANGLE_MASK;
}

void anime_get_key_rot(AnimeJoint *joint, unsigned short *rot)
{
    int track_frame;
    float frac;
    float track_frac;
    int frame;
    unsigned short cur_rot;
    short delta;
    unsigned short next_rot[3];
    unsigned short track[3];

    track[0] = joint->rx;
    track[1] = joint->ry;
    track[2] = joint->rz;
    frame = g_anime_cur_frame;
    frac = g_anime_cur_frame - frame;
    track_frame = frame;
    track_frac = frac;

    track[0] &= ANIME_TRACK_MASK;

    if (track[0] > ANIME_TRACK_CONST_MIN) {
        rot[0] = next_rot[0] = track[0] - ANIME_TRACK_CONST_BIAS;
    } else {
        if (track[0] & ANIME_TRACK_FIXED) {
            track_frac = 0.0f;
            track[0] &= ANIME_TRACK_IDX_MASK;
            track_frame = 0;
        }

        if (!(track_frac != 0.0f)) {
            rot[0] = next_rot[0] = anime_decode_key(track[0], -1, NULL, track_frame);
        } else if (g_anime_frame_total - 1.0f <= track_frame) {
            rot[0] = anime_decode_key(track[0], 0, (short *)&next_rot[0], track_frame);
        } else {
            next_rot[0] =
                anime_decode_key(track[0], track_frame, (short *)&rot[0], track_frame + 1);
        }

        track_frame = frame;
        track_frac = frac;
    }

    track[1] &= ANIME_TRACK_MASK;

    if (track[1] > ANIME_TRACK_CONST_MIN) {
        rot[1] = next_rot[1] = track[1] - ANIME_TRACK_CONST_BIAS;
    } else {
        if (track[1] & ANIME_TRACK_FIXED) {
            track_frac = 0.0f;
            track[1] &= ANIME_TRACK_IDX_MASK;
            track_frame = 0;
        }

        if (!(track_frac != 0.0f)) {
            rot[1] = next_rot[1] = anime_decode_key(track[1], -1, NULL, track_frame);
        } else if (g_anime_frame_total - 1.0f <= track_frame) {
            rot[1] = anime_decode_key(track[1], 0, (short *)&next_rot[1], track_frame);
        } else {
            next_rot[1] =
                anime_decode_key(track[1], track_frame, (short *)&rot[1], track_frame + 1);
        }

        track_frame = frame;
        track_frac = frac;
    }

    track[2] &= ANIME_TRACK_MASK;

    if (track[2] > ANIME_TRACK_CONST_MIN) {
        rot[2] = next_rot[2] = track[2] - ANIME_TRACK_CONST_BIAS;
    } else {
        if (track[2] & ANIME_TRACK_FIXED) {
            track_frac = 0.0f;
            track[2] &= ANIME_TRACK_IDX_MASK;
            track_frame = 0;
        }

        if (track_frac == 0.0f) {
            rot[2] = next_rot[2] = anime_decode_key(track[2], -1, NULL, track_frame);
        } else if (g_anime_frame_total - 1.0f <= track_frame) {
            rot[2] = anime_decode_key(track[2], 0, (short *)&next_rot[2], track_frame);
        } else {
            next_rot[2] =
                anime_decode_key(track[2], track_frame, (short *)&rot[2], track_frame + 1);
        }

        track_frame = frame;
        track_frac = frac;
    }

    if (frac != 0.0f) {
        if (rot[0] != next_rot[0]) {
            delta = (next_rot[0] - rot[0]) & ANGLE_MASK;
            if (delta > 408 && delta < 616) {
                math_flip_rotation(&rot[0], &rot[1], &rot[2]);
            }

            delta = (next_rot[0] - rot[0]) & ANGLE_MASK;
            while (delta > ANGLE_HALF) {
                delta -= ANGLE_FULL;
            }

            rot[0] = (short)((short)rot[0] + (short)(delta * frac)) & ANGLE_MASK;
        }

        if (rot[1] != next_rot[1]) {
            delta = (next_rot[1] - rot[1]) & ANGLE_MASK;
            while (delta > ANGLE_HALF) {
                delta -= ANGLE_FULL;
            }

            rot[1] = (short)((short)rot[1] + (short)(delta * frac)) & ANGLE_MASK;
        }

        if (rot[2] != next_rot[2]) {
            delta = (next_rot[2] - rot[2]) & ANGLE_MASK;
            while (delta > ANGLE_HALF) {
                delta -= ANGLE_FULL;
            }

            rot[2] = (short)((short)rot[2] + (short)(delta * frac)) & ANGLE_MASK;
        }
    }
}

unsigned short anime_decode_key(unsigned short pos, int frame_a, short *out_a, int frame_b)
{
    unsigned char code;
    unsigned char hi;
    unsigned short len;

    hi = 0;

    for (;;) {
        code = ANIME_KEY(pos++);

        if (code < 0x78) {
            if (code >= 0x60) {
                hi = ANIME_KEY(pos++);
            } else if (code >= 0x40) {
                hi++;
            } else if (code >= 0x20) {
                hi--;
            }

            len = code & 0x1F;

            if (frame_a >= 0) {
                if (!len || frame_a < len) {
                    *out_a = (hi << 8) + ANIME_KEY(pos + frame_a);
                    frame_a = -1;
                } else {
                    frame_a -= len;
                }
            }

            if (!len || frame_b < len) {
                return (hi << 8) + ANIME_KEY(pos + frame_b);
            }

            frame_b -= len;
            pos += len;
        } else if (code < 0xF0) {
            if (code >= 0xD8) {
                hi = ANIME_KEY(pos++);
            } else if (code >= 0xB8) {
                hi++;
            } else if (code >= 0x98) {
                hi--;
            }

            len = code - 0x78;
            len &= 0x1F;

            if (len != 0) {
                len += 2;
            }

            if (frame_a >= 0) {
                if (!len || frame_a < len) {
                    *out_a = (hi << 8) + ANIME_KEY(pos);
                    frame_a = -1;
                } else {
                    frame_a -= len;
                }
            }

            if (!len || frame_b < len) {
                return (hi << 8) + ANIME_KEY(pos);
            }

            frame_b -= len;
            pos++;
        } else {
            len = code & 0xF;

            if (frame_a >= 0) {
                if (!len || frame_a < len) {
                    *out_a = (ANIME_KEY(pos + frame_a * 2) << 8) + ANIME_KEY(pos + frame_a * 2 + 1);
                    frame_a = -1;
                } else {
                    frame_a -= len;
                }
            }

            if (!len || frame_b < len) {
                return (ANIME_KEY(pos + frame_b * 2) << 8) + ANIME_KEY(pos + frame_b * 2 + 1);
            }

            frame_b -= len;
            hi = ANIME_KEY(pos + len * 2 - 2);
            pos += len * 2;
        }
    }
}

float anime_get_frame_count(ObjSolid *solid)
{
    unsigned int kind;
    unsigned int ref;
    unsigned int hdr;

    kind = solid->AModel & ANIME_KIND_MASK;
    ref = solid->AModel & ANIME_REF_MASK;

    switch (kind) {
        case ANIME_KIND_DEMO:
        case ANIME_KIND_ANIME:
        case ANIME_KIND_JCHAR:
            break;

        default:
            return 0.0f;
    }

    if (ref == 0) {
        return 0.0f;
    }

    hdr = *(unsigned int *)ANIME_REF_SOLID(solid, ref);

    return ANIME_HDR_FRAMES(hdr);
}

void anime_set_default_ambient(unsigned char r, unsigned char g, unsigned char b)
{
    g_anime_default_lights.a.l.col[0] = g_anime_default_lights.a.l.colc[0] = r;
    g_anime_default_lights.a.l.col[1] = g_anime_default_lights.a.l.colc[1] = g;
    g_anime_default_lights.a.l.col[2] = g_anime_default_lights.a.l.colc[2] = b;
}

void anime_set_view(AnimeCamera *camera)
{
    g_anime_view_x = camera->eye.x - camera->at.x;
    g_anime_view_y = camera->eye.y - camera->at.y;
    g_anime_view_z = camera->eye.z - camera->at.z;
    g_anime_view_roll = camera->roll;

    anime_rotate_view(g_anime_cur_solid);
}

int anime_spawn_parts(void *task, ObjSolid *src)
{
    ObjSolid *part;
    int i;
    ObjSolid pose;
    int model;
    signed char count;

    count = 0;

    pose = *src;

    *(int *)&pose = 0;
    pose.rx = 0;
    pose.ry = 0;
    pose.rz = 0;

    model = anime_locate_joint(&pose, src, ANIME_TARGET_NTH_JOINT + 1);

    while (model != 0) {
        part = obj_alloc_back(task, OBJ_KIND_SOLID, 1);

        if (part == NULL) {
            return count;
        }

        math_copy_transform(part, &pose);
        part->AModel = model + ANIME_KIND_MODEL;
        part->header.pri = src->header.pri;
        part->init_glist = src->init_glist;

        for (i = 0; i < WAVE_SEGMENT_COUNT; i++) {
            part->SegWave[i] = src->SegWave[i];
        }

        count++;

        pose.rx = 0;
        pose.ry = 0;
        pose.rz = 0;

        model = anime_locate_joint(&pose, src, count + (ANIME_TARGET_NTH_JOINT + 1));
    }

    return count;
}

int anime_locate_joint(ObjSolid *out, ObjSolid *solid, int target)
{
    return anime_locate_joint_at(out, solid, solid->AModel, solid->time, solid->blend, target);
}

int anime_locate_joint_at(ObjSolid *out, ObjSolid *solid, unsigned int model, float frame,
                          float blend, int target)
{
    ObjSolid pose;
    AnimeJoint *joint;
    ObjSolid *child;
    ObjSolid *right;
    ObjSolid *path_solid;
    unsigned int *script;
    unsigned int hdr;
    AnimeJoint *last_root;
    unsigned int joint_id;
    int found;
    int roots_left;
    unsigned char i;
    unsigned char depth;
    unsigned char have_parent;

    g_anime_found_solid = NULL;
    g_anime_cur_frame = frame;
    g_anime_cur_blend = blend;
    child = NULL;
    have_parent = 0;
    g_anime_cur_solid = solid;

    if ((model & ANIME_KIND_MASK) != ANIME_KIND_JCHAR) {
        right = NULL;
    } else {
        right = g_anime_cur_solid->child;
    }

    script = (unsigned int *)ANIME_REF(model & ANIME_REF_MASK);
    hdr = *script++;

    if (!hdr) {
        return 0;
    }

    joint = NULL;
    g_anime_local = ANIME_HDR_LOCAL(hdr);
    roots_left = ANIME_HDR_ROOTS(hdr);
    g_anime_frame_total = ANIME_HDR_FRAMES(hdr);

    // clang-format off
    g_anime_cur_keys = (unsigned char *) ANIME_REF(*script); script += ANIME_HDR_CAMERAS(hdr) + ANIME_HDR_LIGHTS(hdr) + 1;
    // clang-format on
    depth = 0;

    if ((target & ANIME_TARGET_MASK) == ANIME_TARGET_NTH_JOINT) {
        g_anime_joint_countdown = target - ANIME_TARGET_NTH_JOINT;
    } else {
        g_anime_joint_countdown = 0;
    }

    if ((target & ANIME_TARGET_MASK) == ANIME_TARGET_NTH_ROOT) {
        g_anime_root_countdown = target - ANIME_TARGET_NTH_ROOT;
    } else {
        g_anime_root_countdown = 0;
    }

    for (;;) {
        if (!joint) {
            if (roots_left--) {
            } else {
                break;
            }

            joint = last_root = (AnimeJoint *)ANIME_REF(*script);
            script++;

            if ((model & ANIME_KIND_MASK) == ANIME_KIND_DEMO) {
                g_anime_path_joint[depth] = joint;
                g_anime_path_solids[depth] = NULL;
                depth = 1;
            }

            if (g_anime_root_countdown && --g_anime_root_countdown == 0) {
                break;
            }
        } else if ((model & ANIME_KIND_MASK) == ANIME_KIND_DEMO) {
            g_anime_path_joint[depth] = joint;
            g_anime_path_solids[depth] = NULL;
            depth = 1;
        }

        if (!joint) {
            depth = 0;
            continue;
        }

        joint_id = joint->model & ANIME_ADDR_MASK;

        if ((unsigned int)target == joint_id
            || (joint_id && g_anime_joint_countdown && --g_anime_joint_countdown == 0)) {
            break;
        }

        if (joint->child) {
            if (right) {
                child = anime_get_child_node(joint, right);
                if (!child && right->child) {
                    obj_alloc_free_child(right);
                }
            }

            if (!right || child) {
                found = anime_find_joint_path(ANIME_JOINT_AT(joint, joint->child), target, depth,
                                              child);
                depth = found;

                if (found) {
                    break;
                }
            }
        }

        depth = 0;

        if (right && !anime_get_sibling_node(joint, right) && right->sibling) {
            obj_alloc_free_sibling(right);
        }

        if (joint->sibling) {
            joint = ANIME_JOINT_AT(joint, joint->sibling);
        } else {
            joint = NULL;
        }
    }

    if (out) {
        if (depth) {
            if ((solid->tx != 0.0f) | (solid->ty != 0.0f) | (solid->tz != 0.0f) | solid->rx
                | solid->ry | solid->rz | (solid->sx != 1.0f) | (solid->sy != 1.0f)
                | (solid->sz != 1.0f)) {
                math_solid_to_mtx(g_anime_mtx_stack[have_parent++], solid);
            }

            for (i = 0; i < depth; i++) {
                path_solid = g_anime_path_solids[i];

                if (path_solid) {
                    pose.tx = path_solid->tx;
                    pose.ty = path_solid->ty;
                    pose.tz = path_solid->tz;
                    pose.rx = path_solid->rx;
                    pose.ry = path_solid->ry;
                    pose.rz = path_solid->rz;
                    pose.sx = path_solid->sx;
                    pose.sy = path_solid->sy;
                    pose.sz = path_solid->sz;
                    anime_joint_to_mtx(g_anime_mtx_stack[have_parent], g_anime_path_joint[i],
                                       &pose);
                } else {
                    anime_joint_to_mtx(g_anime_mtx_stack[have_parent], g_anime_path_joint[i], NULL);
                }

                if (have_parent) {
                    math_mtx_multiply(g_anime_mtx_stack[0], g_anime_mtx_stack[1]);
                    *(AnimeMtx *)g_anime_mtx_stack[0] = *(AnimeMtx *)g_anime_mtx_stack[1];
                } else {
                    have_parent = 1;
                }
            }

            joint = g_anime_path_joint[depth - 1];
            math_mtx_decompose(&out->tx, &out->ty, &out->tz, &out->rx, &out->ry, &out->rz, &out->sx,
                               &out->sy, &out->sz, g_anime_mtx_stack[0]);
        } else {
            if (!last_root || (unsigned int)target != (last_root->model & ANIME_ADDR_MASK)) {
                return 0;
            }

            joint = (AnimeJoint *)ANIME_REF(*script);
            math_copy_transform(out, solid);
        }

        if (joint->rx & ANIME_ROT_BILLBOARD) {
            out->rx = ANGLE_BILLBOARD;
        }
        if (joint->ry & ANIME_ROT_BILLBOARD) {
            out->ry = ANGLE_BILLBOARD;
        }
        if (joint->rz & ANIME_ROT_BILLBOARD) {
            out->rz = ANGLE_BILLBOARD;
        }
    } else if (depth) {
        joint = g_anime_path_joint[depth - 1];
    } else {
        joint = last_root;

        if (!last_root || (unsigned int)target != (last_root->model & ANIME_ADDR_MASK)) {
            return 0;
        }
    }

    if (g_anime_found_solid) {
        return (int)g_anime_found_solid;
    }

    return joint->model;
}

int anime_find_joint_path(AnimeJoint *joint, unsigned int target, int depth, ObjSolid *solid)
{
    ObjSolid *sibling;
    ObjSolid *child;
    unsigned int model;
    int found;

    g_anime_path_joint[depth] = joint;
    sibling = NULL;
    child = NULL;
    g_anime_path_solids[depth] = solid;
    model = joint->model & ANIME_ADDR_MASK;

    if (target == model
        || (model != 0 && g_anime_joint_countdown != 0 && --g_anime_joint_countdown == 0)) {
        g_anime_found_solid = solid;
        return (depth + 1) & 0xFF;
    }

    if (joint->child != 0) {
        if (solid != NULL) {
            child = anime_get_child_node(joint, solid);

            if (child == NULL && solid->child != NULL) {
                obj_alloc_free_child(solid);
            }
        }

        if (solid == NULL || child != NULL) {
            found = anime_find_joint_path(ANIME_JOINT_AT(joint, joint->child), target,
                                          g_anime_local != 0 ? depth + 1 : depth, child);

            if (found != 0) {
                return found & 0xFF;
            }
        }
    }

    if (joint->sibling != 0) {
        if (solid != NULL) {
            sibling = anime_get_sibling_node(joint, solid);

            if (sibling == NULL && solid->sibling != NULL) {
                obj_alloc_free_sibling(solid);
            }
        }

        if (solid == NULL || sibling != NULL) {
            found = anime_find_joint_path(ANIME_JOINT_AT(joint, joint->sibling), target, depth,
                                          sibling);

            if (found != 0) {
                return found & 0xFF;
            }
        }
    }

    return 0;
}

int anime_replace_models(ObjSolid *target_solid, unsigned int model, unsigned int *table)
{
    ObjSolid *right;
    unsigned int *script;
    unsigned int hdr;
    unsigned int ref;
    AnimeJoint *joint;
    ObjSolid *solid;
    int spare;
    unsigned int roots_left;

    g_anime_cur_solid = target_solid;

    if (g_anime_cur_solid != NULL && model == 0) {
        model = target_solid->AModel;
    }

    if ((model & ANIME_KIND_MASK) != ANIME_KIND_JCHAR) {
        right = NULL;
    } else {
        right = g_anime_cur_solid->child;
    }

    script = (unsigned int *)ANIME_REF_SOLID(g_anime_cur_solid, model & ANIME_REF_MASK);
    hdr = *script++;

    if (hdr == 0) {
        return 0;
    }

    g_anime_local = ANIME_HDR_LOCAL(hdr);
    roots_left = ANIME_HDR_ROOTS(hdr);
    g_anime_frame_total = ANIME_HDR_FRAMES(hdr);
    g_anime_cur_keys = (unsigned char *)ANIME_REF_SOLID(g_anime_cur_solid, *script);

    if (script == NULL) {
        PRINTF(("WAWAWAWAWAWAWAWAWA!!!!!!!\n"));
        PRINTF(("NANI YATONNJYA !!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
        PRINTF(("!!!!!!!!!!!!!!!!!!!!!!!!!\n"));
    }

    script += ANIME_HDR_CAMERAS(hdr) + ANIME_HDR_LIGHTS(hdr) + 1;

    for (;;) {
        if (roots_left-- == 0) {
            break;
        }

        joint = (AnimeJoint *)ANIME_REF(*script);
        script++;

        if (joint != 0) {
            anime_replace_joint_models(joint, table, right);
        } else {
            PRINTF(("TRANS DAME "));
            PRINTF((""));
        }
    }

    return 1;
}

int anime_replace_joint_models(AnimeJoint *joint, unsigned int *table, ObjSolid *solid)
{
    ObjSolid *sibling;
    ObjSolid *child;
    int i;

    child = NULL;
    sibling = NULL;

    for (i = 0; table[i] != 0; i += 2) {
        if ((joint->model & ANIME_ADDR_MASK) == table[i]) {
            joint->model = table[i + 1];

            if (solid != NULL && (solid->AModel & ANIME_REF_MASK) == table[i]) {
                solid->AModel = table[i + 1];
            }
        }
    }

    if (joint->child != 0) {
        if (solid != NULL) {
            child = anime_get_child_node(joint, solid);

            if (child == NULL && solid->child != NULL) {
                obj_alloc_free_child(solid);
            }
        }

        anime_replace_joint_models(ANIME_JOINT_AT(joint, joint->child), table, child);
    }

    if (joint->sibling != 0) {
        if (solid != NULL) {
            sibling = anime_get_sibling_node(joint, solid);

            if (sibling == NULL && solid->sibling != NULL) {
                obj_alloc_free_sibling(solid);
            }
        }

        anime_replace_joint_models(ANIME_JOINT_AT(joint, joint->sibling), table, sibling);
    }

    return 0;
}

void anime_rotate_view(ObjSolid *solid)
{
    unsigned short rx;
    unsigned short ry;
    unsigned short rz;
    float sin_x;
    float cos_x;
    float sin_y;
    float cos_y;
    float sin_z;
    float cos_z;
    float sinxsiny;
    float cosxsiny;
    float x;
    float y;
    float z;

    rx = solid->rx;
    ry = solid->ry;
    rz = solid->rz;
    sin_x = trig_sincos(rx, &cos_x);
    sin_y = trig_sincos(ry, &cos_y);
    sin_z = trig_sincos(rz, &cos_z);

    sinxsiny = sin_x * sin_y;
    cosxsiny = cos_x * sin_y;

    x = (cos_y * cos_z * g_anime_view_x) + (((sinxsiny * cos_z) - (cos_x * sin_z)) * g_anime_view_y)
      + (((cosxsiny * cos_z) + (sin_x * sin_z)) * g_anime_view_z);
    y = (cos_y * sin_z * g_anime_view_x) + (((sinxsiny * sin_z) + (cos_x * cos_z)) * g_anime_view_y)
      + (((cosxsiny * sin_z) - (sin_x * cos_z)) * g_anime_view_z);
    z = (-sin_y * g_anime_view_x) + (sin_x * cos_y * g_anime_view_y)
      + (cos_x * cos_y * g_anime_view_z);
    g_anime_view_x = x;
    g_anime_view_y = y;
    g_anime_view_z = z;
}
