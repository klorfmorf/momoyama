#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H

#include "common.h"

extern unsigned short g_frame_buffers[3][320 * 240];
extern char g_amem_heap[];
extern unsigned char g_ascii_buffer[];
extern unsigned char g_wave_uty_buffer[];

extern char g_depth_buffer_phys[];
extern char g_ascii_buffer_phys[];

#endif  // MEMORY_MAP_H
