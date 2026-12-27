#ifndef DIARY_OPTION_H
#define DIARY_OPTION_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/yamamoto.h"

#define OPTION_BUTTON_REPEAT(frames) ((frames) == 1 || ((frames) > 10 && (frames) % 4 == 0))

#if defined(JAPAN_0) || defined(JAPAN_1)
#define OPTION_SOUND_TEST_HIDDEN 0xFFFF
#else
#define OPTION_SOUND_TEST_HIDDEN 0xFF
#endif

typedef enum OptionsEnd {
    OPTIONS_END_NONE = 0,
    OPTIONS_END_REOPEN = 1,
    OPTIONS_END_ERASE = 2,
    OPTIONS_END_TITLE = 3
} OptionsEnd;

typedef struct OptionSelectorWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ int value;
    /* 0x20 */ int glyph_width;
    /* 0x24 */ int glyph_height;
    /* 0x28 */ int space_x;
    /* 0x2C */ int space_y;
    /* 0x30 */ int color;
    /* 0x34 */ int sprite_screen;
} OptionSelectorWork;  // size = 0x38

#define OPTION_SELECTOR_WORK(task) ((OptionSelectorWork *)(task)->work.words)

typedef struct OptionWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ unsigned char state;
    /* 0x1D */ unsigned char next_state;
    /* 0x1E */ signed char cursor;
    /* 0x1F */ unsigned char unk_1f;
    /* 0x20 */ short timer;
    /* 0x22 */ signed char sound_mode;
    /* 0x23 */ signed char sound_test;
    /* 0x24 */ short held_frames;
    /* 0x26 */ unsigned char unk_26[0x2];
    /* 0x28 */ unsigned int last_buttons;
    /* 0x2C */ Task *fade;
    /* 0x30 */ Task *hata;
    /* 0x34 */ Task *arrow;
    /* 0x38 */ Task *title_panel;
    /* 0x3C */ Task *panels[4];
    /* 0x4C */ Task *sound_mode_selector;
    /* 0x50 */ Task *sound_test_selector;
} OptionWork;  // size = 0x54

#define OPTION_WORK(task) ((OptionWork *)(task)->work.words)

void option_fade_main(Task *fade, ObjSolid *obj);
void option_fade_set_frames(Task *fade, float frames);
void option_fade_nop(void);
void option_fade_nop_2(void);
void option_fade_to(Task *fade, float target);
Task *option_fade_create(Task *task);
void option_sound_type_main(Task *sel, ObjSolid *obj);
void option_sound_type_delete(Task *sel);
void option_sound_type_set(Task *sel, int value);
Task *option_sound_type_create(Task *task, int x, int y, int draw_list, int value);
void option_sound_test_main(Task *sel, ObjSolid *obj);
void option_sound_test_delete(Task *sel);
void option_sound_test_set(Task *sel, int value);
Task *option_sound_test_create(Task *task, int x, int y, int draw_list, int value);
void option_place_cursor(Task *task, Task *rect);
void option_main(Task *option, ObjSolid *obj);
Task *option_create(Task *task);

#endif  // DIARY_OPTION_H
