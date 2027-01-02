/*
 * Author: Makoto Yamaguchi (possible)
 */

#include "sys/obj_alloc.h"
#include "sys/obj.h"
#include "sys/pal.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>

unsigned short g_obj_alloc_max_counts[8] = {
    0, SPRITE_MAX, SOLID_MAX, MOJI_MAX, 64, GBG_MAX, 0, 0,
};

// <<<<< bss >>>>>
Obj  *g_obj_alloc_free_lists[6];
short g_obj_alloc_used_counts[6];

// clang-format on

void obj_alloc_init(void)
{
    obj_alloc_init_sprites();
    obj_alloc_init_solids();
    obj_alloc_init_mojis();
    obj_alloc_init_gbgs();
}

void obj_alloc_init_sprites(void)
{
    unsigned short i;

    g_obj_alloc_free_lists[1] = &g_sys_real.sprites[0].header;

    for (i = 0; i < SPRITE_MAX; i++) {
        g_sys_real.sprites[i].header.next = &g_sys_real.sprites[i + 1].header;
    }

    g_obj_alloc_used_counts[1] = 0;
    g_sys_real.sprites[SPRITE_MAX - 1].header.next = NULL;
}

void obj_alloc_init_solids(void)
{
    unsigned short i;

    g_obj_alloc_free_lists[2] = &g_sys_real.solids[0].header;

    for (i = 0; i < SOLID_MAX; i++) {
        g_sys_real.solids[i].header.next = &g_sys_real.solids[i + 1].header;
    }

    g_obj_alloc_used_counts[OBJ_KIND_SOLID] = 0;
    g_sys_real.solids[SOLID_MAX - 1].header.next = NULL;
}

void obj_alloc_init_mojis(void)
{
    unsigned short i;

    g_obj_alloc_free_lists[3] = &g_sys_real.mojis[0].header;

    for (i = 0; i < MOJI_MAX; i++) {
        g_sys_real.mojis[i].header.next = &g_sys_real.mojis[i + 1].header;
    }

    g_obj_alloc_used_counts[3] = 0;
    g_sys_real.mojis[MOJI_MAX - 1].header.next = NULL;
}

void obj_alloc_init_gbgs(void)
{
    unsigned short i;

    g_obj_alloc_free_lists[5] = &g_sys_real.backgrounds[0].header;

    for (i = 0; i < GBG_MAX; i++) {
        g_sys_real.backgrounds[i].header.next = &g_sys_real.backgrounds[i + 1].header;
    }

    g_obj_alloc_used_counts[5] = 0;
    g_sys_real.mojis[MOJI_MAX - 1].header.next = NULL;
}

void obj_alloc_nop(void) {}

Obj *obj_alloc_pop_free(short kind)
{
    Obj **head = &g_obj_alloc_free_lists[kind];
    Obj *node;

    if (*head != NULL) {
        node = *head;
        *head = node->next;
        node->next = NULL;
        node->kind &= OBJ_KIND_MASK;
        g_obj_alloc_used_counts[kind]++;

        return node;
    }

    return NULL;
}

void *obj_alloc_front(Task *task, short kind, unsigned char count)
{
    Obj *first = NULL;
    Obj *obj;
    Obj *head;
    unsigned short i;

    if (g_obj_alloc_max_counts[kind] - g_obj_alloc_used_counts[kind] < count) {
        return NULL;
    }

    for (i = 0; i < count; i++) {
        obj = obj_alloc_pop_free(kind);
        if (obj == NULL) {
            return NULL;
        }
        if (first == NULL) {
            first = obj;
        }

        head = task->obj_head;

        if (task->obj_head == NULL) {
            task->obj_tail = obj;
            task->obj_head = obj;
        } else {
            task->obj_head = obj;
            obj->next = head;
        }
    }

    return first;
}

void *obj_alloc_back(Task *task, short kind, unsigned char count)
{
    Obj *first = NULL;
    Obj *obj;
    unsigned short i;

    if (g_obj_alloc_max_counts[kind] - g_obj_alloc_used_counts[kind] < count) {
        return NULL;
    }

    for (i = 0; i < count; i++) {
        obj = obj_alloc_pop_free(kind);
        if (obj == NULL) {
            return NULL;
        }
        if (first == NULL) {
            first = obj;
        }

        if (task->obj_head == NULL) {
            task->obj_head = obj;
        } else {
            task->obj_tail->next = obj;
        }

        task->obj_tail = obj;
    }

    return first;
}

Obj *obj_alloc_push_free(Obj *obj)
{
    Obj *old;
    short kind = obj->kind & OBJ_KIND_MASK;

    old = obj->next;
    obj->next = g_obj_alloc_free_lists[kind];
    g_obj_alloc_free_lists[kind] = obj;
    g_obj_alloc_used_counts[kind]--;

    if (kind == OBJ_KIND_SOLID) {
        obj_alloc_free_below((ObjSolid *)obj);
    }

    return old;
}

Obj *obj_alloc_free_front(Task *task, unsigned char count)
{
    Obj *node;
    unsigned short i;

    if (task->obj_head == NULL) {
        return NULL;
    }
    if (task->obj_head == NULL) {
        return NULL;
    }

    task->obj_head = obj_alloc_push_free(node = task->obj_head);
    if (task->obj_head == NULL) {
        task->obj_tail = NULL;
        obj_alloc_reset(node);

        if (count != 1) {
            return NULL;
        }

        return node;
    }

    obj_alloc_reset(node);

    for (i = 1; i < count; i++) {
        task->obj_head = obj_alloc_push_free(node = task->obj_head);
        if (task->obj_head == NULL) {
            task->obj_tail = NULL;
            obj_alloc_reset(node);
            return NULL;
        }

        obj_alloc_reset(node);
    }

    return node;
}

Obj *obj_alloc_free_from(Task *task, Obj *node, unsigned char count)
{
    Obj *prev = task->obj_head;
    Obj *next;

    if (prev == NULL) {
        return NULL;
    }

    if (prev != node) {
        while (prev != NULL && prev->next != node) {
            prev = prev->next;
        }

        if (prev == NULL) {
            return NULL;
        }
    } else {
        prev = NULL;
    }

    while (count--) {
        next = obj_alloc_push_free(node);
        obj_alloc_reset(node);

        if (prev != NULL) {
            prev->next = next;
        } else {
            task->obj_head = next;
        }

        if (next == NULL) {
            task->obj_tail = prev;

            if (count != 0) {
                return NULL;
            }
        }

        node = next;
    }

    return node;
}

int obj_alloc_free_all(Task *task)
{
    Obj *obj;

    if (task->obj_head == NULL) {
        return 0;
    }

    obj = task->obj_head;
    while (obj != NULL) {
        task->obj_head = obj_alloc_push_free(obj);
        if (task->obj_head == NULL) {
            task->obj_tail = NULL;
            obj_alloc_reset(obj);
            return 0;
        }

        obj_alloc_reset(obj);
        obj = task->obj_head;
    }
}

Obj *obj_alloc_hide_all(Task *task)
{
    Obj *obj;

    for (obj = task->obj_head; obj != NULL; obj = obj->next) {
        obj->kind |= OBJ_HIDDEN;
    }

    return obj;
}

void obj_alloc_reset(Obj *obj)
{
    if (obj != NULL) {
        switch (obj->kind & OBJ_KIND_MASK) {
            case OBJ_KIND_2D:
                autoDelPalW((ObjSprite *)obj);
                obj_init_sprite((ObjSprite *)obj);
                break;
            case OBJ_KIND_SOLID:
                obj_init_solid((ObjSolid *)obj);
                break;
            case OBJ_KIND_MOJI:
                obj_init_moji((ObjMoji *)obj);
                break;
            case OBJ_KIND_BG:
                break;
        }
    }
}

int obj_alloc_move_child_front(ObjSolid *solid, ObjSolid *node)
{
    ObjSolid *prev;
    ObjSolid *cur;

    if (solid == NULL || node == NULL) {
        return 0;
    }

    prev = cur = solid->child;
    cur = cur->sibling;
    while (cur != node) {
        prev = cur;
        cur = cur->sibling;
    }

    if (cur == NULL) {
        return 0;
    }

    prev->sibling = node->sibling;
    node->sibling = solid->child;
    solid->child = node;
    return 1;
}

int obj_alloc_move_sibling_front(ObjSolid *solid, ObjSolid *node)
{
    ObjSolid *prev;
    ObjSolid *cur;

    if (solid == NULL || node == NULL) {
        return 0;
    }

    prev = cur = solid->sibling;
    while (cur != node) {
        prev = cur;
        cur = cur->sibling;
    }

    prev->sibling = node->sibling;
    node->sibling = solid->sibling;
    solid->sibling = node;
    return 1;
}

ObjSolid *Net_sld_req(ObjSolid *solid)
{
    ObjSolid *obj;

    g_tsk_net_solid_count++;
    if (g_tsk_net_solid_max < g_tsk_net_solid_count) {
        g_tsk_net_solid_max = g_tsk_net_solid_count;
    }

    if (g_tsk_net_solid != NULL) {
        if (obj_alloc_free_front(g_tsk_net_solid, 1) == NULL) {
            PRINTF(("JCHR_tcb[%x] Net_sld_req OVER!!\n", solid));
        }
    } else if (g_obj_alloc_max_counts[OBJ_KIND_SOLID] - g_obj_alloc_used_counts[OBJ_KIND_SOLID]
               <= 0) {
        PRINTF(("JCHR_tcb[%x] Net_sld_req OVER!!\n", solid));
        return NULL;
    }

    obj = (ObjSolid *)obj_alloc_pop_free(OBJ_KIND_SOLID);
    if (obj != NULL) {
        return obj;
    }

    return NULL;
}

int obj_alloc_free_below(ObjSolid *obj)
{
    ObjSolid *node;
    ObjSolid *prev;
    int i;
    ObjSolid *stack[32];
    unsigned short depth;

    node = obj;
    depth = 0;

    if (obj == NULL) {
        return 0;
    }

    // clang-format off
    for (i = 0; i < 32; i++) { stack[i] = NULL; }
    // clang-format on

    while (node != NULL) {
        if (depth < 0 || depth >= 32) {
            return 0;
        }

        if (node->child == NULL && node->sibling == NULL) {
            if (node == obj) {
                break;
            }

            obj_alloc_free_net_solid(node);
            prev = node;

            node = stack[--depth];
            if (node->child == prev) {
                node->child = NULL;
            }
            if (node->sibling == prev) {
                node->sibling = NULL;
            }
        } else if (node->sibling == NULL) {
            stack[depth++] = node;
            node = node->child;
        } else if (node->child == NULL) {
            stack[depth++] = node;
            node = node->sibling;
        } else {
            stack[depth++] = node;
            node = node->child;
        }
    }

    return 1;
}

void obj_alloc_free_solid(ObjSolid *solid)
{
    Obj *obj = solid->header.next;
    short kind;

    while (obj != NULL) {
        solid->header.next = obj->next;
        kind = obj->kind & OBJ_KIND_MASK;
        obj->next = g_obj_alloc_free_lists[kind];
        g_obj_alloc_free_lists[kind] = obj;
        g_obj_alloc_used_counts[kind]--;
        obj_alloc_reset(obj);
        obj = solid->header.next;
    }

    kind = solid->header.kind & OBJ_KIND_MASK;
    solid->header.next = g_obj_alloc_free_lists[kind];
    g_obj_alloc_free_lists[kind] = &solid->header;
    g_obj_alloc_used_counts[OBJ_KIND_SOLID]--;
    obj_alloc_reset(&solid->header);
}

int obj_alloc_free_child(ObjSolid *solid)
{
    ObjSolid *child = solid->child;

    solid->child = NULL;

    if (child != NULL) {
        if (obj_alloc_free_below(child) == 0) {
            return 0;
        }

        obj_alloc_free_net_solid(child);
    }

    return 1;
}

int obj_alloc_free_sibling(ObjSolid *solid)
{
    ObjSolid *sibling = solid->sibling;

    solid->sibling = NULL;

    if (sibling != NULL) {
        if (obj_alloc_free_below(sibling) == 0) {
            return 0;
        }

        obj_alloc_free_net_solid(sibling);
    }

    return 1;
}

void obj_alloc_free_net_solid(ObjSolid *solid)
{
    if (solid != NULL) {
        obj_alloc_free_solid(solid);
        g_tsk_net_solid_count--;

        if (g_tsk_net_solid != NULL) {
            obj_alloc_front(g_tsk_net_solid, OBJ_KIND_SOLID, 1);
        }
    }
}
