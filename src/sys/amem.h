#ifndef SYS_AMEM_H
#define SYS_AMEM_H

#include "common.h"

typedef struct AmemBlock {
    /* 0x00 */ char *pt;
    /* 0x04 */ unsigned int size;
    /* 0x08 */ struct AmemBlock *next;
    /* 0x0C */ struct AmemBlock *up;
} AmemBlock;  // size = 0x10

void amem_init(AmemBlock *arena, char *heap, unsigned int size);
void *amem_alloc(AmemBlock *arena, int size);
void *amem_alloc_back(AmemBlock *arena, int size);
void *amem_free(AmemBlock *arena, void *pt);
void amem_print(AmemBlock *arena);

#endif  // SYS_AMEM_H
