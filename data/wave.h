#ifndef WAVE_H
#define WAVE_H

#include "common.h"
#include "sys/anime.h"
#include "sys/vram.h"

#define ANIME_HEADER(roots, frames)     (0x80000000 | (roots) << 8 | (frames))

#define FLAT_ANIM_HEADER(roots, frames) ((roots) << 8 | (frames))

#define HIT_HEADER(items, frames)       ((items) << 8 | (frames))

// clang-format off
#define TEXTURE_BUFFER(buffer, texture) extern unsigned char buffer[];

#define COL_BOX(next, group, range, max_x, max_y, max_z, min_x, min_y, min_z) \
    { { next }, { group }, { range } }, \
    { { (max_x) & 0xFFFF }, { max_y }, { max_z } }, \
    { { (min_x) & 0xFFFF }, { min_y }, { min_z } }

#define COL_NODE(plane, back, front) { { plane }, { back }, { front } }
// clang-format on

#endif  // WAVE_H
