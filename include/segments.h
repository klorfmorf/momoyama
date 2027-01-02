#ifndef SEGMENTS_H
#define SEGMENTS_H

#include "common.h"

#define DECLARE_SEGMENT(name)                        \
    extern unsigned char _##name##SegmentRomStart[]; \
    extern unsigned char _##name##SegmentRomEnd[];   \
    extern unsigned char _##name##SegmentStart[];    \
    extern unsigned char _##name##SegmentEnd[]

#define WAVE_ROM_START(name) ((unsigned int)_##name##SegmentRomStart)
#define WAVE_ROM_END(name)   ((unsigned int)_##name##SegmentRomEnd)

#define WAVE_RAM_START(name) ((unsigned int)_##name##SegmentStart)
#define WAVE_RAM_END(name)   ((unsigned int)_##name##SegmentEnd)

#define WAVE_RAM_SIZE(name)  (_##name##SegmentEnd - _##name##SegmentStart)

// clang-format off
#define SOUND_BANK(name)                 \
    DECLARE_SEGMENT(sound_##name##_ctl); \
    DECLARE_SEGMENT(sound_##name##_tbl);
#include "files/sound_banks.h"

#define BGM(name) DECLARE_SEGMENT(name);
#include "bgm_files.h"

#define ANY_WAVE(name, id) DECLARE_SEGMENT(name);
#include "waves.h"
extern unsigned char _ENDSIZESegmentRomStart[];
// clang-format on

#endif  // SEGMENTS_H
