#ifndef WAVES_ENUMS_H
#define WAVES_ENUMS_H

// clang-format off

// Defines a name for the next number without consuming it
#define NEXT_ID(name)  NEXT_ID_(name)
#define NEXT_ID_(name) name, name##_ = name - 1

// Defines a name for the wave number after a segment, based on the line number of its SEGMENT_END
#define SEGMENT_END_ID(line)  SEGMENT_END_ID_(line)
#define SEGMENT_END_ID_(line) WAVE_SEGMENT_END_##line

// Index into g_rom_wave_vram_table and g_rom_wave_rom_table
typedef enum WaveNo {
    WAVE_NONE,
#define ANY_WAVE(name, id) id,
#define SEGMENT_END(number) NEXT_ID(SEGMENT_END_ID(__LINE__)),
#include "waves.h"
    WAVE_END
} WaveNo;

// Index into g_wave_uty_tex_offsets plus 0x8000 (textures in data/<version>/tex/)
typedef enum TextureId {
    TEX_NONE = 0x7FFF,
#define PIC_TEXTURES(name, id) NEXT_ID(TEX_START_##name),
#define TEXTURE(name) TEX_##name,
#include "tex/textures.h"
    TEX_END
} TextureId;

// clang-format on

#endif  // WAVES_ENUMS_H
