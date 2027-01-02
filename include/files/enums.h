#ifndef FILES_ENUMS_H
#define FILES_ENUMS_H

// clang-format off

// Defines a name for the next number without consuming it
#define NEXT_ID(name)  NEXT_ID_(name)
#define NEXT_ID_(name) name, name##_ = name - 1

// Defines a name for the file number after a segment, based on the line number of its SEGMENT_END
#define SEGMENT_END_ID(line)  SEGMENT_END_ID_(line)
#define SEGMENT_END_ID_(line) FILE_SEGMENT_END_##line

// Index into g_rom_file_vram_table and g_rom_file_rom_table
typedef enum File {
    FILE_NONE,
#define ANY_FILE(name, id) id,
#define SEGMENT_END(number) NEXT_ID(SEGMENT_END_ID(__LINE__)),
#include "files.h"
    FILE_END
} File;

// Index into g_wave_uty_tex_offsets plus 0x8000 (textures in data/<version>/tex/)
typedef enum TextureId {
    TEX_NONE = 0x7FFF,
#define PIC_TEXTURES(name, id) NEXT_ID(TEX_START_##name),
#define TEXTURE(name) TEX_##name,
#include "tex/textures.h"
    TEX_END
} TextureId;

// clang-format on

#endif  // FILES_ENUMS_H
