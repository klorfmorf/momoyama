/*
 * Author: Masaru Moriwaki (possible)
 */

#include "enemy_tlb/steam.h"
#include "math_types.h"
#include "douchu/pl_act.h"
#include "douchu/pl_change.h"
#include "douchu/pl_init.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "files/enums.h"
#include "gfx/item_effect/item_effect.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_steam_fsmoke_spots_0[4] = {
    { -5.0f, -90.0f, -23.0f },
    { 4.0f, -90.0f, 5.0f },
    { -51.0f, -90.0f, 26.0f },
    { -62.0f, -90.0f, -8.0f },
};

Vec3f g_steam_fsmoke_spots_1[7] = {
    { -336.0f, -100.0f, -17.0f },
    { -270.0f, -100.0f, 92.0f },
    { -163.0f, -100.0f, 23.0f },
    { -54.0f, -100.0f, -93.0f },
    { 46.0f, -100.0f, -36.0f },
    { 153.0f, -100.0f, 58.0f },
    { 296.0f, -100.0f, -24.0f },
};

Vec3f g_steam_fsmoke_spots_2[5] = {
    { 88.0f, -88.0f, -14.0f },
    { 22.0f, -88.0f, -63.0f },
    { -16.0f, -88.0f, -10.0f },
    { -35.0f, -88.0f, 56.0f },
    { -110.0f, -88.0f, 4.0f },
};

Vec3f g_steam_fsmoke_spots_3[10] = {
    { -4.0f, -90.0f, -163.0f },
    { 65.0f, -90.0f, -166.0f },
    { 43.0f, -90.0f, -135.0f },
    { 6.0f, -90.0f, -82.0f },
    { 64.0f, -90.0f, -61.0f },
    { -3.0f, -90.0f, -19.0f },
    { -51.0f, -90.0f, 25.0f },
    { -14.0f, -90.0f, 109.0f },
    { 44.0f, -90.0f, 97.0f },
    { 3.0f, -90.0f, 185.0f },
};

Vec3f g_steam_fsmoke_spots_4[9] = {
    { -292.0f, -130.0f, -35.0f },
    { -325.0f, -130.0f, -1.0f },
    { -367.0f, -130.0f, -23.0f },
    { -221.0f, -130.0f, 25.0f },
    { -153.0f, -130.0f, -34.0f },
    { -24.0f, -130.0f, -42.0f },
    { 210.0f, -130.0f, 25.0f },
    { 272.0f, -130.0f, 16.0f },
    { 285.0f, -130.0f, -30.0f },
};

Vec3f g_steam_fsmoke_spots_5[14] = {
    { 639.0f, 140.0f, 10.0f },
    { 722.0f, 140.0f, 37.0f },
    { 733.0f, 140.0f, -56.0f },
    { 616.0f, 140.0f, -20.0f },
    { 574.0f, 140.0f, 54.0f },
    { 533.0f, 140.0f, -10.0f },
    { 405.0f, 140.0f, -16.0f },
    { 365.0f, 140.0f, -44.0f },
    { 343.0f, 140.0f, 2.0f },
    { 310.0f, 140.0f, 19.0f },
    { 110.0f, 140.0f, 20.0f },
    { 158.0f, 140.0f, -33.0f },
    { 12.0f, 140.0f, 46.0f },
    { 20.0f, 140.0f, -30.0f },
};

Vec3f *g_steam_fsmoke_spots[] = {
    g_steam_fsmoke_spots_0,
    g_steam_fsmoke_spots_1,
    g_steam_fsmoke_spots_2,
    g_steam_fsmoke_spots_3,
    g_steam_fsmoke_spots_4,
    g_steam_fsmoke_spots_5,
};

int g_steam_fsmoke_counts[] = { 4, 7, 5, 10, 9, 14 };
// clang-format on

void steam_hot_spring_init(Task *task, ObjSolid *obj)
{
    Task *steam;
    int i;

    for (i = 0; i < 3; i++) {
        steam = (*ene_util_create_child)(task, steam_init, ENE_CATEGORY_EFFECT);
        if (steam != NULL) {
            steam->file.file_id = FILE_STEAM_TLB;
            steam->file.data = (*wave_uty_get_addr)(FILE_STEAM_TLB);
        }
    }

    task->Etimer = 0;
    (*ene_util_set_pl)(task);
    (*tsk_chg)(steam_hot_spring_heal);
}

void steam_hot_spring_heal(Task *task, ObjSolid *obj)
{
    ObjSolid *player = task->Eplayer;

    if (699.0f <= player->tx && player->tx <= 777.0f && -323.0f <= player->tz
        && player->tz <= -245.0f) {
        if (g_pl_1->Pstate == PL_STATE_PRONE_IDLE || g_pl_1->Pstate == PL_STATE_CRAWL) {
            if (++task->Etimer == 180) {
                PRINTF(("１０秒たちました。\n"));
                (*pl_change_add_health)(40);
                PRINTF(("体力回復\n"));
                task->Etimer = 0;
            }
        } else {
            task->Etimer = 0;
        }
    } else {
        task->Etimer = 0;
    }
}

void steam_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_FILE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Etype2 = 1;
    (*ene_util_set_model_scaled)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    obj->header.pri = 4;
    obj->sx = obj->sy = obj->sz = 0.69f;

    (*ene_util_face_cam)(task);
    obj->tx = (*ene_util_rand)(78) + 699;
    obj->tz = (*ene_util_rand)(78) - 323;

    obj->ty = -8.0f;
    task->Esteam_alpha = 117 - (*ene_util_rand)(32);
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Esteam_alpha, 0xFF, 0xFF, 0xFF)
                | ANIME_GLIST_COPY);
    PRINTF(("湯気セット\n"));
    (*tsk_chg)(steam_rise);
}

void steam_rise(Task *task, ObjSolid *obj)
{
    int alpha = task->Esteam_alpha - 1;

    obj->ty += 0.1;
    obj->sx = obj->sy = obj->sz = obj->sx + 0.005;

    if (alpha < 2) {
        alpha = 1;
    }

    task->Esteam_alpha = alpha;
    (*ene_util_env_color_dl)(task, task->Esteam_alpha, 0xFF, 0xFF, 0xFF);

    if (task->Esteam_alpha < 2) {
        obj->tx = (*ene_util_rand)(78) + 699;
        obj->ty = -8.0f;
        obj->tz = (*ene_util_rand)(78) - 323;
        obj->sx = obj->sy = obj->sz = 0.69f;
        task->Esteam_alpha = 117 - (*ene_util_rand)(32);
        (*ene_util_env_color_dl)(task, task->Esteam_alpha, 0xFF, 0xFF, 0xFF);
    }
}

void steam_fsmoke_init(Task *task, ObjSolid *obj)
{
    int stage = task->Efood_smoke_stage;
    int count = g_steam_fsmoke_counts[stage];
    SteamSmokePuff *puffs;
    ObjSolid *node;
    int i;

    task->Efood_smoke_spot_stage = stage;
    task->Efood_smoke_count = count;
    PRINTF(("食い物の煙セット stage[%d]\n", stage));

    puffs = task->Efood_smoke_puffs =
        (*amem_alloc)(g_sys->memory_blocks, count * sizeof(SteamSmokePuff));
    if (puffs == NULL) {
        PRINTF(("FSMOKE BUFF: No memory.\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 1;

    for (i = 0; i < count; i++) {
        node = (*ene_util_add_model)(task, 6);
        if (node != NULL) {
            node->AModel = ANIME_MODEL(g_item_effect_smoke_dl);
            node->SegWave[0].file_id = 0;
            node->SegWave[1].file_id = 0;
            node->SegWave[2].file_id = FILE_ITEM_EFFECT;
            node->SegWave[3].data =
                node->SegWave[2].data - 0x0A000000 + (unsigned int)g_item_effect_tex_smoke_1;
            node->SegWave[4].data = 0;
            node->SegWave[5].data = 0;
            node->tx = g_steam_fsmoke_spots[stage][i].x;
            node->ty = g_steam_fsmoke_spots[stage][i].y;
            node->tz = g_steam_fsmoke_spots[stage][i].z;
            node->rx = ANGLE_BILLBOARD;
            node->ry = ANGLE_BILLBOARD;
            node->rz = ANGLE_BILLBOARD;
            node->header.pri = 4;
            node->sx = node->sy = node->sz = puffs[i].scale = 0.2f;

            puffs[i].alpha = 160;
            node->init_glist = (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(
                                           node, puffs[i].alpha, 0xC0, 0xC0, 0xC0)
                                       | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }
    }

    (*tsk_chg)(steam_fsmoke_main);
}

void steam_fsmoke_main(Task *task, ObjSolid *obj)
{
    SteamSmokePuff *puffs = task->Efood_smoke_puffs;
    int i = 0;
    ObjSolid *node = (ObjSolid *)obj->header.next;
    unsigned short stage = task->Efood_smoke_spot_stage;
    int alpha;
    unsigned char fade;

    do {
        if (puffs[i].alpha < 2) {
            node->tx = g_steam_fsmoke_spots[stage][i].x + (*ene_util_rand)(10);
            node->ty = g_steam_fsmoke_spots[stage][i].y;
            node->tz = g_steam_fsmoke_spots[stage][i].z + (*ene_util_rand)(10);
            node->sx = node->sy = node->sz = puffs[i].scale = (*ene_util_rand)(10) / 100.0f + 0.2;

            fade = (*ene_util_rand)(40);
            puffs[i].alpha = 160 - fade;
            node->init_glist = (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(
                                           node, puffs[i].alpha, 0xC0, 0xC0, 0xC0)
                                       | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }

        node->ty += 0.5;
        puffs[i].scale += 0.01;
        node->sx = node->sy = node->sz = puffs[i].scale;

        alpha = puffs[i].alpha - 3;
        if (alpha < 2) {
            alpha = 1;
        }

        puffs[i].alpha = alpha;
        node->init_glist =
            (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(node, puffs[i].alpha, 0xC0, 0xC0, 0xC0)
                    | ANIME_GLIST_COPY);
        node = (ObjSolid *)node->header.next;
        i++;
    } while (node != NULL);
}
