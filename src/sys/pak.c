/*
 * Author: unknown
 */

#include "sys/pak.h"
#include "sys/amem.h"
#include "sys/joypad.h"
#include "sys/scenario.h"
#include "sys/sys.h"
#include "sys/vpak.h"

// clang-format off

// <<<<< data >>>>>
#if defined(JAPAN_0) || defined(JAPAN_1)
unsigned int g_pak_game_name[4] = {
    0x7C4F8B79, 0x8053724F, 0x00000000, 0x00000000,
};
#else
unsigned int g_pak_game_name[4] = {
    0x26322C2D, 0x221C1A25, 0x0F272227, 0x231A0000,
};
#endif

// <<<<< bss >>>>>
unsigned char g_pak_ext_name[8];
OSPfs         g_pak_saved_pfs;
unsigned char g_pak_unused[8];
MemPak        g_pak_mem_pak;
MemPak       *g_pak_mem_pak_ptr;

// clang-format on

int pak_start(void)
{
    int error;

    g_pak_mem_pak_ptr = &g_pak_mem_pak;
    PRINTF(("pak_start: in \n"));

#ifdef JAPAN_0
    joypad_init();
#endif

    if (g_joypad_status[0].status & CONT_CARD_ON) {
        osPfsInitPak(&g_joypad_si_queue, &g_pak_mem_pak_ptr->pfs, 0);
        error = osPfsInitPak(&g_joypad_si_queue, &g_pak_mem_pak_ptr->pfs, 0);
        if (error == PFS_ERR_ID_FATAL && vpak_init(0) == 0) {
            error = PAK_ERR_VIB_PAK;
        }

        g_pak_mem_pak_ptr->no_pak = 0;
    } else {
        g_pak_mem_pak_ptr->no_pak = 1;
        error = PFS_ERR_NOPACK;
    }

    g_pak_saved_pfs = g_pak_mem_pak_ptr->pfs;
    pak_print_error(error);
    PRINTF(("pak_start: out \n"));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_recheck(void)
{
    unsigned char pattern;

    g_pak_mem_pak_ptr = &g_pak_mem_pak;
    g_pak_mem_pak_ptr->pfs = g_pak_saved_pfs;
    g_pak_mem_pak_ptr->error = osPfsIsPlug(&g_joypad_si_queue, &pattern);
    pak_print_error(g_pak_mem_pak_ptr->error);

    return g_pak_mem_pak_ptr->error;
}

int pak_nop(void)
{
    return 0;
}

int pak_allocate_file(void)
{
    int error = osPfsAllocateFile(&g_pak_mem_pak_ptr->pfs, PAK_COMPANY_CODE, PAK_GAME_CODE,
                                  (unsigned char *)g_pak_game_name, g_pak_ext_name, PAK_FILE_SIZE,
                                  &g_pak_mem_pak_ptr->file_idx);

    PRINTF(("ret = %d, allocated %d\n", error, g_pak_mem_pak_ptr->file_idx));

    if (error != 0) {
        pak_print_error(error);
    }

    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_find_file(void)
{
    int error = osPfsFindFile(&g_pak_mem_pak_ptr->pfs, PAK_COMPANY_CODE, PAK_GAME_CODE,
                              (unsigned char *)g_pak_game_name, g_pak_ext_name,
                              &g_pak_mem_pak_ptr->file_idx);

    pak_print_error(error);
    PRINTF(("File found. descriptor = %d\n", g_pak_mem_pak_ptr->file_idx));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_read_file_state(void)
{
    int error = osPfsFileState(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->file_idx,
                               &g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx]);

    pak_print_error(error);
    PRINTF(("file info. %d\n", g_pak_mem_pak_ptr->file_idx));
    PRINTF((" file size: %d\n", g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].file_size));
    PRINTF((" game code: %08x\n", g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].game_code));
    PRINTF((" company code: %04x\n",
            g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].company_code));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_read_slot(unsigned char *buffer, int slot)
{
    int error;

    g_pak_mem_pak_ptr->buffer = buffer;
    error = osPfsReadWriteFile(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->file_idx, PFS_READ,
                               slot * PAK_SLOT_SIZE + PAK_HEADER_SIZE, PAK_SLOT_SIZE,
                               g_pak_mem_pak_ptr->buffer);
    pak_print_error(error);
    PRINTF(("read file %d\n", slot));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_read_header(unsigned char *buf)
{
    int status;
    unsigned char data[PAK_HEADER_SIZE];

    PRINTF(("read shared\n"));
    status = osPfsReadWriteFile(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->file_idx, PFS_READ, 0,
                                PAK_HEADER_SIZE, data);
    if (status == 0) {
        if (pak_calc_crc(data + 4, sizeof(ContPakHeader)) != *(unsigned int *)data) {
            status = PAK_ERR_CRC;
        } else {
            status = 0;
            *(ContPakHeader *)buf = *(ContPakHeader *)(data + 4);
        }
    }

    pak_print_error(status);
    g_pak_mem_pak_ptr->error = status;
    return g_pak_mem_pak_ptr->error;
}

int pak_write_slot(unsigned char *buffer, int slot)
{
    int error;

    g_pak_mem_pak_ptr->buffer = buffer;
    error = osPfsReadWriteFile(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->file_idx, PFS_WRITE,
                               slot * PAK_SLOT_SIZE + PAK_HEADER_SIZE, PAK_SLOT_SIZE,
                               g_pak_mem_pak_ptr->buffer);
    pak_print_error(error);
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_write_header(ContPakHeader *header)
{
    int error;
    PakHeaderBlock block;
    unsigned int checksum;
    int status;
    ContPakHeader check;
    unsigned char *written;
    unsigned char *read;
    int i;

    block.header = *header;
    checksum = pak_calc_crc((unsigned char *)&block.header, sizeof(ContPakHeader));
    block.checksum = checksum;

#ifndef JAPAN_0
    osWritebackDCache(&block, 16);
#endif

    PRINTF(("write shared\n"));
    error = osPfsReadWriteFile(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->file_idx, PFS_WRITE, 0,
                               PAK_HEADER_SIZE, (unsigned char *)&block);
    if (error == 0) {
        status = pak_read_header((unsigned char *)&check);
        if (status == 0) {
            written = (unsigned char *)&block.header;
            read = (unsigned char *)&check;

            for (i = 0; i < (int)sizeof(ContPakHeader); i++) {
                if (*written++ != *read++) {
                    error = PFS_ERR_BAD_DATA;
                    break;
                }
            }
        }
    }

    pak_print_error(error);
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_count_free_blocks(void)
{
    int error;
    s32 bytes;

    error = osPfsFreeBlocks(&g_pak_mem_pak_ptr->pfs, &bytes);
    pak_print_error(error);
    g_pak_mem_pak_ptr->free_blocks = bytes / 256;
    PRINTF(("free blocks: %d\n", g_pak_mem_pak_ptr->free_blocks));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_count_files(void)
{
    int error = osPfsNumFiles(&g_pak_mem_pak_ptr->pfs, &g_pak_mem_pak_ptr->max_files,
                              &g_pak_mem_pak_ptr->used_files);

    pak_print_error(error);
    PRINTF(("num_files: max:%d, current:%d\n", g_pak_mem_pak_ptr->max_files,
            g_pak_mem_pak_ptr->used_files));
    g_pak_mem_pak_ptr->error = error;
    return g_pak_mem_pak_ptr->error;
}

int pak_is_plugged(void)
{
    unsigned char pattern;

    if (osPfsIsPlug(&g_joypad_si_queue, &pattern) == -1) {
        return -1;
    }

    return pattern & 1;
}

int pak_repair_id(void)
{
    osPfsRepairId(&g_pak_mem_pak_ptr->pfs);
    g_pak_mem_pak_ptr->error = osPfsInitPak(&g_joypad_si_queue, &g_pak_mem_pak_ptr->pfs, 0);
    return g_pak_mem_pak_ptr->error;
}

int pak_read_dir(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        g_pak_mem_pak_ptr->file_errors[i] =
            osPfsFileState(&g_pak_mem_pak_ptr->pfs, i, &g_pak_mem_pak_ptr->files[i]);
        if (g_pak_mem_pak_ptr->file_errors[i] == PFS_ERR_CONTRFAIL
            || g_pak_mem_pak_ptr->file_errors[i] == PFS_ERR_NEW_PACK
            || g_pak_mem_pak_ptr->file_errors[i] == PFS_ERR_INCONSISTENT) {
            g_pak_mem_pak_ptr->error = g_pak_mem_pak_ptr->file_errors[i];
            return g_pak_mem_pak_ptr->error;
        }
    }

    g_pak_mem_pak_ptr->error = 0;
    return g_pak_mem_pak_ptr->error;
}

int pak_delete_file(int index)
{
    int error =
        osPfsDeleteFile(&g_pak_mem_pak_ptr->pfs, g_pak_mem_pak_ptr->files[index].company_code,
                        g_pak_mem_pak_ptr->files[index].game_code,
                        (unsigned char *)g_pak_mem_pak_ptr->files[index].game_name,
                        (unsigned char *)g_pak_mem_pak_ptr->files[index].ext_name);

    pak_print_error(error);
    g_pak_mem_pak_ptr->error = error;
    return error;
}

unsigned int pak_calc_crc(unsigned char *data, int size)
{
    unsigned int crc = 0xFFFFFFFF;
    unsigned int i;
    int bit;

    for (i = 0; i < size; i++) {
        crc ^= data[i] << 24;

        for (bit = 0; bit < 8; bit++) {
            if (crc & 0x80000000) {
                crc = (crc << 1) ^ 0x04C11DB7;
            } else {
                crc <<= 1;
            }
        }
    }

    return ~crc;
}

void pak_print_error(int error)
{
    switch (error) {
        case 0:
            PRINTF(("No error\n"));
            break;
        case PFS_ERR_NOPACK:
            PRINTF(("No controller pak\n"));
            break;
        case PFS_ERR_NEW_PACK:
            PRINTF(("Controller pak changed to another one\n"));
            break;
        case PFS_ERR_INCONSISTENT:
            PRINTF(("File system inconsistent\n"));
            break;
        case PFS_ERR_CONTRFAIL:
            PRINTF(("Hardware CRC Error\n"));
            break;
        case PFS_ERR_INVALID:
            PRINTF(("Invalid parameter or file not found\n"));
            break;
        case PFS_ERR_BAD_DATA:
            PRINTF(("Bad data\n"));
            break;
        case PFS_DATA_FULL:
            PRINTF(("No free pages on ram pack\n"));
            break;
        case PFS_DIR_FULL:
            PRINTF(("No free directories on ram pack\n"));
            break;
        case PFS_ERR_EXIST:
            PRINTF(("File already exists\n"));
            break;
        case PFS_ERR_ID_FATAL:
            PRINTF(("Dead pak\n"));
            break;
        case PFS_ERR_DEVICE:
            PRINTF(("Wrong device type\n"));
            break;
        case PAK_ERR_NO_PAK:
            PRINTF(("No controller pak\n"));
            break;
        case PAK_ERR_NO_CONTROLLER:
            PRINTF(("No controller\n"));
            break;
        case PAK_ERR_CRC:
            PRINTF(("Software CRC check error\n"));
            break;
        case PAK_ERR_VIB_PAK:
            PRINTF(("Vibration pak\n"));
            break;
        default:
            PRINTF(("Unknown error %d\n", error));
            break;
    }
}

void sc_pak_read(void)
{
    int error;
    unsigned int crc;
    unsigned char *buffer = amem_alloc(
        g_sys->memory_blocks, g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].file_size);
    int offset;
    int i;

    if (buffer == NULL) {
        PRINTF(("malloc error\n"));
        return;
    }

    error = pak_read_slot(buffer, 0);

    for (offset = 0; offset < PAK_SLOT_SIZE; offset += 16) {
        PRINTF(("%04x: ", offset));

        for (i = 0; i < 16; i++) {
            PRINTF(("%02x ", buffer[offset + i]));
        }

        PRINTF(("\n"));
    }

    crc = pak_calc_crc(g_pak_mem_pak_ptr->buffer, 1280);
    PRINTF(("CRC = %08x\n", crc));

    amem_free(g_sys->memory_blocks, buffer);

    PRINTF(("sc_pak_read end\n"));
}

void pak_write_test_pattern(void)
{
    unsigned char *buf;
    int i;

    buf = amem_alloc(g_sys->memory_blocks,
                     g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].file_size);
    if (buf != 0) {
        // clang-format off
        for (i = 0; i < PAK_SLOT_SIZE; i++) { buf[i] = i & 0xFF; }
        // clang-format on
        pak_write_slot(buf, 0);
        amem_free(g_sys->memory_blocks, buf);
    } else {
        PRINTF(("malloc error\n"));
    }
}

void pak_write_test_pattern_2(void)
{
    unsigned char *buffer = amem_alloc(
        g_sys->memory_blocks, g_pak_mem_pak_ptr->files[g_pak_mem_pak_ptr->file_idx].file_size);
    int i;

    if (buffer != NULL) {
        // clang-format off
        for (i = 0; i < PAK_SLOT_SIZE; i++) { buffer[i] = i & 0xFF; }
        // clang-format on
        buffer[PAK_SLOT_SIZE - 1] = 0;
        pak_write_slot(buffer, 0);
        amem_free(g_sys->memory_blocks, buffer);
    } else {
        PRINTF(("malloc error\n"));
    }
}

void pak_print_dir(void)
{
    int i;
    int j;

    pak_read_dir();

    for (i = 0; i < 16; i++) {
        PRINTF(("read dir: %d\n", i));
        PRINTF(("return value: %d\n", g_pak_mem_pak_ptr->file_errors[i]));
        PRINTF(("file size: 0x%08x\n", g_pak_mem_pak_ptr->files[i].file_size));
        PRINTF(("game code: 0x%08x\n", g_pak_mem_pak_ptr->files[i].game_code));
        PRINTF(("company code: 0x%04x\n", g_pak_mem_pak_ptr->files[i].company_code));
        PRINTF(("file name: "));

        for (j = 0; j < 16; j++) {
            PRINTF(("%02x ", g_pak_mem_pak_ptr->files[i].game_name[j]));
        }

        PRINTF(("\n"));
    }
}

void sc_pak_delete(void)
{
    pak_delete_file(g_scenario_arg_1);
}
