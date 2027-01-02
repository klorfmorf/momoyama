#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H

#include "common.h"

// Buffers in the RAM-only waves. The spec file defines their addresses

// Placeholders for textures selected per object (see SegWave), which models load from RSP segments 0x0B, 0x0C, and 0x0D
extern unsigned char g_wave_4_buf[];
extern unsigned char g_wave_5_buf[];
extern unsigned char g_wave_6_buf[];

extern unsigned short g_frame_bufs[3][320 * 240];
extern unsigned short g_depth_buf[320 * 240];

extern char g_amem_heap[];
extern unsigned char g_ascii_buf[];

extern unsigned char g_wave_uty_buf[];

#endif  // MEMORY_MAP_H
