#ifndef DIARY_MEMPACK_H
#define DIARY_MEMPACK_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/save.h"
#include "sys/yamamoto.h"

typedef enum MempackChoice {
    MEMPACK_USE_PAK = 0,
    MEMPACK_NOT_USE_PAK = 1,
    MEMPACK_DIARY_1 = 2,
    MEMPACK_DIARY_2 = 3,
    MEMPACK_DIARY_3 = 4,
    MEMPACK_COPY = 5,
    MEMPACK_ERASE = 6
} MempackChoice;

typedef struct MempackPanelPlace {
    /* 0x00 */ int x;
    /* 0x04 */ int y;
    /* 0x08 */ int type;
} MempackPanelPlace;  // size = 0xC

typedef struct MempackWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Task *panels[8];
    /* 0x3C */ Task *title_panel;
    /* 0x40 */ Task *cursor;
    /* 0x44 */ Task *source_cursor;
    /* 0x48 */ ObjSolid *fade;
    /* 0x4C */ void (*action)(void);
    /* 0x50 */ int timer;
    /* 0x54 */ int copying;
} MempackWork;  // size = 0x58

#define MEMPACK_WORK(task) ((MempackWork *)(task)->work.words)

#define PAK_SAVE_SLOT(file) \
    ((PakSaveSlot *)((unsigned char *)(file) - (unsigned int)&((PakSaveSlot *)0)->save))
#define PAK_SLOT_SAVE(slot) ((SaveFile *)((slot) + (unsigned int)&((PakSaveSlot *)0)->save))

void mempack_set_crc(SaveFile *save);
int mempack_check_crc(SaveFile *save);
void mempack_read_keys(void);
void mempack_choose_nop(void);
void mempack_choose_use_pak(void);
void mempack_choose_diary(void);
void mempack_choose_which(void);
void mempack_choose_where(void);
void mempack_delete_panels(Task *menu);
void mempack_delete_all(Task *menu);
void mempack_create_prompt(Task *menu);
void mempack_place_cursor(Task *task, Task *rect);
void mempack_move_cursor(Task *menu, int choice);
void mempack_move_which_cursor(Task *menu, int choice);
void mempack_move_where_cursor(Task *menu, int choice);
void mempack_exit(Task *task, ObjSolid *obj);
void mempack_fade_out(Task *menu, ObjSolid *obj);
void mempack_start_fade_out(Task *menu, ObjSolid *obj);
#if defined(JAPAN_0) || defined(JAPAN_1)
void mempack_wait_not_found(Task *menu, ObjSolid *obj);
void mempack_disp_not_found(Task *menu, ObjSolid *obj);
#endif
void mempack_wait_full(Task *menu, ObjSolid *obj);
void mempack_disp_full(Task *menu, ObjSolid *obj);
void mempack_wait_no_pages(Task *menu, ObjSolid *obj);
void mempack_disp_no_pages(Task *menu, ObjSolid *obj);
void mempack_halt_error(Task *task, ObjSolid *obj);
void disp_pack_err(Task *menu, ObjSolid *obj);
void mempack_halt_inserted(Task *task, ObjSolid *obj);
void mempack_disp_inserted(Task *menu, ObjSolid *obj);
void mempack_wait_no_pak(Task *menu, ObjSolid *obj);
void mempack_disp_no_pak(Task *menu, ObjSolid *obj);
void mempack_wait_destroyed(Task *menu, ObjSolid *obj);
void mempack_disp_destroyed(Task *menu, ObjSolid *obj);
void mempack_create_note(Task *menu, ObjSolid *obj);
void mempack_disp_creating_note(Task *menu, ObjSolid *obj);
int mempack_error(Task *menu, int status);
void mempack_use_pak_main(Task *menu, ObjSolid *obj);
void mempack_use_pak_menu(Task *menu, ObjSolid *obj);
void mempack_where_main(Task *menu, ObjSolid *obj);
void mempack_which_main(Task *menu, ObjSolid *obj);
void mempack_diary_main(Task *menu, ObjSolid *obj);
void mempack_diary_menu(Task *menu, ObjSolid *obj);
void mempack_start(Task *menu, ObjSolid *obj);
void Dtsk_disp_mempack(Task *menu, ObjSolid *obj);
void mempack_init(Task *menu, ObjSolid *obj);

#endif  // DIARY_MEMPACK_H
