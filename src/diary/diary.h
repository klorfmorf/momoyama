#ifndef DIARY_DIARY_H
#define DIARY_DIARY_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/anime.h"
#include "sys/yamamoto.h"

#if defined(JAPAN_0) || defined(JAPAN_1)
#define DIARY_LOCAL_DL_LENGTH 2448
#else
#define DIARY_LOCAL_DL_LENGTH 4000
#endif

typedef enum DiaryScreen {
    DIARY_SCREEN_MEMPACK = 0,
    DIARY_SCREEN_GNOTE = 1,
    DIARY_SCREEN_OPTION = 3
} DiaryScreen;

typedef struct DiaryTextWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ unsigned char *text;
    /* 0x20 */ int glyph_width;
    /* 0x24 */ int glyph_height;
    /* 0x28 */ int space_x;
    /* 0x2C */ int space_y;
    /* 0x30 */ int color;
} DiaryTextWork;  // size = 0x34

#define DIARY_TEXT_WORK(task) ((DiaryTextWork *)(task)->work.words)

typedef struct DiaryEntryWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ int sprite_screen;
    /* 0x20 */ int number;
    /* 0x24 */ int health;
    /* 0x28 */ int money;
    /* 0x2C */ int place;
    /* 0x30 */ int lives;
    /* 0x34 */ int minutes;
    /* 0x38 */ int seconds;
} DiaryEntryWork;  // size = 0x3C

#define DIARY_ENTRY_WORK(task) ((DiaryEntryWork *)(task)->work.words)

typedef struct DiaryPanelWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ int type;
    /* 0x20 */ int width;
    /* 0x24 */ int height;
    /* 0x28 */ unsigned short *buffer;
} DiaryPanelWork;  // size = 0x2C

#define DIARY_PANEL_WORK(task) ((DiaryPanelWork *)(task)->work.words)

typedef struct DiaryRectWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ int width;
    /* 0x20 */ int height;
    /* 0x24 */ int r;
    /* 0x28 */ int g;
    /* 0x2C */ int b;
    /* 0x30 */ int a;
    /* 0x34 */ int blink;
    /* 0x38 */ int pulse;
    /* 0x3C */ int pulse_step;
} DiaryRectWork;  // size = 0x40

#define DIARY_RECT_WORK(task) ((DiaryRectWork *)(task)->work.words)

void diary_load_tex(void);
void diary_put_health(int sprite, int x, int y, int count);
void diary_text_main(Task *label, ObjSolid *obj);
void diary_text_set_font(Task *label, int glyph_width, int glyph_height, int space_x, int space_y);
void diary_text_set_color(Task *label, int color);
void diary_text_set(Task *label, unsigned char *text);
Task *diary_text_create(Task *task, int x, int y, int draw_list, unsigned char *text);
void diary_entry_main(Task *entry, ObjSolid *obj);
void diary_entry_set(Task *entry, int number, int health, int money, int place, int lives,
                     int time);
void diary_entry_delete(Task *entry);
Task *diary_entry_create(Task *task, int x, int y, int draw_list);
void diary_arrow_main(Task *task, ObjSolid *obj);
Task *diary_arrow_create(Task *parent, int x, int y, int draw_list);
void diary_cube_main(Task *task, ObjSolid *obj);
Task *diary_cube_create(Task *parent, int x, int y, int draw_list);
void diary_panel_main(Task *panel, ObjSolid *obj);
Vtx *diary_panel_get_vtx(Task *panel);
int diary_panel_measure(Task *panel, int *width, int *height);
void diary_panel_get_size(Task *panel, int *width, int *height);
Task *diary_panel_create(Task *parent, int x, int y, int draw_list, int type);
void diary_rect_main(Task *rect, ObjSolid *obj);
void diary_rect_set_color(Task *rect, int r, int g, int b, int a, int blink);
void diary_rect_get_size(Task *rect, int *width, int *height);
Task *diary_rect_create(Task *task, int x, int y, int draw_list, int type);
void diary_update_hata(Task *task);
void diary_check_hata(int value);
void Eripple_hata(Task *task, ObjSolid *obj);
void diary_init_mempack(Task *diary, ObjSolid *obj);
void diary_swap_dl(Task *task, ObjSolid *obj);
void diary_nop(Task *task, ObjSolid *obj);
void Dtsk_start_diary(Task *diary, ObjSolid *obj);

extern Gfx *g_diary_dl;
extern AnimeCamera *g_diary_cam;

#endif  // DIARY_DIARY_H
