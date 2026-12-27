#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H

#include "common.h"

// Buffers in the RAM-only files. The spec file defines their addresses

// Placeholders for textures selected per object (see SegWave), which models load from RSP segments 0x0B, 0x0C, and 0x0D
extern unsigned char g_file_4_buffer[];
extern unsigned char g_file_5_buffer[];
extern unsigned char g_file_6_buffer[];

extern unsigned short g_frame_buffers[3][320 * 240];
extern unsigned short g_depth_buffer[320 * 240];

extern char g_amem_heap[];
extern unsigned char g_ascii_buffer[];

extern unsigned char g_wave_uty_buffer[];

#endif  // MEMORY_MAP_H
