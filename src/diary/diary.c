/*
 * Author: Masahiro Yamamoto
 */

#include "diary/diary.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "diary/diary_frame.h"
#include "diary/gnote.h"
#include "diary/mempack.h"
#include "diary/option.h"
#include "sys/anime.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/pak.h"
#include "sys/ripple.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/diary_uni/diary_uni.h"

extern Vtx g_diary_uni_vtx_1F0[];
extern Vtx g_diary_uni_vtx_350[];
extern Vtx g_diary_uni_vtx_4B0[];
extern Vtx g_diary_uni_vtx_610[];
extern Vtx g_diary_uni_vtx_8F0[];
extern Vtx g_diary_uni_vtx_A50[];
extern Vtx g_diary_uni_vtx_BB0[];

// clang-format off

// <<<<< data >>>>>
unsigned short g_diary_waves[] = { WAVE_DIARY_UNI, 0 };

#if defined(JAPAN_0) || defined(JAPAN_1)
// 旅日記
unsigned short g_diary_entry_texts[] = { 0xE5, 0xE6, 0xE7, 0 };

// はじめから\0エリア\0クリア
unsigned short g_diary_beginning_text[] = { 0x27, 0x46, 0x2F, 0x13, 0x34, 0, 0x61, 0x85, 0x5E, 0, 0x65, 0x85, 0x5E, 0 };

// プレイタイム
unsigned short g_diary_time_text[] = { 0xA6, 0x87, 0x5F, 0x6D, 0x5F, 0x7E, 0 };

// P×
unsigned short g_diary_rest_text[] = { 0xC9, 0xEB, 0 };
#else
unsigned char *g_diary_entry_texts[5] = { NULL };
#endif

// <<<<< bss >>>>>
Gfx      *g_diary_dl_bufs[2];
Gfx      *g_diary_dl;
Gfx       g_diary_dl_buf_0[DIARY_LOCAL_DL_LENGTH];
Gfx       g_diary_dl_buf_1[DIARY_LOCAL_DL_LENGTH];
Gfx       g_diary_panel_buf[0x800];
AnimeCamera *g_diary_cam;
int       g_diary_unused;
int       g_diary_unused_2;
int       g_diary_icons;
int       g_diary_hata_tex;
Task     *g_diary_hata;
Gfx      *g_diary_dl_start;
// clang-format on

void diary_load_tex(void)
{
    wave_uty_load_list(g_diary_waves);
    PRINTF(("wave decode = %08XU \n", g_diary_waves));
    g_diary_icons = yamamoto_alloc_tex(32, 64, 16, 0, g_diary_uni_tex_1, WAVE_DIARY_UNI);
    g_diary_hata_tex = yamamoto_alloc_tex(64, 32, 16, 0, g_diary_uni_tex_2, WAVE_DIARY_UNI);
}

void diary_put_health(int sprite, int x, int y, int count)
{
    int i;
    int icon_x = x;
    int icon_y = y;

    count = (count + 1) / 2;
    if (count > 20) {
        count = 20;
    }

    for (i = 0; i < count; i++) {
        if (i == 10) {
            icon_x = x;
            icon_y += 8;
        }

        write_sprite(sprite, icon_x, icon_y, 8, 8, g_diary_icons, 24, 0);
        icon_x += 8;
    }
}

void diary_text_main(Task *label, ObjSolid *obj)
{
    DiaryTextWork *L = DIARY_TEXT_WORK(label);

    link2D_update(label);
    obj->init_glist = g_diary_dl;
    yamamoto_set_font_size(L->glyph_width, L->glyph_height, L->space_x, L->space_y);
    g_diary_dl = yamamoto_begin_text(g_diary_dl);
    g_diary_dl = yamamoto_set_font_pal(g_diary_dl, L->color);
    g_diary_dl = yamamoto_draw_text(g_diary_dl, L->link.x, L->link.y, L->text);
    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void diary_text_set_font(Task *label, int glyph_width, int glyph_height, int space_x, int space_y)
{
    DiaryTextWork *L = DIARY_TEXT_WORK(label);

    L->glyph_width = glyph_width;
    L->glyph_height = glyph_height;
    L->space_x = space_x;
    L->space_y = space_y;
}

void diary_text_set_color(Task *label, int color)
{
    DiaryTextWork *L = DIARY_TEXT_WORK(label);

    L->color = color;
}

void diary_text_set(Task *label, unsigned char *text)
{
    DiaryTextWork *L = DIARY_TEXT_WORK(label);

    L->text = text;
}

Task *diary_text_create(Task *task, int x, int y, int draw_list, unsigned char *text)
{
    Task *label = tsk_create_last_from(task, diary_text_main, 0);
    DiaryTextWork *L;

    if (label == NULL) {
        return NULL;
    }

    L = DIARY_TEXT_WORK(label);
    link2D_set_parent(label, task);
    link2D_set_pos(label, x, y);
    L->text = text;

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->glyph_width = 12;
    L->glyph_height = 12;
    L->space_x = 2;
    L->space_y = 4;
#else
    L->glyph_width = 8;
    L->glyph_height = 12;
    L->space_x = 1;
    L->space_y = 1;
#endif

    L->color = 0;
    yamamoto_alloc_solid_front(label, draw_list);
    return label;
}

// clang-format off
// Defined here to match the order of .rodata
#if defined(JAPAN_0) || defined(JAPAN_1)
unsigned short g_diary_place_names[][12] = {
    { 0x27, 0x42, 0x37, 0x114, 0xD, 0x31, 0x4E, 0x31, 0 },  // はぐれ町 やどや
    { 0x123, 0x111, 0x112, 0x46, 0x3F, 0x10, 0xD, 0x2C, 0x11, 0 },  // 大江戸じょう まえ
    { 0x123, 0x111, 0x112, 0x46, 0x3F, 0x10, 0xD, 0x65, 0x85, 0x5E, 0 },  // 大江戸じょう クリア
    { 0x5F, 0x8B, 0xA4, 0x65, 0x71, 0x121, 0xD, 0xB1, 0 },  // インパクト戦 1
    { 0x5F, 0xD, 0x90, 0 },  // イ ガ
    { 0x45, 0x48, 0x3B, 0x114, 0xD, 0x31, 0x4E, 0x31, 0 },  // ざぜん町 やどや
    { 0x11, 0x34, 0x31, 0x3C, 0x1E, 0x3D, 0x115, 0xD, 0x31, 0x4E, 0x31, 0 },  // えらやっちゃ村 やどや
    { 0x12, 0x30, 0x1E, 0x3D, 0x46, 0x3F, 0x10, 0xD, 0x2C, 0x11, 0 },  // おもちゃじょう まえ
    { 0x12, 0x30, 0x1E, 0x3D, 0x46, 0x3F, 0x10, 0xD, 0x65, 0x85, 0x5E, 0 },  // おもちゃじょう クリア
    { 0x20, 0x3B, 0x56, 0x36, 0x46, 0x3F, 0x10, 0xD, 0x2C, 0x11, 0 },  // てんぷるじょう まえ
    { 0x20, 0x3B, 0x56, 0x36, 0x46, 0x3F, 0x10, 0xD, 0x65, 0x85, 0x5E, 0 },  // てんぷるじょう クリア
    { 0x12, 0x2C, 0x1F, 0x35, 0x115, 0xD, 0x31, 0x4E, 0x31, 0 },  // おまつり村 やどや
    { 0x5F, 0x8B, 0xA4, 0x65, 0x71, 0x121, 0xD, 0xB2, 0 },  // インパクト戦 2
    { 0x21, 0x10, 0x2B, 0x15, 0xD, 0x13, 0xF, 0x40, 0x3B, 0x1B, 0x3B, 0 },  // とうほく かいがんせん
    { 0xA7, 0x80, 0x18, 0xF, 0x4A, 0x3B, 0 },  // ペモさいだん
    { 0x1C, 0x43, 0x3B, 0x114, 0xD, 0x31, 0x4E, 0x31, 0 },  // そげん町 やどや
    { 0x5F, 0x8B, 0xA4, 0x65, 0x71, 0x121, 0xD, 0xB3, 0 },  // インパクト戦 3
};
#else
unsigned char *g_diary_place_names[] = {
    NULL,
    "Oedo Town:INN",
    "Oedo Castle:Front",
    "Oedo Castle:complete",
    "The Battle of Large Boss 1",
    "Iga",
    "Zazen Town:INN",
    "Folkypoke Village:INN",
    "Ghost Toys Castle:Front",
    "Ghost Toys Castle:complete",
    "Festival Temple Castle:Front",
    "Festival Temple Castle:complete",
    "Festival Village:INN",
    "The Battle of Large Boss 2",
    "The Northeast:Shoreline",
    "Pemopemo God:Altar",
    "Sogen Town:INN",
    "The Battle of Large Boss 3",
};
#endif
// clang-format on

void diary_entry_main(Task *entry, ObjSolid *obj)
{
    DiaryEntryWork *L = DIARY_ENTRY_WORK(entry);
    int x;
    int y;

    link2D_update(entry);
    x = L->link.x;
    y = L->link.y;
    obj->init_glist = g_diary_dl;

    g_diary_dl = yamamoto_begin_text(g_diary_dl);
#if defined(JAPAN_0) || defined(JAPAN_1)
    yamamoto_set_font_size(12, 12, 2, 4);
    g_diary_dl = yamamoto_draw_text(g_diary_dl, x, y, g_diary_entry_texts);
    g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 42, y, L->number, 1);

    if (L->health == 0) {
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 80, y + 6, g_diary_beginning_text);
    } else {
        yamamoto_set_font_size(8, 8, 2, 4);

        if (L->place != 0) {
            g_diary_dl =
                yamamoto_draw_text(g_diary_dl, x, y + 16, g_diary_place_names[L->place - 1]);
        }

        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 120, y + 16, g_diary_time_text);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 188, y + 16, L->minutes, 10);
        g_diary_dl = yamamoto_draw_char(g_diary_dl, x + 208, y + 16, 0xDE);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 218, y + 16, L->seconds, 2);
        yamamoto_set_font_size(8, 12, 2, 4);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 146, y, L->money, 10000);
        g_diary_dl = yamamoto_draw_char(g_diary_dl, x + 196, y, 0xEC);
        yamamoto_set_font_size(8, 10, 1, 3);
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 208, y + 2, g_diary_rest_text);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 228, y + 2, L->lives - 1, 1);
    }
#else
    yamamoto_set_font_size(12, 12, 2, 4);
    g_diary_dl = yamamoto_set_font_pal(g_diary_dl, 6);
    g_diary_dl = yamamoto_draw_number(g_diary_dl, x, y, L->number, 1);
    g_diary_dl = yamamoto_set_font_pal(g_diary_dl, 0);

    if (L->health == 0) {
        yamamoto_set_font_size(8, 12, 2, 4);
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 50, y + 6, "From the beginning");
    } else {
        yamamoto_set_font_size(6, 12, 1, 4);

        if (L->place != 0) {
            g_diary_dl = yamamoto_draw_text(g_diary_dl, x, y + 15, g_diary_place_names[L->place]);
        }

        yamamoto_set_font_size(8, 12, 1, 4);
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 164, y + 15, "Time");
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 195, y + 15, L->minutes, 10);
        g_diary_dl = yamamoto_draw_char(g_diary_dl, x + 214, y + 15, 0x3A);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 218, y + 15, L->seconds, 2);
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 100, y, L->money, 10000);
        yamamoto_set_font_size(8, 12, 0, 4);
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 146, y, "ryo");
        yamamoto_set_font_size(8, 12, 1, 2);
        g_diary_dl = yamamoto_draw_text(g_diary_dl, x + 184, y, "Rest %");
        g_diary_dl = yamamoto_draw_number(g_diary_dl, x + 228, y, L->lives - 1, 1);
    }
#endif
    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void diary_entry_set(Task *entry, int number, int health, int money, int place, int lives, int time)
{
    DiaryEntryWork *L = DIARY_ENTRY_WORK(entry);

    if (entry != NULL) {
        L->number = number;
        L->health = health;
        L->money = money;
        L->place = place;
        L->lives = lives;
        L->minutes = time / 60;
        L->seconds = time % 60;
        yamamoto_clear_sp_screen(L->sprite_screen);

        if (health != 0) {
#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_put_health(L->sprite_screen, 62, 0, health);
#else
            diary_put_health(L->sprite_screen, 20, -1, health);
#endif
        }

        yamamoto_finish_sp_screen(L->sprite_screen);
    }
}

void diary_entry_delete(Task *entry)
{
    DiaryEntryWork *L = DIARY_ENTRY_WORK(entry);

    yamamoto_free_sp_screen(L->sprite_screen);
}

Task *diary_entry_create(Task *task, int x, int y, int draw_list)
{
    Task *entry = tsk_create_last_from(task, diary_entry_main, 0);

    if (entry == NULL) {
        return NULL;
    }

    DIARY_ENTRY_WORK(entry)->link.parent = LINK2D_WORK(task);
    DIARY_ENTRY_WORK(entry)->link.destroy = (void (*)(Task *))diary_entry_delete;
    link2D_set_pos(entry, x, y);

    DIARY_ENTRY_WORK(entry)->sprite_screen = yamamoto_create_sp_screen(entry, 20, draw_list);
    if (DIARY_ENTRY_WORK(entry)->sprite_screen == -1) {
        PRINTF(("Error: not create sprite screen!"));
        return NULL;
    }

    if (yamamoto_alloc_solid_front(entry, draw_list) == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
    }

    return entry;
}

void diary_arrow_main(Task *task, ObjSolid *obj)
{
    obj->rx += 0x40;
    obj->rx &= ANGLE_MASK;
    link2D_update(task);
}

Task *diary_arrow_create(Task *parent, int x, int y, int draw_list)
{
    Task *task = tsk_create_model_last_from(
        parent, diary_arrow_main, ANIME_MODEL(g_diary_uni_arrow_dl), g_gfx_data_lit_opa_dl, 0.0f,
        0.0f, 0.0f, 0, 0, 0, 0.06f, 0.06f, 0.06f, WAVE_DIARY_UNI, 0);
    Obj *model;

    if (task == NULL) {
        return NULL;
    }

    model = task->obj_head;
    model->pri = draw_list;
    LINK2D_WORK(task)->parent = LINK2D_WORK(parent);
    link2D_set_pos(task, x, y);

    return task;
}

void diary_cube_main(Task *task, ObjSolid *obj)
{
    obj->rx += 4;
    obj->rx &= ANGLE_MASK;
    obj->ry += 2;
    obj->ry &= ANGLE_MASK;
    obj->rz += 1;
    obj->rz &= ANGLE_MASK;
    link2D_update(task);
}

Task *diary_cube_create(Task *parent, int x, int y, int draw_list)
{
    Task *task = tsk_create_model_last_from(
        parent, diary_cube_main, ANIME_MODEL(g_diary_uni_cube_dl), g_gfx_data_lit_opa_dl, 0.0f,
        0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, WAVE_DIARY_UNI, 0);
    Obj *model;

    if (task == NULL) {
        return NULL;
    }

    model = task->obj_head;
    model->pri = draw_list;
    LINK2D_WORK(task)->parent = LINK2D_WORK(parent);
    link2D_set_pos(task, x, y);

    return task;
}

void diary_panel_main(Task *panel, ObjSolid *obj)
{
    int x;
    int y;
    int width;
    int height;
    Vtx *vtx;
    DiaryPanelWork *L = DIARY_PANEL_WORK(panel);

    link2D_update(panel);
    x = L->link.x - L->width / 2 / 1.5;
    y = L->link.y - L->height / 2 / 1.5;
    width = L->width / 1.5;
    height = L->height / 1.5;
    vtx = diary_panel_get_vtx(panel);
    diary_frame_set_uv(vtx, x, y, width, height);
    obj->AModel = ANIME_MODEL(g_diary_dl);
    g_diary_dl = diary_frame_draw(g_diary_dl, vtx, x, y, width, height, L->buffer);
    g_diary_dl++;

    ANIME_WRITEBACK(obj->AModel, g_diary_dl);
}

Vtx *diary_panel_get_vtx(Task *panel)
{
    DiaryPanelWork *L = DIARY_PANEL_WORK(panel);
    ObjSolid *model = (ObjSolid *)panel->obj_head;
    unsigned int vtx;

    switch (L->type) {
        default:
            return NULL;
        case 1:
            vtx = (unsigned int)g_diary_uni_vtx_1F0;
            break;
        case 2:
            vtx = (unsigned int)g_diary_uni_vtx_350;
            break;
        case 3:
            vtx = (unsigned int)g_diary_uni_vtx_4B0;
            break;
        case 4:
            vtx = (unsigned int)g_diary_uni_vtx_610;
            break;
        case 5:
            vtx = (unsigned int)g_diary_uni_vtx_8F0;
            break;
        case 6:
            vtx = (unsigned int)g_diary_uni_vtx_A50;
            break;
        case 7:
            vtx = (unsigned int)g_diary_uni_vtx_BB0;
            break;
    }

    vtx = model->SegWave[0].data + vtx - 0x08000000;
    return (Vtx *)vtx;
}

int diary_panel_measure(Task *panel, int *width, int *height)
{
    Vtx *vtx;
    float x;
    float y;
    float z;
    float x0;
    float y0;
    float x1;
    float y1;
    DiaryPanelWork *L = DIARY_PANEL_WORK(panel);
    ObjSolid *model = (ObjSolid *)panel->obj_head;
    AnimeCamera *camera;

    link2D_update(panel);

    switch (L->type) {
        default:
            return -1;

        case 0:
#if defined(JAPAN_0) || defined(JAPAN_1)
            *width = 52;
#else
            *width = 56;
#endif

            *height = 28;
            return 0;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            vtx = diary_panel_get_vtx(panel);
            break;
    }

    x = vtx[2].v.ob[0] * model->sx + model->tx;
    y = vtx[2].v.ob[1] * model->sy + model->ty;
    z = vtx[2].v.ob[2] * model->sz + model->tz;
    camera = g_diary_cam;
    math_project_to_screen(camera, x, y, z, &x0, &y0);
    x = vtx[8].v.ob[0] * model->sx + model->tx;
    y = vtx[8].v.ob[1] * model->sy + model->ty;
    z = vtx[8].v.ob[2] * model->sz + model->tz;
    camera = g_diary_cam;
    math_project_to_screen(camera, x, y, z, &x1, &y1);

    if (x0 < x1) {
        *width = x1 - x0;
    } else {
        *width = x0 - x1;
    }

    if (y0 < y1) {
        *height = y1 - y0;
    } else {
        *height = y0 - y1;
    }

    return 0;
}

void diary_panel_get_size(Task *panel, int *width, int *height)
{
    DiaryPanelWork *L = DIARY_PANEL_WORK(panel);

    if (panel != NULL) {
        *width = L->width;
        *height = L->height;
    }
}

Task *diary_panel_create(Task *parent, int x, int y, int draw_list, int type)
{
    unsigned int id;
    Task *panel;
    ObjSolid *node;
    DiaryPanelWork *L;
    Task *task;
    Link2DWork *link;
    unsigned short *buffer;
    int kind = type;

    switch (kind) {
        default:
            id = ANIME_MODEL(g_yamamoto_empty_dl);
            break;
        case 0:
            id = ANIME_MODEL(g_yamamoto_empty_dl);
            break;
        case 1:
            id = ANIME_MODEL(g_diary_uni_panel_1_dl);
            break;
        case 2:
            id = ANIME_MODEL(g_diary_uni_panel_2_dl);
            break;
        case 3:
            id = ANIME_MODEL(g_diary_uni_panel_3_dl);
            break;
        case 4:
            id = ANIME_MODEL(g_diary_uni_panel_4_dl);
            break;
        case 5:
            id = ANIME_MODEL(g_diary_uni_panel_5_dl);
            break;
        case 6:
            id = ANIME_MODEL(g_diary_uni_panel_6_dl);
            break;
        case 7:
            id = ANIME_MODEL(g_diary_uni_panel_7_dl);
            break;
    }

    task = tsk_create_model_last_from(parent, diary_panel_main, id, g_gfx_data_lit_opa_dl, 0.0f,
                                      0.0f, 0.0f, 0, 0, 0, 0.61f, 0.61f, 0.61f, WAVE_DIARY_UNI, 0);
    panel = task;
    if (panel == NULL) {
        return NULL;
    }

    L = DIARY_PANEL_WORK(panel);
    node = (ObjSolid *)panel->obj_head;
    node->header.pri = draw_list;
    link = LINK2D_WORK(parent);
    L->link.parent = link;
    link2D_set_pos(panel, x, y);
    L->type = kind;
    diary_panel_measure(panel, &L->width, &L->height);
    buffer = (unsigned short *)g_diary_panel_buf;
    L->buffer = buffer;
    diary_panel_get_vtx(panel);

    return panel;
}

void diary_rect_main(Task *rect, ObjSolid *obj)
{
    int r;
    int g;
    int b;
    int a;
    DiaryRectWork *L = DIARY_RECT_WORK(rect);

    link2D_update(rect);

    if (L->blink != 1) {
        r = L->r;
        g = L->g;
        b = L->b;
        a = L->a;
    } else {
        L->pulse += L->pulse_step;
        if ((unsigned short)(L->pulse + L->pulse_step) >= 0x100) {
            L->pulse_step = -L->pulse_step;
        }

        r = (L->r * L->pulse) >> 8;
        g = (L->g * L->pulse) >> 8;
        b = (L->b * L->pulse) >> 8;
        a = L->a;
    }

    obj->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);
    g_diary_dl =
        yamamoto_fill_rect(g_diary_dl, L->link.x, L->link.y, L->width, L->height, r, g, b, a);
    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void diary_rect_set_color(Task *rect, int r, int g, int b, int a, int blink)
{
    DiaryRectWork *L = DIARY_RECT_WORK(rect);

    if (rect != NULL) {
        // clang-format off
        L->pulse = 0x100; L->pulse_step = -4;
        // clang-format on
        L->r = r;
        L->g = g;
        L->b = b;
        L->a = a;
        L->blink = blink;
    }
}

void diary_rect_get_size(Task *rect, int *width, int *height)
{
    DiaryRectWork *L = DIARY_RECT_WORK(rect);

    if (rect != NULL) {
        *width = L->width;
        *height = L->height;
    }
}

Task *diary_rect_create(Task *task, int x, int y, int draw_list, int type)
{
    Task *rect =
        tsk_create_model_last_from(task, diary_rect_main, ANIME_MODEL(g_yamamoto_empty_dl), NULL,
                                   0.0f, 0.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, WAVE_DIARY_UNI, 0);
    int width;
    int height;
    Obj *node;
    DiaryRectWork *L;
    Task *panel;

    if (rect == NULL) {
        return NULL;
    }

    node = rect->obj_head;
    node->pri = draw_list;
    L = DIARY_RECT_WORK(rect);
    L->link.parent = LINK2D_WORK(task);
    link2D_set_pos(rect, x, y);
    panel = diary_panel_create(rect, 160, 120, draw_list - 1, type);
    diary_panel_get_size(panel, &width, &height);
    link2D_set_pos(panel, width / 2, height / 2);
    L->width = width;
    L->height = height;

    return rect;
}

void diary_update_hata(Task *task)
{
    RippleSurface *surface = task->Ebuf00P;
    int i;
    int j;
    float wave;

    for (i = 0; i < surface->rows + 2; i++) {
        for (j = 0; j < surface->cols + 2; j++) {
            wave = trig_sin(
                (int)((g_sys->game_loops_count * 1.4 * 2 + j * 5 + ((surface->rows - i) * 5 + 5))
                      * 9.0)
                & 0x3FF);
            surface->heights[RIPPLE_CELL(surface, j, i)] =
                (trig_sin((int)((g_sys->game_loops_count * 1.4 * 2 + j * 8
                                 + ((surface->rows - i) * 8 + 8))
                                * 14.0)
                          & 0x3FF)
                 + wave)
                * 200.0f;
        }
    }
}

void diary_check_hata(int value)
{
    RippleSurface *rp;

    if (g_diary_hata != NULL) {
        rp = g_diary_hata->Ebuf00P;
        if (rp->texture == NULL) {
            PRINTF(("Coution!!: wrong rp->texture in hata\n"));
            PRINTF(("  --> "));
        }
    }
}

void Eripple_hata(Task *task, ObjSolid *obj)
{
    RippleSurface *surface = ripple_create_surface();
    ObjSolid *model;

    PRINTF(("Eripple_hata: in \n"));

    if (surface == NULL) {
        PRINTF(("Eripple_temp: no memory\n"));
        tsk_kill_self();
        return;
    }

    g_diary_hata = task;
    task->Ebuf00P = surface;
    surface->cols = 15;
    surface->rows = 15;
    surface->width = 2000;
    surface->depth = 2000;
    surface->flags = RIPPLE_COPY_GLIST | RIPPLE_DOUBLE_BUF | RIPPLE_NO_SIMULATE | RIPPLE_TEXTURED
                   | RIPPLE_SMOOTH;
    surface->texture = (unsigned short *)GetAddress((int)g_diary_uni_tex_2, WAVE_DIARY_UNI);
    surface->tex_scale_s = 5.0f;
    surface->damping = 0.02f;
    surface->time_step = 0.04f;

    model = yamamoto_alloc_solid_front(task, 9);
    model->rx = 0x100;
    model->ry = 0;
    model->rz = 0;
    model->header.pri = 3;
    model->sx = model->sy = model->sz = 0.2f;
    model->tx = 10.0f;
    model->ty = 0.0f;
    model->tz = -300.0f;

    task->Etimer = 0;
    surface->exec = NULL;
    surface->update = diary_update_hata;
    tsk_chg(ripple_start);
    PRINTF(("Eripple_hata: out \n"));
}

void diary_init_mempack(Task *diary, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(diary);

    pak_recheck();
    PRINTF((" Dtsk_start_diary: init_jwin \n"));
    diary_load_tex();
    yamamoto_set_font_pal(g_diary_dl, 0);
    anime_set_default_ambient(100, 100, 100);
    g_diary_cam = link2D_create_camera(diary, 2, 0);
    L->fade = yamamoto_alloc_solid_front(diary, 11);
    tsk_chg(mempack_init);
}

void diary_swap_dl(Task *task, ObjSolid *obj)
{
    int size = (unsigned int)g_diary_dl - (unsigned int)g_diary_dl_start;

    if (size > sizeof(g_diary_dl_buf_0)) {
        PRINTF(("Error: local display list buffer over! \n"));
        PRINTF(("  local display list size = %d \n", size));
    }

    g_diary_dl = g_diary_dl_bufs[g_sys->cur_graphics_pool];
    g_diary_dl_start = g_diary_dl;
}

void diary_nop(Task *task, ObjSolid *obj) {}

void Dtsk_start_diary(Task *diary, ObjSolid *obj)
{
    PRINTF(("stage no:  %d \n", g_sys->stage_no));
    PRINTF(("stage nok: %d \n", g_sys->stage_nai_no));
    init_sp_screen();

    PRINTF((" Dtsk_start_diary: init_sp_screen \n"));
    g_diary_dl_bufs[0] = g_diary_dl_buf_0;
    g_diary_dl_bufs[1] = g_diary_dl_buf_1;

    g_diary_dl_start = g_diary_dl = g_diary_dl_bufs[g_sys->cur_graphics_pool];
    PRINTF((" Dtsk_start_diary: keep local dl \n"));

    if (g_diary_dl_bufs[0] == NULL || g_diary_dl_bufs[1] == NULL) {
        PRINTF(("Error: dl_buff no memory \n"));
    }

    tsk_chg_before(diary_swap_dl);
    PRINTF(("task: Dtsk_start_diary\n"));

    switch (g_sys->stage_nai_no) {
        case DIARY_SCREEN_MEMPACK:
            tsk_chg(diary_init_mempack);
            break;
        case DIARY_SCREEN_GNOTE:
            tsk_chg(gnote_init);
            break;
        case 2:
            break;
        case DIARY_SCREEN_OPTION:
            option_create(diary);
            tsk_chg(diary_nop);
            break;
    }
}
