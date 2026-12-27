/*
 * Author: unknown
 */

#include "pakfiler/pakfiler.h"
#include "sys/joypad.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/wave_uty.h"
#include "files/enums.h"

// clang-format off

// <<<<< data >>>>>
static Gfx init_dl[] = {
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 319, 239),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

static Gfx copy_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};

static Gfx xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetCombineMode(G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
static OSContStatus   cont_status[4];
static OSPfsState     notes[16];
static OSPfs          pfs[4];
static signed char    cur_channel;
static signed char    cursor;
static unsigned short stick_held;
static unsigned short stick_pressed;
static signed char    repeat_timer;
static unsigned short cur_keys;
static unsigned short repeat_keys;
static unsigned char  frame;
static unsigned char  fade;
static short          fade_alpha;
static unsigned char  reload;
static unsigned char  no_pak;
static unsigned char  dialog;
static unsigned char  damaged_shown;
static unsigned char  answer;
static s32            free_bytes;
static s32            max_file_count;
static s32            used_file_count;
static unsigned char  pak_unusable[4];
static s32            note_errors[16];
// clang-format on

void pakfiler_query(OSContStatus *status)
{
    osContStartQuery(&g_si_queue);
    osRecvMesg(&g_si_queue, NULL, OS_MESG_BLOCK);
    osContGetQuery(status);
}

void pakfiler_init_paks(void)
{
    unsigned char channel;

    for (channel = 0; channel < MAXCONTROLLERS; channel++) {
        if (g_joypad_status[channel].status & CONT_CARD_ON) {
            osPfsInitPak(&g_si_queue, &g_pfs[channel], channel);
            g_pak_state[channel] = 0;
        } else {
            g_pak_state[channel] = 1;
        }
    }
}

int pakfiler_allocate_file(unsigned char channel, OSPfsState *note, int length, s32 *file_no)
{
    if (!g_pak_state[channel]) {
        return osPfsAllocateFile(&g_pfs[channel], note->company_code, note->game_code,
                                 (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                                 length, file_no);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_delete_file(unsigned char channel, OSPfsState *note)
{
    if (!g_pak_state[channel]) {
        return osPfsDeleteFile(&g_pfs[channel], note->company_code, note->game_code,
                               (unsigned char *)note->game_name, (unsigned char *)note->ext_name);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_find_file(unsigned char channel, OSPfsState *note, s32 *file_no)
{
    if (!g_pak_state[channel]) {
        return osPfsFindFile(&g_pfs[channel], note->company_code, note->game_code,
                             (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                             file_no);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_get_file_state(unsigned char channel, int file_no, OSPfsState *state)
{
    if (!g_pak_state[channel]) {
        return osPfsFileState(&g_pfs[channel], file_no, state);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_count_files(unsigned char channel, s32 *max_files, s32 *files_used)
{
    if (!g_pak_state[channel]) {
        return osPfsNumFiles(&g_pfs[channel], max_files, files_used);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_count_free_blocks(unsigned char channel, s32 *bytes_free)
{
    if (!g_pak_state[channel]) {
        return osPfsFreeBlocks(&g_pfs[channel], bytes_free);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_is_plugged(unsigned char *pattern)
{
    return osPfsIsPlug(&g_si_queue, pattern);
}

int pakfiler_read_file(unsigned char channel, int file_no, int offset, int size,
                       unsigned char *buffer)
{
    if (!g_pak_state[channel]) {
        return osPfsReadWriteFile(&g_pfs[channel], file_no, PFS_READ, offset, size, buffer);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_write_file(unsigned char channel, int file_no, int offset, int size,
                        unsigned char *buffer)
{
    if (!g_pak_state[channel]) {
        return osPfsReadWriteFile(&g_pfs[channel], file_no, PFS_WRITE, offset, size, buffer);
    }

    return pakfiler_get_error(channel);
}

#if defined(JAPAN_0) || defined(JAPAN_1)
int pakfiler_resize_file(unsigned char channel, OSPfsState *note, int length)
{
    if (!g_pak_state[channel]) {
        return osPfsReSizeFile(&g_pfs[channel], note->company_code, note->game_code,
                               (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                               length);
    }

    return pakfiler_get_error(channel);
}
#endif

int pakfiler_get_error(unsigned char channel)
{
    pakfiler_query(cont_status);

    if (cont_status[channel].status & CONT_CARD_ON) {
        return PFS_ERR_NEW_PACK;
    }

    return PFS_ERR_NOPACK;
}

int pakfiler_init(void)
{
    unsigned char channel;

    stick_held = 0;
    stick_pressed = 0;
    cur_channel = 0;
    cursor = PAKFILER_CURSOR_EXIT;
    repeat_timer = 18;
    cur_keys = 0;
    repeat_keys = 0;
    frame = 0;
    fade = 1;
    fade_alpha = 255;
    reload = 1;
    no_pak = 0;
    dialog = PAKFILER_DIALOG_NONE;
    damaged_shown = 0;
    pakfiler_read_keys();
    SdSet2(SD_ALL_OFF);
    wave_uty_load(FILE_PAKFILER_TEX);
    pakfiler_query(cont_status);

    for (channel = 0; channel < MAXCONTROLLERS; channel++) {
        if (cont_status[channel].status & CONT_CARD_ON) {
            pak_unusable[channel] = 0;
            osPfsInit(&g_si_queue, &pfs[channel], channel);
        } else {
            pak_unusable[channel] = 1;
        }
    }

    if (pak_unusable[0] && pak_unusable[1] && pak_unusable[2] && pak_unusable[3]) {
        return 1;
    }

    return 0;
}

int pakfiler_main(Gfx **gfx, unsigned char *data)
{
    unsigned char ext_mark = 0x3C;
    unsigned char i;
    int pal;
    int y;
    int result;

    frame++;

    if (g_sys->controller[0].btn_pressed == A_BUTTON && fade == 0) {
        switch (dialog) {
            case PAKFILER_DIALOG_NONE:
            case PAKFILER_DIALOG_NEW_PAK:
                if (cursor == PAKFILER_CURSOR_EXIT) {
                    fade = 2;
                } else {
                    dialog = PAKFILER_DIALOG_DELETE;
                    answer = 1;
                }
                break;

            case PAKFILER_DIALOG_DELETE:
                if (answer == 0) {
                    if (osPfsDeleteFile(&pfs[cur_channel], notes[cursor].company_code,
                                        notes[cursor].game_code,
                                        (unsigned char *)notes[cursor].game_name,
                                        (unsigned char *)notes[cursor].ext_name)
                        != 0) {
                        dialog = PAKFILER_DIALOG_DELETE_FAILED;
                    }

                    cursor = PAKFILER_CURSOR_EXIT;
                    reload = 1;
                    dialog = PAKFILER_DIALOG_NONE;
                } else {
                    dialog = PAKFILER_DIALOG_NONE;
                }
                break;

            case PAKFILER_DIALOG_DELETE_FAILED:
            case PAKFILER_DIALOG_DAMAGED:
                dialog = PAKFILER_DIALOG_NONE;
                break;
        }
    }

    if (fade == 0) {
        pakfiler_read_keys();

        switch (dialog) {
            case PAKFILER_DIALOG_NONE:
            case PAKFILER_DIALOG_NEW_PAK:
                if ((g_sys->controller[0].btn_pressed | stick_pressed) & L_JPAD) {
                    cur_channel--;
                    reload = 1;
                    no_pak = 0;
                    dialog = PAKFILER_DIALOG_NONE;
                    damaged_shown = 0;
                }

                if ((g_sys->controller[0].btn_pressed | stick_pressed) & R_JPAD) {
                    cur_channel++;
                    reload = 1;
                    no_pak = 0;
                    dialog = PAKFILER_DIALOG_NONE;
                    damaged_shown = 0;
                }
                break;

            case PAKFILER_DIALOG_DELETE:
                if ((g_sys->controller[0].btn_pressed | stick_pressed) & (L_JPAD | R_JPAD)) {
                    answer ^= 1;
                }
                break;

            case PAKFILER_DIALOG_DELETE_FAILED:
            case PAKFILER_DIALOG_DAMAGED:
                break;
        }
    }

    if (cur_channel < 0) {
        cur_channel = 3;
    }
    if (cur_channel > 3) {
        cur_channel = 0;
    }

    pakfiler_query(cont_status);

    for (i = 0; i < MAXCONTROLLERS; i++) {
        if (cont_status[i].status & CONT_CARD_PULL) {
            pak_unusable[i] = 1;
        }
    }

    if (cont_status[cur_channel].status & CONT_CARD_ON) {
        no_pak = 0;
        result = osPfsNumFiles(&pfs[cur_channel], &max_file_count, &used_file_count);
        if (result == PFS_ERR_CONTRFAIL || result == PFS_ERR_INCONSISTENT) {
            if (damaged_shown == 0) {
                reload = 1;
                cursor = PAKFILER_CURSOR_EXIT;
                dialog = PAKFILER_DIALOG_DAMAGED;
                no_pak = 1;
                damaged_shown = 1;
            }
        }

        if (result == PFS_ERR_NEW_PACK) {
            pak_unusable[cur_channel] = 1;
        }

        if (pak_unusable[cur_channel]) {
            reload = 1;
            cursor = PAKFILER_CURSOR_EXIT;
            dialog = PAKFILER_DIALOG_NEW_PAK;
            no_pak = 1;
        }
    } else {
        reload = 1;
        cursor = PAKFILER_CURSOR_EXIT;
        dialog = PAKFILER_DIALOG_NONE;
        no_pak = 1;
    }

    if (no_pak == 0) {
        if (reload) {
            for (i = 0; i < 16; i++) {
                note_errors[i] = osPfsFileState(&pfs[cur_channel], i, &notes[i]);
            }

            reload = 0;
            osPfsFreeBlocks(&pfs[cur_channel], &free_bytes);

            if (cursor < PAKFILER_CURSOR_EXIT && note_errors[cursor] != 0) {
                cursor = PAKFILER_CURSOR_EXIT;
            }
        }

        if (fade == 0 && dialog == PAKFILER_DIALOG_NONE) {
            if (cur_keys & U_JPAD) {
                cursor--;
                if (cursor < 0) {
                    cursor = PAKFILER_CURSOR_EXIT;
                } else {
                    while (note_errors[cursor] != 0) {
                        cursor--;
                        if (cursor < 0) {
                            cursor = PAKFILER_CURSOR_EXIT;
                            break;
                        }
                    }
                }
            }

            if (cur_keys & D_JPAD) {
                cursor++;
                if (cursor > PAKFILER_CURSOR_EXIT) {
                    cursor = 0;
                }

                if (cursor != PAKFILER_CURSOR_EXIT) {
                    while (note_errors[cursor] != 0) {
                        cursor++;
                        if (cursor > 15) {
                            cursor = PAKFILER_CURSOR_EXIT;
                            break;
                        }
                    }
                }
            }
        }
    }

    gSPDisplayList((*gfx)++, init_dl);
    gSPDisplayList((*gfx)++, copy_dl);
    gDPLoadTLUT_pal256((*gfx)++, data);

    pakfiler_draw_tile_32(gfx, data + 0x6600, 96, 96, 0, 0, 319, 239, 5);
    pakfiler_draw_tile_32(gfx, data + 0x4600, 0, 96, 22, 14, 53, 45, 7);
    pakfiler_draw_image(gfx, data + 0x8600, 64, 0, 102, 21, 157, 44, 2);
    pakfiler_draw_image(gfx, data + 0x8600, 0, 32, 167, 12, 238, 51, 4);
    pakfiler_draw_tile_32(gfx, data + 0x4600, 32, 64, 198, 16, 229, 47, 1);
    pakfiler_draw_image(gfx, data + 0x4600, 64, 64, 60, 45, 123, 60, 0);
    pakfiler_draw_image(gfx, data + 0x4600, 64, 96, 252, 45, 315, 60, 0);
    pakfiler_draw_tile_32(gfx, data + 0x4600, 0, 64, 226, 218, 257, 233, 0);

    for (i = 0; i < 16; i++) {
        pal = (cursor == i) ? 8 : 0;
        pakfiler_draw_tile_16(gfx, data + 0x4600, (i * 16) & 0x7F, (i & 8) * 2, 31, i * 10 + 58, 46,
                              i * 10 + 67, pal);
    }

    pal = (cursor == i) ? 8 : 0;
    pakfiler_draw_tile_32(gfx, data + 0x4600, 32, 96, 31, i * 10 + 58, 62, i * 10 + 73, pal);

    if (no_pak == 0) {
        for (i = 0; i < 16; i++) {
            if (note_errors[i] == 0) {
                pal = (cursor == i) ? 8 : 0;
                y = i * 10 + 58;
                pakfiler_draw_text(gfx, data, notes[i].game_name, 16, 44, y, pal);

                if (notes[i].ext_name[0] || notes[i].ext_name[1] || notes[i].ext_name[2]
                    || notes[i].ext_name[3]) {
                    pakfiler_draw_text(gfx, data, (char *)&ext_mark, 1, 204, y, pal);
                }

                pakfiler_draw_text(gfx, data, notes[i].ext_name, 4, 214, y, pal);
                pakfiler_draw_number(gfx, data, (unsigned short)(notes[i].file_size + 255) >> 8,
                                     264, y, pal);
            }
        }

        pakfiler_draw_number(gfx, data, (unsigned short)free_bytes >> 8, 260, 218, 0);
    }

    pakfiler_draw_tile_16(gfx, data + 0x4600, 16, 48, 20, cursor * 10 + 60, 35, cursor * 10 + 69,
                          1);

    if (!pak_unusable[cur_channel] || (frame & 4)) {
        i = cur_channel * 6 + 113;

        if (cur_channel >= 2) {
            i += 8;
        }

        pakfiler_draw_tile_16(gfx, data + 0x4600, 0, 48, i, 32, i + 15, 47, 1);
    }

    pakfiler_draw_tile_16(gfx, data + 0x4600, cur_channel * 16, 32, 180, 17, 195, 32, 1);
    pakfiler_draw_tile_16(gfx, data + 0x4600, cur_channel * 16 + 64, 112, 180, 33, 195, 48, 1);

    if (cont_status[cur_channel].errno & CONT_NO_RESPONSE_ERROR) {
        pakfiler_draw_tile_16(gfx, data + 0x4600, 112, 32, 202, 21, 217, 36, 1);
    } else if (!(cont_status[cur_channel].status & CONT_CARD_ON) || pak_unusable[cur_channel]) {
        pakfiler_draw_tile_16(gfx, data + 0x4600, 96, 32, 203, 15, 218, 30, 1);
    }

    if (dialog == PAKFILER_DIALOG_DELETE) {
        if (cursor < 5 || cursor >= 13) {
            y = 106;
        } else if (cursor >= 9) {
            y = 68;
        } else {
            y = 144;
        }

        gSPDisplayList((*gfx)++, xlu_dl);

        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 64, y, 255, y + 63, 1);
        gSPDisplayList((*gfx)++, copy_dl);

        pakfiler_draw_image(gfx, data + 0x8600, 0, 0, 136, y + 8, 183, y + 23, 6);
        pakfiler_draw_image(gfx, data + 0x6600, 0, 0, 64, y, 191, y + 63, 1);
        pakfiler_draw_image(gfx, data + 0x6600, 0, 64, 192, y, 255, y + 63, 1);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 32, 48, answer * 64 + 96, y + 40,
                              answer * 64 + 111, y + 55, 1);
    }

    if (dialog == PAKFILER_DIALOG_DELETE_FAILED) {
        gSPDisplayList((*gfx)++, xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 48, 112, 271, 151, 1);
        gSPDisplayList((*gfx)++, copy_dl);
        pakfiler_draw_image(gfx, data + 0x9800, 0, 0, 48, 112, 175, 151, 1);
        pakfiler_draw_image(gfx, data + 0x9800, 0, 64, 176, 112, 271, 151, 1);
    }

    if (dialog == PAKFILER_DIALOG_NEW_PAK) {
        pakfiler_draw_image(gfx, data + 0xB200, 0, 0, 56, 112, 183, 151, 1);
        pakfiler_draw_image(gfx, data + 0xB200, 0, 64, 184, 112, 263, 151, 1);
    }

    if (dialog == PAKFILER_DIALOG_DAMAGED) {
        gSPDisplayList((*gfx)++, xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 52, 112, 267, 151, 1);
        gSPDisplayList((*gfx)++, copy_dl);
        pakfiler_draw_image(gfx, data + 0xCC00, 0, 0, 52, 112, 179, 151, 1);
        pakfiler_draw_image(gfx, data + 0xCC00, 0, 64, 180, 112, 267, 151, 1);
    }

    if (fade == 1) {
        gSPDisplayList((*gfx)++, xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, fade_alpha);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 48, 112, 0, 0, 319, 239, 0);
        fade_alpha -= 8;

        if (fade_alpha <= 0) {
            fade = 0;
            fade_alpha = 0;
        }
    }

    if (fade == 2) {
        gSPDisplayList((*gfx)++, xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, fade_alpha);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 48, 112, 0, 0, 319, 239, 0);

        if (fade_alpha == 255) {
            return 1;
        }

        fade_alpha += 8;

        if (fade_alpha >= 255) {
            fade_alpha = 255;
        }
    }

    return 0;
}

void pakfiler_draw_text(Gfx **gfx, unsigned char *font, char *text, unsigned char count, int x,
                        unsigned int y, int pal)
{
    unsigned char i;
    int pos = 0;
    unsigned int s;
    unsigned int t;

    for (i = 0; i < count; i++, text++, pos += 10) {
        if (*text >= 16) {
            s = ((*text - 16) & 7) * 16;
            t = (*text - 16) / 8 * 16;
            gDPLoadTextureTile_4b((*gfx)++, font + 0x200, G_IM_FMT_CI, 128, 0, s, t, s + 9, t + 9,
                                  pal, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4,
                                  G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle((*gfx)++, (x + pos) << 2, y << 2, (x + pos + 9) << 2,
                                    (y + 9) << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10);
        }
    }
}

void pakfiler_draw_number(Gfx **gfx, unsigned char *font, unsigned short value, int x,
                          unsigned int y, int pal)
{
    unsigned short digits[3];
    unsigned char i;
    unsigned int s;
    unsigned int t;

    digits[0] = value / 100;
    digits[1] = value / 10 % 10;
    digits[2] = value % 10;
    i = 0;

    if (digits[0] == 0) {
        i = 1;
    }
    if (digits[0] == 0 && digits[1] == 0) {
        i = 2;
    }

    for (; i < 3; i++) {
        s = (digits[i] & 7) * 16;
        t = digits[i] / 8 * 16;
        gDPLoadTextureTile_4b((*gfx)++, font + 0x200, G_IM_FMT_CI, 128, 0, s, t, s + 9, t + 9, pal,
                              G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 4, 4,
                              G_TX_NOLOD, G_TX_NOLOD);
        gSPScisTextureRectangle((*gfx)++, (i * 10 + x) << 2, y << 2, (i * 10 + x + 9) << 2,
                                (y + 9) << 2, G_TX_RENDERTILE, 0, 0, 4 << 10, 1 << 10);
    }
}

void pakfiler_draw_tile_16(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                           unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                           int pal)
{
    gDPLoadTextureTile_4b((*gfx)++, texels, G_IM_FMT_CI, 128, 0, s, t, s + 15, t + 15, pal,
                          G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 4, 4, G_TX_NOLOD,
                          G_TX_NOLOD);
    gSPScisTextureRectangle((*gfx)++, xl << 2, yl << 2, xh << 2, yh << 2, G_TX_RENDERTILE, 0, 0,
                            4 << 10, 1 << 10);
}

void pakfiler_draw_tile_32(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                           unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                           int pal)
{
    gDPLoadTextureTile_4b((*gfx)++, texels, G_IM_FMT_CI, 128, 0, s, t, s + 31, t + 31, pal,
                          G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD,
                          G_TX_NOLOD);
    gSPScisTextureRectangle((*gfx)++, xl << 2, yl << 2, xh << 2, yh << 2, G_TX_RENDERTILE, 0, 0,
                            4 << 10, 1 << 10);
}

void pakfiler_draw_image(Gfx **gfx, unsigned char *texels, unsigned int s, unsigned int t,
                         unsigned int xl, unsigned int yl, unsigned int xh, unsigned int yh,
                         int pal)
{
    unsigned int i;
    unsigned int j;
    unsigned int cols = (xh - xl + 1) / 32;
    unsigned int rows = (yh - yl + 1) / 32;
    unsigned int rem_x;
    unsigned int rem_y;

    if (cols != 0 && rows != 0) {
        for (i = 0; i < rows; i++) {
            for (j = 0; j < cols; j++) {
                pakfiler_draw_tile_32(gfx, texels, j * 32 + s, i * 32 + t, j * 32 + xl, i * 32 + yl,
                                      j * 32 + xl + 31, i * 32 + yl + 31, pal);
            }
        }
    }

    rem_x = (xh - xl + 1) % 32;
    if (rem_x != 0 && rows != 0) {
        for (i = 0; i < rows; i++) {
            pakfiler_draw_tile_32(gfx, texels, cols * 32 + s, i * 32 + t, cols * 32 + xl,
                                  i * 32 + yl, cols * 32 + xl + rem_x - 1, i * 32 + yl + 31, pal);
        }
    }

    rem_y = (yh - yl + 1) % 32;
    if (rem_y != 0 && cols != 0) {
        for (j = 0; j < cols; j++) {
            pakfiler_draw_tile_32(gfx, texels, j * 32 + s, rows * 32 + t, j * 32 + xl,
                                  rows * 32 + yl, j * 32 + xl + 31, rows * 32 + yl + rem_y - 1,
                                  pal);
        }
    }

    if (rem_x != 0 && rem_y != 0) {
        pakfiler_draw_tile_32(gfx, texels, cols * 32 + s, rows * 32 + t, cols * 32 + xl,
                              rows * 32 + yl, cols * 32 + xl + rem_x - 1,
                              rows * 32 + yl + rem_y - 1, pal);
    }
}

void pakfiler_read_keys(void)
{
    unsigned int dpad;
    unsigned short keys = 0;

    if (g_sys->controller[0].stick_raw_x < -40) {
        keys |= L_JPAD;
    }
    if (g_sys->controller[0].stick_raw_x > 40) {
        keys |= R_JPAD;
    }
    if (g_sys->controller[0].stick_raw_y > 40) {
        keys |= U_JPAD;
    }
    if (g_sys->controller[0].stick_raw_y < -40) {
        keys |= D_JPAD;
    }

    stick_pressed = (stick_held ^ keys) & keys;
    stick_held = keys;

    keys = g_sys->controller[0].btn_pressed;
    dpad = keys | stick_pressed;
    if ((dpad &= U_JPAD | D_JPAD | L_JPAD | R_JPAD)
        || (g_sys->controller[0].btn_pressed & (A_BUTTON | B_BUTTON))) {
        cur_keys = repeat_keys = dpad;
        repeat_timer = 18;
    } else {
        cur_keys = 0;
    }

    if (repeat_timer == 0) {
        cur_keys = (g_sys->controller[0].btn_held_down | stick_held) & repeat_keys;
        repeat_timer = 6;
    } else {
        repeat_timer--;
    }
}
