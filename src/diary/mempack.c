/*
 * Author: Masahiro Yamamoto
 */

#include "diary/mempack.h"
#include "bomber/bomber.h"
#include "diary/diary.h"
#include "diary/option.h"
#include "sys/anime.h"
#include "sys/pak.h"
#include "sys/save.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/yamamoto.h"

#if !defined(JAPAN_0) && !defined(JAPAN_1)
extern unsigned char *g_mempack_where_text;
extern unsigned char *g_mempack_where_copy_text;
extern unsigned char *g_mempack_which_text;
extern unsigned char *g_mempack_which_erase_text;
#endif
extern MempackPanelPlace g_mempack_panel_places[7];

// clang-format off

unsigned char g_mempack_slots[3][PAK_SLOT_SIZE];

// <<<<< data >>>>>
SaveFile *g_mempack_saves[3] = {
    PAK_SLOT_SAVE(g_mempack_slots[0]), PAK_SLOT_SAVE(g_mempack_slots[1]), PAK_SLOT_SAVE(g_mempack_slots[2]),
};

#if defined(JAPAN_0) || defined(JAPAN_1)
// 旅日記をえらぶべし！
unsigned short g_mempack_select_text[] = { 0xE5, 0xE6, 0xE7, 0x3A, 0x11, 0x34, 0x51, 0x52, 0x19, 0xD4, 0x00 };

// 旅日記をうつす
unsigned short g_mempack_copy_text[] = { 0xE5, 0xE6, 0xE7, 0x3A, 0x10, 0x1F, 0x1A, 0x00 };

// 旅日記をけす
unsigned short g_mempack_erase_text[] = { 0xE5, 0xE6, 0xE7, 0x3A, 0x16, 0x1A, 0x00 };

// コントローラパックをつかう
unsigned short g_mempack_use_pak_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x3A, 0x1F, 0x13, 0x10, 0x00 };

// コントローラパックをつかわない
unsigned short g_mempack_not_use_pak_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x3A, 0x1F, 0x13, 0x39, 0x22,
    0x0F, 0x00 };

// やっぱりやめる
unsigned short g_mempack_cancel_text[] = { 0x31, 0x3C, 0x54, 0x35, 0x31, 0x2F, 0x36, 0x00 };

// どれをうつす？
unsigned short g_mempack_which_copy_text[] = { 0x03, 0x02, 0x4E, 0x37, 0x3A, 0x10, 0x1F, 0x1A, 0xE0, 0x00 };

// A 決定\nB もどる
unsigned short g_mempack_ok_text[] = { 0xBA, 0x03, 0xE9, 0xEA, 0x01, 0xBB, 0x03, 0x30, 0x4E, 0x36, 0x00 };

// コントローラパックが見つかりません
unsigned short g_mempack_not_found_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x40, 0xF5, 0x1F, 0x13, 0x35,
    0x2C, 0x1B, 0x3B, 0x00 };

// ゲームノートがいっぱいです\nデータを削除してください
unsigned short g_mempack_full_text[] = { 0x93, 0xAF, 0x7E, 0x76, 0xAF, 0x71, 0x40, 0x0F, 0x3C, 0x54, 0x0F, 0x4D, 0x1A, 0x01,
    0x02, 0x9D, 0xAF, 0x6D, 0x3A, 0xF3, 0xF4, 0x19, 0x20, 0x15, 0x4A, 0x18, 0x0F, 0x00 };

// あきページがたりません\nデータを削除してください
unsigned short g_mempack_no_pages_text[] = { 0x03, 0x0E, 0x14, 0xA7, 0xAF, 0x96, 0x40, 0x1D, 0x35, 0x2C, 0x1B, 0x3B, 0x01, 0x02,
    0x9D, 0xAF, 0x6D, 0x3A, 0xF3, 0xF4, 0x19, 0x20, 0x15, 0x4A, 0x18, 0x0F, 0x00 };

// コントローラパックに異常があります\nセットし直して本体のリセットボタンを\nおしてください
unsigned short g_mempack_pak_error_text[] = { 0x02, 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x23, 0xF6, 0xF7, 0x40,
    0x0E, 0x35, 0x2C, 0x1A, 0x01, 0x6B, 0x8C, 0x71, 0x19, 0xF8, 0x19, 0x20, 0x0100, 0x0101, 0x26, 0x85, 0x6B, 0x8C,
    0x71, 0xA3, 0x6D, 0x8B, 0x3A, 0x01, 0x03, 0x03, 0x03, 0x03, 0x03, 0x12, 0x19, 0x20, 0x15, 0x4A, 0x18, 0x0F,
    0x00 };

// コントローラパックが、あとづけ\nされました。本体のリセットボタンを\nおして、さいしょからはじめて下さい
unsigned short g_mempack_inserted_text[] = { 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x40, 0x0128, 0x0E, 0x21, 0x4C,
    0x16, 0x01, 0x18, 0x37, 0x2C, 0x19, 0x1D, 0xE2, 0x0100, 0x0101, 0x26, 0x85, 0x6B, 0x8C, 0x71, 0xA3, 0x6D, 0x8B,
    0x3A, 0x01, 0x12, 0x19, 0x20, 0x0128, 0x18, 0x0F, 0x19, 0x3F, 0x13, 0x34, 0x27, 0x46, 0x2F, 0x20, 0x012A, 0x18,
    0x0F, 0x00 };

// コントローラパックがささっていません\nこのままだとデータを保存できませんが\nよろしいですか？
unsigned short g_mempack_no_pak_text[] = { 0x02, 0x67, 0x8B, 0x71, 0x88, 0xAF, 0x84, 0xA4, 0x8C, 0x65, 0x40, 0x18, 0x18, 0x3C,
    0x20, 0x0F, 0x2C, 0x1B, 0x3B, 0x01, 0x02, 0x17, 0x26, 0x2C, 0x2C, 0x4A, 0x21, 0x9D, 0xAF, 0x6D, 0x3A, 0xFE,
    0xFF, 0x4D, 0x14, 0x2C, 0x1B, 0x3B, 0x40, 0x01, 0x03, 0x03, 0x03, 0x03, 0x03, 0x33, 0x38, 0x19, 0x0F, 0x4D,
    0x1A, 0x13, 0xE0, 0x00 };

// この旅日記のデータはこわれています\n旅日記をけし、最初からはじめてくだ\nさい
unsigned short g_mempack_destroyed_text[] = { 0x17, 0x26, 0xE5, 0xE6, 0xE7, 0x26, 0x9D, 0xAF, 0x6D, 0x27, 0x17, 0x39, 0x37, 0x20,
    0x0F, 0x2C, 0x1A, 0x01, 0xE5, 0xE6, 0xE7, 0x3A, 0x16, 0x19, 0x0128, 0xFB, 0xFC, 0x13, 0x34, 0x27, 0x46, 0x2F,
    0x20, 0x15, 0x4A, 0x01, 0x18, 0x0F, 0x00 };

// ゴエモンノート作成中
unsigned short g_mempack_creating_text[] = { 0x94, 0x61, 0x80, 0x8B, 0x76, 0xAF, 0x71, 0xF0, 0xF1, 0xF2, 0x00 };

// どこへ？
unsigned short g_mempack_where_text[] = { 0x4E, 0x17, 0x2A, 0xE0, 0x00 };

// どこにうつす？
unsigned short g_mempack_where_copy_text[] = { 0x03, 0x02, 0x4E, 0x17, 0x23, 0x10, 0x1F, 0x1A, 0xE0, 0x00 };

// どれを？
unsigned short g_mempack_which_text[] = { 0x4E, 0x37, 0x3A, 0xE0, 0x00 };

// どれをけす？
unsigned short g_mempack_which_erase_text[] = { 0x03, 0x03, 0x4E, 0x37, 0x3A, 0x16, 0x1A, 0xE0, 0x00 };
#else
unsigned char *g_mempack_select_text = "Select Adventure Diary";

unsigned char *g_mempack_copy_text = " Copy";

unsigned char *g_mempack_erase_text = "Erase";

unsigned char *g_mempack_cancel_text = "Cancel";

unsigned char *g_mempack_which_copy_text = "Which to copy?";
#endif

// <<<<< bss >>>>>
unsigned char g_mempack_slots[3][PAK_SLOT_SIZE];
SaveFile     g_mempack_new_save;
int          g_mempack_cur_choice;
int          g_mempack_last_choice;
int          g_mempack_source;
int          g_mempack_stick_x;
int          g_mempack_unused;
int          g_mempack_unused_2;
int          g_mempack_unused_3;
unsigned int g_mempack_keys;
unsigned int g_mempack_last_keys;
int          g_mempack_held_frames;
// clang-format on

void mempack_set_crc(SaveFile *save)
{
    PAK_SAVE_SLOT(save)->checksum = pak_calc_crc((unsigned char *)save, sizeof(SaveFile));
}

int mempack_check_crc(SaveFile *save)
{
    PRINTF(("CRC=%08X\n", PAK_SAVE_SLOT(save)->checksum));

    if (pak_calc_crc((unsigned char *)save, sizeof(SaveFile)) == PAK_SAVE_SLOT(save)->checksum) {
        return 1;
    }

    PRINTF(("mempack: CRC Error! \n"));
    return 0;
}

void mempack_read_keys(void)
{
    g_mempack_last_keys = g_mempack_keys;
    g_mempack_keys = g_sys->controller[0].btn_held_down;

    if (g_sys->controller[0].stick_raw_y < -40) {
        g_mempack_keys |= D_JPAD;
    } else if (g_sys->controller[0].stick_raw_y > 40) {
        g_mempack_keys |= U_JPAD;
    }

    if (g_sys->controller[0].stick_raw_x < -40) {
        g_mempack_keys |= L_JPAD;
    } else if (g_sys->controller[0].stick_raw_x > 40) {
        g_mempack_keys |= R_JPAD;
    }

    if (g_mempack_last_keys == g_mempack_keys) {
        g_mempack_held_frames++;
    } else {
        g_mempack_held_frames = 1;
    }
}

void mempack_choose_nop(void) {}

void mempack_choose_use_pak(void)
{
    mempack_read_keys();

    if (g_mempack_keys & U_JPAD) {
        g_mempack_cur_choice = MEMPACK_USE_PAK;
    }
    if (g_mempack_keys & D_JPAD) {
        g_mempack_cur_choice = MEMPACK_NOT_USE_PAK;
    }
}

void mempack_choose_diary(void)
{
    mempack_read_keys();
    g_mempack_stick_x = g_sys->controller[0].stick_raw_x;

    switch (g_mempack_cur_choice) {
        case MEMPACK_DIARY_1:
        case MEMPACK_DIARY_2:
            if (((g_mempack_keys & (D_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
                g_mempack_cur_choice++;
            } else if (((g_mempack_keys & (U_JPAD))
                        && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
                g_mempack_cur_choice--;
            }
            break;

        case MEMPACK_DIARY_3:
            if (((g_mempack_keys & (D_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
                if (g_mempack_keys & R_JPAD) {
                    g_mempack_cur_choice = MEMPACK_ERASE;
                } else {
                    g_mempack_cur_choice = MEMPACK_COPY;
                }
            } else if (((g_mempack_keys & (U_JPAD))
                        && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
                g_mempack_cur_choice--;
            }
            break;

        case MEMPACK_COPY:
            if (g_mempack_keys & U_JPAD) {
                g_mempack_cur_choice--;
            } else if (g_mempack_keys & R_JPAD) {
                g_mempack_cur_choice++;
            }
            break;

        case MEMPACK_ERASE:
            if (g_mempack_keys & U_JPAD) {
                g_mempack_cur_choice -= 2;
            } else if (g_mempack_keys & L_JPAD) {
                g_mempack_cur_choice--;
            }
            break;
    }

    if (g_mempack_cur_choice < MEMPACK_DIARY_1) {
        g_mempack_cur_choice = MEMPACK_DIARY_1;
    }
    if (g_mempack_cur_choice > MEMPACK_ERASE) {
        g_mempack_cur_choice = MEMPACK_ERASE;
    }
}

void mempack_choose_which(void)
{
    mempack_read_keys();

    if (((g_mempack_keys & (D_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
        g_mempack_cur_choice++;
    } else if (((g_mempack_keys & (U_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
        g_mempack_cur_choice--;
    }

    if (g_mempack_cur_choice < MEMPACK_DIARY_1) {
        g_mempack_cur_choice = MEMPACK_DIARY_1;
    }
    if (g_mempack_cur_choice > MEMPACK_COPY) {
        g_mempack_cur_choice = MEMPACK_COPY;
    }
}

void mempack_choose_where(void)
{
    mempack_read_keys();

    if (((g_mempack_keys & (D_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
        g_mempack_cur_choice++;
        if (g_mempack_cur_choice == g_mempack_source) {
            g_mempack_cur_choice++;
        }
    } else if (((g_mempack_keys & (U_JPAD)) && OPTION_BUTTON_REPEAT(g_mempack_held_frames))) {
        g_mempack_cur_choice--;
        if (g_mempack_cur_choice == g_mempack_source) {
            g_mempack_cur_choice--;
        }
    }

    if (g_mempack_cur_choice < MEMPACK_DIARY_1) {
        g_mempack_cur_choice = MEMPACK_DIARY_1;
        if (g_mempack_cur_choice == g_mempack_source) {
            g_mempack_cur_choice = MEMPACK_DIARY_2;
        }
    }

    if (g_mempack_cur_choice > MEMPACK_COPY) {
        g_mempack_cur_choice = MEMPACK_COPY;
        if (g_mempack_cur_choice == g_mempack_source) {
            g_mempack_cur_choice = MEMPACK_DIARY_3;
        }
    }
}

void mempack_delete_panels(Task *menu)
{
    MempackWork *L = MEMPACK_WORK(menu);
    int i;

    for (i = 0; i < 8; i++) {
        if (L->panels[i] != NULL) {
            L->panels[i] = link2D_destroy(L->panels[i]);
        }
    }
}

void mempack_delete_all(Task *menu)
{
    MempackWork *L = MEMPACK_WORK(menu);

    mempack_delete_panels(menu);
    L->cursor = link2D_destroy(L->cursor);
    L->source_cursor = link2D_destroy(L->source_cursor);
    L->title_panel = link2D_destroy(L->title_panel);
}

// clang-format off
// Defined here to match the order of .rodata
#if !defined(JAPAN_0) && !defined(JAPAN_1)
unsigned char *g_mempack_ok_text = "\002\004A\002\000  OK\001\002\005B\002\000 Go back";

unsigned char *g_mempack_full_text = "The game note is full.\001Please erase some data. 1 free\001note (and 16 pages) required.";

unsigned char *g_mempack_no_pages_text = "There are not enough empty pages.\001Please erase some data. 1 free\001note (and 16 pages) required.";

unsigned char *g_mempack_pak_error_text = "There is a problem with the \001Controller Pak.\001Please reconnect the Controller\001Pak and press the Reset Button.";
#endif
// clang-format on

void mempack_create_prompt(Task *menu)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    L->cursor = diary_arrow_create(menu, -16, 0, 10);
    L->source_cursor = NULL;
    L->title_panel = diary_rect_create(menu, 244, 22, 9, 0);
    diary_rect_set_color(L->title_panel, 0, 0, 0, 0x80, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
    label = diary_text_create(L->title_panel, 4, 2, 10, g_mempack_ok_text);
    diary_text_set_font(label, 8, 10, 1, 4);
#else
    label = diary_text_create(L->title_panel, 2, 2, 10, g_mempack_ok_text);
    diary_text_set_font(label, 8, 12, 0, 2);
#endif
}

void mempack_place_cursor(Task *task, Task *rect)
{
    int width;
    int height;

    link2D_set_parent(task, rect);
    diary_rect_get_size(rect, &width, &height);
    link2D_set_pos(task, -16, height / 2);
}

void mempack_move_cursor(Task *menu, int choice)
{
    MempackWork *L = MEMPACK_WORK(menu);

    g_mempack_cur_choice = choice;
    diary_rect_set_color(L->panels[g_mempack_last_choice], 0x20, 0x20, 0x20, 0x60, 0);
    diary_rect_set_color(L->panels[g_mempack_cur_choice], 0, 0, 0xFF, 0x80, 1);
    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);
    g_mempack_last_choice = g_mempack_cur_choice;
    SdSet(0x2A6);
}

void mempack_move_which_cursor(Task *menu, int choice)
{
    MempackWork *L = MEMPACK_WORK(menu);

    g_mempack_cur_choice = choice;
    diary_rect_set_color(L->panels[g_mempack_last_choice], 0x20, 0x20, 0x20, 0x60, 0);

    if (g_mempack_last_choice < MEMPACK_COPY) {
        link2D_move(L->panels[g_mempack_last_choice], -30, 0);
    }

    diary_rect_set_color(L->panels[g_mempack_cur_choice], 0, 0, 0xFF, 0x80, 1);

    if (g_mempack_cur_choice < MEMPACK_COPY) {
        link2D_move(L->panels[g_mempack_cur_choice], 30, 0);
        link2D_set_parent(L->cursor->next, L->cursor);
    } else {
        link2D_set_parent(L->cursor->next, menu);
    }

    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);
    g_mempack_last_choice = g_mempack_cur_choice;
    SdSet(0x2A6);
}

void mempack_move_where_cursor(Task *menu, int choice)
{
    MempackWork *L = MEMPACK_WORK(menu);

    g_mempack_cur_choice = choice;
    diary_rect_set_color(L->panels[g_mempack_last_choice], 0x20, 0x20, 0x20, 0x60, 0);

    if (g_mempack_last_choice < MEMPACK_COPY) {
        link2D_move(L->panels[g_mempack_last_choice], -30, 0);
    }

    diary_rect_set_color(L->panels[g_mempack_cur_choice], 0, 0xFF, 0, 0x80, 1);

    if (g_mempack_cur_choice < MEMPACK_COPY) {
        link2D_move(L->panels[g_mempack_cur_choice], 30, 0);
        link2D_set_parent(L->cursor->next, L->cursor);
    } else {
        link2D_set_parent(L->cursor->next, menu);
    }

    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);
    g_mempack_last_choice = g_mempack_cur_choice;
    SdSet(0x2A6);
}

void mempack_exit(Task *task, ObjSolid *obj)
{
    g_sys->stepw_end = 1;
}

void mempack_fade_out(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer >= 10) {
        L->timer = 9;
        g_sys->stepw_end = 2;
    }

    L->fade->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);
    g_diary_dl = yamamoto_fill_rect(g_diary_dl, 0, 0, 320, 240, 0, 0, 0, L->timer * 28);
    g_diary_dl++;

    ANIME_WRITEBACK(L->fade->init_glist, g_diary_dl);
    L->timer++;
}

void mempack_start_fade_out(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    L->timer = 0;
    tsk_chg(mempack_fade_out);
}

#if defined(JAPAN_0) || defined(JAPAN_1)
void mempack_wait_not_found(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer == 0) {
        tsk_chg(mempack_start);
    }

    L->timer--;
}

void mempack_disp_not_found(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    mempack_delete_all(menu);
    L->panels[0] = diary_rect_create(menu, 48, 100, 9, 5);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

    label = diary_text_create(L->panels[0], 4, 4, 10, g_mempack_not_found_text);
    diary_text_set_font(label, 10, 12, 2, 4);

    L->timer = 90;
    tsk_chg(mempack_wait_not_found);
}
#endif

void mempack_wait_full(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer == 0) {
        tsk_chg(mempack_start);
    }

    L->timer--;
}

void mempack_disp_full(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    mempack_delete_all(menu);
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 6);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_create(L->panels[0], 20, 6, 10, g_mempack_full_text);
#else
    diary_text_create(L->panels[0], 4, 0, 10, g_mempack_full_text);
#endif

    L->timer = 90;
    tsk_chg(mempack_wait_full);
}

void mempack_wait_no_pages(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer == 0) {
        tsk_chg(mempack_start);
    }

    L->timer--;
}

void mempack_disp_no_pages(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    mempack_delete_all(menu);
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 6);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_create(L->panels[0], 20, 6, 10, g_mempack_no_pages_text);
#else
    diary_text_create(L->panels[0], 4, 0, 10, g_mempack_no_pages_text);
#endif

    L->timer = 90;
    tsk_chg(mempack_wait_no_pages);
}

void mempack_halt_error(Task *task, ObjSolid *obj) {}

void disp_pack_err(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    PRINTF(("disp_pack_err: in\n"));
    mempack_delete_all(menu);
    PRINTF(("disp_pack_err: destroy_all_obj OK \n"));
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 7);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    label = diary_text_create(L->panels[0], 4, 4, 10, g_mempack_pak_error_text);
    diary_text_set_font(label, 10, 12, 2, 4);
#else
    label = diary_text_create(L->panels[0], 4, 3, 10, g_mempack_pak_error_text);
    diary_text_set_font(label, 8, 12, 1, 1);
#endif

    L->timer = 90;
    tsk_chg(mempack_halt_error);
}

void mempack_halt_inserted(Task *task, ObjSolid *obj) {}

// clang-format off
// Defined here to match the order of .rodata
#if !defined(JAPAN_0) && !defined(JAPAN_1)
unsigned char *g_mempack_inserted_text = "The Controller Pak has now been \001connected. Please press the Reset \001Button and start from the\001beginning.";

unsigned char *g_mempack_no_pak_text = "The Controller Pak is not \001connected. Data cannot be saved.\001Is that OK?";

unsigned char *g_mempack_destroyed_text = "This Adventure Diary has been \001destroyed. Please erase the \001Adventure Diary and start \001from the beginning.";

unsigned char *g_mempack_creating_text = "Now creating ^MYSTICAL NINJA\" Note";
#endif
// clang-format on

void mempack_disp_inserted(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    mempack_delete_all(menu);
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 7);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    label = diary_text_create(L->panels[0], 4, 4, 10, g_mempack_inserted_text);
    diary_text_set_font(label, 10, 12, 2, 4);
#else
    label = diary_text_create(L->panels[0], 4, 3, 10, g_mempack_inserted_text);
    diary_text_set_font(label, 8, 12, 1, 1);
#endif

    L->timer = 90;
    tsk_chg(mempack_halt_inserted);
}

void mempack_wait_no_pak(Task *menu, ObjSolid *obj)
{
    if (g_sys->controller[0].btn_held_down & (A_BUTTON | START_BUTTON)) {
        SdSet(0x167);
        g_sys->pak_save_slot = -1;
        save_init();
        save_start_game();
        tsk_chg(mempack_start_fade_out);
    } else if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        tsk_chg(mempack_exit);
    }
}

void mempack_disp_no_pak(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    mempack_delete_all(menu);
    mempack_create_prompt(menu);
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 7);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

    label = diary_text_create(L->panels[0], 4, 4, 10, g_mempack_no_pak_text);
#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_set_font(label, 10, 12, 1, 4);
#else
    diary_text_set_font(label, 8, 12, 1, 2);
#endif

    link2D_exec_after_release(menu, mempack_wait_no_pak);
}

void mempack_wait_destroyed(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer == 0) {
        mempack_create_prompt(menu);
        tsk_chg(mempack_diary_menu);
    }

    L->timer--;
}

void mempack_disp_destroyed(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    Task *label;

    mempack_delete_all(menu);
    L->panels[0] = diary_rect_create(menu, 48, 90, 9, 7);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    label = diary_text_create(L->panels[0], 12, 4, 10, g_mempack_destroyed_text);
    diary_text_set_font(label, 10, 12, 2, 4);
#else
    label = diary_text_create(L->panels[0], 4, 3, 10, g_mempack_destroyed_text);
    diary_text_set_font(label, 8, 12, 1, 1);
#endif

    L->timer = 90;
    tsk_chg(mempack_wait_destroyed);
}

void mempack_create_note(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    int status = pak_allocate_file();

    switch (status) {
        default:
            mempack_error(menu, status);
            return;

        case 0:
            *g_mempack_saves[0] = g_mempack_new_save;
            *g_mempack_saves[1] = g_mempack_new_save;
            *g_mempack_saves[2] = g_mempack_new_save;

            mempack_set_crc(g_mempack_saves[0]);
            mempack_set_crc(g_mempack_saves[1]);
            mempack_set_crc(g_mempack_saves[2]);

            pak_write_slot(g_mempack_slots[0], 0);
            pak_write_slot(g_mempack_slots[1], 1);
            pak_write_slot(g_mempack_slots[2], 2);
            break;

        case PFS_DIR_FULL:
            tsk_chg(mempack_disp_full);
            return;

        case PFS_DATA_FULL:
            tsk_chg(mempack_disp_no_pages);
            return;
    }

    tsk_chg(mempack_diary_menu);
    L->timer--;
}

void mempack_disp_creating_note(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
#if !defined(JAPAN_0) && !defined(JAPAN_1)
    Task *label;
#endif

    mempack_delete_panels(menu);
    L->panels[0] = diary_rect_create(menu, 48, 100, 9, 5);
    diary_rect_set_color(L->panels[0], 0, 0, 0xFF, 0x80, 1);

#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_create(L->panels[0], 32, 4, 10, g_mempack_creating_text);
#else
    label = diary_text_create(L->panels[0], 8, 4, 10, g_mempack_creating_text);
    diary_text_set_font(label, 7, 12, 1, 2);
#endif

    L->timer = 90;
    mempack_place_cursor(L->cursor, menu);
    tsk_chg(mempack_create_note);
}

int mempack_error(Task *menu, int status)
{
    PRINTF(("error trap: "));

    switch (status) {
        case 0:
            PRINTF(("No error\n"));
            break;
        case PAK_ERR_VIB_PAK:
            PRINTF(("振動\n"));
            tsk_chg(mempack_disp_no_pak);
            break;
        case PFS_ERR_NOPACK:
        case PFS_ERR_NEW_PACK:
        case PFS_ERR_INCONSISTENT:
        case PFS_ERR_CONTRFAIL:
        case PFS_ERR_INVALID:
        case PFS_ERR_BAD_DATA:
        case PFS_DATA_FULL:
        case PFS_DIR_FULL:
        case PFS_ERR_EXIST:
        case PFS_ERR_ID_FATAL:
        case PFS_ERR_DEVICE:
        default:
            PRINTF(("error 発生\n"));
            tsk_chg(disp_pack_err);
            break;
    }

    return status;
}

void mempack_use_pak_main(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    int status;

    L->action();

    if (g_mempack_cur_choice != g_mempack_last_choice) {
        mempack_move_cursor(menu, g_mempack_cur_choice);
    }

    if (g_sys->controller[0].btn_held_down & (A_BUTTON | START_BUTTON)) {
        SdSet(0x167);

        switch (g_mempack_cur_choice) {
            case MEMPACK_USE_PAK:
                PRINTF(("pak_find_file\n"));
                status = pak_find_file();
                switch (status) {
                    default:
                        PRINTF(("パックエラー\n"));
                        mempack_error(menu, status);
                        break;

                    case MEMPACK_USE_PAK:
                        PRINTF(("ゴエモンノートを発見\n"));
                        pak_read_file_state();
                        tsk_chg(mempack_diary_menu);
                        break;

                    case PFS_ERR_INVALID:
                        PRINTF(("ゴエモンノートを作成します\n"));

#if !defined(JAPAN_0) && !defined(JAPAN_1)
                        if (pak_count_files() == 0
                            && g_pak_mem_pak_ptr->used_files >= g_pak_mem_pak_ptr->max_files) {
                            tsk_chg(mempack_disp_full);
                            return;
                        }
                        if (pak_count_free_blocks() == 0 && g_pak_mem_pak_ptr->free_blocks < 16) {
                            tsk_chg(mempack_disp_no_pages);
                            return;
                        }
#endif

                        tsk_chg(mempack_disp_creating_note);
                        break;
                }

                return;

            case MEMPACK_NOT_USE_PAK:
                save_init();
                save_start_game();
                g_sys->pak_save_slot = -1;
                tsk_chg(mempack_start_fade_out);
                return;
        }
    }

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        tsk_chg(mempack_exit);
    }
}

void mempack_use_pak_menu(Task *menu, ObjSolid *obj)
{
    Task *label;
    MempackWork *L = MEMPACK_WORK(menu);

    mempack_delete_panels(menu);

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->panels[0] = diary_rect_create(menu, 48, 80, 9, 4);
#else
    L->panels[0] = diary_rect_create(menu, 56, 80, 9, 4);
#endif

    diary_rect_set_color(L->panels[0], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
    label = diary_text_create(L->panels[0], 6, 4, 10, g_mempack_use_pak_text);
#else
    label = diary_text_create(L->panels[0], 26, 5, 10, "Use Controller Pak");
#endif

#if defined(JAPAN_0) || defined(JAPAN_1)
    L->panels[1] = diary_rect_create(menu, 48, 122, 9, 4);
#else
    L->panels[1] = diary_rect_create(menu, 56, 122, 9, 4);
#endif

    diary_rect_set_color(L->panels[1], 0x20, 0x20, 0x20, 0x60, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_create(L->panels[1], 6, 4, 10, g_mempack_not_use_pak_text);
#else
    diary_text_create(L->panels[1], 26, 5, 10, "Not use Controller Pak");
#endif

    if (pak_is_plugged() == 0) {
        diary_text_set_color(label, 2);
        L->action = mempack_choose_nop;
        g_mempack_cur_choice = g_mempack_last_choice = MEMPACK_NOT_USE_PAK;
    } else {
        L->action = mempack_choose_use_pak;
        g_mempack_cur_choice = g_mempack_last_choice = MEMPACK_USE_PAK;
    }

    diary_rect_set_color(L->panels[g_mempack_cur_choice], 0, 0, 0xFF, 0x80, 1);
    link2D_set_parent(L->cursor, L->panels[g_mempack_cur_choice]);
    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);
    link2D_exec_after_release(menu, mempack_use_pak_main);
}

void mempack_where_main(Task *menu, ObjSolid *obj)
{
    int slot;
    MempackWork *L = MEMPACK_WORK(menu);
    SaveFile **state;

    mempack_choose_where();

    if (g_mempack_cur_choice != g_mempack_last_choice) {
        mempack_move_where_cursor(menu, g_mempack_cur_choice);
    }

    if (g_sys->controller[0].btn_held_down & (A_BUTTON | START_BUTTON)) {
        SdSet(0x167);

        switch (g_mempack_cur_choice) {
            case MEMPACK_DIARY_1:
            case MEMPACK_DIARY_2:
            case MEMPACK_DIARY_3:
                slot = g_mempack_cur_choice - MEMPACK_DIARY_1;
                state = &g_mempack_saves[slot];
                **state = *g_mempack_saves[g_mempack_source - MEMPACK_DIARY_1];
                mempack_set_crc(*state);

                if (mempack_error(menu, pak_write_slot(g_mempack_slots[slot], slot)) != 0) {
                    return;
                }

                diary_entry_set(L->panels[g_mempack_cur_choice]->next->next, slot + 1,
                                (*state)->stats.max_health, (*state)->stats.money,
                                (*state)->entry_id, (*state)->stats.lives,
                                (*state)->play_seconds / 60);

            case MEMPACK_COPY:
                L->copying = 0;
                link2D_destroy(L->cursor);
                L->cursor = L->source_cursor;
                L->source_cursor = NULL;
                link2D_destroy(L->cursor->next);
                tsk_chg(mempack_diary_menu);
                return;
        }
    }

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        switch (g_mempack_cur_choice) {
            case MEMPACK_DIARY_1:
            case MEMPACK_DIARY_2:
            case MEMPACK_DIARY_3:
                link2D_move(L->panels[g_mempack_cur_choice], -30, 0);

            case MEMPACK_COPY:
                diary_rect_set_color(L->panels[g_mempack_cur_choice], 0x20, 0x20, 0x20, 0x60, 0);
                link2D_destroy(L->cursor);
                L->cursor = L->source_cursor;
                L->source_cursor = NULL;
                g_mempack_cur_choice = g_mempack_last_choice = g_mempack_source;
                diary_text_set(L->panels[0]->next->next, g_mempack_which_copy_text);
                link2D_exec_after_release(menu, mempack_which_main);
                break;
        }
    }
}

void mempack_which_main(Task *menu, ObjSolid *obj)
{
    int slot;
    MempackWork *L = MEMPACK_WORK(menu);
    SaveFile **state;

    mempack_choose_which();

    if (g_mempack_cur_choice != g_mempack_last_choice) {
        mempack_move_which_cursor(menu, g_mempack_cur_choice);
    }

    if (g_sys->controller[0].btn_held_down & (A_BUTTON | START_BUTTON)) {
        SdSet(0x167);

        switch (g_mempack_cur_choice) {
            case MEMPACK_DIARY_1:
            case MEMPACK_DIARY_2:
            case MEMPACK_DIARY_3:
                slot = g_mempack_cur_choice - MEMPACK_DIARY_1;
                state = &g_mempack_saves[slot];
                if ((*state)->stats.max_health == 0) {
                    link2D_exec_after_release(menu, mempack_which_main);
                    return;
                }

                if (L->copying == 1) {
                    if (mempack_check_crc(*state) == 0) {
                        tsk_chg(mempack_disp_destroyed);
                        return;
                    }

                    g_mempack_source = g_mempack_cur_choice;
                    g_mempack_cur_choice = g_mempack_last_choice =
                        ((slot ^ 1) & 1) + MEMPACK_DIARY_1;
                    link2D_move(L->panels[g_mempack_cur_choice], 30, 0);
                    L->source_cursor = L->cursor;
                    L->cursor = diary_arrow_create(menu, 16, 0, 10);
                    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);

#if defined(JAPAN_0) || defined(JAPAN_1)
                    diary_text_set_font(
                        diary_text_create(L->cursor, -40, -5, 10, g_mempack_where_text), 8, 8, 2,
                        4);
#else
                    diary_text_create(L->cursor, -40, -5, 10, g_mempack_where_text);
#endif

                    diary_text_set(L->panels[0]->next->next, g_mempack_where_copy_text);
                    mempack_move_where_cursor(menu, g_mempack_cur_choice);
                    link2D_exec_after_release(menu, mempack_where_main);
                    return;
                }

                **state = g_mempack_new_save;
                mempack_set_crc(g_mempack_saves[slot]);

                if (mempack_error(menu, pak_write_slot(g_mempack_slots[slot], slot)) != 0) {
                    return;
                }

                diary_entry_set(L->panels[g_mempack_cur_choice]->next->next, slot + 1,
                                (*state)->stats.max_health, (*state)->stats.money,
                                (*state)->story_scene_count, (*state)->stats.lives,
                                (*state)->play_seconds / 60);
                goto back;

            case MEMPACK_COPY:
                goto leave;
        }
    }

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        switch (g_mempack_cur_choice) {
            case MEMPACK_DIARY_1:
            case MEMPACK_DIARY_2:
            case MEMPACK_DIARY_3:
            back:
                link2D_move(L->panels[g_mempack_cur_choice], -30, 0);

            case MEMPACK_COPY:
            leave:
                link2D_destroy(L->cursor->next);
                link2D_exec_after_release(menu, mempack_diary_main);
                L->copying = 0;
                diary_text_set(L->panels[0]->next->next, g_mempack_select_text);
                diary_text_set(L->panels[MEMPACK_COPY]->next->next, g_mempack_copy_text);
                break;
        }
    }
}

void mempack_diary_main(Task *menu, ObjSolid *obj)
{
    int slot;
    MempackWork *L = MEMPACK_WORK(menu);
    SaveFile **state;
#if defined(JAPAN_0) || defined(JAPAN_1)
    Task *label;
#endif

    mempack_choose_diary();

    if (g_mempack_cur_choice != g_mempack_last_choice) {
        mempack_move_cursor(menu, g_mempack_cur_choice);
    }

    if (g_sys->controller[0].btn_held_down & (A_BUTTON | START_BUTTON)) {
        SdSet(0x167);

        switch (g_mempack_cur_choice) {
            case MEMPACK_DIARY_1:
            case MEMPACK_DIARY_2:
            case MEMPACK_DIARY_3:
                slot = g_mempack_cur_choice - MEMPACK_DIARY_1;
                state = &g_mempack_saves[slot];
                if ((*state)->stats.max_health != 0) {
                    if (mempack_check_crc(*state) == 0) {
                        tsk_chg(mempack_disp_destroyed);
                        return;
                    }

                    g_save = **state;
                } else {
                    save_init();
                }

                save_start_game();
                g_sys->pak_save_slot = slot;
                tsk_chg(mempack_start_fade_out);
                return;

            case MEMPACK_COPY:
                L->copying = 1;
                mempack_move_cursor(menu, MEMPACK_DIARY_1);
                link2D_move(L->panels[g_mempack_cur_choice], 30, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
                label = diary_text_create(L->cursor, -40, -5, 10, g_mempack_which_text);
                diary_text_set_font(label, 8, 8, 2, 4);
#else
                diary_text_create(L->cursor, -40, -5, 10, g_mempack_which_text);
#endif

                diary_text_set(L->panels[0]->next->next, g_mempack_which_copy_text);
                diary_text_set(L->panels[MEMPACK_COPY]->next->next, g_mempack_cancel_text);
                link2D_exec_after_release(menu, mempack_which_main);
                return;

            case MEMPACK_ERASE:
                mempack_move_cursor(menu, MEMPACK_DIARY_1);
                link2D_move(L->panels[g_mempack_cur_choice], 30, 0);

#if defined(JAPAN_0) || defined(JAPAN_1)
                label = diary_text_create(L->cursor, -40, -5, 10, g_mempack_which_text);
                diary_text_set_font(label, 8, 8, 2, 4);
#else
                diary_text_create(L->cursor, -40, -5, 10, g_mempack_which_text);
#endif

                diary_text_set(L->panels[0]->next->next, g_mempack_which_erase_text);
                diary_text_set(L->panels[MEMPACK_COPY]->next->next, g_mempack_cancel_text);
                link2D_exec_after_release(menu, mempack_which_main);
                return;
        }
    }

    if (g_sys->controller[0].btn_held_down & B_BUTTON) {
        tsk_chg(mempack_use_pak_menu);
    }
}

void mempack_diary_menu(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
#if defined(JAPAN_0) || defined(JAPAN_1)
    Task *label;
#endif
    Task *entry;
    SaveFile *state;
    int i;

    mempack_delete_panels(menu);

    for (i = 0; i < 7; i++) {
        if (i == 1) {
            continue;
        }

        L->panels[i] =
            diary_rect_create(menu, g_mempack_panel_places[i].x, g_mempack_panel_places[i].y, 9,
                              g_mempack_panel_places[i].type);
        diary_rect_set_color(L->panels[i], 0x20, 0x20, 0x20, 0x60, 0);
    }

#if defined(JAPAN_0) || defined(JAPAN_1)
    diary_text_create(L->panels[0], 10, 2, 10, g_mempack_select_text);
    label = diary_text_create(L->panels[MEMPACK_COPY], 2, 2, 10, g_mempack_copy_text);
    diary_text_set_font(label, 12, 12, 1, 4);
    diary_text_create(L->panels[MEMPACK_ERASE], 4, 2, 10, g_mempack_erase_text);
#else
    diary_text_create(L->panels[0], 4, 2, 10, g_mempack_select_text);
    diary_text_create(L->panels[MEMPACK_COPY], 30, 2, 10, g_mempack_copy_text);
    diary_text_create(L->panels[MEMPACK_ERASE], 30, 2, 10, g_mempack_erase_text);
#endif

    for (i = 0; i < 3; i++) {
        entry = diary_entry_create(L->panels[MEMPACK_DIARY_1 + i], 4, 4, 10);
        state = g_mempack_saves[i];
        diary_entry_set(entry, i + 1, state->stats.max_health, state->stats.money, state->entry_id,
                        state->stats.lives, state->play_seconds / 60);
    }

    g_mempack_cur_choice = g_mempack_last_choice = MEMPACK_DIARY_1;
    diary_rect_set_color(L->panels[g_mempack_cur_choice], 0, 0, 0xFF, 0x80, 1);
    link2D_set_parent(L->cursor, L->panels[g_mempack_cur_choice]);
    mempack_place_cursor(L->cursor, L->panels[g_mempack_cur_choice]);
    link2D_exec_after_release(menu, mempack_diary_main);
}

void mempack_start(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    mempack_delete_all(menu);
    L->link.parent = NULL;
    L->link.offset_x = 0;
    L->link.offset_y = 0;
    L->link.x = 0;
    L->link.y = 0;

#if defined(JAPAN_0) || defined(JAPAN_1)
    PRINTF(("task: arrow create \n"));
#endif

    mempack_create_prompt(menu);

    if (pak_is_plugged() == 0) {
        tsk_chg(mempack_disp_no_pak);
    } else {
        tsk_chg(mempack_use_pak_menu);
    }
}

void Dtsk_disp_mempack(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);

    if (L->timer < 0) {
        L->fade->init_glist = NULL;
        PRINTF(("Dtsk_disp_mempack: end \n"));
        tsk_chg(mempack_start);
        return;
    }

    L->fade->init_glist = g_diary_dl;
    g_diary_dl = yamamoto_begin_fill(g_diary_dl);
    g_diary_dl = yamamoto_fill_rect(g_diary_dl, 0, 0, 320, 240, 0, 0, 0, L->timer * 28);
    g_diary_dl++;

    ANIME_WRITEBACK(L->fade->init_glist, g_diary_dl);
    L->timer--;
}

// clang-format off
// Defined here to match the order of .rodata
#if !defined(JAPAN_0) && !defined(JAPAN_1)
unsigned char *g_mempack_where_text = "Where?";

unsigned char *g_mempack_where_copy_text = "Where to copy?";

unsigned char *g_mempack_which_text = "Which?";

unsigned char *g_mempack_which_erase_text = "Which to erase?";
#endif

MempackPanelPlace g_mempack_panel_places[] = {
    { 78, 28, 1 }, { 244, 22, 0 }, { 42, 59, 2 }, { 42, 101, 2 }, { 42, 143, 2 }, { 45, 189, 3 }, { 187, 189, 3 },
};
// clang-format on

void mempack_init(Task *menu, ObjSolid *obj)
{
    MempackWork *L = MEMPACK_WORK(menu);
    int i;

    tsk_create_last(Eripple_hata, 0);
    PRINTF(("集めた招き猫の数=%d \n", g_save.fortune_dolls_found));
    L->timer = 9;
    tsk_chg(Dtsk_disp_mempack);

    if (pak_is_plugged() != 0) {
        PRINTF(("cntroller pack plug OK!!\n"));

        switch (g_sys->pak_status) {
            case PAK_ERR_VIB_PAK:
                tsk_chg(mempack_disp_no_pak);
                break;

            case 0:
                pak_recheck();
                pak_find_file();
                pak_read_file_state();

                for (i = 0; i < 3; i++) {
                    pak_read_slot(g_mempack_slots[i], i);
                }
                break;

            default:
                PRINTF(("電源投入時にパックがささっていませんでした \n"));
                tsk_chg(mempack_disp_inserted);
                break;
        }
    }

    menu->exec[1](menu, menu->obj_head);
}
