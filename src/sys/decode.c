/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/decode.h"
#include "sys/main.h"
#include "sys/sys.h"

// clang-format off

// <<<<< bss >>>>>
unsigned int   g_decode_rom_addr;
unsigned int   g_decode_pos;
int            g_decode_rom_left;
int            g_decode_left;
int            g_decode_buf_left;
unsigned short g_decode_plane;
unsigned short g_decode_planes;

// clang-format on

unsigned char *decode_ram(unsigned char *src, unsigned char *dst)
{
    unsigned char *end = src + *(int *)src;
    unsigned char c;
    unsigned short n;
    unsigned short dist;
    unsigned char *from;
    unsigned char fill;

    src += 4;

    while (src < end) {
        c = *src++;
        if (c < 0x80) {
            dist = ((c << 8) + *src++) & 0x3FF;
            n = (c >> 2) + 2;
            from = dst - dist;

            while (n--) {
                *dst++ = *from++;
            }
        } else if (c < 0xA0) {
            n = c & 0x1F;
            while (n--) {
                *dst++ = *src++;
            }
        } else {
            if (c < 0xE0) {
                n = (c & 0x1F) + 2;
                fill = *src++;
            } else if (c < 0xFF) {
                fill = 0;
                n = (c & 0x1F) + 2;
            } else {
                fill = 0;
                n = *src++ + 2;
            }

            while (n--) {
                *dst++ = fill;
            }
        }
    }

    return dst;
}

unsigned char *decode(unsigned int rom, unsigned char *dst, int size)
{
    unsigned char *in;
    unsigned int header;
    unsigned int end;
    unsigned char c;
    unsigned short n;
    unsigned short dist;
    unsigned char fill;
    unsigned char *base;
    unsigned short passes;
    unsigned char *from;

    g_decode_rom_addr = g_decode_pos = rom;
    g_decode_rom_left = g_decode_left = size;
    g_decode_left--;
    in = g_sys->decode_buf;
    decode_fill_buf();

    while (g_decode_left > 0) {
        header = *in << 24;
        in = decode_next_byte(in);
        header += *in << 16;
        in = decode_next_byte(in);
        header += *in << 8;
        in = decode_next_byte(in);
        header += *in;
        in = decode_next_byte(in);
        end = g_decode_pos + header - 4;

        if (header & 0xF0000000) {
            while (g_decode_pos < end) {
                c = *in;
                in = decode_next_byte(in);

                if (c < 0x80) {
                    dist = ((c << 8) + *in) & 0x3FF;
                    in = decode_next_byte(in);
                    n = (c >> 2) + 2;
                    from = dst - dist;

                    while (n--) {
                        *dst++ = *from++;
                    }
                } else if (c < 0xA0) {
                    n = c & 0x1F;
                    while (n--) {
                        *dst++ = *in;
                        in = decode_next_byte(in);
                    }
                } else {
                    if (c < 0xE0) {
                        n = (c & 0x1F) + 2;
                        fill = *in;
                        in = decode_next_byte(in);
                    } else if (c < 0xFF) {
                        fill = 0;
                        n = (c & 0x1F) + 2;
                    } else {
                        fill = 0;
                        n = *in + 2;
                        in = decode_next_byte(in);
                    }

                    while (n--) {
                        *dst++ = fill;
                    }
                }
            }
        } else {
            g_decode_plane = 0;
            passes = (header & 0xF0000000) >> 28;
            g_decode_planes = passes + 1;
            for (base = dst; g_decode_plane < g_decode_planes; base++, g_decode_plane++) {
                if (g_decode_plane != 0) {
                    header = *in << 24;
                    in = decode_next_byte(in);
                    header += *in << 16;
                    in = decode_next_byte(in);
                    header += *in << 8;
                    in = decode_next_byte(in);
                    header += *in;
                    in = decode_next_byte(in);
                    end = g_decode_pos + header - 4;
                    dst = base;
                }

                header &= 0x0FFFFFFF;

                while (g_decode_pos < end) {
                    c = *in;
                    in = decode_next_byte(in);

                    if (c < 0x80) {
                        dist = ((c << 8) + *in) & 0x3FF;
                        n = (c >> 2) + 2;
                        in = decode_next_byte(in);
                        from = dst - dist * g_decode_planes;

                        while (n--) {
                            *dst = *from;
                            dst += g_decode_planes;
                            from += g_decode_planes;
                        }
                    } else if (c < 0xA0) {
                        n = c & 0x1F;
                        while (n--) {
                            *dst = *in;
                            dst += g_decode_planes;
                            in = decode_next_byte(in);
                        }
                    } else {
                        if (c < 0xE0) {
                            n = (c & 0x1F) + 2;
                            fill = *in;
                            in = decode_next_byte(in);
                        } else if (c < 0xFF) {
                            fill = 0;
                            n = (c & 0x1F) + 2;
                        } else {
                            fill = 0;
                            n = *in + 2;
                            in = decode_next_byte(in);
                        }

                        while (n--) {
                            *dst = fill;
                            dst += g_decode_planes;
                        }
                    }
                }
            }
        }

#if !defined(JAPAN_0) && !defined(JAPAN_1)
        while (end++ & 0xF) {
            in = decode_next_byte(in);
        }
#endif
    }

    return dst;
}

unsigned char *decode_next_byte(unsigned char *p)
{
    g_decode_pos++;
    g_decode_buf_left--;
    g_decode_left--;

    if (g_decode_buf_left != 0) {
        p++;
    } else {
        p = g_sys->decode_buf;
        decode_fill_buf();
    }

    return p;
}

void decode_fill_buf(void)
{
    g_decode_buf_left = 0x2000;
    g_decode_rom_left -= g_decode_buf_left;

    if (g_decode_rom_left < 0) {
        g_decode_buf_left += (g_decode_rom_left + 1) & ~1;
        g_decode_rom_left = 0;
    }

    if (g_decode_buf_left > 0) {
        main_read_rom(g_decode_rom_addr, g_sys->decode_buf, g_decode_buf_left);
    }

    g_decode_rom_addr += g_decode_buf_left;
}
