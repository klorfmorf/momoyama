#ifndef SYS_WAVE_UTY_H
#define SYS_WAVE_UTY_H

#include "common.h"
#include "task.h"
#include "sys/rom_wave.h"

#define WAVE_DECODE_MAX                48
#define WAVE_SEGMENT_FIRST             8
#define WAVE_SEGMENT_ADDR              0x08000000
#define WAVE_SEGMENT_COUNT             6
#define WAVE_SEGMENT_INDEX_ADDR(index) (WAVE_SEGMENT_ADDR + ((index) << 24))
#define WAVE_OFFSET_MASK               0x80FFFFFF
#define LOADED_WAVE_TLB                0x40000000

typedef struct WaveTex {
    /* 0x00 */ unsigned int wave_no;
    /* 0x04 */ unsigned int dest_addr;
} WaveTex;  // size = 0x8

void wave_uty_init(void);
void wave_uty_clear_from(unsigned short i);
void wave_uty_clear(unsigned short wave_no);
int wave_uty_load_list(unsigned short *wave_nos);
int wave_uty_load(unsigned short wave_no);
void wave_uty_redecode(unsigned short index);
int wave_uty_load_step(unsigned short *wave_nos);
int wave_uty_load_step_by(unsigned short *ids, unsigned char steps);
int wave_uty_get_addr(unsigned int wave_no);
int wave_uty_set_solid_segments(ObjSolid *solid);
int wave_uty_load_textures(unsigned int id, unsigned int addr);
unsigned char *wave_uty_load_tex(unsigned int id, unsigned char *src, unsigned char *dst);
unsigned char *wave_uty_read(unsigned int id, unsigned char *data);
unsigned int wave_uty_get_size(unsigned int id, int *rom);
void wave_uty_map_task(Task *task);
int GetAddress();

extern void *g_wave_uty_textures[LOAD_WAVE_MAX - 1];
extern Wave WaveMem[WAVE_DECODE_MAX];

#endif  // SYS_WAVE_UTY_H
