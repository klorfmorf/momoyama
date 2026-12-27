/* Textures in tex/<name>/. configure.py defines TEXTURES as the texture list and TEXTURE_ALIGN as the alignment. */

    .section .data

#define PATH(file) #file
#define TEXTURE(name) .balign TEXTURE_ALIGN; .globl name; name: .incbin PATH(name.bin);
#include TEXTURES
