#ifndef DIARY_GNOTE_H
#define DIARY_GNOTE_H

#include "common.h"
#include "task.h"
#include "sys/yamamoto.h"

typedef struct GnoteListWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ unsigned int scroll;
    /* 0x20 */ int speed;
    /* 0x24 */ int remaining;
    /* 0x28 */ int move;
    /* 0x2C */ int settle_step;
} GnoteListWork;  // size = 0x30

#define GNOTE_LIST_WORK(task) ((GnoteListWork *)(task)->work.words)

typedef struct GnoteCounterWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ int pages;
} GnoteCounterWork;  // size = 0x20

#define GNOTE_COUNTER_WORK(task) ((GnoteCounterWork *)(task)->work.words)

typedef struct GnoteWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Task *back;
    /* 0x20 */ Task *label;
    /* 0x24 */ Task *counter;
    /* 0x28 */ Task *list;
    /* 0x2C */ ObjSolid *fade;
    /* 0x30 */ int fade_level;
} GnoteWork;  // size = 0x34

#define GNOTE_WORK(task) ((GnoteWork *)(task)->work.words)

void gnote_load_tex(void);
Gfx *gnote_begin_copy(Gfx *gfx);
Gfx *gnote_draw_tile(Gfx *gfx, int x, int y, int width, int height, int sprite, int s, int t);
Gfx *gnote_begin_strip(Gfx *gfx);
Gfx *gnote_draw_strip(Gfx *gfx, int x, int y, int width, int height, unsigned short *texels);
void gnote_nop(void);
void gnote_error_wait(Task *screen, ObjSolid *obj);
int gnote_error(Task *screen, int status);
Gfx *gnote_draw_note(Gfx *gfx, int x, int y, int file);
void gnote_list_main(Task *list, ObjSolid *obj);
void gnote_list_scroll_by(Task *list, int remaining, int speed);
void gnote_list_scroll(Task *list, int direction);
void gnote_list_move_by(Task *list, int delta);
int gnote_list_get_selected(Task *list);
Task *gnote_list_create(Task *task, int x, int y, int draw_list);
void gnote_back_main(Task *task, ObjSolid *obj);
Task *gnote_back_create(Task *parent, int x, int y, int draw_list);
void gnote_shade_main(Task *task, ObjSolid *obj);
Task *gnote_shade_create(Task *parent, int x, int y, int draw_list);
void gnote_pages_needed_main(Task *counter, ObjSolid *obj);
void gnote_pages_needed_set(Task *counter, int pages);
Task *gnote_pages_needed_create(Task *task, int x, int y, int draw_list);
void erase_to_option(Task *screen, ObjSolid *obj);
void gnote_erase_main(Task *screen, ObjSolid *obj);
void gnote_select_main(Task *screen, ObjSolid *obj);
void gnote_fade_in(Task *screen, ObjSolid *obj);
void gnote_init(Task *screen, ObjSolid *obj);

extern Gfx g_gnote_copy_mode_dl[];

#endif  // DIARY_GNOTE_H
