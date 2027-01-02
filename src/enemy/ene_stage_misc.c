/*
 * Author: Makoto Yamaguchi (likely)
 */

#include "enemy/ene_stage_misc.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_util.h"
#include "sys/demo.h"
#include "sys/flag.h"
#include "sys/obj_alloc.h"
#include "sys/solid_atari.h"
#include "sys/sprite.h"
#include "sys/stage.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"

// clang-format off

// <<<<< data >>>>>
unsigned char g_ene_stage_misc_douchu_16_color[42] = { 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 };

unsigned char g_ene_stage_misc_machi_16_color[33] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 };
// clang-format on

void ene_stage_misc_change_point_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    obj->sx = obj->sy = obj->sz = 0.2f;
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_stage_misc_change_point_wait);
}

void ene_stage_misc_change_point_wait(Task *task, ObjSolid *obj)
{
    ObjSolid *player;
    int hit;
    WorkBuf third;

    if (g_sys->trigger_id == 0 || g_sys->stage_change_flags != 0) {
        return;
    }

    third.i = task->Earg02I;

    if (g_sys->trigger_id > 0x10) {
        if ((player = g_pl_1_sld) != NULL
            && (hit = ene_stage_misc_in_doorway(player, obj, STAGE_CHANGE_RANGE(third)))
                   == COL_HIT) {
            g_pl_tasks[0]->status |= 0x04;
            stage_setup_lock_input();
            g_sys->stage_exit_pl = g_pl_1_sld;
            ene_stage_misc_change_point_go(task);
            tsk_chg(ene_stage_misc_change_done);
        }
    } else if (g_sys->trigger_id == STAGE_CHANGE_TRIGGER(third)) {
        ene_stage_misc_change_point_go(task);
        tsk_chg(ene_stage_misc_change_done);
    }
}

void ene_stage_misc_change_point_go(Task *task)
{
    WorkBuf first;
    WorkBuf second;
    WorkBuf third;

    first.i = task->Earg00I;
    second.i = task->Earg01I;
    third.i = task->Earg02I;
    g_sys->next_stage_no = first.h0;

    if (g_sys->next_stage_no != 452) {
        goto from_spawn;
    }

    if (flag_test(SAVE_FLAG_KYUSHU_GONE)) {
        g_sys->next_stage_no = 463;
        g_sys->next_pos.x = 82;
        g_sys->next_pos.y = -50;
        g_sys->next_pos.z = 167;
        g_sys->next_pos.direction = third.h0;
        g_sys->exit_trigger = STAGE_CHANGE_TRIGGER(third);
        g_sys->next_pos.cam_yaw_step = STAGE_CHANGE_YAW_STEP(third);

        goto done;
    }

from_spawn:
    g_sys->next_pos.x = first.h1;
    g_sys->next_pos.y = second.h0;
    g_sys->next_pos.z = second.h1;
    g_sys->next_pos.direction = third.h0;
    g_sys->exit_trigger = STAGE_CHANGE_TRIGGER(third);
    g_sys->next_pos.cam_yaw_step = STAGE_CHANGE_YAW_STEP(third);

done:
    g_sys->pl_input_locked = 1;
    g_sys->stage_change_flags++;
}

void ene_stage_misc_change_done(Task *task, ObjSolid *obj) {}

int ene_stage_misc_in_doorway(ObjSolid *from, ObjSolid *model, unsigned char range)
{
    float x = from->tx;
    float y = from->ty;
    float z = from->tz;

    if (model->tx - range < x && x < model->tx + range && model->ty - 5.0f < y
        && y < model->ty + range && model->tz - range < z && z < model->tz + range) {
        if (model->ry == 0 || model->ry == ANGLE_HALF) {
            if (model->tx - range < x && x < model->tx + range && model->tz - 25.0f < z
                && z < model->tz + 25.0f) {
                return COL_HIT;
            }
        }

        if (model->ry == ANGLE_QUARTER || model->ry == ANGLE_HALF + ANGLE_QUARTER) {
            if (model->tx - 25.0f < x && x < model->tx + 25.0f && model->tz - range < z
                && z < model->tz + range) {
                return COL_HIT;
            }
        }

        if (model->ry != 0 && model->ry != ANGLE_QUARTER && model->ry != ANGLE_HALF
            && model->ry != ANGLE_HALF + ANGLE_QUARTER) {
            x = x - model->tx;
            y = y - model->ty;
            z = z - model->tz;
            solid_atari_rotate_inverse(0, model->ry, 0, &x, &y, &z);

            if (-25.0f < x && x < 25.0f && -range < z && z < range) {
                return COL_HIT;
            }
        }
    }

    return 0;
}

void ene_stage_misc_change_touch_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    ene_util_set_model(task, 8);
    obj->sx = obj->sy = obj->sz = 0.2f;
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    tsk_chg(ene_stage_misc_change_touch_wait);
}

void ene_stage_misc_change_touch_wait(Task *task, ObjSolid *obj)
{
    WorkBuf first;
    WorkBuf second;
    WorkBuf third;
    unsigned char found = 0;

    third.i = task->Earg02I;

    if (g_pl_1_sld != NULL) {
        if (ene_stage_misc_in_box(g_pl_1_sld, obj, STAGE_CHANGE_RANGE(third)) == COL_HIT) {
            g_sys->stage_exit_pl = g_pl_1_sld;
            found = 1;
        }
    }

    if (found) {
        first.i = task->Earg00I;
        second.i = task->Earg01I;
        third.i = task->Earg02I;

        g_sys->next_stage_no = first.h0;
        g_sys->next_pos.x = first.h1;
        g_sys->next_pos.y = second.h0;
        g_sys->next_pos.z = second.h1;
        g_sys->next_pos.direction = third.h0;
        g_sys->exit_trigger = STAGE_CHANGE_TRIGGER(third);
        g_sys->next_pos.cam_yaw_step = STAGE_CHANGE_YAW_STEP(third);
        g_sys->unk_cf899 = 0;
        g_sys->stage_change_flags++;

        PRINTF(("NEXT INFO %x,%d,%d,%d,%d,%x\n", first.h0, first.h1, second.h0, second.h1, third.h0,
                STAGE_CHANGE_YAW_STEP(third)));
        tsk_chg(ene_stage_misc_change_done);
    }
}

void ene_stage_misc_nop(void) {}

int ene_stage_misc_in_box(ObjSolid *model, ObjSolid *center, unsigned char size)
{
    float x = model->tx;
    float y = model->ty;
    float z = model->tz;

    if (center->tx - size < x && x < center->tx + size && center->ty - 10.0f < y
        && y < center->ty + 10.0f && center->tz - size < z && z < center->tz + size) {
        return COL_HIT;
    }

    return 0;
}

void ene_stage_misc_set_defaults(Task *task, ObjSolid *obj)
{
    WorkBuf first;
    WorkBuf second;

    first.i = task->Earg00I;
    second.i = task->Earg01I;
    g_sys_real.minimap_yaw = obj->tx;
    g_sys_real.kill_plane_y = obj->ty;
    stage_setup_light_color(obj->rx, obj->ry, obj->rz);

    g_sys_real.cam_type = first.h0;
    g_sys_real.cam_rail_x = first.h1;
    g_sys_real.cam_rail_y = second.h0;
    g_sys_real.cam_rail_z = second.h1;

    PRINTF(("SET CAMERA DEF DATA \n"));
    tsk_kill_self_and_children();
}

void ene_stage_misc_add_cam_area(Task *task, ObjSolid *obj)
{
    WorkBuf first;
    WorkBuf second;
    WorkBuf third;
    unsigned short i = 0;

    first.i = task->Earg00I;
    second.i = task->Earg01I;
    third.i = task->Earg02I;

    while (g_sys_real.cam_areas[i].type != 0) {
        i++;
    }

    g_sys_real.cam_areas[i].type = obj->ry;
    g_sys_real.cam_areas[i].max_x = obj->tx;
    g_sys_real.cam_areas[i].max_y = obj->ty;
    g_sys_real.cam_areas[i].max_z = obj->tz;
    g_sys_real.cam_areas[i].rail_x = first.h0;
    g_sys_real.cam_areas[i].rail_y = first.h1;
    g_sys_real.cam_areas[i].rail_z = second.h0;
    g_sys_real.cam_areas[i].min_x = second.h1;
    g_sys_real.cam_areas[i].min_y = third.h0;
    g_sys_real.cam_areas[i].min_z = third.h1;

    PRINTF(("SET CAMERA AREA DATA \n"));
    PRINTF(("AREA CAMERA %d,%d,%f,%f,%f \n", i, obj->ry, obj->tx, obj->ty, obj->tz));
    tsk_kill_self_and_children();
}

void ene_stage_misc_minimap_main(Task *task, ObjSprite *sprite)
{
    unsigned int addr;
    int colors;

    if (task->Emap_step == 0) {
        g_sys_real.minimap_x = ((ObjSolid *)sprite)->tx;
        g_sys_real.minimap_y = ((ObjSolid *)sprite)->ty;

        g_sys_real.minimap_scale = ((ObjSolid *)sprite)->rx;
#ifndef JAPAN_0
        if (g_sys_real.stage_no == 306) {
            g_sys_real.minimap_scale = 6900;
        }
#endif
    }

    sprite = task->Emap_marker;

    switch (task->Emap_step) {
        case 0:
            obj_alloc_free_all(task);
            addr = wave_uty_get_addr(*g_ene_common_kinds[task->Emap_kind - 1]->wave_no);
            PRINTF(("TEX DATA ADDR %d,%8x\n", task->Emap_kind, addr));

            if (g_sys_real.stage_group == STAGE_GROUP_DOUCHU) {
                PRINTF(("DOUCHU COLOR\n"));
                colors = g_ene_stage_misc_douchu_16_color[g_sys_real.stage_nai_no];
            } else {
                PRINTF(("MACHI COLOR\n"));
                colors = g_ene_stage_misc_machi_16_color[g_sys_real.stage_nai_no];
            }

            task->Emap_16_color = colors;
            PRINTF(("PAL DATA ADDR %8x\n", addr));

            if (colors == 0) {
                PRINTF(("FULL COLOR\n"));
                g_stage_setup_minimap_textures[1].wave =
                    *g_ene_common_kinds[task->Emap_kind - 1]->wave_no;
                PRINTF(("CHARA CHARA %8x,%d\n", addr, g_stage_setup_minimap_textures[1].wave));
            } else {
                PRINTF(("16 COLOR\n"));
                g_stage_setup_minimap_textures[2].wave =
                    *g_ene_common_kinds[task->Emap_kind - 1]->wave_no;
            }

            if (obj_alloc_back(task, 1, 1) == NULL) {
                tsk_kill(task);
                return;
            }

            sprite = (ObjSprite *)task->obj_tail;
            sprite->header.s_pri = 0x20;
            task->Emap_frame = sprite;
            sprite_set_parts_and_textures(sprite, &g_stage_setup_minimap_frames[3],
                                          g_stage_setup_minimap_textures);
            ene_stage_misc_minimap_sprite_init(sprite, 1, 1);
            sprite->x = 24;
            sprite->y = 24;

            if (obj_alloc_back(task, 1, 1) == NULL) {
                tsk_kill(task);
                return;
            }

            sprite = (ObjSprite *)task->obj_tail;
            sprite->header.s_pri = 0x30;
            task->Emap_marker = sprite;
            sprite_set_parts_and_textures(sprite, &g_stage_setup_minimap_frames[2],
                                          g_stage_setup_minimap_textures);
            ene_stage_misc_minimap_sprite_init(sprite, 1, 1);
            sprite->x = 48;
            sprite->y = 48;

            if (obj_alloc_back(task, 1, 1) == NULL) {
                tsk_kill(task);
                return;
            }

            sprite = (ObjSprite *)task->obj_tail;
            sprite->header.s_pri = 0x10;

            if (colors == 0) {
                PRINTF(("FULL COLOR2\n"));
                sprite_set_parts_and_textures(sprite, &g_stage_setup_minimap_frames[0],
                                              g_stage_setup_minimap_textures);
            } else {
                PRINTF(("16 COLOR2\n"));
                sprite_set_parts_and_textures(sprite, &g_stage_setup_minimap_frames[1],
                                              g_stage_setup_minimap_textures);
                sprite->palette = (unsigned short *)(WAVE_SEGMENT_ADDR + 0x800);
                sprite->pal_slot = 15;
            }

            ene_stage_misc_minimap_sprite_init(sprite, 2, 2);
            task->Emap_step++;
            break;

        case 1:
            if ((g_sys_real.minimap_open != 0
                 || (!(g_sys->controller[0].btn_held_down & R_TRIG)
                     && (g_sys->controller[0].btn_pressed & R_CBUTTONS)))
                && g_sys_real.event_input_locked == 0 && g_sys_real.demo_mode == DEMO_MODE_OFF) {
                g_sys_real.minimap_open = 1;
                task->Emap_step++;
            }
            break;

        case 2:
            ene_stage_misc_minimap_update_marker(task, sprite);
            sprite = (ObjSprite *)sprite->header.next;
            if (sprite->a <= 0x90) {
                sprite->a += 0x10;
            } else {
                sprite->a = 0xA0;
            }

            task->Emap_frame->a = sprite->a;

            if ((!(g_sys->controller[0].btn_held_down & R_TRIG)
                 && (g_sys->controller[0].btn_pressed & R_CBUTTONS))
                || g_sys_real.event_input_locked != 0 || g_sys_real.demo_mode != DEMO_MODE_OFF) {
                g_sys_real.minimap_open = 0;
                task->Emap_step++;
            }
            break;

        case 3:
            ene_stage_misc_minimap_update_marker(task, sprite);
            sprite = (ObjSprite *)sprite->header.next;
            if (sprite->a >= 0x10) {
                sprite->a -= 0x10;
            } else {
                sprite->a = 0;
                task->Emap_step = 1;
                task->Emap_dimming = 0;
                task->Emap_marker->a = 0;
            }

            task->Emap_frame->a = sprite->a;

            if (g_sys->controller[1].btn_held_down & A_BUTTON) {
                task->Emap_step = 2;
            }
            break;
    }
}

void ene_stage_misc_minimap_sprite_init(ObjSprite *sprite, unsigned short scale_x,
                                        unsigned short scale_y)
{
    sprite->header.kind = 1;
    sprite->flags.scaled = 1;
    sprite->flags.mode = 2;
    sprite->scale_x = scale_x;
    sprite->scale_y = scale_y;
    sprite->header.pri = 10;
    sprite->x = 16;
    sprite->y = 16;
    sprite->flags.tex_width_shift = 6;
    sprite->a = 0;
}

void ene_stage_misc_minimap_update_marker(Task *task, ObjSprite *marker)
{
    float scale;
    float x;
    float y;
    unsigned char bottom;
    unsigned int angle;

    if (task->Emap_dimming == 0) {
        if (marker->a <= 0xA0) {
            marker->a += 0x20;
        } else {
            marker->a = 0xC0;
            task->Emap_dimming = 1;
        }
    } else {
        if (marker->a >= 0x20) {
            marker->a -= 0x20;
        } else {
            marker->a = 0;
            task->Emap_dimming = 0;
        }
    }

    scale = 128.0 / g_sys_real.minimap_scale;

    switch (g_sys_real.minimap_yaw) {
        case 0:
            x = -(g_pl_1_sld->tx * scale);
            y = -(g_pl_1_sld->tz * scale);
            break;
        case 0x100:
            y = -(g_pl_1_sld->tx * scale);
            x = g_pl_1_sld->tz * scale;
            break;
        case 0x200:
            x = g_pl_1_sld->tx * scale;
            y = g_pl_1_sld->tz * scale;
            break;
        case 0x300:
        default:
            y = g_pl_1_sld->tx * scale;
            x = -(g_pl_1_sld->tz * scale);
            break;
    }

    marker->x = g_sys_real.minimap_x + 13 + (int)x;
    marker->y = g_sys_real.minimap_y + 13 + (int)y;

    if (marker->x < 8) {
        marker->x = 8;
    }
    if (marker->x > 0x90) {
        marker->x = 0x90;
    }
    if (marker->y < 8) {
        marker->y = 8;
    }

    bottom = task->Emap_16_color != 0 ? 0x90 : 0x50;
    if (marker->y > bottom) {
        marker->y = bottom;
    }

    if (!pl_interact_is_in_long_idle_state()) {
        angle = g_sys_real.minimap_yaw - g_pl_1->Pangle;
        angle &= 0x3FF;
    } else {
        angle = g_sys_real.minimap_yaw - g_pl_1->Pangle - ANGLE_HALF;
        angle &= 0x3FF;
    }

    if (angle < 0x20) {
        marker->parts = &g_stage_setup_minimap_arrows[0];
    } else if (angle < 0x60) {
        marker->parts = &g_stage_setup_minimap_arrows[1];
    } else if (angle < 0xA0) {
        marker->parts = &g_stage_setup_minimap_arrows[2];
    } else if (angle < 0xE0) {
        marker->parts = &g_stage_setup_minimap_arrows[3];
    } else if (angle < 0x120) {
        marker->parts = &g_stage_setup_minimap_arrows[4];
    } else if (angle < 0x160) {
        marker->parts = &g_stage_setup_minimap_arrows[5];
    } else if (angle < 0x1A0) {
        marker->parts = &g_stage_setup_minimap_arrows[6];
    } else if (angle < 0x1E0) {
        marker->parts = &g_stage_setup_minimap_arrows[7];
    } else if (angle < 0x220) {
        marker->parts = &g_stage_setup_minimap_arrows[8];
    } else if (angle < 0x260) {
        marker->parts = &g_stage_setup_minimap_arrows[9];
    } else if (angle < 0x2A0) {
        marker->parts = &g_stage_setup_minimap_arrows[10];
    } else if (angle < 0x2E0) {
        marker->parts = &g_stage_setup_minimap_arrows[11];
    } else if (angle < 0x320) {
        marker->parts = &g_stage_setup_minimap_arrows[12];
    } else if (angle < 0x360) {
        marker->parts = &g_stage_setup_minimap_arrows[13];
    } else if (angle < 0x3A0) {
        marker->parts = &g_stage_setup_minimap_arrows[14];
    } else if (angle < 0x3E0) {
        marker->parts = &g_stage_setup_minimap_arrows[15];
    } else {
        marker->parts = &g_stage_setup_minimap_arrows[0];
    }
}
