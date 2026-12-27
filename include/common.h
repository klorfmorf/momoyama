#ifndef COMMON_H
#define COMMON_H

#include <ultra64.h>

#ifdef __sgi
#pragma intrinsic(sqrtf)
#endif

// Debug prints from the original code, which produce no output. PRINTF evaluates its arguments, while PRINTF_DEAD is a
// call that is never executed. Use whichever variant matches.
#ifdef __clang__
#define PRINTF(args) ((void)sizeof(osSyncPrintf args))
#else
#define PRINTF(args) ((void)(args))
#endif

#define PRINTF_DEAD(args)  \
    if (0) {               \
        osSyncPrintf args; \
    }

#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240

// gDPLoadTextureBlock with a configurable render tile and tile origin (uls, ult), used for scrolling textures
#define GDP_LOAD_SCROLLED_BLOCK(pkt, timg, tmem, rtile, fmt, siz, width, height, uls, ult, cms,   \
                                cmt, masks, maskt, shifts, shiftt)                                \
    {                                                                                             \
        gDPSetTextureImage(pkt, fmt, siz, 1, timg);                                               \
        gDPSetTile(pkt, fmt, siz, 0, tmem, G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks,      \
                   shifts);                                                                       \
        gDPLoadSync(pkt);                                                                         \
        gDPLoadBlock(pkt, G_TX_LOADTILE, 0, 0, (width) * (height) - 1,                            \
                     CALC_DXT(width, G_IM_SIZ_16b_BYTES));                                        \
        gDPPipeSync(pkt);                                                                         \
        gDPSetTile(pkt, fmt, siz, (((width) * G_IM_SIZ_16b_LINE_BYTES) + 7) >> 3, tmem, rtile, 0, \
                   cmt, maskt, shiftt, cms, masks, shifts);                                       \
        gDPSetTileSize(pkt, rtile, uls, ult, ((width) - 1) << G_TEXTURE_IMAGE_FRAC,               \
                       ((height) - 1) << G_TEXTURE_IMAGE_FRAC);                                   \
    }

#endif  // COMMON_H
