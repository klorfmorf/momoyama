/* Texture buffers of a wave. configure.py defines TEXTURES as the wave's textures.h file. */

#include "gfx/texture_sizes.h"

#define TEXTURE_BUFFER(buffer, texture) \
    .globl buffer; \
    buffer: .space texture##_SIZE;

    .section .bss
#include TEXTURES
