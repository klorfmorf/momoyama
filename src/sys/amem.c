/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "sys/amem.h"

void amem_init(AmemBlock *arena, char *heap, unsigned int size)
{
    char *data;
    unsigned int i;

    i = 0;

    if (size != 0) {
        data = heap;

        do {
            i += 1;
            *data = 0;
            data += 1;
        } while (i < size);
    }

    arena->pt = heap;
    arena->size = size;
    arena->next = 0;
}

void *amem_alloc(AmemBlock *arena, int size)
{
    AmemBlock *cur;
    AmemBlock *prev;
    AmemBlock *last;
    char *start;
    char *heap;
    unsigned int amem_size;
    char *p;
    unsigned int n;

    heap = arena->pt;
    amem_size = arena->size;
    start = heap;
    prev = 0;
    cur = arena->next;
    last = 0;

    if (cur != 0) {
        do {
            last = cur;

            if ((unsigned int)(cur->pt - start) >= ((unsigned int)(size + 0x4F) >> 6 << 6)) {
                break;
            }

            prev = cur;
            start = (char *)(cur + 1);
            cur = cur->next;
        } while (cur != 0);
    }

    n = (unsigned int)(size + 0x4F) >> 6 << 6;

    if (cur == 0) {
        cur = (AmemBlock *)(start + n - 0x10);

        if (arena->next != 0) {
            start = (char *)(prev + 1);
        } else {
            start = heap;
        }

        if ((unsigned int)(heap + amem_size - start) < n) {
            return 0;
        }

        cur->pt = start;
        cur->size = n;
    } else {
        cur = (AmemBlock *)(start + n - 0x10);
        cur->pt = start;
        cur->size = n;
        last->up = cur;
    }

    if (prev == 0) {
        cur->next = arena->next;
        cur->up = 0;
        arena->next = cur;
    } else {
        cur->next = prev->next;
        cur->up = prev;
        prev->next = cur;
    }

    p = start;
    while (p < (char *)cur) {
        *p++ = 0;
    }

    return cur->pt;
}

void *amem_alloc_back(AmemBlock *arena, int size)
{
    AmemBlock *cur;
    AmemBlock *last;
    AmemBlock *blk;
    char *start;
    char *heap;
    unsigned int amem_size;
    char *p;
    unsigned int n;

    heap = arena->pt;
    amem_size = arena->size;
    start = heap;
    last = 0;

    for (cur = arena->next; cur != 0; cur = cur->next) {
        last = cur;
        start = (char *)(cur + 1);
    }

    n = (unsigned int)(size + 0x4F) >> 6 << 6;

    if ((unsigned int)heap + amem_size - (unsigned int)start >= n) {
        cur = (AmemBlock *)(heap + amem_size - 0x10);
        start = heap + amem_size - n;
        cur->pt = start;
        cur->size = n;
    } else {
        if (last == 0) {
            return 0;
        }

        blk = last;
        while (blk != 0) {
            last = blk->up;
            if (last == 0) {
                start = heap;
            } else {
                start = (char *)(last + 1);
            }

            if ((unsigned int)(blk->pt - start) >= n) {
                break;
            }

            blk = last;
        }

        if (blk == 0) {
            return 0;
        }

        cur = (AmemBlock *)(blk->pt - 0x10);
        start = blk->pt - n;
        cur->pt = start;
        cur->size = n;
        blk->up = cur;
    }

    if (last == 0) {
        cur->next = arena->next;
        cur->up = 0;
        arena->next = cur;
    } else {
        cur->next = last->next;
        cur->up = last;
        last->next = cur;
    }

    p = start;
    while (p < (char *)cur) {
        *p++ = 0;
    }

    return cur->pt;
}

void *amem_free(AmemBlock *arena, void *pt)
{
    AmemBlock *blk;
    AmemBlock *prev;
    AmemBlock *next;
    int n;
    char *p;

    for (blk = arena->next; blk != 0; blk = blk->next) {
        if (pt == blk->pt) {
            break;
        }
    }

    if (blk == 0) {
        return 0;
    }

    prev = blk->up;
    next = blk->next;

    if (blk == arena->next) {
        arena->next = next;
    } else {
        prev->next = next;
    }

    if (next != 0) {
        next->up = prev;
    }

    p = blk->pt;
    n = blk->size;

    while (n--) {
        *p++ = 0;
    }

    return pt;
}

void amem_print(AmemBlock *arena)
{
    AmemBlock *blk;
    int i;

    PRINTF(("DEBUG amem = %p (%x)\n", arena->pt, arena->size));

    for (i = 0, blk = arena->next; blk != 0; i++, blk = blk->next) {
        PRINTF(("DEBUG AMhed[%d]%p { pt=%p size=%x next=%p up=%p}\n", i, blk, blk->pt, blk->size,
                blk->next, blk->up));
    }
}
