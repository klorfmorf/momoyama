/*
 * Author: Noriyuki Gonda (likely)
 */

#include "sys/pic.h"
#include "memory_map.h"
#include "segments.h"
#include "sys/amem.h"
#include "sys/bit_reader.h"
#include "sys/sys.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
FileReq g_pic_ascii_req = {
    FILE_ASCII | FILE_REQ_LAST,
    g_ascii_buf,
};

FileReq g_pic_sprite_req = {
    FILE_SPRITE | FILE_REQ_LAST,
    g_wave_uty_buf,
};

// <<<<< bss >>>>>
int             g_pic_bit_len;
int             g_pic_width;
int             g_pic_height;
int             g_pic_transparent;
unsigned char  *g_pic_buf_ptr;
unsigned char   g_pic_bit_buf;
ColorCacheEntry g_pic_color_cache[128];
int             g_pic_color_cache_top;
unsigned short *g_pic_img16;
unsigned char  *g_pic_img_indexed;
unsigned char  *g_pic_chain_flags;

// clang-format on

Pic *pic_open(unsigned char *data, Pic *pic)
{
    bit_reader_init(data);
    pic->data = data;
    g_pic_bit_len = 8;
    g_pic_buf_ptr = pic->data;
    g_pic_bit_buf = *g_pic_buf_ptr;
    pic_init_color_cache();
    pic_read_header(pic);

    return pic;
}

Pic *picDecode(unsigned char *src, void *buf, Pic *pic)
{
    int size;
    int i;

    pic_init_color_cache();

    switch (pic->bits) {
        case 15:
        case 16:
            pic->image = g_pic_img16 = buf;
            size = pic->width * pic->height;

            for (i = 0; i < size; i++) {
                g_pic_img16[i] = 0;
            }

            pic_expand_16bit(pic);

            if (pic->bits == 15 && pic->transparent != PIC_NO_COLOR) {
                pic_clear_transparent(pic);
            }
            break;

        case 8:
            pic_decode_8bit(src, buf, pic);
            break;

        case 4:
            pic_decode_4bit(src, buf, pic);
            break;

        default:
            PRINTF(("picDecode: unknown format\n"));
            break;
    }

    return pic;
}

void *pic_decode_8bit(unsigned char *src, void *buf, Pic *pic)
{
    int size;
    int i;
    int allocated;
    int c;

    allocated = FALSE;
    g_pic_img_indexed = buf;
    pic->image = buf;

    if (pic->type == PIC_TYPE_PAL) {
        pic->palette = (unsigned short *)(((int)pic->image + pic->width * pic->height + 7) & ~7);
        pic_read_pal(256, pic);
    }

    size = pic->width * pic->height;
    g_pic_chain_flags = amem_alloc(g_sys->memory_blocks, size / 8 + 1);

    if (g_pic_chain_flags == NULL) {
        if (g_sys->disable_graphics_tasks) {
            PRINTF(("PIC: warning: use frame buffer\n"));
            g_pic_chain_flags = (unsigned char *)
                g_frame_bufs[(g_sys->cur_frame_buf == 2) ? 0 : g_sys->cur_frame_buf + 1];
        } else {
            PRINTF(("PIC: fatal: no memory\n"));

            return NULL;
        }
    } else {
        allocated = TRUE;
    }

    for (i = 0; i < size; i++) {
        g_pic_img_indexed[i] = 0;
        pic_clear_chain_flag(g_pic_chain_flags, i);
    }

    pic_expand_8bit(pic);

    for (i = 0; i < size; i++) {
        if (pic_test_chain_flag(g_pic_chain_flags, i)) {
            c = g_pic_img_indexed[i];
        }

        g_pic_img_indexed[i] = c;
    }

    if (allocated) {
        amem_free(g_sys->memory_blocks, g_pic_chain_flags);
    }

    return buf;
}

void *pic_decode_4bit(unsigned char *src, void *buf, Pic *pic)
{
    int width;
    int size;
    int i;
    int x;
    int y;
    int c;
    int n;
    int allocated = FALSE;

    width = (pic->width + 1) & ~1;
    size = pic->height * width;
    pic->image = g_pic_img_indexed = buf;

    if (pic->type == PIC_TYPE_PAL) {
        pic->palette =
            (unsigned short *)(((unsigned int)pic->image + (size / 2 + (size & 1)) + 7) & ~7);
        pic_read_pal(16, pic);
    }

    g_pic_chain_flags = amem_alloc(g_sys->memory_blocks, size / 8 + 1);

    if (g_pic_chain_flags == NULL) {
        if (g_sys->disable_graphics_tasks) {
            PRINTF(("PIC: warning: use frame buffer\n"));
            g_pic_chain_flags = (unsigned char *)
                g_frame_bufs[(g_sys->cur_frame_buf == 2) ? 0 : g_sys->cur_frame_buf + 1];
        } else {
            PRINTF(("PIC: fatal: no memory\n"));

            return NULL;
        }
    } else {
        allocated = TRUE;
    }

    for (i = 0; i < size / 8 + 1; i++) {
        g_pic_chain_flags[i] = 0;
    }

    i = 0;
    pic_expand_4bit(pic);

    for (y = 0; y < pic->height; y++) {
        for (x = 0; x < width; x++) {
            if (pic_test_chain_flag(g_pic_chain_flags, i++)) {
                c = pic_pget4(x, y);
            }

            pic_pset4(x, y, c);
        }
    }

    if (allocated) {
        amem_free(g_sys->memory_blocks, g_pic_chain_flags);
    }
}

void pic_read_pal(int n, Pic *pic)
{
    int i;
    int r;
    int g;
    int b;

    for (i = 0; i < n; i++) {
        g = bit_reader_get(5);
        r = bit_reader_get(5);
        b = bit_reader_get(5);

        if (bit_reader_get(1)) {
            g = 1;
            b = 1;
            r = 1;
        }

        pic->palette[i] = (r << 11) | (g << 6) | (b << 1) | 1;

        if (pic->transparent != PIC_NO_COLOR && pic->transparent == (pic->palette[i] & 0xFFFE)) {
            pic->palette[i] &= 0xFFFE;
        }
    }
}

void pic_read_header(Pic *pic)
{
    unsigned char hex[4];
    int mode;
    int c;

    bit_reader_get(8);
    bit_reader_get(8);
    bit_reader_get(8);
    g_pic_transparent = PIC_NO_COLOR;
    c = (unsigned char)bit_reader_get(8);
    hex[0] = c;

    if (c != 0x1A) {
        hex[1] = bit_reader_get(8);
        hex[2] = bit_reader_get(8);
        hex[3] = bit_reader_get(8);
        g_pic_transparent = pic_parse_hex(hex);

        while (bit_reader_get(8) != 0x1A) {
        }
    }

    while (bit_reader_get(8) != 0) {
    }
    bit_reader_get(8);
    mode = bit_reader_get(4);
    bit_reader_get(4);
    pic->bits = bit_reader_get(16);
    g_pic_width = bit_reader_get(16);
    g_pic_height = bit_reader_get(16);

    if (g_pic_height > 512) {
        g_pic_height = 512;
    }

    pic->width = g_pic_width;
    pic->height = g_pic_height;
    pic->image = NULL;
    pic->palette = NULL;
    pic->transparent = g_pic_transparent;

    if (mode == 4) {
        pic->type = PIC_TYPE_NO_PAL;
        pic->size = ((g_pic_width + 1) & ~1) * g_pic_height * pic->bits / 8;
    } else if (pic->bits == 15 || pic->bits == 16) {
        pic->type = PIC_TYPE_DIRECT;
        pic->size = g_pic_width * g_pic_height * 2;
    } else {
        pic->type = PIC_TYPE_PAL;
        // clang-format off
        pic->size = ((g_pic_width * g_pic_height * pic->bits) / 8 + (g_pic_width * g_pic_height & 1) * 2 +
                     (pic->bits == 4) * 32 + (pic->bits == 8) * 512 + 7) & ~7;
        // clang-format on
    }
}

void pic_expand_16bit(Pic *pic)
{
    int x = -1;
    int y = 0;
    int c = 0;
    int l;
    int a;

    for (;;) {
        l = pic_read_len();

        while (--l) {
            if (++x == g_pic_width) {
                x = 0;

                if (++y == g_pic_height) {
                    return;
                }
            }

            if ((a = pic_pget(x, y)) != 0) {
                if (pic->bits == 16) {
                    c = a;
                } else {
                    c = a & 0xFFFE;
                }
            }

            pic_pset(pic, x, y, c);
        }

        if (++x == g_pic_width) {
            x = 0;

            if (++y == g_pic_height) {
                return;
            }
        }

        c = pic_read_color(pic);
        pic_pset(pic, x, y, c);

        if (bit_reader_get(1)) {
            pic_expand_chain_16bit(pic, x, y, c);
        }
    }
}

void pic_expand_chain_16bit(Pic *pic, int x, int y, int c)
{
    int in_range = TRUE;

    for (;;) {
        switch (bit_reader_get(2)) {
            case 0:
                if (bit_reader_get(1) == 0) {
                    return;
                }

                if (bit_reader_get(1) == 0) {
                    x -= 2;
                } else {
                    x += 2;
                }
                break;

            case 1:
                x--;
                break;

            case 2:
                break;

            case 3:
                x++;
                break;
        }

        if (x >= g_pic_width) {
            return;
        }

        if (++y >= g_pic_height) {
            in_range = FALSE;
        }

        if (in_range) {
            pic_pset(pic, x, y, c);
        }
    }
}

void pic_expand_8bit(Pic *pic)
{
    int i;
    int x;
    int y;

    pic_pset8(0, 0, 0);
    i = -1;

    while (i < pic->width * pic->height) {
        i += pic_read_len_indexed(pic);

        if (i < pic->width * pic->height) {
            x = i % pic->width;
            y = i / pic->width;
            pic_expand_chain_8bit(pic, x, y, bit_reader_get(pic->bits));
        }
    }
}

void pic_expand_4bit(Pic *pic)
{
    int i;
    int x;
    int y;

    pic_pset4(0, 0, 0);
    i = -1;

    while (i < pic->width * pic->height) {
        i += pic_read_len_indexed(pic);

        if (i < pic->width * pic->height) {
            x = i % pic->width;
            y = i / pic->width;
            pic_expand_chain_4bit(pic, x, y, bit_reader_get(pic->bits));
        }
    }
}

int pic_read_len_indexed(Pic *pic)
{
    int base;
    int n;

    // clang-format off
    base = 2; n = 1; while (bit_reader_get(1) == 1) {
        // clang-format on
        base *= 2;
        n++;
    }

    return bit_reader_get(n) + base - 1;
}

void pic_expand_chain_8bit(Pic *pic, int x, int y, int c)
{
    unsigned char done;

    pic_pset8(x, y, c);

    if (bit_reader_get(1) == 1) {
        done = FALSE;

        do {
            switch (bit_reader_get(2)) {
                case 1:
                    x--;
                    y++;
                    pic_pset8(x, y, c);
                    break;

                case 2:
                    y++;
                    pic_pset8(x, y, c);
                    break;

                case 3:
                    x++;
                    y++;
                    pic_pset8(x, y, c);
                    break;

                case 0:
                    if (bit_reader_get(1) == 0) {
                        done = TRUE;
                    } else if (bit_reader_get(1) == 0) {
                        x -= 2;
                        y++;
                        pic_pset8(x, y, c);
                    } else {
                        x += 2;
                        y++;
                        pic_pset8(x, y, c);
                    }
                    break;
            }
        } while (!done);
    }
}

void pic_expand_chain_4bit(Pic *pic, int x, int y, int c)
{
    unsigned char done;

    pic_pset4(x, y, c);

    if (bit_reader_get(1) == 1) {
        done = FALSE;

        do {
            switch (bit_reader_get(2)) {
                case 1:
                    x--;
                    y++;
                    pic_pset4(x, y, c);
                    break;

                case 2:
                    y++;
                    pic_pset4(x, y, c);
                    break;

                case 3:
                    x++;
                    y++;
                    pic_pset4(x, y, c);
                    break;

                case 0:
                    if (bit_reader_get(1) == 0) {
                        done = TRUE;
                    } else if (bit_reader_get(1) == 0) {
                        x -= 2;
                        y++;
                        pic_pset4(x, y, c);
                    } else {
                        x += 2;
                        y++;
                        pic_pset4(x, y, c);
                    }
                    break;
            }
        } while (!done);
    }
}

int pic_read_len(void)
{
    int a = 1;

    while (bit_reader_get(1)) {
        a++;
    }

    return bit_reader_get(a) + (1 << a) - 1;
}

int pic_read_color(Pic *pic)
{
    unsigned int bits = pic->bits;

    if (bits == 15 || bits == 16) {
        if (bit_reader_get(1) == 0) {
            return pic_new_color(pic, bit_reader_get(pic->bits));
        }

        return pic_get_color(pic, bit_reader_get(7));
    }

    return bit_reader_get(bits);
}

void pic_init_color_cache(void)
{
    int i;

    for (i = 0; i < 128; i++) {
        g_pic_color_cache[i].color = 0;
        g_pic_color_cache[i].prev = i + 1;
        g_pic_color_cache[i].next = i - 1;
    }

    g_pic_color_cache[127].prev = 0;
    g_pic_color_cache[0].next = 127;
    g_pic_color_cache_top = 0;
}

int pic_new_color(Pic *pic, int c)
{
    if (pic->bits == 15) {
        c = ((c >> 5) & 0x3FF) + ((c & 0x1F) << 10);
        g_pic_color_cache_top = g_pic_color_cache[g_pic_color_cache_top].prev;
        g_pic_color_cache[g_pic_color_cache_top].color = c;

        return c << 1;
    }

    c = ((c & 0xFFC0) >> 5) | ((c & 0x3E) << 10) | (c & 1);
    g_pic_color_cache_top = g_pic_color_cache[g_pic_color_cache_top].prev;
    g_pic_color_cache[g_pic_color_cache_top].color = c;

    return c;
}

int pic_get_color(Pic *pic, int idx)
{
    int c;

    if (g_pic_color_cache_top != idx) {
        g_pic_color_cache[g_pic_color_cache[idx].prev].next = g_pic_color_cache[idx].next;
        g_pic_color_cache[g_pic_color_cache[idx].next].prev = g_pic_color_cache[idx].prev;
        g_pic_color_cache[g_pic_color_cache[g_pic_color_cache_top].prev].next = idx;
        g_pic_color_cache[idx].prev = g_pic_color_cache[g_pic_color_cache_top].prev;
        g_pic_color_cache[g_pic_color_cache_top].prev = idx;
        g_pic_color_cache[idx].next = g_pic_color_cache_top;
        g_pic_color_cache_top = idx;
    }

    if (pic->bits == 16) {
        c = g_pic_color_cache[idx].color;
    } else {
        c = g_pic_color_cache[idx].color * 2;
    }

    return c;
}

int pic_pget(int x, int y)
{
    unsigned short c = g_pic_img16[g_pic_width * y + x];

    return (((c & 0x3E) >> 1) << 11) | (((c & 0x7C0) >> 6) << 6) | (((c & 0xF800) >> 11) << 1)
         | (c & 1);
}

void pic_pset(Pic *pic, int x, int y, int c)
{
    int a;

    if (x >= 0 && x < g_pic_width && y >= 0 && y <= g_pic_height) {
        a = (pic->bits == 16) ? (c & 1) : 1;
        g_pic_img16[g_pic_width * y + x] =
            (((c & 0x3E) >> 1) << 11) | (((c & 0x7C0) >> 6) << 6) | (((c & 0xF800) >> 11) << 1) | a;
    } else {
        PRINTF(("PIC: decode overrun(pset). x=%d, y=%d\n", x, y));
    }
}

void pic_reset(int x, int y)
{
    if (x >= 0 && x < g_pic_width && y >= 0 && y <= g_pic_height) {
        g_pic_img16[g_pic_width * y + x] = 0;
    } else {
        PRINTF(("PIC: decode overrun(reset). x=%d, y=%d\n", x, y));
    }
}

void pic_nop(void) {}

void pic_pset8(int x, int y, int c)
{
    if (x < 0 || x >= g_pic_width || y < 0 || y > g_pic_height) {
        PRINTF(("PIC: decode overrun(pset8). x=%d, y=%d\n", x, y));
    }

    g_pic_img_indexed[g_pic_width * y + x] = c;
    pic_set_chain_flag(g_pic_chain_flags, g_pic_width * y + x);
}

int pic_pget4(int x, int y)
{
    int width = g_pic_width;
    int i;

    width = (width + 1) & ~1;
    i = width * y + x;

    if (i & 1) {
        return g_pic_img_indexed[i / 2] & 0xF;
    }

    return (g_pic_img_indexed[i / 2] & 0xF0) >> 4;
}

void pic_pset4(int x, int y, int c)
{
    int width = (g_pic_width + 1) & ~1;
    int i;
    char color;

    if (x >= 0 && x < g_pic_width && y >= 0 && y <= g_pic_height) {
        i = width * y + x;
        color = c;

        if (i & 1) {
            g_pic_img_indexed[i / 2] |= color;
        } else {
            g_pic_img_indexed[i / 2] |= color << 4;
        }

        pic_set_chain_flag(g_pic_chain_flags, i);
    } else {
        PRINTF(("PIC: decode overrun(pset4). x=%d, y=%d\n", x, y));
    }
}

int pic_parse_hex(unsigned char *s)
{
    int value = 0;
    int i;
    int j;
    int shift;
    char *digits = "0123456789abcdef";

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            if (*s == digits[j]) {
                shift = -i * 4 + 12;
                goto found;
            }
        }

        return PIC_NO_COLOR;

    found:
        s++;
        value += j << shift;
    }

    return value;
}

void pic_clear_transparent(Pic *pic)
{
    int x;
    int y;

    for (y = 0; y < pic->height; y++) {
        for (x = 0; x < pic->width; x++) {
            if (pic->transparent == (pic_pget(x, y) & 0xFFFE)) {
                pic_reset(x, y);
            }
        }
    }
}

void pic_set_chain_flag(unsigned char *bits, int i)
{
    bits[i >> 3] |= 1 << (i & 7);
}

void pic_clear_chain_flag(unsigned char *bits, int i)
{
    bits[i >> 3] &= ~(1 << (i & 7));
}

int pic_test_chain_flag(unsigned char *bits, int i)
{
    int set;

    if (bits[i >> 3] & (1 << (i & 7))) {
        set = TRUE;
    } else {
        set = FALSE;
    }

    return set;
}
