/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "douchu/gauge.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "sys/demo.h"
#include "sys/obj_alloc.h"
#include "sys/pal.h"
#include "sys/save.h"
#include "sys/sprite.h"
#include "sys/sys.h"
#include "sys/tsk.h"

// clang-format off

// <<<<< data >>>>>
ObjSpritePart g_gauge_unused_parts[27] = {
    { 0xC000, 16, 16, 0, 0, 0x0, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x200, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x400, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x600, 0x0 },
    { 0xC000, 16, 16, 0, 0, 0x0, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x200, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x400, 0x200 },
    { 0xC000, 16, 16, 0, 0, 0x600, 0x200 },
    { 0xC000, 32, 32, 0, 0, 0x0, 0x0 },
    { 0xC000, 32, 32, 0, 0, 0x400, 0x0 },
    { 0xC000, 64, 32, 0, 0, 0x0, 0x0 },
    { 0x4000, 16, 16, 0, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 16, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 32, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 48, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 64, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 80, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 96, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 112, 0, 0x400, 0x200 },
    { 0x0000, 16, 16, 8, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 24, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 40, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 56, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 72, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 88, 16, 0x400, 0x200 },
    { 0x0000, 16, 16, 104, 16, 0x400, 0x200 },
    { 0x8000, 16, 16, 120, 16, 0x400, 0x200 },
};

ObjSpritePart g_gauge_backdrop[9] = {
    { 0x4012, 32, 32, 16, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 48, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 80, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 112, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 144, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 176, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 208, 191, 0x400, 0x0 },
    { 0x0000, 32, 32, 240, 191, 0x400, 0x0 },
    { 0x8000, 32, 32, 272, 191, 0x400, 0x0 },
};

ObjSpritePart g_gauge_panel[7] = {
    { 0x4006, 16, 16, 165, 207, 0x600, 0x200 },
    { 0x0000, 16, 16, 129, 207, 0x600, 0x0 },
    { 0x4007, 16, 16, 60, 207, 0x600, 0x0 },
    { 0x4012, 32, 32, 25, 191, 0x0, 0x0 },
    { 0x4013, 64, 32, 193, 191, 0x0, 0x0 },
    { 0x4014, 40, 32, 257, 191, 0x0, 0x0 },
    { 0xC015, 48, 16, 221, 185, 0x0, 0x0 },
};

ObjSpritePart g_gauge_digit_0[1] = { { 0xC001, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_digit_1[1] = { { 0xC001, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_digit_2[1] = { { 0xC002, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_digit_3[1] = { { 0xC002, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_digit_4[1] = { { 0xC003, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_digit_5[1] = { { 0xC003, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_digit_6[1] = { { 0xC004, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_digit_7[1] = { { 0xC004, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_digit_8[1] = { { 0xC005, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_digit_9[1] = { { 0xC005, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_face_goe[1] = { { 0xC010, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_face_ebi[1] = { { 0xC010, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_face_sas[1] = { { 0xC011, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_face_yae[1] = { { 0xC011, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_pipe_1[1] = { { 0xC001, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_pipe_2[1] = { { 0xC001, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_pipe_3[1] = { { 0xC002, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_chain_pipe[1] = { { 0xC002, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_koban[1] = { { 0xC003, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_flame_koban[1] = { { 0xC003, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_hammer_1[1] = { { 0xC008, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_hammer_2[1] = { { 0xC008, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_hammer_3[1] = { { 0xC009, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_meat_hammer[1] = { { 0xC009, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_windup_cam[1] = { { 0xC00F, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_kunai_1[1] = { { 0xC006, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_kunai_2[1] = { { 0xC006, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_kunai_3[1] = { { 0xC007, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_ice_kunai[1] = { { 0xC007, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_firecracker_bomb[1] = { { 0xC00A, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_sword_1[1] = { { 0xC004, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_sword_2[1] = { { 0xC004, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_sword_3[1] = { { 0xC005, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_bazooka[1] = { { 0xC005, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_flute[1] = { { 0xC014, 24, 24, 0, 0, 0x500, 0x0 } };

ObjSpritePart g_gauge_heal_item_1[1] = { { 0xC00D, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_heal_item_2[1] = { { 0xC00D, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_heal_item_3[1] = { { 0xC00E, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_helmet_1[1] = { { 0xC00A, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_helmet_2[1] = { { 0xC018, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_helmet_3[1] = { { 0xC018, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_armor_1[1] = { { 0xC00E, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_armor_2[1] = { { 0xC017, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_armor_3[1] = { { 0xC017, 24, 24, 0, 0, 0x300, 0x0 } };

ObjSpritePart g_gauge_armor_hits_1[1] = { { 0xC008, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_armor_hits_2[1] = { { 0xC008, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_armor_hits_3[1] = { { 0xC009, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_armor_hits_4[1] = { { 0xC009, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_armor_hits_5[1] = { { 0xC00A, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_armor_hits_6[1] = { { 0xC00A, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_armor_hits_7[1] = { { 0xC00B, 16, 16, 0, 0, 0x600, 0x0 } };

ObjSpritePart g_gauge_armor_hits_8[1] = { { 0xC00B, 16, 16, 0, 0, 0x600, 0x200 } };

ObjSpritePart g_gauge_locked_hearts[20] = {
    { 0x4001, 8, 8, 60, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x200, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x200, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x200, 0x300 },
    { 0xC001, 8, 8, 132, 199, 0x200, 0x300 },
};

ObjSpritePart g_gauge_empty_hearts[20] = {
    { 0x4001, 8, 8, 132, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x100, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x100, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x100, 0x300 },
    { 0xC001, 8, 8, 60, 191, 0x100, 0x300 },
};

ObjSpritePart g_gauge_full_hearts[20] = {
    { 0x4001, 8, 8, 132, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 124, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 116, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 108, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 100, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 92, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 84, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 76, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 68, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 60, 199, 0x0, 0x300 },
    { 0x4001, 8, 8, 132, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 124, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 116, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 108, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 100, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 92, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 84, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 76, 191, 0x0, 0x300 },
    { 0x4001, 8, 8, 68, 191, 0x0, 0x300 },
    { 0xC001, 8, 8, 60, 191, 0x0, 0x300 },
};

ObjSpritePart g_gauge_half_heart[1] = { { 0xC001, 8, 8, 0, 0, 0x0, 0x300 } };

ObjSpritePart g_gauge_unused_icon_1[1] = { { 0xC019, 24, 24, 0, 0, 0x0, 0x0 } };

ObjSpritePart g_gauge_unused_icon_2[1] = { { 0xC019, 24, 24, 0, 0, 0x300, 0x400 } };

GaugeSpriteEntry g_gauge_sprites[19] = {
    { 143, 198, NULL, GAUGE_ENTRY_SCALE_95, 2 },
    { 177, 204, NULL, 0, 2 },
    { 75, 207, NULL, 0, 2 },
    { 87, 207, NULL, 0, 2 },
    { 99, 207, NULL, 0, 2 },
    { 111, 207, NULL, 0, 2 },
    { 29, 195, NULL, 0, 3 },
    { 201, 195, NULL, GAUGE_ENTRY_SCALE_95, 3 },
    { 241, 203, NULL, GAUGE_ENTRY_SCALE_95, 4 },
    { 233, 195, NULL, GAUGE_ENTRY_SCALE_95, 3 },
    { 272, 203, NULL, GAUGE_ENTRY_SCALE_95, 4 },
    { 264, 195, NULL, GAUGE_ENTRY_SCALE_95, 3 },
    { 0, 0, g_gauge_half_heart, GAUGE_ENTRY_SCALE_50, 4 },
    { 0, 0, g_gauge_full_hearts, 0, 4 },
    { 0, 0, g_gauge_empty_hearts, 0, 3 },
    { 0, 0, g_gauge_locked_hearts, GAUGE_ENTRY_ALPHA, 2 },
    { 0, 0, g_gauge_panel, 0, 2 },
    { 0, 0, g_gauge_backdrop, GAUGE_ENTRY_ALPHA, 1 },
    { GAUGE_ENTRY_END, 0, NULL, 0, 0 },
};
// clang-format on

void gauge_init(Task *task, ObjSolid *obj)
{
    GaugeSpriteEntry *entry;
    ObjSprite *sprite;
    unsigned short i;

    if (g_sys_real.demo_mode != DEMO_MODE_OFF) {
        return;
    }

    task->Spool_swaps = 0;
    task->Slast_pool = 0;
    g_sys->sprite_tex_table = g_sprite_status_textures;
    pal_free_all();

    for (i = 0;; i++) {
        entry = &g_gauge_sprites[i];
        if (entry->x == GAUGE_ENTRY_END) {
            break;
        }

        if (obj_alloc_back((Task *)&task->next, 1, 1) == NULL) {
            tsk_kill((Task *)&task->next);
            return;
        }

        sprite = (ObjSprite *)task->obj_tail;
        sprite_set_parts_and_textures(sprite, entry->parts, g_sprite_status_textures);
        sprite->header.kind = 1;
        sprite->flags.scaled = 0;
        sprite->flags.mode = 1;
        sprite->scale_x = 1.0f;
        sprite->scale_y = 1.0f;
        sprite->header.pri = 10;
        sprite->header.s_pri = entry->sort_priority;
        sprite->pal_slot = 0;
        sprite->x = entry->x;
        sprite->y = entry->y;
        sprite->flags.tex_width_shift = 6;
        sprite->textures = g_sprite_status_textures;

        if (entry->flags & GAUGE_ENTRY_SCALE_95) {
            sprite->scale_x = 0.95f;
            sprite->scale_y = 0.95f;
            sprite->flags.scaled = 1;
        }

        if (entry->flags & GAUGE_ENTRY_SCALE_50) {
            sprite->scale_x = 0.5f;
            sprite->scale_y = 0.5f;
            sprite->flags.scaled = 1;
        }

        if (entry->flags & GAUGE_ENTRY_ALPHA) {
            sprite->flags.mode = 2;
            sprite->a = 0x40;
        }
    }

    tsk_chg(gauge_update);
}

void gauge_update(Task *task, ObjSolid *obj)
{
    ObjSprite *sprite;
    unsigned short index;
    unsigned short health;
    ObjSpritePart *faces[4] = {
        g_gauge_face_goe,
        g_gauge_face_ebi,
        g_gauge_face_sas,
        g_gauge_face_yae,
    };
    ObjSpritePart *digits[11] = {
        g_gauge_digit_0,
        g_gauge_digit_1,
        g_gauge_digit_2,
        g_gauge_digit_3,
        g_gauge_digit_4,
        g_gauge_digit_5,
        g_gauge_digit_6,
        g_gauge_digit_7,
        g_gauge_digit_8,
        g_gauge_digit_9,
        NULL,
    };
    ObjSpritePart *modes[4 * 8] = {
        NULL,
        g_gauge_pipe_1,
        g_gauge_pipe_2,
        g_gauge_pipe_3,
        g_gauge_chain_pipe,
        g_gauge_koban,
        g_gauge_flame_koban,
        g_gauge_koban,
        NULL,
        g_gauge_hammer_1,
        g_gauge_hammer_2,
        g_gauge_hammer_3,
        g_gauge_meat_hammer,
        g_gauge_windup_cam,
        g_gauge_windup_cam,
        NULL,
        NULL,
        g_gauge_kunai_1,
        g_gauge_kunai_2,
        g_gauge_kunai_3,
        g_gauge_firecracker_bomb,
        g_gauge_ice_kunai,
        g_gauge_ice_kunai,
        NULL,
        NULL,
        g_gauge_sword_1,
        g_gauge_sword_2,
        g_gauge_sword_3,
        g_gauge_flute,
        g_gauge_bazooka,
        g_gauge_bazooka,
        NULL,
    };
    ObjSpritePart *heals[4] = { NULL, g_gauge_heal_item_1, g_gauge_heal_item_2,
                                g_gauge_heal_item_3 };
    ObjSpritePart *helmets[4] = { NULL, g_gauge_helmet_1, g_gauge_helmet_2, g_gauge_helmet_3 };
    ObjSpritePart *armors[4] = { NULL, g_gauge_armor_1, g_gauge_armor_2, g_gauge_armor_3 };
    ObjSpritePart *hits[9] = {
        NULL,
        g_gauge_armor_hits_1,
        g_gauge_armor_hits_2,
        g_gauge_armor_hits_3,
        g_gauge_armor_hits_4,
        g_gauge_armor_hits_5,
        g_gauge_armor_hits_6,
        g_gauge_armor_hits_7,
        g_gauge_armor_hits_8,
    };

    if (task->Slast_pool != g_sys->cur_graphics_pool) {
        task->Spool_swaps++;
        task->Slast_pool = g_sys->cur_graphics_pool;
    }

    sprite = (ObjSprite *)task->obj_head;
    sprite->parts = faces[g_stats.character];

    sprite = (ObjSprite *)sprite->header.next;
    index = (g_stats.lives < 11) ? g_stats.lives : 9;
    if (index == 0) {
        index = 1;
    }

    sprite->parts = digits[index - 1];

    if (g_stats.money >= 10000) {
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[9];
    } else {
        sprite = (ObjSprite *)sprite->header.next;
        index = g_stats.money / 1000 % 10;
        sprite->parts = digits[index = (index != 0) ? index : GAUGE_DIGIT_BLANK];
        sprite = (ObjSprite *)sprite->header.next;

        if (index == GAUGE_DIGIT_BLANK) {
            index = g_stats.money / 100 % 10;
            sprite->parts = digits[index = (index != 0) ? index : GAUGE_DIGIT_BLANK];
        } else {
            sprite->parts = digits[index = g_stats.money / 100 % 10];
        }

        sprite = (ObjSprite *)sprite->header.next;

        if (index == GAUGE_DIGIT_BLANK) {
            index = g_stats.money / 10 % 10;
            sprite->parts = digits[index = (index != 0) ? index : GAUGE_DIGIT_BLANK];
        } else {
            sprite->parts = digits[index = g_stats.money / 10 % 10];
        }

        sprite = (ObjSprite *)sprite->header.next;
        sprite->parts = digits[g_stats.money % 10];
    }

    switch (g_stats.weapon) {
        case WEAPON_NONE:
            break;

        case WEAPON_MAIN:
            index = g_save.weapon_level[g_stats.character] + 1;
            break;

        case WEAPON_SUB_1:
            index = g_stats.weapon + 2;
            break;

        case WEAPON_SUB_2:
            index = g_stats.weapon + 2;

            if (g_pl_1->Pcontrol->charge_level == 2) {
                index = g_stats.weapon + 3;
            } else if (g_pl_1->Pcontrol->charge_level == 1) {
                index = 1;

                if (g_pl_1->Pcontrol->charge_frames < 30) {
                    index = 2;
                }

                if (g_sys_real.frames_elapsed & index) {
                    index = g_stats.weapon + 4;
                } else {
                    index = g_stats.weapon + 3;
                }
            }
            break;
    }

    index += g_stats.character * 8;

    // clang-format off
    sprite = (ObjSprite *) sprite->header.next; sprite->parts = modes[index];
    // clang-format on

    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = heals[g_stats.healing_item];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = hits[g_stats.helmet_hits];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = helmets[g_stats.helmet];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = hits[g_stats.armor_hits];
    sprite = (ObjSprite *)sprite->header.next;
    sprite->parts = armors[g_stats.armor];

    sprite = (ObjSprite *)sprite->header.next;
    health = g_stats.health;
    if (health >= 40) {
        health = 40;
    }

    index = health % 2;
    if (index != 0) {
        sprite->parts = g_gauge_half_heart;
        index = health;

        if (health > 20) {
            index = health - 20;
            sprite->y = 201;
        } else {
            sprite->y = 193;
        }

        index = index / 2 * 8;
        sprite->x = index + 62;
    } else {
        sprite->parts = NULL;
    }

    sprite = (ObjSprite *)sprite->header.next;
    index = 20 - health / 2;
    if (index < 20) {
        sprite->parts = GAUGE_RECT_AT(g_gauge_full_hearts, index);
    } else {
        sprite->parts = NULL;
    }

    sprite = (ObjSprite *)sprite->header.next;
    health = g_stats.max_health;
    if (health >= 40) {
        health = 40;
    }

    index = 20 - (health + 1) / 2;
    if (index < 20) {
        sprite->parts = GAUGE_RECT_AT(g_gauge_empty_hearts, index);
    } else {
        sprite->parts = NULL;
    }

    sprite = (ObjSprite *)sprite->header.next;
    index = (health + 1) / 2;
    if (index < 20) {
        sprite->parts = GAUGE_RECT_AT(g_gauge_locked_hearts, index);
    } else {
        sprite->parts = NULL;
    }
}

void gauge_nop_2(Task *task, ObjSolid *obj) {}

void gauge_nop_3(Task *task, ObjSolid *obj) {}

void gauge_show(void)
{
    Task *task = g_sys->gauge_task;

    if (task != NULL) {
        PRINTF(("FLAM_ON \n"));
        task->status &= ~(TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW);
    }
}

void gauge_hide(void)
{
    Task *task = g_sys->gauge_task;

    if (task != NULL) {
        PRINTF(("FLAM_OFF \n"));
        task->status |= TASK_STATUS_SUSPEND_UPDATE | TASK_STATUS_SUSPEND_DRAW;
    }
}
