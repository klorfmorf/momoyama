/*
 * Author: Masahiro Yamamoto
 */

#include "diary/option.h"
#include "math_types.h"
#include "bomber/bomber.h"
#include "diary/diary.h"
#include "opening/opening.h"
#include "sys/anime.h"
#include "sys/pak.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/warp.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/diary_uni/diary_uni.h"

typedef enum OptionState {
    OPTION_START = 0,
    OPTION_OPEN_MENU = 1,
    OPTION_MENU = 2,
    OPTION_TO_ERASE = 3,
    OPTION_TO_BOSS3D = 4,
    OPTION_TO_TITLE = 5,
    OPTION_OPEN_BOSS_MENU = 6,
    OPTION_BOSS_MENU = 7,
    OPTION_OPEN_SOUND = 8,
    OPTION_SOUND = 9
} OptionState;

// clang-format off

// <<<<< data >>>>>
#if defined(JAPAN_0) || defined(JAPAN_1)
// A 決定\nB もどる
unsigned short g_option_ok_text[] = { 0xBA, 0x3, 0xE9, 0xEA, 0x1, 0xBB, 0x3, 0x30, 0x4E, 0x36, 0 };

// オプション
unsigned short g_option_title_text[] = { 0x62, 0xA6, 0x69, 0x8F, 0x8B, 0 };

// データ削除モード
unsigned short g_option_erase_text[] = { 0x9D, 0xAF, 0x6D, 0xF3, 0xF4, 0x80, 0xAF, 0x9E, 0 };

// サウンドモード
unsigned short g_option_sound_text[] = { 0x68, 0x60, 0x8B, 0x9E, 0x80, 0xAF, 0x9E, 0 };

// 連戦！巨大ボスモード
unsigned short g_option_boss_text[] = { 0x120, 0x121, 0xD4, 0x122, 0x123, 0xA3, 0x6A, 0x80, 0xAF, 0x9E, 0 };

// サウンドタイプ
unsigned short g_option_sound_type_text[] = { 0x68, 0x60, 0x8B, 0x9E, 0x6D, 0x5F, 0xA6, 0 };

// ステレオ
unsigned short g_option_stereo_text[] = { 0x6A, 0x70, 0x87, 0x62, 0 };

// モノラル
unsigned short g_option_mono_text[] = { 0x80, 0x76, 0x84, 0x86, 0 };

// サウンドテスト
unsigned short g_option_sound_test_text[] = { 0x68, 0x60, 0x8B, 0x9E, 0x70, 0x6A, 0x71, 0 };

// Each entry starts with the song ID, followed by the name
unsigned short g_option_bgm_list[][16] = {
    { 0x20, 0x40, 0x3B, 0x4F, 0x37, 0x94, 0x61, 0x80, 0x8B, 0x26, 0x70, 0xAF, 0x7C, 0 },  // がんばれゴエモンのテーマ
    { 0x11, 0x3, 0x3, 0x12, 0x37, 0x27, 0x5F, 0x8B, 0xA4, 0x65, 0x71, 0 },  // おれはインパクト
    { 0x3A, 0x2, 0x94, 0xAF, 0x96, 0x8D, 0x6A, 0x7C, 0x5F, 0x6A, 0x70, 0xAF, 0x96, 0 },  // ゴージャスマイステージ
    { 0x24, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0 },  // その1
    { 0x23, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0 },  // その2
    { 0x16, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0 },  // その3
    { 0x48, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0 },  // その4
    { 0x1A, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0 },  // その5
    { 0x1B, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0 },  // その6
    { 0x3D, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB7, 0 },  // その7
    { 0x27, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB8, 0 },  // その8
    { 0x6B, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB9, 0 },  // その9
    { 0x68, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB0, 0 },  // その10
    { 0x56, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB1, 0 },  // その11
    { 0x32, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB2, 0 },  // その12
    { 0x33, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB3, 0 },  // その13
    { 0x34, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB4, 0 },  // その14
    { 0x1E, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB5, 0 },  // その15
    { 0x30, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB6, 0 },  // その16
    { 0x4F, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB7, 0 },  // その17
    { 0x40, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB8, 0 },  // その18
    { 0x41, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB1, 0xB9, 0 },  // その19
    { 0x42, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB0, 0 },  // その20
    { 0x6A, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB1, 0 },  // その21
    { 0x1F, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB2, 0 },  // その22
    { 0x5E, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB3, 0 },  // その23
    { 0x26, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB4, 0 },  // その24
    { 0x2A, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB5, 0 },  // その25
    { 0x19, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB6, 0 },  // その26
    { 0x59, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB7, 0 },  // その27
    { 0x5A, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB8, 0 },  // その28
    { 0x5B, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB2, 0xB9, 0 },  // その29
    { 0x67, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB0, 0 },  // その30
    { 0x49, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB1, 0 },  // その31
    { 0x51, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB2, 0 },  // その32
    { 0x5F, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB3, 0 },  // その33
    { 0x53, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB4, 0 },  // その34
    { 0x54, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB5, 0 },  // その35
    { 0x55, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB6, 0 },  // その36
    { 0x15, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB7, 0 },  // その37
    { 0x2B, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB8, 0 },  // その38
    { 0x25, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB3, 0xB9, 0 },  // その39
    { 0x3B, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB0, 0 },  // その40
    { 0x35, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB1, 0 },  // その41
    { 0x37, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB2, 0 },  // その42
    { 0x50, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB3, 0 },  // その43
    { 0x5D, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB4, 0 },  // その44
    { 0x63, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB5, 0 },  // その45
    { 0x64, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB6, 0 },  // その46
    { 0x52, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB7, 0 },  // その47
    { 0x12, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB8, 0 },  // その48
    { 0x29, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB4, 0xB9, 0 },  // その49
    { 0x13, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB0, 0 },  // その50
    { 0x14, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB1, 0 },  // その51
    { 0x43, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB2, 0 },  // その52
    { 0x44, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB3, 0 },  // その53
    { 0x45, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB4, 0 },  // その54
    { 0x46, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB5, 0 },  // その55
    { 0x47, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB6, 0 },  // その56
    { 0x5C, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB7, 0 },  // その57
    { 0x21, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB8, 0 },  // その58
    { 0x66, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB5, 0xB9, 0 },  // その59
    { 0x69, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB0, 0 },  // その60
    { 0x10, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB1, 0 },  // その61
    { 0x2C, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB2, 0 },  // その62
    { 0x57, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB3, 0 },  // その63
    { 0x4E, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB4, 0 },  // その64
    { 0x3E, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB5, 0 },  // その65
    { 0x2E, 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB6, 0 },  // その66
    { 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB7, 0 },  // その67
    { 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB8, 0 },  // その68
    { 0x3, 0x3, 0x3, 0x3, 0x2, 0x1C, 0x26, 0xB6, 0xB9, 0 },  // その69
};
#else
unsigned char *g_option_ok_text = "\002\004A\002\000  OK\001\002\005B\002\000 Go back";

unsigned char *g_option_title_text = "Option";

unsigned char *g_option_erase_text = "Data Erasing Mode";

unsigned char *g_option_sound_text = "Sound Mode";

unsigned char *g_option_boss_text = "Consecutive Fighting! Large Boss Mode";

unsigned char *g_option_sound_type_text = "Sound Type";

unsigned char *g_option_stereo_text = " Stereo";

unsigned char *g_option_mono_text = "  Mono";

unsigned char *g_option_sound_test_text = "Sound Test";

unsigned char g_option_bgm_list[][36] = {
    "\040\003\001\004\007The Theme of ^MYSTICAL NINJA\"",
    "\021        I am Impact!",
    "\072     Gorgeous my stage",
    "\044             No.1",
    "\043             No.2",
    "\026             No.3",
    "\110             No.4",
    "\032             No.5",
    "\033             No.6",
    "\075             No.7",
    "\047             No.8",
    "\153             No.9",
    "\150            No.10",
    "\126            No.11",
    "\062            No.12",
    "\063            No.13",
    "\064            No.14",
    "\036            No.15",
    "\060            No.16",
    "\117            No.17",
    "\100            No.18",
    "\101            No.19",
    "\102            No.20",
    "\152            No.21",
    "\037            No.22",
    "\136            No.23",
    "\046            No.24",
    "\052            No.25",
    "\031            No.26",
    "\131            No.27",
    "\132            No.28",
    "\133            No.29",
    "\147            No.30",
    "\111            No.31",
    "\121            No.32",
    "\137            No.33",
    "\123            No.34",
    "\124            No.35",
    "\125            No.36",
    "\025            No.37",
    "\053            No.38",
    "\045            No.39",
    "\073            No.40",
    "\065            No.41",
    "\067            No.42",
    "\120            No.43",
    "\135            No.44",
    "\143            No.45",
    "\144            No.46",
    "\122            No.47",
    "\022            No.48",
    "\051            No.49",
    "\023            No.50",
    "\024            No.51",
    "\103            No.52",
    "\104            No.53",
    "\105            No.54",
    "\106            No.55",
    "\107            No.56",
    "\134            No.57",
    "\041            No.58",
    "\146            No.59",
    "\151            No.60",
    "\020            No.61",
    "\054            No.62",
    "\127            No.63",
    "\116            No.64",
    "\076            No.65",
    "\056            No.66",
};
#endif

// <<<<< bss >>>>>
int g_option_icons;
// clang-format on

void option_fade_main(Task *fade, ObjSolid *obj)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    if (0.001 < L->alpha_speed) {
        if (ABS_DIFF(L->target_alpha, L->alpha) < L->alpha_speed) {
            L->alpha = L->target_alpha;
            L->alpha_speed = 0.0f;
        } else if (L->target_alpha < L->alpha) {
            L->alpha -= L->alpha_speed;
        } else {
            L->alpha += L->alpha_speed;
        }
    }

    obj->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);

    if (1.0 <= L->alpha) {
        g_diary_dl =
            yamamoto_fill_rect(g_diary_dl, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void option_fade_set_frames(Task *fade, float frames)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->frames = frames;
}

void option_fade_nop(void) {}

void option_fade_nop_2(void) {}

void option_fade_to(Task *fade, float target)
{
    OpeningFadeWork *L = OPENING_FADE_WORK(fade);

    L->target_alpha = target;
    L->alpha_speed = ABS_DIFF(L->target_alpha, L->alpha) / L->frames;
}

Task *option_fade_create(Task *task)
{
    Task *fade = tsk_create_last_from(task, option_fade_main, 0);
    OpeningFadeWork *L;

    if (fade == NULL) {
        return NULL;
    }

    L = OPENING_FADE_WORK(fade);
    yamamoto_alloc_solid_front(fade, 11);
    L->frames = 16.0f;
    L->alpha = 255.0f;

    return fade;
}

void option_sound_type_main(Task *sel, ObjSolid *obj)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    yamamoto_clear_sp_screen(L->sprite_screen);

    if (L->value != 0) {
        write_sprite(L->sprite_screen, 138, 4, 6, 12, g_option_icons, 26, 52);
    }
    if (L->value <= 0) {
        write_sprite(L->sprite_screen, 210, 4, 6, 12, g_option_icons, 0, 52);
    }

    yamamoto_finish_sp_screen(L->sprite_screen);
    link2D_update(sel);
    obj->init_glist = g_diary_dl;
    yamamoto_set_font_size(L->glyph_width, L->glyph_height, L->space_x, L->space_y);
    g_diary_dl = yamamoto_begin_text(g_diary_dl);
    g_diary_dl = yamamoto_set_font_pal(g_diary_dl, L->color);

    switch (L->value) {
        case 0:
            g_diary_dl = yamamoto_draw_text(g_diary_dl, L->link.x + 150, L->link.y + 4,
                                            g_option_stereo_text);
            break;
        case 1:
            g_diary_dl =
                yamamoto_draw_text(g_diary_dl, L->link.x + 150, L->link.y + 4, g_option_mono_text);
            break;
    }

    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void option_sound_type_delete(Task *sel)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    yamamoto_free_sp_screen(L->sprite_screen);
}

void option_sound_type_set(Task *sel, int value)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    L->value = value;
}

Task *option_sound_type_create(Task *task, int x, int y, int draw_list, int value)
{
    Task *sel;
    int sprite;
    OptionSelectorWork *L;

    sel = tsk_create_last_from(task, option_sound_type_main, 0);
    if (sel == NULL) {
        return NULL;
    }

    L = OPTION_SELECTOR_WORK(sel);
    link2D_set_parent(sel, task);
    link2D_set_pos(sel, x, y);
    L->link.destroy = (void (*)(Task *))option_sound_type_delete;

    L->sprite_screen = sprite = yamamoto_create_sp_screen(sel, 2, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!"));
        return NULL;
    }

    L->value = value;

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->glyph_width = 12;
#else
    L->glyph_width = 8;
#endif

    L->glyph_height = 12;
    L->space_x = 2;
    L->space_y = 4;
    L->color = 0;
    yamamoto_alloc_solid_front(sel, draw_list);

    return sel;
}

void option_sound_test_main(Task *sel, ObjSolid *obj)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    yamamoto_clear_sp_screen(L->sprite_screen);

    if (L->value != 0) {
        write_sprite(L->sprite_screen, 6, 32, 6, 12, g_option_icons, 26, 52);
    }
    if (L->value < 68) {
        write_sprite(L->sprite_screen, 210, 32, 6, 12, g_option_icons, 0, 52);
    }

    yamamoto_finish_sp_screen(L->sprite_screen);
    link2D_update(sel);
    obj->init_glist = g_diary_dl;
    yamamoto_set_font_size(L->glyph_width, L->glyph_height, L->space_x, L->space_y);

    g_diary_dl = yamamoto_begin_text(g_diary_dl);
    g_diary_dl = yamamoto_set_font_pal(g_diary_dl, L->color);
#if defined(JAPAN_0) || defined(JAPAN_1)
    g_diary_dl = yamamoto_draw_text(g_diary_dl, L->link.x + 26, L->link.y + 32,
#else
    g_diary_dl = yamamoto_draw_text(g_diary_dl, L->link.x + 18, L->link.y + 32,
#endif

                                    &g_option_bgm_list[L->value][1]);
    g_diary_dl++;

    ANIME_WRITEBACK(obj->init_glist, g_diary_dl);
}

void option_sound_test_delete(Task *sel)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    yamamoto_free_sp_screen(L->sprite_screen);
}

void option_sound_test_set(Task *sel, int value)
{
    OptionSelectorWork *L = OPTION_SELECTOR_WORK(sel);

    L->value = value;
}

Task *option_sound_test_create(Task *task, int x, int y, int draw_list, int value)
{
    Task *sel;
    int sprite;
    OptionSelectorWork *L;

    sel = tsk_create_last_from(task, option_sound_test_main, 0);
    if (sel == NULL) {
        return NULL;
    }

    L = OPTION_SELECTOR_WORK(sel);
    link2D_set_parent(sel, task);
    link2D_set_pos(sel, x, y);
    L->link.destroy = (void (*)(Task *))option_sound_test_delete;

    L->sprite_screen = sprite = yamamoto_create_sp_screen(sel, 2, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!"));
        return NULL;
    }

    L->value = value;

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->glyph_width = 12;
#else
    L->glyph_width = 8;
#endif

    L->glyph_height = 12;
    L->space_x = 2;
    L->space_y = 4;
    L->color = 0;
    yamamoto_alloc_solid_front(sel, draw_list);

    return sel;
}

void option_place_cursor(Task *task, Task *rect)
{
    int width;
    int height;

    if (task != NULL && rect != NULL) {
        link2D_set_parent(task, rect);
        diary_rect_get_size(rect, &width, &height);
        link2D_set_pos(task, -16, height / 2);
    }
}

void option_main(Task *option, ObjSolid *obj)
{
    OptionWork *L = OPTION_WORK(option);
    Task *label;
    signed char cursor;
    signed char sound_mode;
    signed char sound_test;
    unsigned int buttons;
    short stick_x;
    short stick_y;
    int i;

    buttons = g_sys->controller[0].btn_held_down;
    stick_x = g_sys->controller[0].stick_raw_x;
    if (stick_x < -40) {
        buttons |= L_JPAD;
    } else if (stick_x > 40) {
        buttons |= R_JPAD;
    }

    stick_y = g_sys->controller[0].stick_raw_y;
    if (stick_y < -40) {
        buttons |= D_JPAD;
    } else if (stick_y > 40) {
        buttons |= U_JPAD;
    }

    if (buttons == L->last_buttons) {
        L->held_frames++;
    } else {
        L->held_frames = 1;
    }

    switch (L->state) {
        case OPTION_START:
            option_fade_set_frames(L->fade, 16.0f);
            option_fade_to(L->fade, 0.0f);
            L->arrow = diary_arrow_create(option, -16, 0, 10);
            L->title_panel = diary_rect_create(option, 244, 22, 9, 0);
            diary_rect_set_color(L->title_panel, 0, 0, 0, 0x80, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            label = diary_text_create(L->title_panel, 4, 2, 10, g_option_ok_text);
            diary_text_set_font(label, 8, 10, 1, 4);
#else
            label = diary_text_create(L->title_panel, 2, 2, 10, g_option_ok_text);
            diary_text_set_font(label, 8, 12, 0, 2);
#endif

            if (((ContPakHeader *)g_pak_header)->word[1] == 0 && g_sys_real.song_flag_1 == 0) {
                PRINTF(("歌フラグ１は立っていません \n"));
                g_option_bgm_list[1][0] = OPTION_SOUND_TEST_HIDDEN;
            }

            if (((ContPakHeader *)g_pak_header)->word[2] == 0 && g_sys_real.song_flag_2 == 0) {
                PRINTF(("歌フラグ２は立っていません \n"));
                g_option_bgm_list[2][0] = OPTION_SOUND_TEST_HIDDEN;
            }

            if (((ContPakHeader *)g_pak_header)->word[0] != 0 || g_sys_real.agame_clr_fg != 0) {
                PRINTF(("agame_clr_fg が立っていました \n"));
                L->state = OPTION_OPEN_BOSS_MENU;
            } else if ((buttons & ~(A_BUTTON | START_BUTTON)) == (Z_TRIG | L_CBUTTONS | R_CBUTTONS)
                       && g_sys->pak_status == PAK_ERR_VIB_PAK) {
                PRINTF(("コマンドが入力されました \n"));
                L->state = OPTION_OPEN_BOSS_MENU;
            } else {
                L->state = OPTION_OPEN_MENU;
            }

            L->timer = 0;
            break;

        case OPTION_OPEN_MENU:
            for (i = 0; i < 4; i++) {
                L->panels[i] = link2D_destroy(L->panels[i]);
            }

            L->panels[0] = diary_rect_create(option, 78, 28, 6, 1);
            diary_rect_set_color(L->panels[0], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            label = diary_text_create(L->panels[0], 48, 2, 7, g_option_title_text);
            diary_text_set_font(label, 12, 12, 1, 4);
#else
            label = diary_text_create(L->panels[0], 60, 2, 7, g_option_title_text);
            diary_text_set_font(label, 8, 12, 2, 4);
#endif

            L->panels[1] = diary_rect_create(option, 48, 104, 6, 4);
            diary_rect_set_color(L->panels[1], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_create(L->panels[1], 60, 4, 7, g_option_erase_text);
#else
            diary_text_create(L->panels[1], 52, 4, 7, g_option_erase_text);
#endif

            L->panels[2] = diary_rect_create(option, 48, 144, 6, 4);
            diary_rect_set_color(L->panels[2], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_create(L->panels[2], 68, 4, 7, g_option_sound_text);
#else
            diary_text_create(L->panels[2], 76, 4, 7, g_option_sound_text);
#endif

            L->cursor = 1;
            option_place_cursor(L->arrow, L->panels[L->cursor]);
            diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
            L->timer = 0;
            L->state = OPTION_MENU;
            break;

        case OPTION_MENU:
            cursor = L->cursor;

            if (buttons & U_JPAD) {
                L->cursor = 1;
            } else if (buttons & D_JPAD) {
                L->cursor = 2;
            }

            if (cursor != L->cursor) {
                SdSet(0x2A6);
                diary_rect_set_color(L->panels[cursor], 0x20, 0x20, 0x20, 0x60, 0);
                diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
                option_place_cursor(L->arrow, L->panels[L->cursor]);
            }

            if ((buttons & A_BUTTON) && L->held_frames == 1) {
                SdSet(0x167);

                switch (L->cursor) {
                    case 1:
                        option_fade_to(L->fade, 255.0f);
                        L->timer = 0;
                        L->state = OPTION_TO_ERASE;
                        break;

                    case 2:
                        L->timer = 0;
                        L->next_state = OPTION_OPEN_MENU;
                        L->state = OPTION_OPEN_SOUND;
                        break;
                }
            }

            if ((buttons & B_BUTTON) && L->held_frames == 1) {
                option_fade_to(L->fade, 255.0f);
                L->timer = 0;
                L->state = OPTION_TO_TITLE;
            }
            break;

        case OPTION_TO_ERASE:
            if (L->timer == 16) {
                PRINTF(("option_to_erase: \n"));
                warp_options_to_erase();
            }
            break;

        case OPTION_TO_TITLE:
            if (L->timer == 16) {
                PRINTF(("option_to_title: \n"));
                warp_options_to_title();
            }
            break;

        case OPTION_OPEN_BOSS_MENU:
            for (i = 0; i < 4; i++) {
                L->panels[i] = link2D_destroy(L->panels[i]);
            }

            L->panels[0] = diary_rect_create(option, 78, 28, 6, 1);
            diary_rect_set_color(L->panels[0], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            label = diary_text_create(L->panels[0], 48, 2, 7, g_option_title_text);
            diary_text_set_font(label, 12, 12, 1, 4);
#else
            label = diary_text_create(L->panels[0], 60, 2, 7, g_option_title_text);
            diary_text_set_font(label, 8, 12, 2, 4);
#endif

            L->panels[1] = diary_rect_create(option, 48, 88, 6, 4);
            diary_rect_set_color(L->panels[1], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_create(L->panels[1], 60, 4, 7, g_option_erase_text);
#else
            diary_text_create(L->panels[1], 52, 4, 7, g_option_erase_text);
#endif

            L->panels[2] = diary_rect_create(option, 48, 128, 6, 4);
            diary_rect_set_color(L->panels[2], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_create(L->panels[2], 68, 4, 7, g_option_sound_text);
#else
            diary_text_create(L->panels[2], 76, 4, 7, g_option_sound_text);
#endif

            L->panels[3] = diary_rect_create(option, 48, 168, 6, 4);
            diary_rect_set_color(L->panels[3], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            diary_text_create(L->panels[3], 46, 4, 7, g_option_boss_text);
#else
            label = diary_text_create(L->panels[3], 8, 4, 7, g_option_boss_text);
            diary_text_set_font(label, 7, 12, 1, 2);
#endif

            L->cursor = 1;
            option_place_cursor(L->arrow, L->panels[L->cursor]);
            diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
            L->timer = 0;
            L->state = OPTION_BOSS_MENU;
            break;

        case OPTION_BOSS_MENU:
            cursor = L->cursor;

            if ((buttons & U_JPAD) && OPTION_BUTTON_REPEAT(L->held_frames)) {
                L->cursor--;
                if (L->cursor < 1) {
                    L->cursor = 1;
                }
            } else if ((buttons & D_JPAD) && OPTION_BUTTON_REPEAT(L->held_frames)) {
                L->cursor++;
                if (L->cursor > 3) {
                    L->cursor = 3;
                }
            }

            if (cursor != L->cursor) {
                SdSet(0x2A6);
                diary_rect_set_color(L->panels[cursor], 0x20, 0x20, 0x20, 0x60, 0);
                diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
                option_place_cursor(L->arrow, L->panels[L->cursor]);
            }

            if ((buttons & A_BUTTON) && L->held_frames == 1) {
                SdSet(0x167);

                switch (L->cursor) {
                    case 1:
                        option_fade_to(L->fade, 255.0f);
                        L->timer = 0;
                        L->state = OPTION_TO_ERASE;
                        break;

                    case 2:
                        L->timer = 0;
                        L->next_state = OPTION_OPEN_BOSS_MENU;
                        L->state = OPTION_OPEN_SOUND;
                        break;

                    case 3:
                        option_fade_to(L->fade, 255.0f);
                        L->timer = 0;
                        L->state = OPTION_TO_BOSS3D;
                        break;
                }
            }

            if ((buttons & B_BUTTON) && L->held_frames == 1) {
                option_fade_to(L->fade, 255.0f);
                L->timer = 0;
                L->state = OPTION_TO_TITLE;
            }
            break;

        case OPTION_TO_BOSS3D:
            if (L->timer == 16) {
                PRINTF(("option_to_boss3d: \n"));
                warp_to_first_boss3d_op();
            }
            break;

        case OPTION_OPEN_SOUND:
            L->sound_mode = g_sys->sound_mode;

            for (i = 0; i < 4; i++) {
                L->panels[i] = link2D_destroy(L->panels[i]);
            }

            L->panels[0] = diary_rect_create(option, 78, 28, 6, 1);
            diary_rect_set_color(L->panels[0], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
            label = diary_text_create(L->panels[0], 36, 2, 7, g_option_sound_text);
            diary_text_set_font(label, 12, 12, 1, 4);
#else
            label = diary_text_create(L->panels[0], 40, 2, 7, g_option_sound_text);
            diary_text_set_font(label, 8, 12, 2, 4);
#endif

            L->panels[1] = diary_rect_create(option, 48, 96, 6, 4);
            diary_rect_set_color(L->panels[1], 0x20, 0x20, 0x20, 0x60, 0);
            diary_text_create(L->panels[1], 14, 4, 7, g_option_sound_type_text);

            L->sound_mode_selector = option_sound_type_create(L->panels[1], 0, 0, 7, L->sound_mode);
            L->panels[2] = diary_rect_create(option, 48, 136, 6, 7);
            diary_rect_set_color(L->panels[2], 0x20, 0x20, 0x20, 0x60, 0);
            diary_text_create(L->panels[2], 14, 8, 7, g_option_sound_test_text);

            L->sound_test_selector = option_sound_test_create(L->panels[2], 0, 0, 7, L->sound_test);
            L->cursor = 1;
            option_place_cursor(L->arrow, L->panels[L->cursor]);
            diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
            L->timer = 0;
            L->state = OPTION_SOUND;
            break;

        case OPTION_SOUND:
            cursor = L->cursor;
            sound_mode = L->sound_mode;
            sound_test = L->sound_test;

#ifndef JAPAN_0
            if ((buttons & B_BUTTON) && L->held_frames == 1) {
                g_sys->sound_mode = L->sound_mode;
                SdSet(SD_ALL_OFF);
                L->timer = 0;
                L->state = L->next_state;
                break;
            }
#endif

            if (buttons & U_JPAD) {
                L->cursor = 1;
            } else if (buttons & D_JPAD) {
                L->cursor = 2;
            }

            switch (L->cursor) {
                case 1:
                    if (buttons & L_JPAD) {
                        L->sound_mode = 0;
                        SdSet(SD_STEREO);
                    } else if (buttons & R_JPAD) {
                        L->sound_mode = 1;
                        SdSet(SD_MONO);
                    }

                    if ((buttons & A_BUTTON) && L->held_frames == 1) {
                    }
                    break;

                case 2:
                    if ((buttons & L_JPAD) && OPTION_BUTTON_REPEAT(L->held_frames)) {
                        L->sound_test--;
                        while (g_option_bgm_list[L->sound_test][0] == OPTION_SOUND_TEST_HIDDEN) {
                            L->sound_test--;
                        }

                        if (L->sound_test < 0) {
                            L->sound_test = 0;
                        }
                    } else if ((buttons & R_JPAD) && OPTION_BUTTON_REPEAT(L->held_frames)) {
                        L->sound_test++;
                        while (g_option_bgm_list[L->sound_test][0] == OPTION_SOUND_TEST_HIDDEN) {
                            L->sound_test++;
                        }

                        if (L->sound_test > 68) {
                            L->sound_test = 68;
                        }
                    }

                    if ((buttons & A_BUTTON) && L->held_frames == 1) {
                        SdSet(SD_ALL_OFF);
                        SdSet(g_option_bgm_list[L->sound_test][0]);
                    }
                    break;
            }

#ifdef JAPAN_0
            if ((buttons & B_BUTTON) && L->held_frames == 1) {
                g_sys->sound_mode = L->sound_mode;
                SdSet(SD_ALL_OFF);
                L->timer = 0;
                L->state = L->next_state;
            }
#endif

            if (cursor != L->cursor) {
                SdSet(0x2A6);
                diary_rect_set_color(L->panels[cursor], 0x20, 0x20, 0x20, 0x60, 0);
                diary_rect_set_color(L->panels[L->cursor], 0, 0, 0xFF, 0x80, 1);
                option_place_cursor(L->arrow, L->panels[L->cursor]);
            }

            if (sound_mode != L->sound_mode) {
                option_sound_type_set(L->sound_mode_selector, L->sound_mode);
            }
            if (sound_test != L->sound_test) {
                option_sound_test_set(L->sound_test_selector, L->sound_test);
            }
            break;
    }

    L->last_buttons = buttons;
    L->timer++;
}

Task *option_create(Task *task)
{
    Task *option;
    int sprite;
    AnimeCamera *camera;
    Task *hata;
    Task *fade;
    OptionWork *L;

    PRINTF(("option_create: in \n"));
    option = tsk_create_last_from(task, option_main, 0);
    if (option == NULL) {
        return NULL;
    }

    wave_uty_load(WAVE_DIARY_UNI);
    sprite = yamamoto_alloc_tex(0x20, 0x40, 0x10, 0, g_diary_uni_tex_1, WAVE_DIARY_UNI);
    g_option_icons = sprite;
    yamamoto_set_font_pal(g_diary_dl, 0);
    camera = link2D_create_camera(option, 2, 0);
    g_diary_cam = camera;
    L = OPTION_WORK(option);
    hata = tsk_create_last(Eripple_hata, 0);
    L->hata = hata;
    fade = option_fade_create(option);
    L->fade = fade;
    PRINTF(("option: out \n"));

    return option;
}
