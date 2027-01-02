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
Gfx g_pakfiler_init_dl[] = {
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

Gfx g_pakfiler_copy_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_COPY),
    gsDPSetRenderMode(G_RM_NOOP, G_RM_NOOP2),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};

Gfx g_pakfiler_xlu_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetCombineMode(G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM),
    gsSPEndDisplayList(),
};

// <<<<< bss >>>>>
OSContStatus   g_pakfiler_cont_status[4];
OSPfsState     g_pakfiler_notes[16];
OSPfs          g_pakfiler_pfs[4];
signed char    g_pakfiler_cur_channel;
signed char    g_pakfiler_cursor;
unsigned short g_pakfiler_stick_held;
unsigned short g_pakfiler_stick_pressed;
signed char    g_pakfiler_repeat_timer;
unsigned short g_pakfiler_cur_keys;
unsigned short g_pakfiler_repeat_keys;
unsigned char  g_pakfiler_frame;
unsigned char  g_pakfiler_fade;
short          g_pakfiler_fade_alpha;
unsigned char  g_pakfiler_reload;
unsigned char  g_pakfiler_no_pak;
unsigned char  g_pakfiler_dialog;
unsigned char  g_pakfiler_damaged_shown;
unsigned char  g_pakfiler_answer;
s32            g_pakfiler_free_bytes;
s32            g_pakfiler_max_file_count;
s32            g_pakfiler_used_file_count;
unsigned char  g_pakfiler_pak_unusable[4];
s32            g_pakfiler_note_errors[16];
// clang-format on

void pakfiler_query(OSContStatus *status)
{
    osContStartQuery(&g_joypad_si_queue);
    osRecvMesg(&g_joypad_si_queue, NULL, OS_MESG_BLOCK);
    osContGetQuery(status);
}

void pakfiler_init_paks(void)
{
    unsigned char channel;

    for (channel = 0; channel < MAXCONTROLLERS; channel++) {
        if (g_joypad_status[channel].status & CONT_CARD_ON) {
            osPfsInitPak(&g_joypad_si_queue, &g_joypad_pfs[channel], channel);
            g_joypad_pak_state[channel] = 0;
        } else {
            g_joypad_pak_state[channel] = 1;
        }
    }
}

int pakfiler_allocate_file(unsigned char channel, OSPfsState *note, int length, s32 *file_no)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsAllocateFile(&g_joypad_pfs[channel], note->company_code, note->game_code,
                                 (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                                 length, file_no);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_delete_file(unsigned char channel, OSPfsState *note)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsDeleteFile(&g_joypad_pfs[channel], note->company_code, note->game_code,
                               (unsigned char *)note->game_name, (unsigned char *)note->ext_name);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_find_file(unsigned char channel, OSPfsState *note, s32 *file_no)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsFindFile(&g_joypad_pfs[channel], note->company_code, note->game_code,
                             (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                             file_no);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_get_file_state(unsigned char channel, int file_no, OSPfsState *state)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsFileState(&g_joypad_pfs[channel], file_no, state);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_count_files(unsigned char channel, s32 *max_files, s32 *files_used)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsNumFiles(&g_joypad_pfs[channel], max_files, files_used);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_count_free_blocks(unsigned char channel, s32 *bytes_free)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsFreeBlocks(&g_joypad_pfs[channel], bytes_free);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_is_plugged(unsigned char *pattern)
{
    return osPfsIsPlug(&g_joypad_si_queue, pattern);
}

int pakfiler_read_file(unsigned char channel, int file_no, int offset, int size,
                       unsigned char *buffer)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsReadWriteFile(&g_joypad_pfs[channel], file_no, PFS_READ, offset, size, buffer);
    }

    return pakfiler_get_error(channel);
}

int pakfiler_write_file(unsigned char channel, int file_no, int offset, int size,
                        unsigned char *buffer)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsReadWriteFile(&g_joypad_pfs[channel], file_no, PFS_WRITE, offset, size, buffer);
    }

    return pakfiler_get_error(channel);
}

#if defined(JAPAN_0) || defined(JAPAN_1)
int pakfiler_resize_file(unsigned char channel, OSPfsState *note, int length)
{
    if (!g_joypad_pak_state[channel]) {
        return osPfsReSizeFile(&g_joypad_pfs[channel], note->company_code, note->game_code,
                               (unsigned char *)note->game_name, (unsigned char *)note->ext_name,
                               length);
    }

    return pakfiler_get_error(channel);
}
#endif

int pakfiler_get_error(unsigned char channel)
{
    pakfiler_query(g_pakfiler_cont_status);

    if (g_pakfiler_cont_status[channel].status & CONT_CARD_ON) {
        return PFS_ERR_NEW_PACK;
    }

    return PFS_ERR_NOPACK;
}

int pakfiler_init(void)
{
    unsigned char channel;

    g_pakfiler_stick_held = 0;
    g_pakfiler_stick_pressed = 0;
    g_pakfiler_cur_channel = 0;
    g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
    g_pakfiler_repeat_timer = 18;
    g_pakfiler_cur_keys = 0;
    g_pakfiler_repeat_keys = 0;
    g_pakfiler_frame = 0;
    g_pakfiler_fade = 1;
    g_pakfiler_fade_alpha = 255;
    g_pakfiler_reload = 1;
    g_pakfiler_no_pak = 0;
    g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
    g_pakfiler_damaged_shown = 0;
    pakfiler_read_keys();
    SdSet2(SD_ALL_OFF);
    wave_uty_load(FILE_PAKFILER_TEX);
    pakfiler_query(g_pakfiler_cont_status);

    for (channel = 0; channel < MAXCONTROLLERS; channel++) {
        if (g_pakfiler_cont_status[channel].status & CONT_CARD_ON) {
            g_pakfiler_pak_unusable[channel] = 0;
            osPfsInit(&g_joypad_si_queue, &g_pakfiler_pfs[channel], channel);
        } else {
            g_pakfiler_pak_unusable[channel] = 1;
        }
    }

    if (g_pakfiler_pak_unusable[0] && g_pakfiler_pak_unusable[1] && g_pakfiler_pak_unusable[2]
        && g_pakfiler_pak_unusable[3]) {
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

    g_pakfiler_frame++;

    if (g_sys->controller[0].btn_pressed == A_BUTTON && g_pakfiler_fade == 0) {
        switch (g_pakfiler_dialog) {
            case PAKFILER_DIALOG_NONE:
            case PAKFILER_DIALOG_NEW_PAK:
                if (g_pakfiler_cursor == PAKFILER_CURSOR_EXIT) {
                    g_pakfiler_fade = 2;
                } else {
                    g_pakfiler_dialog = PAKFILER_DIALOG_DELETE;
                    g_pakfiler_answer = 1;
                }
                break;

            case PAKFILER_DIALOG_DELETE:
                if (g_pakfiler_answer == 0) {
                    if (osPfsDeleteFile(
                            &g_pakfiler_pfs[g_pakfiler_cur_channel],
                            g_pakfiler_notes[g_pakfiler_cursor].company_code,
                            g_pakfiler_notes[g_pakfiler_cursor].game_code,
                            (unsigned char *)g_pakfiler_notes[g_pakfiler_cursor].game_name,
                            (unsigned char *)g_pakfiler_notes[g_pakfiler_cursor].ext_name)
                        != 0) {
                        g_pakfiler_dialog = PAKFILER_DIALOG_DELETE_FAILED;
                    }

                    g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
                    g_pakfiler_reload = 1;
                    g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
                } else {
                    g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
                }
                break;

            case PAKFILER_DIALOG_DELETE_FAILED:
            case PAKFILER_DIALOG_DAMAGED:
                g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
                break;
        }
    }

    if (g_pakfiler_fade == 0) {
        pakfiler_read_keys();

        switch (g_pakfiler_dialog) {
            case PAKFILER_DIALOG_NONE:
            case PAKFILER_DIALOG_NEW_PAK:
                if ((g_sys->controller[0].btn_pressed | g_pakfiler_stick_pressed) & L_JPAD) {
                    g_pakfiler_cur_channel--;
                    g_pakfiler_reload = 1;
                    g_pakfiler_no_pak = 0;
                    g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
                    g_pakfiler_damaged_shown = 0;
                }

                if ((g_sys->controller[0].btn_pressed | g_pakfiler_stick_pressed) & R_JPAD) {
                    g_pakfiler_cur_channel++;
                    g_pakfiler_reload = 1;
                    g_pakfiler_no_pak = 0;
                    g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
                    g_pakfiler_damaged_shown = 0;
                }
                break;

            case PAKFILER_DIALOG_DELETE:
                if ((g_sys->controller[0].btn_pressed | g_pakfiler_stick_pressed)
                    & (L_JPAD | R_JPAD)) {
                    g_pakfiler_answer ^= 1;
                }
                break;

            case PAKFILER_DIALOG_DELETE_FAILED:
            case PAKFILER_DIALOG_DAMAGED:
                break;
        }
    }

    if (g_pakfiler_cur_channel < 0) {
        g_pakfiler_cur_channel = 3;
    }
    if (g_pakfiler_cur_channel > 3) {
        g_pakfiler_cur_channel = 0;
    }

    pakfiler_query(g_pakfiler_cont_status);

    for (i = 0; i < MAXCONTROLLERS; i++) {
        if (g_pakfiler_cont_status[i].status & CONT_CARD_PULL) {
            g_pakfiler_pak_unusable[i] = 1;
        }
    }

    if (g_pakfiler_cont_status[g_pakfiler_cur_channel].status & CONT_CARD_ON) {
        g_pakfiler_no_pak = 0;
        result = osPfsNumFiles(&g_pakfiler_pfs[g_pakfiler_cur_channel], &g_pakfiler_max_file_count,
                               &g_pakfiler_used_file_count);
        if (result == PFS_ERR_CONTRFAIL || result == PFS_ERR_INCONSISTENT) {
            if (g_pakfiler_damaged_shown == 0) {
                g_pakfiler_reload = 1;
                g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
                g_pakfiler_dialog = PAKFILER_DIALOG_DAMAGED;
                g_pakfiler_no_pak = 1;
                g_pakfiler_damaged_shown = 1;
            }
        }

        if (result == PFS_ERR_NEW_PACK) {
            g_pakfiler_pak_unusable[g_pakfiler_cur_channel] = 1;
        }

        if (g_pakfiler_pak_unusable[g_pakfiler_cur_channel]) {
            g_pakfiler_reload = 1;
            g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
            g_pakfiler_dialog = PAKFILER_DIALOG_NEW_PAK;
            g_pakfiler_no_pak = 1;
        }
    } else {
        g_pakfiler_reload = 1;
        g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
        g_pakfiler_dialog = PAKFILER_DIALOG_NONE;
        g_pakfiler_no_pak = 1;
    }

    if (g_pakfiler_no_pak == 0) {
        if (g_pakfiler_reload) {
            for (i = 0; i < 16; i++) {
                g_pakfiler_note_errors[i] = osPfsFileState(&g_pakfiler_pfs[g_pakfiler_cur_channel],
                                                           i, &g_pakfiler_notes[i]);
            }

            g_pakfiler_reload = 0;
            osPfsFreeBlocks(&g_pakfiler_pfs[g_pakfiler_cur_channel], &g_pakfiler_free_bytes);

            if (g_pakfiler_cursor < PAKFILER_CURSOR_EXIT
                && g_pakfiler_note_errors[g_pakfiler_cursor] != 0) {
                g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
            }
        }

        if (g_pakfiler_fade == 0 && g_pakfiler_dialog == PAKFILER_DIALOG_NONE) {
            if (g_pakfiler_cur_keys & U_JPAD) {
                g_pakfiler_cursor--;
                if (g_pakfiler_cursor < 0) {
                    g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
                } else {
                    while (g_pakfiler_note_errors[g_pakfiler_cursor] != 0) {
                        g_pakfiler_cursor--;
                        if (g_pakfiler_cursor < 0) {
                            g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
                            break;
                        }
                    }
                }
            }

            if (g_pakfiler_cur_keys & D_JPAD) {
                g_pakfiler_cursor++;
                if (g_pakfiler_cursor > PAKFILER_CURSOR_EXIT) {
                    g_pakfiler_cursor = 0;
                }

                if (g_pakfiler_cursor != PAKFILER_CURSOR_EXIT) {
                    while (g_pakfiler_note_errors[g_pakfiler_cursor] != 0) {
                        g_pakfiler_cursor++;
                        if (g_pakfiler_cursor > 15) {
                            g_pakfiler_cursor = PAKFILER_CURSOR_EXIT;
                            break;
                        }
                    }
                }
            }
        }
    }

    gSPDisplayList((*gfx)++, g_pakfiler_init_dl);
    gSPDisplayList((*gfx)++, g_pakfiler_copy_dl);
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
        pal = (g_pakfiler_cursor == i) ? 8 : 0;
        pakfiler_draw_tile_16(gfx, data + 0x4600, (i * 16) & 0x7F, (i & 8) * 2, 31, i * 10 + 58, 46,
                              i * 10 + 67, pal);
    }

    pal = (g_pakfiler_cursor == i) ? 8 : 0;
    pakfiler_draw_tile_32(gfx, data + 0x4600, 32, 96, 31, i * 10 + 58, 62, i * 10 + 73, pal);

    if (g_pakfiler_no_pak == 0) {
        for (i = 0; i < 16; i++) {
            if (g_pakfiler_note_errors[i] == 0) {
                pal = (g_pakfiler_cursor == i) ? 8 : 0;
                y = i * 10 + 58;
                pakfiler_draw_text(gfx, data, g_pakfiler_notes[i].game_name, 16, 44, y, pal);

                if (g_pakfiler_notes[i].ext_name[0] || g_pakfiler_notes[i].ext_name[1]
                    || g_pakfiler_notes[i].ext_name[2] || g_pakfiler_notes[i].ext_name[3]) {
                    pakfiler_draw_text(gfx, data, (char *)&ext_mark, 1, 204, y, pal);
                }

                pakfiler_draw_text(gfx, data, g_pakfiler_notes[i].ext_name, 4, 214, y, pal);
                pakfiler_draw_number(gfx, data,
                                     (unsigned short)(g_pakfiler_notes[i].file_size + 255) >> 8,
                                     264, y, pal);
            }
        }

        pakfiler_draw_number(gfx, data, (unsigned short)g_pakfiler_free_bytes >> 8, 260, 218, 0);
    }

    pakfiler_draw_tile_16(gfx, data + 0x4600, 16, 48, 20, g_pakfiler_cursor * 10 + 60, 35,
                          g_pakfiler_cursor * 10 + 69, 1);

    if (!g_pakfiler_pak_unusable[g_pakfiler_cur_channel] || (g_pakfiler_frame & 4)) {
        i = g_pakfiler_cur_channel * 6 + 113;

        if (g_pakfiler_cur_channel >= 2) {
            i += 8;
        }

        pakfiler_draw_tile_16(gfx, data + 0x4600, 0, 48, i, 32, i + 15, 47, 1);
    }

    pakfiler_draw_tile_16(gfx, data + 0x4600, g_pakfiler_cur_channel * 16, 32, 180, 17, 195, 32, 1);
    pakfiler_draw_tile_16(gfx, data + 0x4600, g_pakfiler_cur_channel * 16 + 64, 112, 180, 33, 195,
                          48, 1);

    if (g_pakfiler_cont_status[g_pakfiler_cur_channel].errno & CONT_NO_RESPONSE_ERROR) {
        pakfiler_draw_tile_16(gfx, data + 0x4600, 112, 32, 202, 21, 217, 36, 1);
    } else if (!(g_pakfiler_cont_status[g_pakfiler_cur_channel].status & CONT_CARD_ON)
               || g_pakfiler_pak_unusable[g_pakfiler_cur_channel]) {
        pakfiler_draw_tile_16(gfx, data + 0x4600, 96, 32, 203, 15, 218, 30, 1);
    }

    if (g_pakfiler_dialog == PAKFILER_DIALOG_DELETE) {
        if (g_pakfiler_cursor < 5 || g_pakfiler_cursor >= 13) {
            y = 106;
        } else if (g_pakfiler_cursor >= 9) {
            y = 68;
        } else {
            y = 144;
        }

        gSPDisplayList((*gfx)++, g_pakfiler_xlu_dl);

        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 64, y, 255, y + 63, 1);
        gSPDisplayList((*gfx)++, g_pakfiler_copy_dl);

        pakfiler_draw_image(gfx, data + 0x8600, 0, 0, 136, y + 8, 183, y + 23, 6);
        pakfiler_draw_image(gfx, data + 0x6600, 0, 0, 64, y, 191, y + 63, 1);
        pakfiler_draw_image(gfx, data + 0x6600, 0, 64, 192, y, 255, y + 63, 1);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 32, 48, g_pakfiler_answer * 64 + 96, y + 40,
                              g_pakfiler_answer * 64 + 111, y + 55, 1);
    }

    if (g_pakfiler_dialog == PAKFILER_DIALOG_DELETE_FAILED) {
        gSPDisplayList((*gfx)++, g_pakfiler_xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 48, 112, 271, 151, 1);
        gSPDisplayList((*gfx)++, g_pakfiler_copy_dl);
        pakfiler_draw_image(gfx, data + 0x9800, 0, 0, 48, 112, 175, 151, 1);
        pakfiler_draw_image(gfx, data + 0x9800, 0, 64, 176, 112, 271, 151, 1);
    }

    if (g_pakfiler_dialog == PAKFILER_DIALOG_NEW_PAK) {
        pakfiler_draw_image(gfx, data + 0xB200, 0, 0, 56, 112, 183, 151, 1);
        pakfiler_draw_image(gfx, data + 0xB200, 0, 64, 184, 112, 263, 151, 1);
    }

    if (g_pakfiler_dialog == PAKFILER_DIALOG_DAMAGED) {
        gSPDisplayList((*gfx)++, g_pakfiler_xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, 224);
        pakfiler_draw_tile_16(gfx, data + 0x6600, 64, 64, 52, 112, 267, 151, 1);
        gSPDisplayList((*gfx)++, g_pakfiler_copy_dl);
        pakfiler_draw_image(gfx, data + 0xCC00, 0, 0, 52, 112, 179, 151, 1);
        pakfiler_draw_image(gfx, data + 0xCC00, 0, 64, 180, 112, 267, 151, 1);
    }

    if (g_pakfiler_fade == 1) {
        gSPDisplayList((*gfx)++, g_pakfiler_xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, g_pakfiler_fade_alpha);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 48, 112, 0, 0, 319, 239, 0);
        g_pakfiler_fade_alpha -= 8;

        if (g_pakfiler_fade_alpha <= 0) {
            g_pakfiler_fade = 0;
            g_pakfiler_fade_alpha = 0;
        }
    }

    if (g_pakfiler_fade == 2) {
        gSPDisplayList((*gfx)++, g_pakfiler_xlu_dl);
        gDPSetPrimColor(g_glistp++, 0, 0, 255, 255, 255, g_pakfiler_fade_alpha);
        pakfiler_draw_tile_16(gfx, data + 0x4600, 48, 112, 0, 0, 319, 239, 0);

        if (g_pakfiler_fade_alpha == 255) {
            return 1;
        }

        g_pakfiler_fade_alpha += 8;

        if (g_pakfiler_fade_alpha >= 255) {
            g_pakfiler_fade_alpha = 255;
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

    g_pakfiler_stick_pressed = (g_pakfiler_stick_held ^ keys) & keys;
    g_pakfiler_stick_held = keys;

    keys = g_sys->controller[0].btn_pressed;
    dpad = keys | g_pakfiler_stick_pressed;
    if ((dpad &= U_JPAD | D_JPAD | L_JPAD | R_JPAD)
        || (g_sys->controller[0].btn_pressed & (A_BUTTON | B_BUTTON))) {
        g_pakfiler_cur_keys = g_pakfiler_repeat_keys = dpad;
        g_pakfiler_repeat_timer = 18;
    } else {
        g_pakfiler_cur_keys = 0;
    }

    if (g_pakfiler_repeat_timer == 0) {
        g_pakfiler_cur_keys =
            (g_sys->controller[0].btn_held_down | g_pakfiler_stick_held) & g_pakfiler_repeat_keys;
        g_pakfiler_repeat_timer = 6;
    } else {
        g_pakfiler_repeat_timer--;
    }
}
