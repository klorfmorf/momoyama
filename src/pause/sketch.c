/*
 * Author: Masahiro Yamamoto
 */

#include "pause/sketch.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "douchu/pl_init.h"
#include "pause/atlas.h"
#include "pause/cmap_data.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/gfx_data.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/okutani.h"
#include "sys/play.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/atlas_face/atlas_face.h"
#include "gfx/pause_uni/pause_uni.h"

// clang-format off

// <<<<< data >>>>>
AnimeCamera g_sketch_cam = {
    { 0.0f, 0.0f, 100.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0xA00, 50.0f, 2000.0f, { 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    32, 32, 0, 0, NULL, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
};

AnimeLight g_sketch_light = { { 100, 100, 100 }, { 0xFF, 0xFF, 0xFF } };

AnimeAmbient g_sketch_ambient = { { 0x80, 0x80, 0x80 }, 0 };

unsigned short g_sketch_waves[] = { WAVE_ATLAS, WAVE_ATLAS_FACE, WAVE_PAUSE_UNI, 0 };

Gfx g_sketch_copy_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 0x80),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsSPEndDisplayList(),
};

Gfx g_sketch_scissor_dl[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 92, 80, 260, 192),
    gsSPDisplayList(g_gfx_data_lit_opa_dl),
    gsSPEndDisplayList(),
};

Gfx g_sketch_unscissor_dl[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 320, 240),
    gsSPEndDisplayList(),
};

#if defined(JAPAN_0) || defined(JAPAN_1)
// 視点切替
unsigned short g_sketch_cam_angle[] = { 0x118, 0x119, 0x11A, 0x11B, 0 };
#endif

// <<<<< bss >>>>>
int g_sketch_back_tex;
int g_sketch_icons;
int g_sketch_icons_2;
Gfx g_sketch_fade_dl[8];
// clang-format on

void sketch_load_tex(void)
{
    wave_uty_load_list(g_sketch_waves);
    g_sketch_back_tex = yamamoto_alloc_tex(288, 208, 16, 0, g_pause_uni_tex_1, WAVE_PAUSE_UNI);
    g_sketch_icons = yamamoto_alloc_tex(64, 32, 16, 0, g_pause_uni_tex_2, WAVE_PAUSE_UNI);
    g_sketch_icons_2 = yamamoto_alloc_tex(64, 32, 16, 0, g_pause_uni_tex_3, WAVE_PAUSE_UNI);
}

void sketch_free_tex(void)
{
    yamamoto_free_tex(g_sketch_back_tex);
    yamamoto_free_tex(g_sketch_icons);
    yamamoto_free_tex(g_sketch_icons_2);
}

Gfx *sketch_begin_copy(Gfx *gfx)
{
    gSPDisplayList(gfx++, g_sketch_copy_dl);
    gSPEndDisplayList(gfx);
    return gfx;
}

Gfx *sketch_draw_tile(Gfx *gfx, int x, int y, int width, int height, int sprite, int s, int t)
{
    ObjSpriteTex *entry = &g_yamamoto_tex_table[sprite];
    unsigned short *texels = (unsigned short *)GetAddress((int)entry->data, entry->wave);
    int right;
    int bottom;

    gDPPipeSync(gfx++);
    gDPLoadTextureTile(gfx++, texels + (entry->width * t + s), G_IM_FMT_RGBA, G_IM_SIZ_16b,
                       entry->width, 0, 0, 0, width - 1, height - 1, 0, G_TX_CLAMP, G_TX_CLAMP,
                       G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    right = x + width - 1;
    bottom = y + height - 1;
    gSPTextureRectangle(gfx++, x << 2, y << 2, right << 2, bottom << 2, G_TX_RENDERTILE, 0, 0,
                        4 << 10, 1 << 10);
    gSPEndDisplayList(gfx);

    return gfx;
}

ObjSolid *sketch_add_pl(Task *task, int type, int draw_list)
{
    unsigned int id;
    ObjSolid *model;

    switch (type) {
        default:
        case CHR_GOE:
            id = ANIME_MODEL(g_atlas_face_goemon_dl);
            break;
        case CHR_EBI:
            id = ANIME_MODEL(g_atlas_face_ebisumaru_dl);
            break;
        case CHR_SAS:
            id = ANIME_MODEL(g_atlas_face_sasuke_dl);
            break;
        case CHR_YAE:
            id = ANIME_MODEL(g_atlas_face_yae_dl);
            break;
    }

    model = okutani_add_solid(
        task, id, (Gfx *)((unsigned int)g_atlas_tex_edge_dl | ANIME_GLIST_COPY), 0.0f, 0.0f, 0.0f,
        0x8000, 0x8000, 0x8000, 3.0f, 3.0f, 3.0f, WAVE_ATLAS_FACE, 0);
    model->header.pri = draw_list;
    return model;
}

ObjSolid *sketch_add_yajirushi(Task *task, int draw_list)
{
    ObjSolid *model =
        okutani_add_solid(task, ANIME_MODEL(g_pause_uni_yajirushi_dl),
                          (Gfx *)((unsigned int)g_atlas_tex_edge_dl | ANIME_GLIST_COPY), 0.0f, 0.0f,
                          0.0f, 0x8000, 0x8000, 0x8000, 3.0f, 3.0f, 3.0f, WAVE_PAUSE_UNI, 0);

    model->header.pri = draw_list;
    return model;
}

void sketch_yajirushi_main(Task *task, ObjSolid *obj)
{
    link3D_update(task);
}

Task *sketch_yajirushi_create(Task *parent, float x, float y, float z, int draw_list)
{
    Task *task = tsk_create_last_from(parent, sketch_yajirushi_main, 0);

    if (task == NULL) {
        return NULL;
    }

    link3D_set_parent(task, parent);
    link3D_set_pos(task, x, y, z);
    sketch_add_yajirushi(task, draw_list);
    link3D_update(task);

    return task;
}

void cmap_main(Task *cmap, ObjSolid *obj)
{
    CmapWork *L = CMAP_WORK(cmap);
    Link3DWork *link = &L->link;
    Gfx *gfx;

    if (0.001 < L->speed) {
        if (ABS_DIFF(L->target_y, L->y) < L->speed) {
            L->y = L->target_y;
            L->speed = 0.0f;
        } else if (L->target_y < L->y) {
            L->y -= L->speed;
        } else {
            L->y += L->speed;
        }
    }

    if (L->color != NULL) {
        gfx = L->color;
        gDPSetPrimColor(gfx++, 0, 0, L->fade * 15, 0, 255 - L->fade * 15, 255);
        ANIME_WRITEBACK(L->color, gfx);
        L->fade += L->fade_step;

        if (L->fade < 0) {
            L->fade = 0;
            L->fade_step = 1;
        }

        if (L->fade > 17) {
            L->fade = 17;
            L->fade_step = -1;
        }
    }

    switch (L->mode) {
        case CMAP_SPIN:
            L->turn_y.angle += 2;
            L->turn_y.angle &= ANGLE_MASK;
            break;

        case CMAP_FLATTEN:
            if (L->turn_x.frames == 0 && L->turn_y.frames == 0) {
                L->mode = CMAP_SPIN;
            }

        case CMAP_TILT:
            if (L->turn_x.frames != 0) {
                L->turn_x.angle = (L->turn_x.angle + L->turn_x.step) & ANGLE_MASK;
                L->turn_x.frames--;
            } else {
                L->turn_x.angle = L->turn_x.target;
            }

            if (L->turn_y.frames != 0) {
                L->turn_y.angle = (L->turn_y.angle + L->turn_y.step) & ANGLE_MASK;
                L->turn_y.frames--;
            } else {
                L->turn_y.angle = L->turn_y.target;
            }
            break;
    }

    link->offset_rx = L->turn_x.angle;
    link->offset_ry = L->turn_y.angle;
    link->offset_z = L->z;
    link->offset_x = L->x;
    link->offset_y = L->y;
    link3D_update(cmap);
}

void cmap_delete(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    cmap_data_reset_color(L->color);
    tsk_kill_with_children(cmap);
}

int cmap_is_moving(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    if (0.001 < L->speed) {
        return 1;
    }

    return 0;
}

void cmap_view_flat(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);
    int delta;

    L->turn_x.target = 0;
    L->mode = CMAP_FLATTEN;
    L->turn_x.frames = 8;

    delta = (L->turn_x.target - L->turn_x.angle) & ANGLE_MASK;
    if (delta > 0x200) {
        delta -= 0x400;
    }

    L->turn_x.step = delta / L->turn_x.frames;
}

void cmap_view_tilted(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);
    int delta;

    L->mode = CMAP_TILT;
    L->turn_x.target = 0x80;
    L->turn_x.frames = 8;

    delta = (L->turn_x.target - L->turn_x.angle) & ANGLE_MASK;
    if (delta > 0x200) {
        delta -= 0x400;
    }

    L->turn_x.step = delta / L->turn_x.frames;
    L->turn_y.target = 0;
    L->turn_y.frames = 8;

    delta = (L->turn_y.target - L->turn_y.angle) & ANGLE_MASK;
    if (delta > 0x200) {
        delta -= 0x400;
    }

    L->turn_y.step = delta / L->turn_y.frames;
}

void cmap_rise(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    L->target_y = L->y + 100.0;
    L->speed = 100.0f / 6;
}

void cmap_sink(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    L->target_y = L->y - 100.0;
    L->speed = 100.0f / 6;
}

void cmap_set_above(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    L->y = 87.5f;
}

void cmap_set_below(Task *cmap)
{
    CmapWork *L = CMAP_WORK(cmap);

    L->y = -112.5f;
}

Task *cmap_create(Task *task, int draw_list, int unused, int castle, int floor, int room,
                  unsigned char *bits)
{
    Task *cmap = tsk_create_model_last_from(
        task, cmap_main, cmap_data_get_floor_model(castle, floor, bits), g_sketch_scissor_dl, 0.0f,
        0.0f, 0.0f, 0, 0, 0, 0.1f, 0.1f, 0.1f, WAVE_PAUSE_UNI, 0);
    CmapWork *L;
    ObjSolid *node;
    ObjSolid *model;
    int mark_room;
    float dx;
    float dz;

    PRINTF(("cmap_create: in \n"));

    if (cmap == NULL) {
        return NULL;
    }

    PRINTF(("Error: _type_=%d \n", unused));
    L = CMAP_WORK(cmap);
    link3D_set_parent(cmap, NULL);
    link3D_update(cmap);

    L->model = (ObjSolid *)cmap->obj_head;
    L->model->header.pri = draw_list;
    L->x = 15.0f;
    L->y = -12.5f;
    L->z = 0.0f;

    if (room != -1 && room < cmap_data_get_room_count(castle, floor)
        && (bits[room / 8] & (1 << (room % 8)))) {
        ObjSolid point;

        L->color = cmap_data_find_color(castle, floor, room);
        L->fade = 0;
        L->fade_step = 1;

        anime_locate_joint(&point, L->model, room + 0xE0000001);
        model = L->model;
        dx = model->tx - point.tx;
        dz = model->tz - point.tz;
        L->radius = sqrtf(dx * dx + dz * dz);
        L->angle = trig_atan2(dx, dz) & ANGLE_MASK;
    } else {
        L->angle = 0;
        L->radius = 0.0f;
    }

    if (g_save.has_area_marker[castle] != 0 && cmap_data_get_mark_floor(castle) == floor) {
        ObjSolid mark;

        PRINTF(("やじるし君もってるぞ \n"));
        mark_room = cmap_data_get_mark_room(castle);
        anime_locate_joint(&mark, L->model, mark_room + 0xE0000001);
        sketch_yajirushi_create(cmap, mark.tx, mark.ty, mark.tz, draw_list + 1);
    }

    node = yamamoto_alloc_solid_back(cmap, draw_list);
    if (node != NULL) {
        node->init_glist = g_sketch_scissor_dl;
    }

    node = yamamoto_alloc_solid_back(cmap, draw_list + 2);
    if (node != NULL) {
        node->init_glist = g_sketch_unscissor_dl;
    }

    PRINTF(("cmap_create: out \n"));
    return cmap;
}

int sketch_get_floor_y(int index, int count)
{
    return 112 / (count + 1) * index + 37;
}

void sketchback_main(Task *panel, ObjSolid *obj)
{
#if !defined(JAPAN_0) && !defined(JAPAN_1)
    static char *g_sketch_cam_angle[] = { "Camera\x01 Angle" };
#endif
    Gfx *gfx;
    int x;
    int y;
    int row;
    int col;
    int i;
    int pos;
    SketchbackWork *L = SKETCHBACK_WORK(panel);

    if (!L->still) {
        if ((L->blink_timer & 0x1F) == 0) {
            if (L->arrow_next > 0) {
                yamamoto_show_sprite(L->sprite_screen, L->arrow_next);
            }
            if (L->arrow_prev > 0) {
                yamamoto_show_sprite(L->sprite_screen, L->arrow_prev);
            }

            L->blink_timer = 0;
        } else if ((L->blink_timer & 0xF) == 0) {
            if (L->arrow_next > 0) {
                yamamoto_hide_sprite(L->sprite_screen, L->arrow_next);
            }
            if (L->arrow_prev > 0) {
                yamamoto_hide_sprite(L->sprite_screen, L->arrow_prev);
            }
        }

        L->blink_timer++;
    }

    link2D_update(panel);
    x = L->link.x;
    y = L->link.y;
    gfx = L->gfx;
    L->model->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = sketch_begin_copy(gfx);

    for (row = 0; row < 208; row += 52) {
        for (i = 0; i < 9; i++) {
            col = i * 32;
            gfx = sketch_draw_tile(gfx, x + col, y + row, 32, 52, g_sketch_back_tex, col, row);
        }
    }

    gfx++;
    L->text->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    yamamoto_set_font_pal(gfx, 0);

    gfx = yamamoto_begin_text(gfx);
#if defined(JAPAN_0) || defined(JAPAN_1)
    yamamoto_set_font_size(14, 16, 2, 4);
    gfx = yamamoto_draw_text(gfx, x + 0x58, y + 0x11,
                             (unsigned char *)cmap_data_get_castle_name(L->castle));
    yamamoto_set_font_size(12, 16, 0, 4);
    gfx = yamamoto_draw_text(gfx, x + 0xD2, y + 0x3C,
                             (unsigned char *)cmap_data_get_floor_name(L->castle, L->floor));
    yamamoto_set_font_size(10, 12, 0, 2);
    gfx = yamamoto_draw_text(gfx, x + 0xEF, y + 0x13, (unsigned char *)g_sketch_cam_angle);
    yamamoto_set_font_size(10, 8, 1, 4);

    for (i = 1; i <= L->floor_count; i++) {
        pos = sketch_get_floor_y(i, L->floor_count);
        gfx = yamamoto_draw_text(
            gfx, x + 0x14, pos + y + 4,
            (unsigned char *)cmap_data_get_floor_name(L->castle, L->floor_count - i));
    }
#else
    yamamoto_set_font_size(8, 12, 1, 0);
    gfx = yamamoto_draw_text(gfx, x + 84, y + 14,
                             (unsigned char *)cmap_data_get_castle_name(L->castle));
    yamamoto_set_font_size(8, 12, 0, 4);
    gfx = yamamoto_draw_text(gfx, x + 210, y + 68,
                             (unsigned char *)cmap_data_get_floor_name(L->castle, L->floor));
    yamamoto_set_font_size(8, 12, 0, -1);
    gfx = yamamoto_draw_text(gfx, x + 239, y + 14, (unsigned char *)g_sketch_cam_angle[0]);
    yamamoto_set_font_size(8, 12, 1, 4);

    for (i = 1; i <= L->floor_count; i++) {
        pos = sketch_get_floor_y(i, L->floor_count);
        gfx = yamamoto_draw_text(
            gfx, x + 20, pos + y + 3,
            (unsigned char *)cmap_data_get_floor_name(L->castle, L->floor_count - i));
    }
#endif
    PRINTF(("dl_buff=%d \r", gfx - L->gfx));
}

void sketchback_delete(Task *panel)
{
    SketchbackWork *L = SKETCHBACK_WORK(panel);

    if (panel != NULL) {
        sketch_free_tex();
        yamamoto_free_sp_screen(L->sprite_screen);

        if (L->gfx != NULL) {
            amem_free(g_sys->memory_blocks, L->gfx);
        }
    }
}

void sketchback_stop_blink(Task *panel)
{
    SketchbackWork *L = SKETCHBACK_WORK(panel);

    L->still = 1;
    yamamoto_hide_sprite(L->sprite_screen, L->arrow_next);
    yamamoto_hide_sprite(L->sprite_screen, L->arrow_prev);
}

void sketchback_start_blink(Task *panel)
{
    SketchbackWork *L = SKETCHBACK_WORK(panel);

    L->still = 0;
}

void sketchback_set_floor(Task *panel, int floor)
{
    SketchbackWork *L = SKETCHBACK_WORK(panel);

    if (panel != NULL) {
        L->floor = floor;
        L->arrow_next = ABS(L->arrow_next);
        L->arrow_prev = ABS(L->arrow_prev);
        yamamoto_show_sprite(L->sprite_screen, L->arrow_next);
        yamamoto_show_sprite(L->sprite_screen, L->arrow_prev);

        if (floor >= L->floor_count - 1) {
            yamamoto_hide_sprite(L->sprite_screen, L->arrow_next);
            L->arrow_next = -L->arrow_next;
        } else if (floor <= 0) {
            yamamoto_hide_sprite(L->sprite_screen, L->arrow_prev);
            L->arrow_prev = -L->arrow_prev;
        }
    }
}

Task *sketchback_create(Task *task, int x, int y, int draw_list, int unused_a, int unused_b,
                        int unused_c, int type, int castle, int floor)
{
    Task *panel = tsk_create_last_from(task, sketchback_main, 0);
    ObjSolid *model;
    int mark_floor;
    int i;
    SketchbackWork *L;

    if (panel == NULL) {
        return NULL;
    }

    L = SKETCHBACK_WORK(panel);
    link2D_set_parent(panel, task);
    link2D_set_pos(panel, x, y);
    L->link.destroy = (void (*)(Task *))sketchback_delete;

    L->sprite_screen = yamamoto_create_sp_screen(panel, 9, draw_list + 1);
    if (L->sprite_screen == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        sketchback_delete(panel);
        return NULL;
    }

    L->model = yamamoto_alloc_solid_front(panel, draw_list);
    if (L->model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        sketchback_delete(panel);
        return NULL;
    }

    L->text = yamamoto_alloc_solid_front(panel, draw_list + 2);
    if (L->text == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        sketchback_delete(panel);
        return NULL;
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->gfx = amem_alloc(g_sys->memory_blocks, 6800);
#else
    L->gfx = amem_alloc(g_sys->memory_blocks, 7600);
#endif
    if (L->gfx == NULL) {
        PRINTF(("Error: not enough memory in sketchback\n"));
        sketchback_delete(panel);
        return NULL;
    }

    L->floor_count = cmap_data_get_floor_count(castle);
    write_sprite(L->sprite_screen, 222, 11, 16, 16, g_sketch_icons, 48, 0);
    write_sprite(L->sprite_screen, 222, 26, 16, 16, g_sketch_icons, 48, 16);

    for (i = 0; i < L->floor_count; i++) {
        write_sprite(L->sprite_screen, 16, sketch_get_floor_y(i + 1, L->floor_count), 32, 16,
                     g_sketch_icons_2, 0, 0);
    }

    L->arrow_next = write_sprite(L->sprite_screen, 148, 56, 16, 16, g_sketch_icons_2, 0, 16);
    L->arrow_prev = write_sprite(L->sprite_screen, 148, 168, 16, 16, g_sketch_icons_2, 16, 16);

    switch (g_save.castle_key_held[castle]) {
        case 1:
            write_sprite(L->sprite_screen, 20, 169, 24, 24, g_sketch_icons, 0, 0);
            break;
        case 2:
            write_sprite(L->sprite_screen, 44, 169, 24, 24, g_sketch_icons_2, 32, 0);
            break;
        case 3:
            write_sprite(L->sprite_screen, 68, 169, 24, 24, g_sketch_icons, 24, 0);
            break;
    }

    yamamoto_finish_sp_screen(L->sprite_screen);
    model = sketch_add_pl(panel, type, draw_list + 2);
    link2D_set_solid_pos(model, 53,
                         sketch_get_floor_y(L->floor_count - floor, L->floor_count) + 16);

    if (g_save.has_area_marker[castle] != 0) {
        mark_floor = cmap_data_get_mark_floor(castle);
        PRINTF_DEAD(("やじるし君もってるぞ \n"));
        model = sketch_add_yajirushi(panel, draw_list + 2);
        link2D_set_solid_pos(model, 12,
                             sketch_get_floor_y(L->floor_count - mark_floor, L->floor_count) + 16);
    }

    sketchback_set_floor(panel, floor);
    L->castle = castle;
    L->floor = floor;
    return panel;
}

void sketch_get_view_pos(int index, float *x, float *y, float *z)
{
    double slot = index + 0.5;

    *x = 15.0 - slot * 10.0;
    *y = slot * (374.0 / 3);
    *z = slot * (628.0 / 3);
}

void sketch_control(Task *sketch, ObjSolid *obj)
{
    SketchWork *L = SKETCH_WORK(sketch);
    float x;
    float y;
    float z;
    float lift;
    int count;
    int last;
    int last_view;
    unsigned int held;

    if (g_sys->pause_close_state == PAUSE_CLOSE_START) {
        L->fade = 0;
        tsk_chg(sketch_fade_out);
        return;
    }

    held = g_sys->controller[0].btn_held_down;
    if (held == L->last_buttons) {
        L->held_frames++;
    } else {
        L->held_frames = 1;
    }

    switch (L->mode) {
        case SKETCH_FLOOR_DOWN:
            if (cmap_is_moving(L->cmap) == 1) {
                break;
            }

            cmap_delete(L->cmap);

            if (L->floor == L->start_floor) {
                cmap_create(sketch, 1, L->character, L->castle, L->floor, L->start_room,
                            &L->bits[L->floor * 8]);
            } else {
                cmap_create(sketch, 1, -1, L->castle, L->floor, -1, &L->bits[L->floor * 8]);
            }

            sketchback_set_floor(L->back, L->floor);
            cmap_set_below(L->cmap);
            cmap_rise(L->cmap);

            switch (L->view) {
                case SKETCH_VIEW_FLAT:
                    cmap_view_flat(L->cmap);
                    break;
                case SKETCH_VIEW_TILTED:
                case SKETCH_VIEW_NEAR:
                    cmap_view_tilted(L->cmap);
                    break;
            }

            L->mode = SKETCH_FLOOR_ENTER;
            break;

        case SKETCH_FLOOR_UP:
            if (cmap_is_moving(L->cmap) == 1) {
                break;
            }

            cmap_delete(L->cmap);

            if (L->floor == L->start_floor) {
                cmap_create(sketch, 1, L->character, L->castle, L->floor, L->start_room,
                            &L->bits[L->floor * 8]);
            } else {
                cmap_create(sketch, 1, -1, L->castle, L->floor, -1, &L->bits[L->floor * 8]);
            }

            sketchback_set_floor(L->back, L->floor);
            cmap_set_above(L->cmap);
            cmap_sink(L->cmap);

            switch (L->view) {
                case SKETCH_VIEW_FLAT:
                    cmap_view_flat(L->cmap);
                    break;
                case SKETCH_VIEW_TILTED:
                case SKETCH_VIEW_NEAR:
                    cmap_view_tilted(L->cmap);
                    break;
            }

            L->mode = SKETCH_FLOOR_ENTER;
            break;

        case SKETCH_FLOOR_ENTER:
            if (cmap_is_moving(L->cmap) == 1) {
                break;
            }

            L->mode = SKETCH_IDLE;
            break;

        case SKETCH_IDLE:
            last_view = L->view;
            L->pan_x += g_sys->controller[0].stick_raw_x / 30.0;
            L->pan_y += g_sys->controller[0].stick_raw_y / 30.0;

            if (L->pan_x < -60.0f) {
                L->pan_x = -60.0f;
            } else if (60.0f < L->pan_x) {
                L->pan_x = 60.0f;
            }

            if (L->pan_y < -60.0f) {
                L->pan_y = -60.0f;
            } else if (60.0f < L->pan_y) {
                L->pan_y = 60.0f;
            }

            sketch_get_view_pos(L->view_point, &x, &y, &z);
            lift = L->pan_y / sqrtf(2.0f);
            dracam_move_ipos(L->camera, L->pan_x + x, lift, -lift);
            dracam_move_pos(L->camera, L->pan_x + x, y + lift, z - lift);

            if ((held & B_BUTTON) && L->held_frames == 1) {
                count = cmap_data_get_floor_count(L->castle);
                last = count - 1;

                L->floor++;
                if (last < L->floor) {
                    L->floor = last;
                } else {
                    cmap_sink(L->cmap);
                    L->mode = SKETCH_FLOOR_UP;
                }
            } else if ((held & A_BUTTON) && L->held_frames == 1) {
                L->floor--;
                if (L->floor < 0) {
                    L->floor = 0;
                } else {
                    cmap_rise(L->cmap);
                    L->mode = SKETCH_FLOOR_DOWN;
                }
            }

            if ((held & D_CBUTTONS) && L->held_frames == 1) {
                L->view--;
                if (L->view < 0) {
                    L->view = SKETCH_VIEW_FLAT;
                }
            }

            if ((held & U_CBUTTONS) && L->held_frames == 1) {
                L->view++;
                if (L->view >= 3) {
                    L->view = SKETCH_VIEW_NEAR;
                }
            }

            if (last_view != L->view) {
                switch (L->view) {
                    case SKETCH_VIEW_FLAT:
                        cmap_view_flat(L->cmap);
                        L->view_point = 1;
                        break;
                    case SKETCH_VIEW_TILTED:
                        cmap_view_tilted(L->cmap);
                        L->view_point = 1;
                        break;
                    case SKETCH_VIEW_NEAR:
                        cmap_view_tilted(L->cmap);
                        L->view_point = 0;
                        break;
                }
            }
            break;
    }

    L->last_buttons = held;
}

void sketch_delete(Task *sketch)
{
    SketchWork *L = SKETCH_WORK(sketch);

    L->back = link2D_destroy(L->back);
    tsk_kill_with_children(sketch);
    g_sys->pause_close_state = PAUSE_CLOSE_DONE;
}

Task *sketch_create(Task *task, int character, int unused_a, int unused_b, int unused_c, int castle,
                    int floor, int room, unsigned char *bits)
{
    Task *sketch;
    float x;
    float y;
    float z;
    SketchWork *L;
    ObjSolid *node;

    sketch = tsk_create_last_from(task, sketch_fade_in, 0);
    if (sketch == NULL) {
        return NULL;
    }

    L = SKETCH_WORK(sketch);
    sketch_load_tex();
    g_sys->retraces_per_game_step = 2;

    if (g_save.has_area_marker[castle] != 0) {
        bits[cmap_data_get_mark_floor(castle) * 8] |= 1 << cmap_data_get_mark_room(castle);
    }

    node = (ObjSolid *)obj_alloc_back(sketch, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_sketch_ambient + ANIME_KIND_AMBIENT;
    node->header.pri = 0;

    node = (ObjSolid *)obj_alloc_back(sketch, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_sketch_light + ANIME_KIND_LIGHT;
    node->header.pri = 0;

    L->view_point = 1;
    L->view = SKETCH_VIEW_FLAT;
    sketch_get_view_pos(L->view_point, &x, &y, &z);

    L->camera = dracam_create(sketch, 0);
    dracam_set_pos(L->camera, x, y, z);
    dracam_set_steps(L->camera, 6.0f);

    if (L->camera == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    L->cmap = cmap_create(sketch, 1, character, castle, floor, room, &bits[floor * 8]);
    if (L->cmap == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    node = (ObjSolid *)obj_alloc_back(sketch, 2, 1);
    if (node == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    node->header.kind = 2;
    node->AModel = (unsigned int)&g_sketch_cam + ANIME_KIND_CAMERA;
    node->header.pri = 4;
    node->sx = node->sy = node->sz = 1.0f;

    L->back = sketchback_create(sketch, 20, 16, 5, unused_a, unused_b, unused_c, character, castle,
                                floor);
    if (L->back == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    L->view = g_sys_real.sketch_view;
    switch (L->view) {
        case SKETCH_VIEW_FLAT:
            cmap_view_flat(L->cmap);
            L->view_point = 1;
            break;
        case SKETCH_VIEW_TILTED:
            cmap_view_tilted(L->cmap);
            L->view_point = 1;
            break;
        case SKETCH_VIEW_NEAR:
            cmap_view_tilted(L->cmap);
            L->view_point = 0;
            break;
    }

    L->bits = bits;
    L->start_room = room;
    L->start_floor = floor;
    L->castle = castle;
    L->character = character;
    L->floor = L->start_floor;

    L->fade_obj = yamamoto_alloc_solid_front(sketch, 11);
    if (L->fade_obj == NULL) {
        PRINTF(("Error: in sketch_create\n"));
        sketch_delete(sketch);
        return NULL;
    }

    L->fade = 9;
    return sketch;
}

void sketch_fade_in(Task *sketch, ObjSolid *obj)
{
    SketchWork *L = SKETCH_WORK(sketch);
    Gfx *gfx;

    if (L->fade < 0) {
        SKETCH_WORK(sketch)->fade_obj->init_glist = NULL;
        tsk_chg(sketch_control);
        return;
    }

    gfx = g_sketch_fade_dl;

    if (L->fade_obj != NULL) {
        L->fade_obj->init_glist = ANIME_COPY_GLIST(gfx, 0);
    }

    gfx = yamamoto_begin_fill(gfx);
    gfx = yamamoto_fill_rect(gfx, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 0, L->fade * 28);
    L->fade--;
}

void sketch_fade_out(Task *sketch, ObjSolid *obj)
{
    SketchWork *L = SKETCH_WORK(sketch);
    Gfx *gfx;

    PRINTF(("sketch_fade_out: in \n"));

    if (L->fade >= 10) {
        L->fade = 9;
        g_sys_real.sketch_view = L->view;
        L->back = link2D_destroy(L->back);
        g_sys->pause_close_state = PAUSE_CLOSE_DONE;
        PRINTF(("sketch_fade_out: kill task \n"));
    }

    PRINTF(("sketch_fade_out: end \n"));
    gfx = g_sketch_fade_dl;

    if (L->fade_obj != NULL) {
        L->fade_obj->init_glist = ANIME_COPY_GLIST(gfx, 0);
    }

    gfx = yamamoto_begin_fill(gfx);
    gfx = yamamoto_fill_rect(gfx, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0, 0, L->fade * 28);
    L->fade++;
    PRINTF(("sketch_fade_out: out \n"));
}
