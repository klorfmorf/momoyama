#ifndef SYS_WAVE_UTY_H
#define SYS_WAVE_UTY_H

#include "common.h"
#include "task.h"
#include "sys/rom_file.h"

#define WAVE_DECODE_MAX                48
#define FILE_SEGMENT_FIRST             8
#define FILE_SEGMENT_ADDR              0x08000000
#define FILE_SEGMENT_COUNT             6
#define FILE_SEGMENT_INDEX_ADDR(index) (FILE_SEGMENT_ADDR + ((index) << 24))
#define FILE_OFFSET_MASK               0x80FFFFFF
#define LOADED_FILE_TLB                0x40000000

#define TEXTURE(id, buffer)            id, (unsigned int)(buffer)

#define TEX_OFFSET(name)               ((unsigned int)(name))

typedef struct FileTex {
    /* 0x00 */ unsigned int file_id;
    /* 0x04 */ unsigned int dest_addr;
} FileTex;  // size = 0x8

void wave_uty_init(void);
void wave_uty_clear_from(unsigned short i);
void wave_uty_clear_file(unsigned short file_id);
int wave_uty_load_list(unsigned short *file_ids);
int wave_uty_load(unsigned short file_id);
void wave_uty_redecode(unsigned short index);
int wave_uty_load_step(unsigned short *file_ids);
int wave_uty_load_step_by(unsigned short *ids, unsigned char steps);
int wave_uty_get_addr(unsigned int file_id);
int wave_uty_set_solid_segments(ObjSolid *solid);
int wave_uty_load_textures(unsigned int id, unsigned int addr);
unsigned char *wave_uty_load_tex(unsigned int id, unsigned char *src, unsigned char *dst);
unsigned char *wave_uty_read_file(unsigned int id, unsigned char *data);
unsigned int wave_uty_get_file_size(unsigned int id, int *rom);
void wave_uty_map_task_file(Task *task);
int GetAddress();

extern void *g_wave_uty_textures[LOAD_FILE_MAX - 1];
extern LoadedFile WaveMem[WAVE_DECODE_MAX];

#endif  // SYS_WAVE_UTY_H
