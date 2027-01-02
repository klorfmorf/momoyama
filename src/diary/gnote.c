/*
 * Author: Masahiro Yamamoto
 */

#include "diary/gnote.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "diary/diary.h"
#include "diary/gnote_name.h"
#include "sys/anime.h"
#include "sys/obj.h"
#include "sys/pak.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/gnote/gnote.h"

// clang-format off

// <<<<< data >>>>>
#if defined(JAPAN_0) || defined(JAPAN_1)
// コントローラパックが\nセットされていないぜ\0リセットしてさいしょから\nはじめてくれよな！
unsigned short g_gnote_no_pak_texts[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x40, 0x1, 0x6B, 0x8C, 0x71, 0x18,
    0x37, 0x20, 0xF, 0x22, 0xF, 0x48, 0, 0x85, 0x6B, 0x8C, 0x71, 0x19, 0x20, 0x18, 0xF, 0x19, 0x3F, 0x13, 0x34, 0x1,
    0x27, 0x46, 0x2F, 0x20, 0x15, 0x37, 0x33, 0x22, 0xD4, 0 };

// コントローラパックに\n異常があるぜ！
unsigned short g_gnote_pak_error_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x23, 0x1, 0x3, 0x3, 0xF6, 0xF7,
    0x40, 0xE, 0x36, 0x48, 0xD4, 0 };
#else
unsigned char *g_gnote_no_pak_texts[2] = { "The Controller Pak\001   not connected.", "Please Reset Button and \001      start again." };

unsigned char *g_gnote_pak_error_text = "   Problem with \001the Controller Pak.";
#endif

unsigned short g_gnote_waves[] = { WAVE_GNOTE, 0 };

Gfx g_gnote_copy_mode_dl[] = {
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

// <<<<< bss >>>>>
int g_gnote_back_left;
int g_gnote_back_right;
int g_gnote_pages_needed;
// clang-format on

void gnote_load_tex(void)
{
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    wave_uty_init();
    SdSet2(SD_ALL_OFF);
    wave_uty_load_list(g_gnote_waves);
    g_gnote_back_left = yamamoto_alloc_tex(160, 240, 16, 0, g_gnote_tex_1, WAVE_GNOTE);
    g_gnote_back_right = yamamoto_alloc_tex(160, 240, 16, 0, g_gnote_tex_2, WAVE_GNOTE);
}

Gfx *gnote_begin_copy(Gfx *gfx)
{
    gSPDisplayList(gfx++, g_gnote_copy_mode_dl);
    gSPEndDisplayList(gfx);
    return gfx;
}

Gfx *gnote_draw_tile(Gfx *gfx, int x, int y, int width, int height, int sprite, int s, int t)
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

Gfx *gnote_begin_strip(Gfx *gfx)
{
    gSPDisplayList(gfx++, g_gnote_copy_mode_dl);
    gSPEndDisplayList(gfx);
    return gfx;
}

Gfx *gnote_draw_strip(Gfx *gfx, int x, int y, int width, int height, unsigned short *texels)
{
    gDPPipeSync(gfx++);
    gDPLoadTextureBlock(gfx++, texels, G_IM_FMT_RGBA, G_IM_SIZ_16b, width, height, 0, G_TX_CLAMP,
                        G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + width - 1) << 2, (y + height - 1) << 2,
                        G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10);
    gSPEndDisplayList(gfx);

    return gfx;
}

void gnote_nop(void) {}

void gnote_error_wait(Task *screen, ObjSolid *obj)
{
    GnoteWork *L = GNOTE_WORK(screen);

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        L->fade_level = 0;
        tsk_chg(erase_to_option);
    }
}

int gnote_error(Task *screen, int status)
{
    GnoteWork *L = GNOTE_WORK(screen);

    switch (status) {
        case 0:
            break;

        case PFS_ERR_NOPACK:
        case PAK_ERR_NO_PAK:
        case PAK_ERR_NO_CONTROLLER:
        no_pak:
#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_set(L->label, g_gnote_no_pak_texts);
            link2D_set_pos(L->label, 128, 152);
#else
            diary_text_set(L->label, g_gnote_no_pak_texts[0]);
#endif
            tsk_chg(gnote_error_wait);
            break;

        default:
            PRINTF(("gnote: mempack error\n"));

            if (pak_is_plugged() == 0) {
                goto no_pak;
            }

            diary_text_set(L->label, g_gnote_pak_error_text);

#if defined(JAPAN_0) || defined(JAPAN_1)
            link2D_set_pos(L->label, 128, 152);
#endif

            tsk_chg(gnote_error_wait);
            break;
    }

    return status;
}

// clang-format off
// Defined here to match the order of .rodata
#if defined(JAPAN_0) || defined(JAPAN_1)
// ページ\0がんばれゴエモン
unsigned short g_gnote_page_text[] = { 0xA7, 0xAF, 0x96, 0, 0x40, 0x3B, 0x4F, 0x37, 0x94, 0x61, 0x80, 0x8B, 0 };
#else
unsigned char *g_gnote_page_text = "Page";
#endif
// clang-format on

Gfx *gnote_draw_note(Gfx *gfx, int x, int y, int file)
{
    int width = 200;
    int height = 10;
    int last_height = 2;
    unsigned short *image = (unsigned short *)GetAddress((int)g_gnote_tex_3, WAVE_GNOTE);
    unsigned char *name = (unsigned char *)g_pak_mem_pak_ptr->files[file].game_name;
    unsigned char *ext = (unsigned char *)g_pak_mem_pak_ptr->files[file].ext_name;
    int pages = g_pak_mem_pak_ptr->files[file].file_size >> 8;
    int row;

    gfx = gnote_begin_strip(gfx);
    row = (file * 32) % 192;
    gfx = gnote_draw_strip(gfx, x - 14, y, width, height, image + row * width);
    gfx = gnote_draw_strip(gfx, x - 14, y + 10, width, height, image + (row + 10) * width);
    gfx = gnote_draw_strip(gfx, x - 14, y + 20, width, height, image + (row + 20) * width);
    gfx = gnote_draw_strip(gfx, x - 14, y + 30, width, last_height, image + (row + 30) * width);

    x += 8;
    y += 2;
    yamamoto_set_font_size(8, 10, 2, 4);
    gfx = yamamoto_begin_text(gfx);
    gfx = yamamoto_draw_number(gfx, x, y, file + 1, 10);

    if (g_pak_mem_pak_ptr->file_errors[file] == 0) {
        gfx = yamamoto_draw_number(gfx, x + 40, y, pages, 100);
        gfx = yamamoto_draw_text(gfx, x + 70, y, g_gnote_page_text);
        yamamoto_set_font_size(7, 10, 0, 4);

        gfx = gnote_name_draw(gfx, x + 16, y + 16, name, 16);
#if defined(JAPAN_0) || defined(JAPAN_1)
        gfx = yamamoto_draw_char(gfx, x + 128, y + 16, 0xDC);
#else
        gfx = yamamoto_draw_char(gfx, x + 128, y + 16, 0x2E);
#endif

        yamamoto_set_font_size(7, 10, 0, 4);
        gfx = gnote_name_draw(gfx, x + 131, y + 16, ext, 4);
    }

    return gfx;
}

void gnote_list_main(Task *list, ObjSolid *obj)
{
    GnoteListWork *L = GNOTE_LIST_WORK(list);
    int i;
    int row;
    int y;

    if (L->remaining != 0) {
        if (ABS(L->remaining) >= ABS(L->speed)) {
            L->scroll += L->speed;
            L->remaining -= L->speed;
        } else {
            L->scroll += L->remaining;
            L->remaining = 0;
        }
    }

    L->scroll &= 0xFFF;
    L->scroll &= 0x1FF;
    link2D_update(list);
    obj->init_glist = g_diary_dl;
    row = ((L->scroll >> 5) - 1) & 0xF;
    y = L->link.y - (L->scroll & 0x1F) - 12;

    for (i = 0; i < 4; i++) {
        g_diary_dl = gnote_draw_note(g_diary_dl, L->link.x, y, row);
        row = (row + 1) & 0xF;
        y += 32;
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void gnote_list_scroll_by(Task *list, int remaining, int speed)
{
    GnoteListWork *L = GNOTE_LIST_WORK(list);

    L->remaining = remaining;
    L->speed = speed;
}

void gnote_list_scroll(Task *list, int direction)
{
    GnoteListWork *L = GNOTE_LIST_WORK(list);

    if (direction == 0) {
        return;
    }

    if (direction < 0) {
        L->remaining = -1 - ((L->scroll - 1) & 0x1F);
        L->speed = -8;
    } else if (direction > 0) {
        L->remaining = 32 - (L->scroll & 0x1F);
        L->speed = 8;
    }
}

void gnote_list_move_by(Task *list, int delta)
{
    GnoteListWork *L = GNOTE_LIST_WORK(list);

    L->move = delta;

    if (delta == 0) {
        if (L->scroll & 0x1F) {
            L->scroll += L->settle_step;
        }
    } else {
        L->scroll += delta;

        if (delta < 0) {
            L->settle_step = -1;
        } else {
            L->settle_step = 1;
        }
    }
}

int gnote_list_get_selected(Task *list)
{
    GnoteListWork *L = GNOTE_LIST_WORK(list);
    int file;

    if ((L->scroll & 0x1F) || L->move != 0) {
        return -1;
    }

    L->scroll &= 0xFFF;
    L->scroll &= 0x1FF;

    file = (L->scroll >> 5) & 0xF;
    if (g_pak_mem_pak_ptr->file_errors[file] != 0) {
        return -1;
    }

    return file;
}

Task *gnote_list_create(Task *task, int x, int y, int draw_list)
{
    Task *list = tsk_create_last_from(task, gnote_list_main, 0);

    if (list == NULL) {
        return NULL;
    }

    link2D_set_parent(list, task);
    link2D_set_pos(list, x, y);
    yamamoto_alloc_solid_front(list, draw_list);
    return list;
}

void gnote_back_main(Task *task, ObjSolid *obj)
{
    Link2DWork *L;
    int x;
    int y;

    link2D_update(task);
    L = LINK2D_WORK(task);
    obj->init_glist = g_diary_dl;
    g_diary_dl = gnote_begin_copy(g_diary_dl);

    // clang-format off
    if (L == NULL) { PRINTF((" Error: not create dummy3D \n")); } for (y = 0; y < 240; y += 60) {
        // clang-format on

        for (x = 0; x < 160; x += 32) {
            g_diary_dl =
                gnote_draw_tile(g_diary_dl, L->x + x, L->y + y, 32, 60, g_gnote_back_left, x, y);
        }
    }

    for (y = 0; y < 240; y += 60) {
        for (x = 0; x < 160U; x += 32) {
            g_diary_dl = gnote_draw_tile(g_diary_dl, L->x + x + 160, L->y + y, 32, 60,
                                         g_gnote_back_right, x, y);
        }
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

Task *gnote_back_create(Task *parent, int x, int y, int draw_list)
{
    Task *task = tsk_create_last_from(parent, gnote_back_main, 0);

    if (task == NULL) {
        return NULL;
    }

    link2D_set_parent(task, parent);
    link2D_set_pos(task, x, y);
    yamamoto_alloc_solid_front(task, 10);
    return task;
}

void gnote_shade_main(Task *task, ObjSolid *obj)
{
    Link2DWork *L = LINK2D_WORK(task);
    int i;

    link2D_update(task);
    obj->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);

    for (i = 0; i < 16; i++) {
        g_diary_dl = yamamoto_fill_rect(g_diary_dl, L->x, L->y + i, 172, 1, 0, 0, 0, 0xFF - i * 8);
    }

    for (i = 0; i < 16; i++) {
        g_diary_dl =
            yamamoto_fill_rect(g_diary_dl, L->x, L->y + i + 52, 172, 1, 0, 0, 0, 0x7F + i * 8);
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

Task *gnote_shade_create(Task *parent, int x, int y, int draw_list)
{
    Task *task = tsk_create_last_from(parent, gnote_shade_main, 0);

    if (task == NULL) {
        return NULL;
    }

    link2D_set_parent(task, parent);
    link2D_set_pos(task, x, y);
    yamamoto_alloc_solid_front(task, draw_list);
    return task;
}

// clang-format off
// Defined here to match the order of .rodata
#if defined(JAPAN_0) || defined(JAPAN_1)
// 必要\nページ数
unsigned short g_gnote_pages_needed_text[] = { 0x3, 0xED, 0xEE, 0x1, 0xA7, 0xAF, 0x96, 0xEF, 0 };

// 3Dスティックでえらべ！
unsigned short g_gnote_note_select_text[] = { 0x3, 0xB3, 0xBD, 0x6A, 0x70, 0xAA, 0x8C, 0x65, 0x4D, 0x11, 0x34, 0x52, 0xD4, 0 };

// ほんとうにけす？
unsigned short g_gnote_erase_ok_text[] = { 0x3, 0x3, 0x3, 0x2B, 0x3B, 0x21, 0x10, 0x23, 0x16, 0x1A, 0xE0, 0 };

// ゴエモンノートがつくれるぞ！
unsigned short g_gnote_create_text[] = { 0x94, 0x61, 0x80, 0x8B, 0x76, 0xAF, 0x71, 0x40, 0x1F, 0x15, 0x37, 0x36, 0x49, 0xD4,
                                 0 };
#else
unsigned char *g_gnote_pages_needed_text = "Pages \001needed";

unsigned char *g_gnote_note_select_text = "  Select with\001   Control Stick.";

unsigned char *g_gnote_erase_ok_text = "\005   Erase OK?";

unsigned char *g_gnote_create_text = "\005  Create a note";
#endif
// clang-format on

void gnote_pages_needed_main(Task *counter, ObjSolid *obj)
{
    GnoteCounterWork *L = GNOTE_COUNTER_WORK(counter);

    link2D_update(counter);
    obj->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_text(g_diary_dl);

#if defined(JAPAN_0) || defined(JAPAN_1)
    yamamoto_set_font_size(6, 8, 1, 1);
#else
    yamamoto_set_font_size(6, 12, 1, -1);
#endif

    g_diary_dl =
        yamamoto_draw_text(g_diary_dl, L->link.x + 31, L->link.y + 130, g_gnote_pages_needed_text);

    if (L->pages < 10) {
#if defined(JAPAN_0) || defined(JAPAN_1)
        yamamoto_set_font_size(10, 10, 0, 4);
#else
        yamamoto_set_font_size(10, 12, 0, 4);
#endif

        g_diary_dl = yamamoto_draw_number(g_diary_dl, L->link.x + 47, L->link.y + 192, L->pages, 1);
    } else {
#if defined(JAPAN_0) || defined(JAPAN_1)
        yamamoto_set_font_size(8, 10, 0, 4);
#else
        yamamoto_set_font_size(8, 12, 0, 4);
#endif

        g_diary_dl =
            yamamoto_draw_number(g_diary_dl, L->link.x + 45, L->link.y + 192, L->pages, 10);
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void gnote_pages_needed_set(Task *counter, int pages)
{
    GnoteCounterWork *L = GNOTE_COUNTER_WORK(counter);

    L->pages = pages;
}

Task *gnote_pages_needed_create(Task *task, int x, int y, int draw_list)
{
    Task *counter = tsk_create_last_from(task, gnote_pages_needed_main, 0);

    if (counter == NULL) {
        return NULL;
    }

    link2D_set_parent(counter, task);
    link2D_set_pos(counter, x, y);
    yamamoto_alloc_solid_front(counter, draw_list);
    return counter;
}

void erase_to_option(Task *screen, ObjSolid *obj)
{
    GnoteWork *L = GNOTE_WORK(screen);

    if (L->fade_level >= 10) {
        L->fade_level = 9;
        PRINTF(("erase_to_option: \n"));
        warp_erase_to_options();
    }

    L->fade->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);
    g_diary_dl = yamamoto_fill_rect(g_diary_dl, 0, 0, 320, 240, 0, 0, 0, L->fade_level * 28);
    g_diary_dl++;

    ANIME_WRITEBACK(L->fade->init_glist, g_diary_dl);
    L->fade_level++;
}

void gnote_erase_main(Task *screen, ObjSolid *obj)
{
    GnoteWork *L = GNOTE_WORK(screen);
    int file;

    if (g_sys->controller[0].btn_held_down & A_BUTTON) {
        file = gnote_list_get_selected(L->list);
        if (file != -1) {
            if (gnote_error(screen, pak_delete_file(file)) != 0) {
                return;
            }
        }

        if (gnote_error(screen, pak_read_dir()) != 0) {
            return;
        }
        if (gnote_error(screen, pak_count_free_blocks()) != 0) {
            return;
        }

        g_gnote_pages_needed = 16 - g_pak_mem_pak_ptr->free_blocks;
        gnote_pages_needed_set(L->counter, g_gnote_pages_needed);
    } else if (g_sys->controller[0].btn_held_down & B_BUTTON) {
    } else {
        return;
    }

    if (g_gnote_pages_needed > 0) {
        diary_text_set(L->label, g_gnote_note_select_text);
    } else {
        diary_text_set(L->label, g_gnote_create_text);
    }

    link2D_exec_after_release(screen, gnote_select_main);
}

void gnote_select_main(Task *screen, ObjSolid *obj)
{
    static unsigned int keys;
    static unsigned int last_keys;
    static int held_frames;
    GnoteWork *L = GNOTE_WORK(screen);
    int file;

    last_keys = keys;
    keys = g_sys->controller[0].btn_held_down;

    if (g_sys->controller[0].stick_raw_y < -40) {
        keys |= D_JPAD;
    } else if (g_sys->controller[0].stick_raw_y > 40) {
        keys |= U_JPAD;
    }

    if (last_keys == keys) {
        held_frames++;
    } else {
        held_frames = 1;
    }

    if ((keys & D_JPAD) && (held_frames == 1 || held_frames > 10)) {
        gnote_list_scroll(L->list, 1);
    } else if ((keys & U_JPAD) && (held_frames == 1 || held_frames > 10)) {
        gnote_list_scroll(L->list, -1);
    }

    if ((keys & A_BUTTON) && held_frames == 1) {
        file = gnote_list_get_selected(L->list);
        if (file != -1) {
            diary_text_set(L->label, g_gnote_erase_ok_text);
            link2D_exec_after_release(screen, gnote_erase_main);
        }
    }

    if ((keys & B_BUTTON) && held_frames == 1) {
        L->fade_level = 0;
        tsk_chg(erase_to_option);
    }
}

void gnote_fade_in(Task *screen, ObjSolid *obj)
{
    GnoteWork *L = GNOTE_WORK(screen);

    if (L->fade_level < 0) {
        L->fade->init_glist = NULL;
        tsk_chg(gnote_select_main);
        return;
    }

    L->fade->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);
    g_diary_dl = yamamoto_fill_rect(g_diary_dl, 0, 0, 320, 240, 0, 0, 0, L->fade_level * 28);
    g_diary_dl++;

    ANIME_WRITEBACK(L->fade->init_glist, g_diary_dl);
    L->fade_level--;
}

void gnote_init(Task *screen, ObjSolid *obj)
{
    GnoteWork *L = GNOTE_WORK(screen);

    gnote_load_tex();
    yamamoto_set_font_pal(g_diary_dl, 1);
    L->fade = yamamoto_alloc_solid_front(screen, 11);
    L->back = gnote_back_create(screen, 0, 0, 9);
    L->list = gnote_list_create(L->back, 74, 64, 7);
    gnote_shade_create(L->list, 0, 0, 8);

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->label = diary_text_create(screen, 118, 157, 10, g_gnote_note_select_text);
    diary_text_set_font(L->label, 6, 8, 1, 3);
#else
    L->label = diary_text_create(screen, 124, 150, 10, g_gnote_note_select_text);
    diary_text_set_font(L->label, 6, 12, 1, 0);
#endif

    diary_text_set_color(L->label, 1);

    if (gnote_error(screen, pak_recheck()) != 0) {
        return;
    }
    if (gnote_error(screen, pak_read_dir()) != 0) {
        return;
    }
    if (gnote_error(screen, pak_count_free_blocks()) != 0) {
        return;
    }

    g_gnote_pages_needed = 16 - g_pak_mem_pak_ptr->free_blocks;
    L->counter = gnote_pages_needed_create(L->back, 0, 0, 10);
    gnote_pages_needed_set(L->counter, g_gnote_pages_needed);

    if (g_gnote_pages_needed <= 0) {
        diary_text_set(L->label, g_gnote_create_text);
    }

    L->fade_level = 9;
    tsk_chg(gnote_fade_in);
    screen->exec[1](screen, screen->obj_head);
}
