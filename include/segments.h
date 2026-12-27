#ifndef SEGMENTS_H
#define SEGMENTS_H

#include "common.h"

#define DECLARE_FILE(name)                           \
    extern unsigned char _##name##SegmentRomStart[]; \
    extern unsigned char _##name##SegmentRomEnd[];   \
    extern unsigned char _##name##SegmentStart[];    \
    extern unsigned char _##name##SegmentEnd[]

#define FILE_ROM_START(name) ((unsigned int)_##name##SegmentRomStart)
#define FILE_ROM_END(name)   ((unsigned int)_##name##SegmentRomEnd)

#define FILE_RAM_START(name) ((unsigned int)_##name##SegmentStart)
#define FILE_RAM_END(name)   ((unsigned int)_##name##SegmentEnd)

#define FILE_RAM_SIZE(name)  (_##name##SegmentEnd - _##name##SegmentStart)

// clang-format off
#define SOUND_BANK(name)                 \
    DECLARE_FILE(sound_##name##_ctl); \
    DECLARE_FILE(sound_##name##_tbl);
#include "files/sound_banks.h"

#define BGM(name) DECLARE_FILE(name);
#include "bgm_files.h"

#define ANY_FILE(name, id) DECLARE_FILE(name);
#include "files.h"
extern unsigned char _ENDSIZESegmentRomStart[];
// clang-format on

#endif  // SEGMENTS_H
