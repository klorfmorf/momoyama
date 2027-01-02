#ifndef SYS_PIC_H
#define SYS_PIC_H

#include "common.h"
#include "sys/wave_queue.h"

#define PIC_NO_COLOR ((int)0x80000000)

typedef enum PicType { PIC_TYPE_DIRECT, PIC_TYPE_PAL, PIC_TYPE_NO_PAL } PicType;

typedef struct Pic {
    /* 0x00 */ int width;
    /* 0x04 */ int height;
    /* 0x08 */ int bits;
    /* 0x0C */ int size;
    /* 0x10 */ int type;
    /* 0x14 */ int transparent;
    /* 0x18 */ unsigned char *data;
    /* 0x1C */ void *image;
    /* 0x20 */ unsigned short *palette;
} Pic;  // size = 0x24

typedef struct ColorCacheEntry {
    /* 0x00 */ short color;
    /* 0x02 */ short next;
    /* 0x04 */ short prev;
} ColorCacheEntry;  // size = 0x6

Pic *pic_open(unsigned char *data, Pic *pic);
Pic *picDecode(unsigned char *src, void *buf, Pic *pic);
void *pic_decode_8bit(unsigned char *src, void *buf, Pic *pic);
void *pic_decode_4bit(unsigned char *src, void *buf, Pic *pic);
void pic_read_pal(int n, Pic *pic);
void pic_read_header(Pic *pic);
void pic_expand_16bit(Pic *pic);
void pic_expand_chain_16bit(Pic *pic, int x, int y, int c);
void pic_expand_8bit(Pic *pic);
void pic_expand_4bit(Pic *pic);
int pic_read_len_indexed(Pic *pic);
void pic_expand_chain_8bit(Pic *pic, int x, int y, int c);
void pic_expand_chain_4bit(Pic *pic, int x, int y, int c);
int pic_read_len(void);
int pic_read_color(Pic *pic);
void pic_init_color_cache(void);
int pic_new_color(Pic *pic, int c);
int pic_get_color(Pic *pic, int idx);
int pic_pget(int x, int y);
void pic_pset(Pic *pic, int x, int y, int c);
void pic_reset(int x, int y);
void pic_nop(void);
void pic_pset8(int x, int y, int c);
int pic_pget4(int x, int y);
void pic_pset4(int x, int y, int c);
int pic_parse_hex(unsigned char *s);
void pic_clear_transparent(Pic *pic);
void pic_set_chain_flag(unsigned char *bits, int i);
void pic_clear_chain_flag(unsigned char *bits, int i);
int pic_test_chain_flag(unsigned char *bits, int i);

extern WaveReq g_pic_ascii_req;
extern WaveReq g_pic_sprite_req;

#endif  // SYS_PIC_H
