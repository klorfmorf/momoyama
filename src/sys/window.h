#ifndef SYS_WINDOW_H
#define SYS_WINDOW_H

#include "common.h"

#if defined(JAPAN_0) || defined(JAPAN_1)
#define WINDOW_ENTRY_COUNT 60
#else
#define WINDOW_ENTRY_COUNT 120
#endif

#define WINDOW_CLIP       0x1
#define WINDOW_PULSE      0x2

#define WINDOW_CHAR_BLINK 0x2
#define WINDOW_CHAR_FLASH 0x4
#define WINDOW_CHAR_SPIN  0x8
#define WINDOW_CHAR_SCALE 0x10

typedef enum WindowState {
    WINDOW_OPEN_START = 1,
    WINDOW_OPENING = 2,
    WINDOW_OPEN_END = 3,
    WINDOW_OPEN = 4,
    WINDOW_CLOSE_START = 5,
    WINDOW_CLOSING = 6
} WindowState;

typedef struct WindowStyle {
    /* 0x00 */ unsigned char *texture;
    /* 0x04 */ unsigned int *palette;
    /* 0x08 */ int width;
    /* 0x0C */ int strip_height;
    /* 0x10 */ int strip_count;
    /* 0x14 */ int r;
    /* 0x18 */ int g;
    /* 0x1C */ int b;
    /* 0x20 */ int a;
} WindowStyle;  // size = 0x24

typedef struct WindowEntry {
    /* 0x00 */ unsigned char *glyph;
    /* 0x04 */ short kind;
    /* 0x06 */ short palette;
    /* 0x08 */ short x;
    /* 0x0A */ short y;
    /* 0x0C */ short unk_0c;
    /* 0x0E */ short unk_0e;
    /* 0x10 */ short unk_10;
    /* 0x12 */ short unk_12;
    /* 0x14 */ float scale_x;
    /* 0x18 */ float scale_y;
    /* 0x1C */ float unk_1c;
#if defined(JAPAN_0) || defined(JAPAN_1)
    /* 0x20 */ float angle_step;
    /* 0x24 */ float angle;
    /* 0x28 */ short unk_20;
    /* 0x2A */ short unk_22;
    /* 0x2C */ int unk_24;
    /* 0x30 */ long long flags;
    /* 0x38 */ Mtx mtx[2];
} WindowEntry;  // size = 0xB8
#else
    /* 0x20 */ short unk_20;
    /* 0x22 */ short unk_22;
    /* 0x24 */ int unk_24;
    /* 0x28 */ long long flags;
} WindowEntry;  // size = 0x30
#endif

typedef struct Window {
    /* 0x000 */ int active;
    /* 0x004 */ unsigned char *texture;
    /* 0x008 */ unsigned int *palette;
    /* 0x00C */ unsigned char pad_00c[4];
    /* 0x010 */ unsigned long long flags;
    /* 0x018 */ unsigned long long char_flags;
    /* 0x020 */ int id;
    /* 0x024 */ int text_pal;
    /* 0x028 */ int style;
    /* 0x02C */ int effect;
    /* 0x030 */ short state;
    /* 0x032 */ short x;
    /* 0x034 */ short y;
    /* 0x036 */ short target_x;
    /* 0x038 */ short target_y;
    /* 0x03A */ short from_x;
    /* 0x03C */ short from_y;
    /* 0x03E */ short width;
    /* 0x040 */ short strip_height;
    /* 0x042 */ short strip_count;
    /* 0x044 */ float scale;
    /* 0x048 */ float rest_scale;
    /* 0x04C */ float scale_speed;
    /* 0x050 */ int text_left;
    /* 0x054 */ int text_top;
    /* 0x058 */ int unk_058;
    /* 0x05C */ int unk_05c;
    /* 0x060 */ int unk_060;
    /* 0x064 */ short clip_x0;
    /* 0x066 */ short clip_y0;
    /* 0x068 */ short clip_x1;
    /* 0x06A */ short clip_y1;
    /* 0x06C */ short column;
    /* 0x06E */ short cursor_x;
    /* 0x070 */ short char_advance;
    /* 0x072 */ short line;
    /* 0x074 */ short cursor_y;
    /* 0x076 */ short line_height;
    /* 0x078 */ int frames;
    /* 0x07C */ int unk_07c;
    /* 0x080 */ float char_angle;
    /* 0x084 */ float char_angle_step;
    /* 0x088 */ float char_scale;
    /* 0x08C */ int unk_08c;
    /* 0x090 */ int unk_090;
    /* 0x094 */ unsigned char pad_094[0x4];
    /* 0x098 */ Mtx projection[2];
    /* 0x118 */ unsigned char unk_118[0x80];
    /* 0x198 */ WindowEntry entries[WINDOW_ENTRY_COUNT];
} Window;

void window_init(void);
void window_set_styles(WindowStyle *styles);
void window_draw_all(void);
int window_draw(int id);
void window_open(int id, int x, int y, int from_x, int from_y, int style, int effect);
int window_get_motion(int id);
void window_close(int id);
void window_new_line(int id);
void window_set_char_advance(int id, int advance);
void window_enable_blink(int id);
void window_disable_blink(int id);
void window_enable_flash(int id);
void window_disable_flash(int id);
void window_set_pal(int id, int palette);
void window_set_char_angle(int id, float angle);
void window_set_spin(int id, float step);
void window_enable_spin(int id);
void window_disable_spin(int id);
void window_set_char_scale(int id, float scale);
void window_enable_char_scale(int id);
void window_disable_char_scale(int id);
void window_set_scale(int id, float value);
void window_display(int id, unsigned char *texture, unsigned int *palette, long long flags, int x,
                    int y, int from_x, int from_y, int width, int strip_height, int strip_count,
                    int style, int effect);
void window_clear_all(void);
void window_clear(int id);
void window_set_clip(int id, int x0, int y0, int x1, int y1);
void window_draw_frame(Window *w);
int window_add_char(int id, int code);
void window_set_entry(int id, int index, unsigned char *glyph, unsigned long long flags,
                      int palette, int x, int y, float scale);
void window_set_large_entry(int id, int index, unsigned char *glyph, unsigned long long flags,
                            int palette, int x, int y, float scale);
void window_clear_text(int id);
void window_clear_entry(int id, int index);
int window_get_open_mask(void);

extern unsigned char g_window_char_widths[96];
extern WindowStyle g_window_styles[12];
extern unsigned char g_window_font[];
extern unsigned int g_window_font_pal_white[];
extern unsigned int g_window_font_pal_yellow[];
extern unsigned int g_window_font_pal_red[];
extern unsigned int g_window_font_pal_blue[];
extern unsigned int g_window_font_pal_green[];
extern Window *g_window_windows[3];

#endif  // SYS_WINDOW_H
