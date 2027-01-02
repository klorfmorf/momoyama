/*
 * Author: Koichi Yagi
 */

#include "douchu/atk_effect.h"
#include "math_types.h"
#include "douchu/atk_main.h"
#include "douchu/cam_main.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "sys/anime.h"
#include "sys/fade.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/obj_alloc.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/ebisumaru/ebisumaru.h"
#include "gfx/effect_uni/effect_uni.h"
#include "gfx/goemon/goemon.h"
#include "gfx/item_effect/item_effect.h"
#include "gfx/sasuke/sasuke.h"
#include "gfx/yae/yae.h"

// clang-format off

// <<<<< data >>>>>
PlAnimFrame g_atk_effect_ring_anim[] = {
    { (unsigned int) g_effect_uni_tex_ring, 1 },
    { 0, 0 },
};

PlAnimFrame g_atk_effect_sword_shield_anim[] = {
    { (unsigned int) g_effect_uni_tex_glow, 1 },
    { 0, 0 },
};

PlAnimFrame g_atk_effect_smoke_anim[] = {
    { (unsigned int) g_item_effect_tex_smoke_1, 2 },
    { (unsigned int) g_item_effect_tex_smoke_2, 2 },
    { (unsigned int) g_item_effect_tex_smoke_3, 2 },
    { (unsigned int) g_item_effect_tex_smoke_4, 2 },
    { (unsigned int) g_item_effect_tex_smoke_5, 2 },
    { (unsigned int) g_item_effect_tex_smoke_6, 2 },
    { (unsigned int) g_item_effect_tex_smoke_7, 2 },
    { (unsigned int) g_item_effect_tex_smoke_8, 2 },
    { (unsigned int) g_item_effect_tex_smoke_9, 2 },
    { (unsigned int) g_item_effect_tex_smoke_10, 2 },
    { 0, 0 },
};

PlAnimFrame g_atk_effect_flame_koban_burst_anim[10] = {
    { (unsigned int) g_item_effect_tex_explosion_1, 2 },
    { (unsigned int) g_item_effect_tex_explosion_2, 2 },
    { (unsigned int) g_item_effect_tex_explosion_3, 2 },
    { (unsigned int) g_item_effect_tex_explosion_4, 2 },
    { (unsigned int) g_item_effect_tex_explosion_5, 2 },
    { (unsigned int) g_item_effect_tex_explosion_6, 2 },
    { (unsigned int) g_item_effect_tex_explosion_7, 2 },
    { (unsigned int) g_item_effect_tex_explosion_8, 2 },
    { (unsigned int) g_item_effect_tex_explosion_9, 2 },
    { (unsigned int) g_item_effect_tex_explosion_10, 2 },
};

unsigned int g_atk_effect_glist_flags[] = {
    0,
    ANIME_GLIST_LOOKAT,
    ANIME_GLIST_COPY,
    ANIME_GLIST_LOOKAT | ANIME_GLIST_COPY,
    ANIME_GLIST_RELOAD,
    ANIME_GLIST_LOOKAT | ANIME_GLIST_RELOAD,
    ANIME_GLIST_COPY | ANIME_GLIST_RELOAD,
    ANIME_GLIST_LOOKAT | ANIME_GLIST_COPY | ANIME_GLIST_RELOAD,
};

ObjSetup g_atk_effect_cam_flash_model = { ANIME_MODEL(g_ebisumaru_camera_flash_dl), 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, WAVE_EBISUMARU, 0, 7 };

ObjSetup g_atk_effect_unused_model = { (unsigned int) g_effect_uni_unused_anim + ANIME_KIND_ANIME, g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT, 5 };

ObjSetup g_atk_effect_backpack_puff_model = { ANIME_MODEL(g_effect_uni_smoke_dl), 0, 0.02f, 0.02f, 0.02f, 0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT, 10 };

Gfx g_atk_effect_xlu_prim_dl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0,
                       PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, TEXEL0, 0, ENVIRONMENT, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx g_atk_effect_xlu_yellow_dl[3] = {
    gsSPDisplayList(g_atk_effect_xlu_prim_dl),
    gsDPSetPrimColor(0, 0, 0xFF, 0xF0, 0x31, 0x00),
    gsSPEndDisplayList(),
};

Gfx g_atk_effect_xlu_pink_dl[3] = {
    gsSPDisplayList(g_atk_effect_xlu_prim_dl),
    gsDPSetPrimColor(0, 0, 0xFF, 0xAD, 0xAD, 0x00),
    gsSPEndDisplayList(),
};

Gfx g_atk_effect_xlu_orange_dl[3] = {
    gsSPDisplayList(g_atk_effect_xlu_prim_dl),
    gsDPSetPrimColor(0, 0, 0xFF, 0x6B, 0x00, 0x00),
    gsSPEndDisplayList(),
};
// clang-format on

void atk_effect_level_2_kunai_1_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 0);
}

void atk_effect_level_2_kunai_2_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 1);
}

void atk_effect_level_2_kunai_3_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 2);
}

void atk_effect_level_2_kunai_air_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 3);
}

void atk_effect_level_3_kunai_1_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 0);
}

void atk_effect_level_3_kunai_2_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 1);
}

void atk_effect_level_3_kunai_3_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 2);
}

void atk_effect_level_3_kunai_air_start(Task *task, unsigned char kind)
{
    atk_effect_kunai_slash_start(task, kind, 3);
}

void atk_effect_kunai_slash_start(Task *task, unsigned char kind, int slot)
{
    Task *player = task->PAplayer;
    Task *attack;
    ObjSolid *head;
    ObjSolid *part;
    unsigned char *color;
    int i;
    int level_2 = kind >= ATK_KIND_LEVEL_2_KUNAI_1 && kind <= ATK_KIND_LEVEL_2_KUNAI_AIR;
    unsigned char yellow[4] = { 0xFF, 0xFF, 0x73 };
    unsigned char pink[4] = { 0xFF, 0xFF, 0x00, 0x66 };
#ifndef JAPAN_0
    unsigned char hit_kinds[3] = { HIT_KIND_PL_BLADE_1, HIT_KIND_PL_BLADE_2, HIT_KIND_PL_BLADE_3 };
#endif

    if (atk_main_count(task, kind) >= 3) {
        return;
    }

    attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
    if (attack == NULL) {
        return;
    }

    head = obj_alloc_back(attack, 2, 1);
    if (head != NULL) {
        head->sx = head->sy = head->sz = 1.0f;
    } else {
        attack->PAquit = 1;
        return;
    }

    for (i = 0; i < 6; i++) {
        part = obj_alloc_back(attack, 2, 1);
        if (part != NULL) {
            atk_effect_kunai_slash_set_part(part, player);
            color = attack->PAsixpart_color(i);

            if (level_2) {
                atk_effect_copy_bytes_4(color, yellow);
            } else {
                atk_effect_copy_bytes_4(color, pink);
            }

            color[0] -= i * 37;
            pl_act_build_tint_dl(
                0, (Gfx *)part->work,
                level_2 ? (Gfx *)((unsigned int)g_atk_effect_xlu_yellow_dl | ANIME_GLIST_COPY)
                        : (Gfx *)((unsigned int)g_atk_effect_xlu_pink_dl | ANIME_GLIST_COPY),
                0, 0, 0, color[1], color[2], color[3], color[0]);
        } else {
            attack->PAquit = 1;
            break;
        }
    }

    if (i < 6) {
        attack->PAquit = 1;
        return;
    }

    attack->PAplayer = player;
    attack->PAkind = kind;
    attack->PAstate = 0;

#ifdef JAPAN_0
    atk_effect_set_col(attack, HIT_FLAG_ATK, -1, HIT_KIND_PL_BLADE_1, level_2 ? 5.0f : 7.5f, 0, 0);
#else
    atk_effect_set_col(attack, HIT_FLAG_ATK, -1, hit_kinds[g_save.weapon_level[CHR_SAS]],
                       level_2 ? 5.0f : 7.5f, 0, 0);
#endif

    if (slot == 0 || slot == 3) {
        player->Pcontrol->effect_tasks[0] = attack;
    }
    if (slot == 1) {
        player->Pcontrol->effect_tasks[1] = attack;
    }
    if (slot == 2) {
        player->Pcontrol->effect_tasks[2] = attack;
    }
}

void atk_effect_kunai_slash_set_part(ObjSolid *obj, Task *task)
{
    tsk_set_solid(obj, ANIME_MODEL(g_sasuke_kunai_slash_dl),
                  (Gfx *)((unsigned int)(Gfx *)obj->work | ANIME_GLIST_COPY), 0.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 0.0f, ANGLE_BILLBOARD, ANGLE_BILLBOARD, ANGLE_BILLBOARD, 0,
                  WAVE_SASUKE, g_sys->common_wave_no);
    obj->SegWave[1].data = g_pl_change_model_wave_addrs[task->Pjoypad];
    obj->header.pri = 7;
}

void atk_effect_kunai_slash_end(Task *task, int action)
{
    Task *player = task;
    Task *attack;

    action &= 3;

    if (action == 0 || action == 3) {
        attack = player->Pcontrol->effect_tasks[0];
    }
    if (action == 1) {
        attack = player->Pcontrol->effect_tasks[1];
    }
    if (action == 2) {
        attack = player->Pcontrol->effect_tasks[2];
    }

    if (attack != NULL) {
        attack->PAstate++;

        if (action == 0 || action == 3) {
            player->Pcontrol->effect_tasks[0] = NULL;
        }
        if (action == 1) {
            player->Pcontrol->effect_tasks[1] = NULL;
        }
        if (action == 2) {
            player->Pcontrol->effect_tasks[2] = NULL;
        }
    }
}

void atk_effect_level_2_kunai_1_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_2_kunai_2_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_2_kunai_3_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_2_kunai_air_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_3_kunai_1_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_3_kunai_2_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_3_kunai_3_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_level_3_kunai_air_main(Task *task, ObjSolid *obj)
{
    atk_effect_kunai_slash_step(task);
}

void atk_effect_kunai_slash_step(Task *task)
{
    ObjSolid *part = (ObjSolid *)task->obj_head;
    int i = 0;
    int gone = 0;
    int kind = task->PAkind;
    int level_2 = kind >= ATK_KIND_LEVEL_2_KUNAI_1 && kind <= ATK_KIND_LEVEL_2_KUNAI_AIR;
    unsigned char *color;

    switch (task->PAstate) {
        case 0:
            atk_effect_copy_pos((ObjSolid *)part->header.next, part);
            break;

        case 1:
            part = (ObjSolid *)part->header.next;
            while (part != NULL) {
                color = task->PAsixpart_color(i);
                if (atk_effect_lower_byte(color, 12, 0)) {
                    gone++;
                }

                pl_act_build_tint_dl(
                    0, (Gfx *)part->work,
                    level_2 ? (Gfx *)((unsigned int)g_atk_effect_xlu_yellow_dl | ANIME_GLIST_COPY)
                            : (Gfx *)((unsigned int)g_atk_effect_xlu_pink_dl | ANIME_GLIST_COPY),
                    0, 0, 0, color[1], color[2], color[3], color[0]);
                part->sx += 0.025f;
                part->sy = part->sz = part->sx;
                i++;
                part = (ObjSolid *)part->header.next;
            }

            if (gone == 6) {
                task->PAquit = 1;
            }
            break;
    }
}

void atk_effect_windup_cam_start(Task *task, unsigned char kind)
{
    atk_effect_cam_flash_start(task, kind, 0);
}

void atk_effect_windup_cam_prone_start(Task *task, unsigned char kind)
{
    atk_effect_cam_flash_start(task, kind, 1);
}

void atk_effect_cam_flash_start(Task *task, unsigned char kind, int unused)
{
    Task *attack;
    Obj *obj;
    Task *player = task->PAplayer;
    unsigned char *color;
    Gfx *setup;
    unsigned char colors[7] = { 0xFF, 0xFF, 0xF5, 0xDE, 0xFF, 0xE8, 0x82 };

    attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
    if (attack != NULL) {
        obj = obj_alloc_back(attack, 2, 1);
        if (obj != NULL) {
            atk_effect_cam_flash_set_model(attack, player);
            color = attack->PAwindup_cam_color;
            atk_effect_copy_bytes_7(color, colors);
            setup = (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_COPY);
            pl_act_build_tint_dl(1, (Gfx *)&attack->PAwindup_cam_list, setup, color[1], color[2],
                                 color[3], color[4], color[5], color[6], color[0]);
        } else {
            attack->PAquit = 1;
            return;
        }

        attack->PAplayer = player;
        attack->PAkind = kind;
        attack->PAstate = 0;
    }
}

void atk_effect_cam_flash_set_model(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;

    atk_effect_setup_obj_list(model, &g_atk_effect_cam_flash_model, 2,
                              (Gfx *)&attack->PAwindup_cam_list);
    model->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
}

// clang-format off
void atk_effect_windup_cam_main(Task *task, Obj *obj) { atk_effect_cam_flash_step(task, 20.319f, 104.1405f, 76.0522f, 12.0f, 0); }

// clang-format on

// clang-format off
void atk_effect_windup_cam_prone_main(Task *task, ObjSolid *obj) { atk_effect_cam_flash_step(task, -22.9647f, 104.1502f, 38.3918f, 10.0f, 0x300); }

// clang-format on

void atk_effect_cam_flash_step(Task *task, float x, float y, float z, float frame,
                               unsigned short rot_x)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned char *color;
    Gfx *list;
    int pad;
    Task *player = task->PAplayer;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;

    switch (task->PAstate) {
        case 0:
#ifndef JAPAN_0
            if (player->Pstate < PL_STATE_WINDUP_CAM
                || player->Pstate >= PL_STATE_MINI_EBISU_START) {
                PRINTF(("**** kcam flash quit ****\n"));
                task->PAquit = 1;
            }
#endif

            if (pl_model->time >= frame) {
                atk_effect_place_offset(pl_model, model, x, y, z);
                atk_effect_copy_scale(pl_model, model);
                model->rx = rot_x;
                model->ry = player->Pangle;
                model->rz = 0;

                task->PAstate++;
                fade_start_color_timed(task, 0xE0, 0xE0, 0xE0, 2, 0, 5);
                SdSet2(0x207);
                player->hit_kind = HIT_KIND_PL_CAMERA;
            }
            break;

        case 1:
            color = task->PAwindup_cam_color;
            if (atk_effect_lower_byte(color, 0x18, 0)) {
                task->PAquit = 1;
                task->PAstate++;
            }

            list = (Gfx *)&task->PAwindup_cam_list;
            pl_act_build_tint_dl(
                1, list, (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_COPY),
                color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
            break;

        case 2:
            break;
    }
}

void atk_effect_firecracker_bomb_start(Task *task, unsigned char kind)
{
    atk_effect_bomb_start(task, kind, 0);
}

void atk_effect_firecracker_bomb_air_start(Task *task, unsigned char kind)
{
    atk_effect_bomb_start(task, kind, 0);
}

void atk_effect_firecracker_bomb_prone_start(Task *task, unsigned char kind)
{
    atk_effect_bomb_start(task, kind, 0);
}

void atk_effect_bomb_start(Task *task, unsigned char kind, int unused)
{
    int count;
    Obj *obj;
    Task *player = task->PAplayer;
    Task *attack;

    count = atk_main_count(task, ATK_KIND_FIRECRACKER_BOMB)
          + atk_main_count(task, ATK_KIND_FIRECRACKER_BOMB_AIR)
          + atk_main_count(task, ATK_KIND_FIRECRACKER_BOMB_PRONE);
    if (count < 3) {
        attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
        if (attack != NULL) {
            obj = obj_alloc_back(attack, 2, 3);
            if (obj == NULL) {
                attack->PAquit = 1;
                return;
            }

            atk_effect_bomb_set_model(attack, player);
            attack->PAplayer = player;
            attack->PAkind = kind;
            attack->PAstate = 0;
        }
    }
}

void atk_effect_bomb_set_model(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;

    tsk_set_solid(model, (unsigned int)g_sasuke_hanabi_bakudan + ANIME_KIND_ANIME,
                  (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 0.0f,
                  0.0f, 0.0f, 0.0f, 0.0f, 0.0f, pl_model->rx, pl_model->ry, pl_model->rz, 0,
                  WAVE_SASUKE, g_sys->common_wave_no);
    model->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
    model->header.pri = 7;
    atk_effect_shadow_set_model((ObjSolid *)model->header.next->next, 3);
}

void atk_effect_firecracker_bomb_main(Task *task, ObjSolid *obj)
{
    atk_effect_bomb_step(task, 0.0f, 125.3f, 75.13f);
}

void atk_effect_firecracker_bomb_air_main(Task *task, ObjSolid *obj)
{
    atk_effect_bomb_step(task, 0.0f, 125.3f, 75.13f);
}

void atk_effect_firecracker_bomb_prone_main(Task *task, ObjSolid *obj)
{
    atk_effect_bomb_step(task, 0.0f, 125.3f, 75.13f);
}

void atk_effect_bomb_step(Task *task, float x, float y, float z)
{
    Task *base = task;
    ObjSolid *model = (ObjSolid *)base->obj_head;
    Task *player = base->PAplayer;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    ObjSolid *third = (ObjSolid *)model->header.next->next;
    unsigned char *color;
    float square;
    Gfx *list;
    float vel_x;
    float vel_y;
    float vel_z;
    ColHit ray;
    Vec3f ahead;

    switch (base->PAstate) {
        case 0:
            pl_change_add_ryo(-1);
            atk_effect_copy_scale(pl_model, model);
            atk_effect_place_offset(pl_model, model, x, y, z);
            atk_effect_set_col(base, HIT_FLAG_ATK, -1, HIT_KIND_PL_BOMB, 30, 0, 0);

            vel_x = player->Pvel_x;
            vel_y = player->Pvel_y + 5.0f;
            vel_z = player->Pvel_z + 3.0f;
            solid_atari_rotate(pl_model->rx, pl_model->ry, pl_model->rz, &vel_x, &vel_y, &vel_z);

            base->PAvel.x = vel_x;
            base->PAvel.y = vel_y;
            base->PAvel.z = vel_z;
            base->PAcount = 90;
            base->PAstate++;

            atk_effect_shadow_put(model, third);
            break;

        case 1:
            if (--base->PAcount <= 0) {
                base->PAquit = 1;
                break;
            }

            base->PAvel.y += -PL_GRAVITY;
            model->tx += base->PAvel.x;
            model->ty += base->PAvel.y;
            model->tz += base->PAvel.z;

            if (base->hit != NULL) {
                base->PAstate++;
                break;
            }

            ahead.x = base->PAvel.x;
            ahead.y = base->PAvel.y;
            ahead.z = base->PAvel.z;

            math_normalize(&ahead);
            ahead.x *= 30.0f * model->sx;
            ahead.y *= 30.0f * model->sy;
            ahead.z *= 30.0f * model->sz;
            ahead.x += model->tx;
            ahead.y += model->ty;
            ahead.z += model->tz;

            ray = vram_cast(ahead.x, ahead.y, ahead.z, base->PAvel.x, base->PAvel.y, base->PAvel.z);
            if (ray.result == COL_HIT) {
                model->tx += ray.hit_x;
                model->ty += ray.ans_y;
                model->tz += ray.hit_z;
                base->PAstate++;
                break;
            }

            atk_effect_shadow_put(model, third);
            break;

        case 2:
            sd_location_play_solid_yaw_range(0x104, (AnimeCamera *)g_cam_obj->AModel, model,
                                             500.0f);
            atk_effect_bomb_burst(task);
            third->hidden = 1;
            base->atk_radius = 100;
            base->PAstate++;
            task->PAbomb_growth = 0.0f;
            break;

        case 3: {
            ObjSolid *next;

            color = task->PAbomb_color;
            task->PAbomb_growth += 0.3f;
            square = task->PAbomb_growth * task->PAbomb_growth;
            model->sx += 0.01f * square;

            if (0.15f < model->sx) {
                model->sx = 0.15f;
                base->PAstate++;
            }

            next = (ObjSolid *)model->header.next;
            model->sy = model->sz = model->sx;
            next->sx = next->sy = next->sz = model->sx;
            list = (Gfx *)&task->PAbomb_list;
            pl_act_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, color[1], color[2],
                                 color[3], color[0]);
            break;
        }

        case 4:
            color = task->PAbomb_color;
            if (atk_effect_lower_byte(color, 0x18, 0)) {
                base->PAquit = 1;
            } else {
                ObjSolid *next = (ObjSolid *)model->header.next;

                model->sx += 0.002f;
                model->sy = model->sz = model->sx;
                next->sx = next->sy = next->sz = model->sx;
                color[2] = color[3] = color[1] -= 12;
            }

            list = (Gfx *)&task->PAbomb_list;
            pl_act_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, color[1], color[2],
                                 color[3], color[0]);
            break;
    }
}

void atk_effect_bomb_burst(Task *task)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *second = (ObjSolid *)head->header.next;
    Task *player;
    ObjSolid *model;
    int i;
    unsigned char tint[4] = { 0xFF, 0x80, 0x80, 0x80 };
    unsigned char *color;

    player = task->PAplayer;
    model = head;

    for (i = 0; i < 2; i++) {
        model->SegWave[1].wave_no = WAVE_SASUKE;
        model->SegWave[0].wave_no = 0;
        model->SegWave[2].wave_no = g_sys_real.common_wave_no;

        wave_uty_set_solid_segments(model);
        model->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
        model->AModel = ANIME_MODEL(g_sasuke_hanabi_bakudan_blast_dl);
        model->init_glist = (Gfx *)((unsigned int)&task->PAbomb_list | ANIME_GLIST_COPY);
        model->sx = model->sy = model->sz = 0.025f;
        model->rx = model->ry = model->rz = 0;
        model = (ObjSolid *)model->header.next;
    }

    second->tx = head->tx;
    second->ty = head->ty;
    second->tz = head->tz;
    second->rx = ANGLE_HALF;

    color = task->PAbomb_color;
    atk_effect_copy_bytes_4(color, tint);
    pl_act_build_tint_dl(0, (Gfx *)&task->PAbomb_list, g_atk_main_xlu_env_dl, 0, 0, 0, color[1],
                         color[2], color[3], color[0]);
}

void atk_effect_charge_sparkle_start(Task *task, unsigned char kind)
{
    Task *player = task->PAplayer;
    Task *attack;
    Obj *obj;
    unsigned char *color;
    int i;
    unsigned char colors[3][7] = { { 0xFF, 0xFF, 0xF5, 0xB8, 0xFF, 0xFA, 0x24 },
                                   { 0xFF, 0xFF, 0xF5, 0xB8, 0xFF, 0xFA, 0x24 },
                                   { 0xFF, 0xFF, 0xF5, 0xB8, 0xFF, 0xFA, 0x24 } };
    Gfx *setup;

    if (atk_main_count(task, ATK_KIND_CHARGE_SPARKLE) != 0) {
        PRINTF(("TAMEKIRA EXIST!![%d]\n", atk_main_count(task, ATK_KIND_CHARGE_SPARKLE)));
        return;
    }

    for (i = 0; i < 3; i++) {
        attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
        if (attack == NULL) {
            PRINTF(("**** TAMEKIRA QUIT 0 ****\n"));
            return;
        }

        obj = obj_alloc_back(attack, 2, 1);
        if (obj == NULL) {
            PRINTF(("**** TAMEKIRA QUIT 1 ****\n"));
            attack->PAquit = 1;
            return;
        }

        atk_effect_charge_sparkle_set_model(attack, player, i);
        color = attack->PAcharge_sparkle_color;
        atk_effect_copy_bytes_7(color, colors[i]);
        setup =
            (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        pl_act_build_tint_dl(1, (Gfx *)&attack->PAcharge_sparkle_list, setup, color[1], color[2],
                             color[3], color[4], color[5], color[6], color[0]);
        Adm_atk_init(attack, task, kind);
        attack->PAindex = i;
    }
}

void atk_effect_charge_sparkle_set_model(Task *attack, Task *player, int index)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    unsigned int ids[3] = { (unsigned int)g_effect_uni_tamekira_1 + ANIME_KIND_ANIME,
                            (unsigned int)g_effect_uni_tamekira_2 + ANIME_KIND_ANIME,
                            (unsigned int)g_effect_uni_tamekira_3 + ANIME_KIND_ANIME };

    tsk_set_solid(model, ids[index],
                  (Gfx *)((unsigned int)&attack->PAcharge_sparkle_list | ANIME_GLIST_RELOAD
                          | ANIME_GLIST_COPY),
                  0.0f, 0.0f, 0.0f, pl_model->tx, pl_model->ty, pl_model->tz, pl_model->rx,
                  pl_model->ry, pl_model->rz, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT);
    model->header.pri = 7;
}

void atk_effect_charge_sparkle_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    int level = player->Pcontrol->charge_level;
    unsigned char *color;
    float heights[4] = { 50.0f, 50.0f, 30.0f, 70.0f };
    unsigned char flash[7] = { 0xFF, 0xF7, 0xBA, 0x00, 0xE6, 0x8C, 0x00 };
    unsigned short spins[3] = { 0x1C, 8, 0x10 };
    unsigned short turns[3] = { 0x24, 0xC, 0x14 };

    switch (task->PAstate) {
        case 0:
            if (level == 3) {
                task->PAstate = 1;
                return;
            }

            if (level == 0) {
                task->PAstate = 3;
                return;
            }

            atk_effect_advance_anim(obj, 0.5f);

            // clang-format off
            obj->ry += (level == 2) ? spins[task->PAindex] : 0; obj->ry &= ANGLE_MASK;
            // clang-format on

            if (pl_model->sx - obj->sx > 0.01f) {
                obj->sx += 0.01f;
            } else {
                obj->sx = pl_model->sx;
            }

            obj->sy = obj->sz = obj->sx;
            task->PAcount++;
#ifdef EUROPE
            if (task->PAcount % 25 == 0) {
                if (task->PAcount / 25 & 1) {
#else
            if (task->PAcount % 30 == 0) {
                if (task->PAcount / 30 & 1) {
#endif
                    SdSet2(0x24D);
                } else {
                    SdSet2(0x24E);
                }
            }
            break;

        case 1:
            color = task->PAcharge_sparkle_color;
            task->PAcount++;
            if (task->PAcount >= 4) {
                atk_effect_copy_bytes_7(color, flash);
                task->PAstate = 2;
            } else {
                color[1] -= 2;
                color[2] -= 14;
                color[3] -= 46;
                color[4] -= 6;
                color[5] -= 27;
                color[6] -= 9;
            }

            obj->sx += 0.002f;
            obj->sy = obj->sz = obj->sx;
            obj->ry += turns[task->PAindex];
            obj->ry &= ANGLE_MASK;
            break;

        case 2:
            color = task->PAcharge_sparkle_color;
            if (atk_effect_lower_byte(color, 0x20, 0)) {
                task->PAquit = 1;
            }

            obj->sx += 0.002f;
            obj->sy = obj->sz = obj->sx;
            obj->ry += turns[task->PAindex];
            obj->ry &= ANGLE_MASK;
            break;

        case 3:
            color = task->PAcharge_sparkle_color;
            if (atk_effect_lower_byte(color, 0x20, 0)) {
                task->PAquit = 1;
                break;
            }

            obj->sx -= 0.002f;
            obj->sy = obj->sz = obj->sx;
            color[1] = color[2] = color[3] = 0x60;
            break;
    }

    color = task->PAcharge_sparkle_color;
    atk_effect_copy_pos(pl_model, obj);
    obj->ty += heights[player->Pcharacter] * pl_model->sx;
    pl_act_build_tint_dl(
        1, (Gfx *)&task->PAcharge_sparkle_list,
        (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
}

void atk_effect_flame_koban_start(Task *task, unsigned char kind)
{
    Task *attack = atk_main_koban_throw(task, kind);

    if (attack != NULL) {
        atk_effect_fire_ring_start(attack);
    } else {
        PRINTF(("**** FIRE QUIT 00 ****\n"));
    }
}

void atk_effect_flame_koban_fly(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ColHit ray;
    unsigned char *alpha;

    if (++task->PAcount >= 60 || task->PAplayer->Pcharacter != CHR_GOE) {
        task->PAquit = 1;
        return;
    }

    switch (task->PAstate) {
        case 0:
            ray = vram_cast(obj->tx, obj->ty, obj->tz, task->PAfire_dir_x, task->PAfire_dir_y,
                            task->PAfire_dir_z);
#ifdef JAPAN_0
            if (task->hit != NULL || ray.result == COL_HIT) {
#else
            if (task->PAcount != 1 && (task->hit != NULL || ray.result == COL_HIT)) {
#endif

                if (ray.result == COL_HIT) {
                    obj->tx += ray.hit_x;
                    obj->ty += ray.ans_y;
                    obj->tz += ray.hit_z;
                }
                atk_effect_flame_koban_burst(task, player);
                task->hit_flags &= ~HIT_FLAG_ATK;
                sd_location_play_solid_yaw_range(0x29A, g_cam_main_cam, obj, 800.0f);
                task->PAstate = 1;
            } else {
                obj->tx += task->PAvel.x;
                obj->ty += task->PAvel.y;
                obj->tz += task->PAvel.z;
                task->PAfire_roll = (task->PAfire_roll + 0x80) & ANGLE_MASK;
                atk_effect_face_dir(obj, task->PAfire_dir_x, task->PAfire_dir_y, task->PAfire_dir_z,
                                    task->PAfire_roll);
                atk_effect_fire_glow_update(task, player, 0);
            }
            break;

        case 1:
            atk_main_frames_step_model(obj, 10);
            alpha = &task->PAfire_alpha;
            if (atk_effect_lower_byte(alpha, 16, 0)) {
                task->PAquit = 1;
            }

            pl_act_build_tint_dl(0, (Gfx *)&task->PAfire_list, g_atk_main_xlu_env_dl, 0, 0, 0, 0, 0,
                                 0, *alpha);
            break;
    }
}

void atk_effect_flame_koban_burst(Task *attack, Task *player)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    unsigned char *alpha = &attack->PAfire_alpha;

    tsk_set_solid(model, ANIME_MODEL(g_effect_uni_explosion_dl),
                  (Gfx *)((unsigned int)&attack->PAfire_list | ANIME_GLIST_COPY), 0.2f, 0.2f, 0.2f,
                  model->tx, model->ty, model->tz, ANGLE_BILLBOARD, ANGLE_BILLBOARD,
                  ANGLE_BILLBOARD, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT);
    atk_main_frames_start(model, 10, g_atk_effect_flame_koban_burst_anim);
    model->header.pri = 7;
    *alpha = 0xFF;
    pl_act_build_tint_dl(0, (Gfx *)&attack->PAfire_list, g_atk_main_xlu_env_dl, 0, 0, 0, 0, 0, 0,
                         *alpha);

    model->tx -= attack->PAvel.x;
    model->ty -= attack->PAvel.y + 15.0f;
    model->tz -= attack->PAvel.z;
}

void atk_effect_fire_glow_update(Task *attack, Task *player, int mode)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *glow = (ObjSolid *)model->header.next;

    switch (mode) {
        case 0:
            if (glow == NULL) {
                glow = (ObjSolid *)obj_alloc_back(attack, 2, 1);
                if (glow == NULL) {
                    return;
                }

                atk_effect_fire_glow_set_model(attack, player, glow);
                pl_act_build_tint_dl(0, (Gfx *)&attack->PAfire_list, g_atk_main_xlu_env_dl, 0, 0, 0,
                                     0, 0, 0, 0x68);
            }

            atk_effect_copy_pos(model, glow);
            atk_effect_copy_rot(model, glow);
            break;

        case 1:
            glow->hidden = 1;
            break;
    }
}

void atk_effect_fire_glow_set_model(Task *attack, Task *player, ObjSolid *glow)
{
    tsk_set_solid(glow, ANIME_MODEL(g_goemon_fire_ring_dl),
                  (Gfx *)((unsigned int)&attack->PAfire_list | ANIME_GLIST_COPY), 0.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 0.0f, 0, 0, 0, 0, WAVE_GOEMON, WAVE_ITEM_EFFECT);
    glow->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
    glow->header.pri = 7;
    glow->sx = glow->sz = glow->sy = 0.125f;
}

void atk_effect_fire_ring_start(Task *task)
{
    Task *effect = tsk_create_last_from(task, atk_effect_fire_ring_main, 0);

    if (effect == NULL) {
        PRINTF(("**** FIRE RING QUIT 0 ****\n"));
        return;
    }

    if (obj_alloc_back(effect, 2, 4) == NULL) {
        PRINTF(("**** FIRE RING QUIT 1 ****\n"));
        task->PAquit = 1;
        return;
    }

    effect->PAstate = 0;
    effect->PAindex = 0;
    effect->PAcount = 0;
    effect->PAplayer = task->PAplayer;
    effect->PAring_parent = task;
}

void atk_effect_fire_ring_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    Task *parent = task->PAring_parent;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;
    ObjSolid *model = obj;
    unsigned char *alpha;
    int i;

    atk_effect_fire_ring_fade(task);

    if (parent->PAstate != 0) {
        return;
    }

    alpha = task->PAring_alpha;

    for (i = 0; i < 4; i++) {
        if (alpha[i] == 0) {
            break;
        }

        model = (ObjSolid *)model->header.next;
    }

    if (model == NULL) {
        PRINTF(("RING next null\n"));
        return;
    }

    task->PAcount++;
    if (task->PAcount < 3) {
        return;
    }

    task->PAcount = 0;
    model->header.pri = 10;
    tsk_set_solid(model, ANIME_MODEL(g_goemon_fire_effect_dl),
                  (Gfx *)((unsigned int)(Gfx *)model->work | ANIME_GLIST_COPY), 0.25f, 0.25f, 0.25f,
                  0.0f, 0.0f, 0.0f, 0, 0, 0, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT);
    atk_main_frames_start(model, 9, g_atk_effect_ring_anim);
    model->SegWave[1].wave_no = WAVE_GOEMON;
    model->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
    atk_effect_copy_pos(parent_model, model);
    atk_effect_copy_rot(parent_model, model);
    alpha[i] = 0xF0;
    pl_act_build_tint_dl(0, (Gfx *)model->work, g_atk_effect_xlu_orange_dl, 0, 0, 0, 0xF5, 0x0D, 0,
                         0xF0);
}

void atk_effect_fire_ring_fade(Task *task)
{
    unsigned char *alpha = task->PAring_alpha;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    int i;

    for (i = 0; i < 4; i++) {
        if (alpha[i] != 0) {
            model->sx += 0.01f;
            model->sy = model->sz = model->sx;
            atk_effect_lower_byte(&alpha[i], 26, 0);
            pl_act_build_tint_dl(0, (Gfx *)model->work, g_atk_effect_xlu_orange_dl, 0, 0, 0, 0xF5,
                                 0x0D, 0, alpha[i]);
        }

        model = (ObjSolid *)model->header.next;
    }
}

void atk_effect_nop_start(Task *task, unsigned char kind) {}

void atk_effect_nop_main(Task *task, Obj *obj) {}

void atk_effect_nop(void) {}

void atk_effect_nop_2(void) {}

void atk_effect_level_2_sword_shield_start(Task *task, unsigned char kind)
{
    atk_effect_sword_shield_start(task, kind, 1);
}

void atk_effect_level_3_sword_shield_start(Task *task, unsigned char kind)
{
    atk_effect_sword_shield_start(task, kind, 0);
}

void atk_effect_sword_shield_start(Task *task, unsigned char kind, int tint)
{
    Task *player = task->PAplayer;
    Task *attack;
    int i;

    if (atk_main_count(task, kind) != 0) {
        return;
    }

    for (i = 0; i < 2; i++) {
        attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
        if (attack == NULL) {
            PRINTF(("**** SHIELD QUIT 0 ****\n"));
            return;
        }

        Adm_atk_init(attack, task, kind);

        if (obj_alloc_back(attack, 2, 1) == NULL) {
            PRINTF(("**** SHIELD QUIT 1 ****\n"));
            attack->PAquit = 1;
            return;
        }

        atk_effect_sword_shield_set_model(attack, player, i, tint);
        attack->PAindex = i;

        if (i == 0) {
            attack->hit_flags = HIT_FLAG_HITTABLE;
            attack->width = 45;
            attack->height = 200;
            attack->offset_y = 0;
            attack->offset_z = 40;
        }
    }

    attack = tsk_create_last_from(attack, atk_effect_sword_shield_side_main, 0);
    if (attack == NULL) {
        PRINTF(("**** SHIELD QUIT 2 ****\n"));
        return;
    }

    Adm_atk_init(attack, task, 0);

    if (obj_alloc_back(attack, 2, 1) == NULL) {
        PRINTF(("**** SHIELD QUIT 2 ****\n"));
        attack->PAquit = 1;
        return;
    }

    attack->PAindex = 2;
    attack->hit_flags = HIT_FLAG_HITTABLE;
    attack->width = 45;
    attack->height = 200;
    attack->offset_y = 0;
    attack->offset_z = 0;
}

void atk_effect_sword_shield_set_model(Task *attack, Task *player, int index, int tint)
{
    ObjSolid *model = (ObjSolid *)attack->obj_head;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    unsigned int ids[2] = { (unsigned int)g_yae_ken_shield_1 + ANIME_KIND_ANIME,
                            (unsigned int)g_yae_ken_shield_2 + ANIME_KIND_ANIME };
    unsigned char tints[2][2][7] = { { { 0x20, 0xF2, 0xFC, 0xFF, 0x8A, 0xDE, 0xFC },
                                       { 0x20, 0x96, 0xE6, 0xFF, 0x00, 0xB3, 0xFF } },
                                     { { 0x20, 0xF5, 0xFF, 0xE0, 0xA8, 0xFF, 0x57 },
                                       { 0x20, 0xAB, 0xFF, 0x8A, 0x94, 0xFF, 0x00 } } };
    unsigned char *color;

    model->header.pri = 10;
    tsk_set_solid(
        model, ids[index],
        (Gfx *)((unsigned int)&attack->PAshield_list | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        pl_model->sx, pl_model->sy, pl_model->sz, pl_model->tx, pl_model->ty, pl_model->tz,
        pl_model->rx, pl_model->ry, pl_model->rz, 0, WAVE_EFFECT_UNI, WAVE_ITEM_EFFECT);

    if (index == 1) {
        atk_main_frames_start(model, 9, g_atk_effect_sword_shield_anim);
    }

    model->SegWave[1].wave_no = WAVE_YAE;
    model->SegWave[1].data = g_pl_change_model_wave_addrs[player->Pjoypad];
    color = model->Oshield_color;
    atk_effect_copy_bytes_7(color, tints[!tint][index]);
    pl_act_build_tint_dl(
        1, (Gfx *)&attack->PAshield_list,
        (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
}

void atk_effect_level_2_sword_shield_main(Task *task, ObjSolid *obj)
{
    atk_effect_sword_shield_step(task);
}

void atk_effect_level_3_sword_shield_main(Task *task, ObjSolid *obj)
{
    atk_effect_sword_shield_step(task);
}

void atk_effect_sword_shield_step(Task *task)
{
    Task *player = task->PAplayer;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    unsigned char *color;
    float scales[2] = { 1.0f, 2.0f };

#ifndef JAPAN_0
    if (g_stats.health <= 0) {
        PRINTF(("**** shield delete\n"));
        task->PAquit = 1;
        model->hidden = 1;
        return;
    }
#endif

    switch (task->PAstate) {
        case 0:
            color = model->Oshield_color;
            if (atk_effect_raise_byte(color, 0x20, 0xC0)) {
                task->PAstate = 1;
            }
            break;

        case 1:
            if (!(g_sys_real.pl_controller[player->Pjoypad].btn_held_down & B_BUTTON)) {
                task->PAstate = 2;
            }

#ifndef JAPAN_0
            if (player->Pstate != PL_STATE_LEVEL_2_SWORD_SHIELD_HOLD
                && player->Pstate != PL_STATE_LEVEL_3_SWORD_SHIELD_HOLD) {
                task->PAstate = 2;
            }
#endif

            task->PAcount++;
            if (task->PAcount % 3 == 0) {
                SdSet2(0x214);
            }
            break;

        case 2:
            color = model->Oshield_color;
            if (atk_effect_lower_byte(color, 0x20, 0)) {
                task->PAquit = 1;
            }
            break;
    }

    color = model->Oshield_color;
    atk_effect_advance_anim(model, scales[task->PAindex]);
    atk_effect_copy_rot(pl_model, model);
    atk_effect_copy_pos(pl_model, model);

    pl_act_build_tint_dl(
        1, (Gfx *)&task->PAshield_list,
        (Gfx *)((unsigned int)g_atk_effect_xlu_prim_dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY),
        color[1], color[2], color[3], color[4], color[5], color[6], color[0]);
    atk_effect_sword_shield_check_hit((Task *)&task->next);
}

void atk_effect_sword_shield_side_main(Task *task, ObjSolid *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;

    atk_effect_copy_rot(pl_model, head);
    atk_effect_place_offset(pl_model, obj, -45.0f, 0.0f, 40.0f);
    atk_effect_sword_shield_check_hit(task);
}

void atk_effect_sword_shield_check_hit(Task *task)
{
    if (task->hit_by != NULL && task->hit_by->hit_kind == HIT_KIND_SHOT) {
        PRINTF(("shield defense\n"));
        SdSet2(0x23B);
    }

    task->hit_by = NULL;
    task->hit = NULL;
}

void atk_effect_backpack_start(Task *task, unsigned char kind)
{
    Task *attack;
    int i;

    if (atk_main_count(task, kind) < 2) {
        for (i = 0; i < 2; i++) {
            attack = tsk_create_last_from(task, g_atk_main_funcs[kind], 0);
            if (attack == NULL) {
                PRINTF((" BACKPACK QUIT 0 \n"));
                return;
            }

            if (obj_alloc_back(attack, 2, 7) == NULL) {
                PRINTF((" BACKPACK QUIT 1 \n"));
                attack->PAquit = 1;
                return;
            }

            Adm_atk_init(attack, task, kind);
            attack->PAindex = i;
        }
    }
}

void atk_effect_backpack_main(Task *task, Obj *obj)
{
    Task *player = task->PAplayer;
    ObjSolid *pl_model = (ObjSolid *)player->obj_head;
    ObjSolid *puff = (ObjSolid *)obj;
    unsigned char *alpha;
    Gfx *list;
    Vec3f offsets[2] = { { 15.0f, 58.0f, -17.0f }, { -15.0f, 58.0f, -17.0f } };
    int i;
    Vec3f *offset;

    switch (task->PAstate) {
        case 0:
            task->PAstate = 1;
            break;

        case 1:
            task->PAvel.y = (100.0f / 39 - player->Pvertical_speed) * -0.5f;
            atk_effect_backpack_step_puffs(task);

            if (player->Pvertical_speed < 0.0f || player->Pstate != PL_STATE_FLIGHT) {
                player->Pcontrol->jyutu_time = 0;
                SdSet2(0x14F | SD_SE_FADE_OUT);
                task->PAstate = 2;
                break;
            }

            alpha = task->PAbackpack_alpha;

            for (i = 0; i < 7; i++) {
                if (alpha[i] <= 0) {
                    break;
                }

                puff = (ObjSolid *)puff->header.next;
            }

            if (puff == NULL) {
                PRINTF(("BSMOKE next null\n"));
                break;
            }

            task->PAcount++;
            if (task->PAcount < 2) {
                break;
            }

            task->PAcount = 0;
            list = (Gfx *)puff->work;
            atk_effect_setup_obj_list(puff, &g_atk_effect_backpack_puff_model, 2, list);
            atk_effect_backpack_anim_start(puff, (PlAnim *)&task->PAbackpack_anim(i));
            offset = &offsets[task->PAindex];
            atk_effect_place_offset(pl_model, puff, offset->x, offset->y, offset->z);
            alpha[i] = 0xE8;
            pl_act_build_tint_dl(0, list, g_atk_main_xlu_env_dl, 0, 0, 0, 0xFF, 0xFF, 0xFF,
                                 alpha[i]);
            break;

        case 2:
            task->PAvel.y = -2.0f;

            if (atk_effect_backpack_step_puffs(task) == 7) {
                task->PAquit = 1;
            }
            break;
    }
}

int atk_effect_backpack_step_puffs(Task *task)
{
    ObjSolid *puff = (ObjSolid *)task->obj_head;
    int gone = 0;
    int i;
    unsigned char *alpha;

    for (i = 0; i < 7; i++) {
        alpha = &task->PAbackpack_alpha[i];
        puff->ty += task->PAvel.y;
        atk_effect_anim_step_seg_10(puff, (PlAnim *)&task->PAbackpack_anim(i));

        if (atk_effect_lower_byte(alpha, 16, 0)) {
            gone++;
        } else {
            puff->sx += 0.004f;
            puff->sy = puff->sz = puff->sx;
            pl_act_build_tint_dl(0, (Gfx *)puff->work, g_atk_main_xlu_env_dl, 0, 0, 0, 0xFF, 0xFF,
                                 0xFF, *alpha);
        }

        puff = (ObjSolid *)puff->header.next;
    }

    return gone;
}

void atk_effect_backpack_anim_start(ObjSolid *obj, PlAnim *anim)
{
    anim->frames = g_atk_effect_smoke_anim;
    anim->index = 0;
    anim->timer = -1;
    atk_effect_anim_step_seg_10(obj, anim);
}

void atk_effect_anim_step_seg_10(ObjSolid *obj, PlAnim *anim)
{
    atk_main_frames_step(obj, 10, anim->frames, &anim->index, &anim->timer);
}

void atk_effect_shadow_set_model(ObjSolid *obj, int draw_list)
{
    tsk_set_solid(obj, ANIME_MODEL(g_effect_uni_shadow_dl),
                  (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 0.0f,
                  0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, WAVE_EFFECT_UNI, g_sys->common_wave_no);
    obj->header.pri = draw_list;
}

void atk_effect_shadow_put(ObjSolid *src, ObjSolid *dst)
{
    ColHit ray;
    float scale;
    int hit;

    if (dst != NULL && src != NULL) {
        ray = vram_find_ground(src->tx, src->ty, src->tz);
        hit = ray.result;
        if (hit != 0 && ray.ans_y < 0.0f) {
            dst->hidden = 0;
            scale = src->sx;
            dst->sx = dst->sy = dst->sz = scale;
            dst->tx = src->tx;
            dst->ty = src->ty + ray.ans_y + 1.0;
            dst->tz = src->tz;
        } else {
            dst->hidden = 1;
        }
    }
}

void atk_effect_set_col(Task *task, int hit_flags, int hit_ref, int hit_kind, int atk_radius,
                        int atk_offset_y, int atk_offset_z)
{
    if (task != NULL) {
        task->hit_flags = hit_flags;
        task->hit_ref = hit_ref;
        task->hit_kind = hit_kind;
        task->atk_radius = atk_radius;
        task->atk_offset_y = atk_offset_y;
        task->atk_offset_z = atk_offset_z;
    }
}

void atk_effect_copy_pos(ObjSolid *src, ObjSolid *dst)
{
    if (src != NULL && dst != NULL) {
        dst->tx = src->tx;
        dst->ty = src->ty;
        dst->tz = src->tz;
    }
}

void atk_effect_copy_scale(ObjSolid *src, ObjSolid *dst)
{
    if (src != NULL && dst != NULL) {
        dst->sx = src->sx;
        dst->sy = src->sy;
        dst->sz = src->sz;
    }
}

void atk_effect_copy_rot(ObjSolid *src, ObjSolid *dst)
{
    if (src != NULL && dst != NULL) {
        dst->rx = src->rx;
        dst->ry = src->ry;
        dst->rz = src->rz;
    }
}

int atk_effect_raise_byte(unsigned char *value, unsigned char step, unsigned char target)
{
    if (step < target - *value) {
        *value += step;
        return 0;
    }

    *value = target;
    return 1;
}

int atk_effect_lower_byte(unsigned char *value, unsigned char step, unsigned char target)
{
    if (step < *value - target) {
        *value -= step;
        return 0;
    }

    *value = target;
    return 1;
}

void atk_effect_copy_bytes_4(unsigned char *dst, unsigned char *src)
{
    if (dst != NULL && src != NULL) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
}

void atk_effect_copy_bytes_7(unsigned char *dst, unsigned char *src)
{
    if (dst != NULL && src != NULL) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
    }
}

void atk_effect_nop_3(int unused0, int unused1, int unused2, int unused3) {}

int atk_effect_trail_objs(Task *task, int unused, float x, float y, float z)
{
    ObjSolid *head = (ObjSolid *)task->obj_head;
    ObjSolid *obj;
    Vec3f old[8];
    int i;

    for (obj = head, i = 0; obj != NULL; obj = (ObjSolid *)obj->header.next, i++) {
        old[i].x = obj->tx;
        old[i].y = obj->ty;
        old[i].z = obj->tz;
    }

    for (obj = (ObjSolid *)head->header.next, i = 0; obj != NULL;
         obj = (ObjSolid *)obj->header.next, i++) {
        obj->tx = old[i].x;
        obj->ty = old[i].y;
        obj->tz = old[i].z;
    }

    head->tx = x;
    head->ty = y;
    head->tz = z;
    return 0;
}

void Adm_atk_init(Task *attack, Task *holder, unsigned char kind)
{
    PRINTF(("**** Adm_atk_init Error ****\n"));
    attack->PAplayer = holder->PAplayer;
    attack->PAstate = 0;
    attack->PAindex = 0;
    attack->PAcount = 0;
    attack->PAkind = kind;
    attack->PAquit = 0;
    attack->PAquit_delay = 0;
    attack->PAholder = holder;
    attack->PAhoming_state = 0;
    attack->PAspawn_timer = 0;
}

void atk_effect_face_dir(ObjSolid *obj, float dir_x, float dir_y, float dir_z, unsigned short angle)
{
    Vec3f dir;

    // clang-format off
    dir.x = dir_x; dir.y = dir_y; dir.z = dir_z;
    // clang-format on
    math_tilt_rotation(&obj->rx, &dir, 0, angle, 0);
}

void atk_effect_place_offset(ObjSolid *base, ObjSolid *dst, float x, float y, float z)
{
    float off_x;
    float off_y;
    float off_z;

    // clang-format off
    off_x = x; off_y = y; off_z = z;
    // clang-format on
    solid_atari_rotate(base->rx, base->ry, base->rz, &off_x, &off_y, &off_z);
    off_x *= base->sx;
    off_y *= base->sy;
    off_z *= base->sz;

    dst->tx = base->tx + off_x;
    dst->ty = base->ty + off_y;
    dst->tz = base->tz + off_z;
}

int atk_effect_advance_anim(ObjSolid *obj, float step)
{
    obj->time += step;

    if (obj->time >= (*anime_get_frame_count)(obj)-1.0f) {
        obj->time -= (*anime_get_frame_count)(obj)-1.0f;
        return 1;
    }

    return 0;
}

void atk_effect_setup_obj(ObjSolid *obj, ObjSetup *setup, int mode)
{
    tsk_set_solid(obj, setup->id, setup->list, setup->scale_x, setup->scale_y, setup->scale_z,
                  setup->x, setup->y, setup->z, setup->rot_x, setup->rot_y, setup->rot_z,
                  setup->wave0, setup->wave1, setup->wave2 ? setup->wave2 : g_sys->common_wave_no);
    obj->header.pri = setup->draw_list;
}

void atk_effect_setup_obj_list(ObjSolid *obj, ObjSetup *setup, int mode, Gfx *list)
{
    atk_effect_setup_obj(obj, setup, mode);
    obj->init_glist = (Gfx *)(g_atk_effect_glist_flags[mode] | (unsigned int)list);
}
