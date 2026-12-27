#ifndef PAKFILER_PAKFILER_H
#define PAKFILER_PAKFILER_H

#include "common.h"

#define PAKFILER_CURSOR_EXIT 16

typedef enum PakfilerDialog {
    PAKFILER_DIALOG_NONE = 0,
    PAKFILER_DIALOG_DELETE = 1,
    PAKFILER_DIALOG_DELETE_FAILED = 2,
    PAKFILER_DIALOG_NEW_PAK = 3,
    PAKFILER_DIALOG_DAMAGED = 4
} PakfilerDialog;

void pakfiler_query(OSContStatus *status);
void pakfiler_init_paks(void);
int pakfiler_allocate_file(unsigned char channel, OSPfsState *note, int length, s32 *file_no);
int pakfiler_delete_file(unsigned char channel, OSPfsState *note);
int pakfiler_find_file(unsigned char channel, OSPfsState *note, s32 *file_no);
int pakfiler_get_file_state(unsigned char channel, int file_no, OSPfsState *state);
int pakfiler_count_files(unsigned char channel, s32 *max_files, s32 *files_used);
int pakfiler_count_free_blocks(unsigned char channel, s32 *bytes_free);
int pakfiler_is_plugged(unsigned char *pattern);
int pakfiler_read_file(unsigned char channel, int file_no, int offset, int size,
                       unsigned char *buffer);
int pakfiler_write_file(unsigned char channel, int file_no, int offset, int size,
                        unsigned char *buffer);
#if defined(JAPAN_0) || defined(JAPAN_1)
int pakfiler_resize_file(unsigned char channel, OSPfsState *note, int length);
#endif
int pakfiler_get_error(unsigned char channel);
int pakfiler_init(void);
int pakfiler_main(Gfx **gfx, unsigned char *data);
void pakfiler_draw_text(Gfx **gfx, unsigned char *font, char *text, unsigned char count, int x,
                        unsigned int y, int pal);
void pakfiler_draw_number(Gfx **gfx, unsigned char *font, unsigned short value, int x,
                          unsigned int y, int pal);
void pakfiler_draw_tile_16(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                           unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                           int pal);
void pakfiler_draw_tile_32(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                           unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                           int pal);
void pakfiler_draw_image(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                         unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                         int pal);
void pakfiler_read_keys(void);

#endif  // PAKFILER_PAKFILER_H
