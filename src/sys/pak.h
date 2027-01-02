#ifndef SYS_PAK_H
#define SYS_PAK_H

#include "common.h"

#define PAK_COMPANY_CODE 0x4134
#if defined(JAPAN_0) || defined(JAPAN_1)
#define PAK_GAME_CODE 0x4E47354A
#elif defined(EUROPE)
#define PAK_GAME_CODE 0x4E473550
#else
#define PAK_GAME_CODE 0x4E473545
#endif
#define PAK_HEADER_SIZE       256
#define PAK_SLOT_SIZE         1280
#define PAK_FILE_SIZE         (PAK_HEADER_SIZE + 3 * PAK_SLOT_SIZE)
#define PAK_ERR_NO_PAK        0x100
#define PAK_ERR_NO_CONTROLLER 0x101
#define PAK_ERR_CRC           0x102
#define PAK_ERR_VIB_PAK       0x200

typedef struct ContPakHeader {
    unsigned int word[3];
} ContPakHeader;  // size = 0xC

typedef struct PakHeaderBlock {
    /* 0x00 */ unsigned int checksum;
    /* 0x04 */ ContPakHeader header;
    /* 0x10 */ unsigned char pad10[0xF0];
} PakHeaderBlock;  // size = 0x100

typedef struct MemPak {
    /* 0x000 */ OSPfs pfs;
    /* 0x068 */ unsigned char unk_68[0x148];
    /* 0x1B0 */ OSPfsState files[16];
    /* 0x3B0 */ unsigned char file_errors[0x40];
    /* 0x3F0 */ s32 file_idx;
    /* 0x3F4 */ unsigned char *buffer;
    /* 0x3F8 */ unsigned char no_pak;
    /* 0x3F9 */ unsigned char pad_3F9[0x3];
    /* 0x3FC */ int error;
    /* 0x400 */ s32 max_files;
    /* 0x404 */ s32 used_files;
    /* 0x408 */ int free_blocks;
} MemPak;  // size = 0x40C

int pak_start(void);
int pak_recheck(void);
int pak_nop(void);
int pak_allocate_file(void);
int pak_find_file(void);
int pak_read_file_state(void);
int pak_read_slot(unsigned char *buffer, int slot);
int pak_read_header(unsigned char *buf);
int pak_write_slot(unsigned char *buffer, int slot);
int pak_write_header(ContPakHeader *header);
int pak_count_free_blocks(void);
int pak_count_files(void);
int pak_is_plugged(void);
int pak_repair_id(void);
int pak_read_dir(void);
int pak_delete_file(int index);
unsigned int pak_calc_crc(unsigned char *data, int size);
void pak_print_error(int error);
void sc_pak_read(void);
void pak_write_test_pattern(void);
void pak_write_test_pattern_2(void);
void pak_print_dir(void);
void sc_pak_delete(void);

extern MemPak *g_pak_mem_pak_ptr;

#endif  // SYS_PAK_H
