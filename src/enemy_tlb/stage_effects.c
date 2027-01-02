/*
 * Author: Masaru Moriwaki (possible)
 */

#include "enemy_tlb/stage_effects.h"
#include "save_flags.h"
#include "douchu/pl_init.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/okutani.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"
#include "gfx/water_341/water_341.h"
#include "gfx/water_tex/water_tex.h"

// clang-format off

// <<<<< data >>>>>
Vec3f g_stage_effects_sakura_path_a[2] = {
    { 909.0f, 222.0f, -1041.0f },
    { 920.0f, 211.0f, -850.0f },
};

Vec3f g_stage_effects_sakura_path_b[3] = {
    { 937.0f, 193.0f, -651.0f },
    { 980.0f, 198.0f, -491.0f },
    { 1101.0f, 220.0f, -344.0f },
};

Vec3f g_stage_effects_sakura_path_c[2] = {
    { 650.0f, 209.0f, -808.0f },
    { 640.0f, 194.0f, -655.0f },
};

Vec3f g_stage_effects_sakura_path_d[2] = {
    { 585.0f, 197.0f, -532.0f },
    { 485.0f, 224.0f, -384.0f },
};

Vec3f g_stage_effects_sakura_path_e[2] = {
    { -908.0f, 248.0f, 385.0f },
    { -1175.0f, 301.0f, 420.0f },
};

Vec3f g_stage_effects_sakura_path_f[2] = {
    { -916.0f, 254.0f, 875.0f },
    { -1193.0f, 301.0f, 811.0f },
};

Vec3f g_stage_effects_sakura_path_g[1] = {
    { 1043.0f, 224.0f, 1114.0f },
};

Vec3f g_stage_effects_sakura_path_h[1] = {
    { 525.0f, 303.0f, 321.0f },
};

Vec3f g_stage_effects_sakura_path_i[1] = {
    { -869.0f, 241.0f, -310.0f },
};

Vec3f *g_stage_effects_sakura_paths[] = {
    g_stage_effects_sakura_path_a,
    g_stage_effects_sakura_path_b,
    g_stage_effects_sakura_path_c,
    g_stage_effects_sakura_path_d,
    g_stage_effects_sakura_path_e,
    g_stage_effects_sakura_path_f,
    g_stage_effects_sakura_path_g,
    g_stage_effects_sakura_path_h,
    g_stage_effects_sakura_path_i,
};
// clang-format on

Gfx g_stage_effects_waters[0x20];

void stage_effects_waters_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Waters]\n"));
    WATERS_TASK = task;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    task->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = WATERS_SPAWN(task)->model;
    task->Ecol_entry = 0;

    (*ene_util_set_model_scaled)(task, 0);
    WATERS_WORK(task)->flags = WATERS_SPAWN(task)->flags;

    WATERS_WORK(task)->kind = WATERS_SPAWN(task)->kind;
    if (WATERS_WORK(task)->kind & 0x100) {
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
    }

    (*stage_effects_waters_set_scroll_speed)(
        task, WATERS_SPAWN(task)->speed_x, WATERS_SPAWN(task)->speed_y,
        WATERS_SPAWN(task)->speed_x2, WATERS_SPAWN(task)->speed_y2);
    WATERS_WORK(task)->interval = 0;

    if (WATERS_WORK(task)->kind & 8) {
        WATERS_WORK(task)->image =
            obj->SegWave[0].data - 0x08000000 + (unsigned int)g_water_341_tex_1;
    } else {
        WATERS_WORK(task)->image = obj->SegWave[1].data - 0x09000000 + (unsigned int)g_water_tex_1;
        PRINTF(("水:共通テクスチャ使用\n"));
    }

    WATERS_SET_SIZE(task);

    if (WATERS_WORK(task)->flags & 0x40) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xE8);
    } else if (WATERS_WORK(task)->kind & 0x40) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0x4E);
    } else if (WATERS_WORK(task)->kind & 0x80) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xFF);
    } else if (WATERS_WORK(task)->flags & 0x80) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xAB);

        if (WATERS_WORK(task)->kind & 0x400) {
            WATERS_WORK(task)->alpha = 0x7E;
        }
    } else if (WATERS_WORK(task)->flags & 8) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xE1);
    } else if (WATERS_WORK(task)->flags & 0x20) {
        WATERS_SET_COLOR(task, 0, 0x1F, 0, 0xB9);
    } else if (WATERS_WORK(task)->kind & 0x4000) {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xC0);
    } else {
        WATERS_SET_COLOR(task, 0, 0, 0, 0xB7);
    }

    if (!(WATERS_WORK(task)->kind & 1)) {
        task->Eflags_08 |= ENE_ATTR_WATER;

        if (WATERS_WORK(task)->flags & 0x100) {
            task->Eflags_08 |= ENE_ATTR_WATER_HURTS;
        }
    }

    if (WATERS_WORK(task)->flags & 0x40) {
        obj->header.pri = 6;
    } else {
        obj->header.pri = 5;
    }

    obj->sx = obj->sy = obj->sz = 1.0f;
    stage_effects_waters_build_list(task, g_stage_effects_waters);
    obj->init_glist =
        (Gfx *)((unsigned int)g_stage_effects_waters | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

    WATERS_WORK(task)->dl = (*ene_util_2_scroll_dl_alloc)();
    if (WATERS_WORK(task)->dl == NULL) {
        PRINTF(("Err: Water memory over\n"));
        (*tsk_kill_self)();
        return;
    }

    obj->init_glist =
        (Gfx *)((unsigned int)WATERS_WORK(task)->dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*tsk_chg)(stage_effects_waters_main);
}

void stage_effects_waters_main(Task *task, ObjSolid *obj)
{
    stage_effects_waters_build_list(task, WATERS_WORK(task)->dl);
    (*stage_effects_waters_scroll)(task);
}

void stage_effects_waters_build_list(Task *task, Gfx *gfx)
{
    if (WATERS_WORK(task)->flags & 0x200) {
        (*ene_move_bob)(task, 0.02f, 5.0f);
    }

    if (WATERS_WORK(task)->kind & 0x800) {
        (*ene_util_2_scroll_dl_make)(
            2, WATERS_WORK(task)->r, WATERS_WORK(task)->g, WATERS_WORK(task)->b,
            WATERS_WORK(task)->alpha, g_gfx_data_water_fog_sky_dl, gfx, WATERS_WORK(task)->tmem,
            WATERS_WORK(task)->image, G_IM_FMT_RGBA, G_IM_SIZ_16b, WATERS_WORK(task)->width,
            WATERS_WORK(task)->height, WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y,
            WATERS_WORK(task)->scroll_x2, WATERS_WORK(task)->scroll_y2, WATERS_WORK(task)->cm_s,
            WATERS_WORK(task)->cm_t, WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
    } else if (WATERS_WORK(task)->kind & 0x1000) {
        (*ene_util_2_scroll_dl_make)(
            2, WATERS_WORK(task)->r, WATERS_WORK(task)->g, WATERS_WORK(task)->b,
            WATERS_WORK(task)->alpha, g_gfx_data_water_fog_orange_dl, gfx, WATERS_WORK(task)->tmem,
            WATERS_WORK(task)->image, G_IM_FMT_RGBA, G_IM_SIZ_16b, WATERS_WORK(task)->width,
            WATERS_WORK(task)->height, WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y,
            WATERS_WORK(task)->scroll_x2, WATERS_WORK(task)->scroll_y2, WATERS_WORK(task)->cm_s,
            WATERS_WORK(task)->cm_t, WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
    } else if (WATERS_WORK(task)->kind & 0x2000) {
        (*ene_util_2_scroll_dl_make)(
            2, WATERS_WORK(task)->r, WATERS_WORK(task)->g, WATERS_WORK(task)->b,
            WATERS_WORK(task)->alpha, g_gfx_data_water_fog_night_dl, gfx, WATERS_WORK(task)->tmem,
            WATERS_WORK(task)->image, G_IM_FMT_RGBA, G_IM_SIZ_16b, WATERS_WORK(task)->width,
            WATERS_WORK(task)->height, WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y,
            WATERS_WORK(task)->scroll_x2, WATERS_WORK(task)->scroll_y2, WATERS_WORK(task)->cm_s,
            WATERS_WORK(task)->cm_t, WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
    } else if (WATERS_WORK(task)->kind & 0x8000) {
        (*ene_util_2_scroll_dl_make)(
            2, WATERS_WORK(task)->r, WATERS_WORK(task)->g, WATERS_WORK(task)->b,
            WATERS_WORK(task)->alpha, g_gfx_data_water_fog_black_dl, gfx, WATERS_WORK(task)->tmem,
            WATERS_WORK(task)->image, G_IM_FMT_RGBA, G_IM_SIZ_16b, WATERS_WORK(task)->width,
            WATERS_WORK(task)->height, WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y,
            WATERS_WORK(task)->scroll_x2, WATERS_WORK(task)->scroll_y2, WATERS_WORK(task)->cm_s,
            WATERS_WORK(task)->cm_t, WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
    } else {
        (*ene_util_2_scroll_dl_make)(
            1, WATERS_WORK(task)->r, WATERS_WORK(task)->g, WATERS_WORK(task)->b,
            WATERS_WORK(task)->alpha, g_gfx_data_decal_tex_edge_dl, gfx, WATERS_WORK(task)->tmem,
            WATERS_WORK(task)->image, G_IM_FMT_RGBA, G_IM_SIZ_16b, WATERS_WORK(task)->width,
            WATERS_WORK(task)->height, WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y,
            WATERS_WORK(task)->scroll_x2, WATERS_WORK(task)->scroll_y2, WATERS_WORK(task)->cm_s,
            WATERS_WORK(task)->cm_t, WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
    }
}

void stage_effects_waters_set_scroll_speed(Task *task, signed char speed_x, signed char speed_y,
                                           signed char speed_x2, signed char speed_y2)
{
    WATERS_WORK(task)->speed_x = speed_x;
    WATERS_WORK(task)->speed_y = speed_y;
    WATERS_WORK(task)->speed_x2 = speed_x2;
    WATERS_WORK(task)->speed_y2 = speed_y2;
    WATERS_WORK(task)->scroll_x2 = 30;
    WATERS_WORK(task)->scroll_y2 = 30;
    PRINTF(("WATER SCRX[%d] SCRY[%d] SCRX2[%d] SCRY2[%d]\n", speed_x, speed_y, speed_x2, speed_y2));
}

void stage_effects_waters_scroll(Task *task)
{
    int step_x;
    int step_x2;
    int step_y;
    int step_y2;

    if (task->Etimer++ >= WATERS_WORK(task)->interval) {
        if (WATERS_WORK(task)->flags & 0x1) {
            step_x = (*trig_cos)(WATERS_WORK(task)->angle & 0x3FF)
                   * (signed char)(WATERS_WORK(task)->speed_x - 0x80);
            step_x2 = (*trig_cos)((WATERS_WORK(task)->angle + 0x60) & 0x3FF)
                    * (signed char)(WATERS_WORK(task)->speed_x2 - 0x80);
        } else {
            step_x = WATERS_WORK(task)->speed_x - 0x80;
            step_x2 = WATERS_WORK(task)->speed_x2 - 0x80;
        }

        if (WATERS_WORK(task)->flags & 0x2) {
            step_y = (*trig_cos)(WATERS_WORK(task)->angle & 0x3FF)
                   * (signed char)(WATERS_WORK(task)->speed_y - 0x80);
            step_y2 = (*trig_cos)((WATERS_WORK(task)->angle + 0x60) & 0x3FF)
                    * (signed char)(WATERS_WORK(task)->speed_y2 - 0x80);
        } else {
            step_y = WATERS_WORK(task)->speed_y - 0x80;
            step_y2 = WATERS_WORK(task)->speed_y2 - 0x80;
        }

        WATERS_WORK(task)->scroll_x =
            WATERS_WORK(task)->wrap_s & (WATERS_WORK(task)->scroll_x + step_x);
        WATERS_WORK(task)->scroll_x2 =
            WATERS_WORK(task)->wrap_s & (WATERS_WORK(task)->scroll_x2 + step_x2);
        WATERS_WORK(task)->scroll_y =
            WATERS_WORK(task)->wrap_t & (WATERS_WORK(task)->scroll_y + step_y);
        WATERS_WORK(task)->scroll_y2 =
            WATERS_WORK(task)->wrap_t & (WATERS_WORK(task)->scroll_y2 + step_y2);
        task->Etimer = 0;
    }

    if (WATERS_WORK(task)->flags & 0x8000) {
        if (WATERS_WORK(task)->kind & 0x10) {
            WATERS_WORK(task)->flow_x = ((float)step_x + step_x2) / 2 / 1;
            WATERS_WORK(task)->flow_z = ((float)step_y + step_y2) / 2 / 1;
            WATERS_WORK(task)->flow_y = 0.5f;
        }

        if (WATERS_WORK(task)->kind & 0x200) {
            WATERS_WORK(task)->flow_x = (float)step_x / 2 / 4;
            WATERS_WORK(task)->flow_z = (float)step_y / 2 / 4;
        } else {
            WATERS_WORK(task)->flow_x = ((float)step_x + step_x2) / 2 / 9;
            WATERS_WORK(task)->flow_z = ((float)step_y + step_y2) / 2 / 9;
        }
    } else {
        WATERS_WORK(task)->flow_x = 0.0f;
        WATERS_WORK(task)->flow_z = 0.0f;
    }
}

void stage_effects_wfsnd_init(Task *task, ObjSolid *obj)
{
    float range;
    unsigned int mode;
    unsigned short sound;

    PRINTF(("WFSND: 滝音源セットします\n"));
    range = STAGE_EFFECTS_WATERFALL_SOUND_SPAWN(task)->range;
    sound = STAGE_EFFECTS_WATERFALL_SOUND_SPAWN(task)->sound;
    mode = STAGE_EFFECTS_WATERFALL_SOUND_SPAWN(task)->mode;

    task->Ewaterfall_sound_range = range;
    task->Etimer = 2;
    task->Ewaterfall_sound_mode = mode;
    task->Ewaterfall_sound_sound = sound;
    PRINTF(("WFSND: 滝までの最大距離[%f] 音源[%d]\n", task->Ewaterfall_sound_range,
            task->Ewaterfall_sound_sound));

    if (task->Ewaterfall_sound_mode == 0) {
        PRINTF(("WFSND: ノーマル\n"));
        task->Ewaterfall_sound_min_volume = 0x70;
        (*tsk_chg)(stage_effects_wfsnd_wait_start);
    } else if (task->Ewaterfall_sound_mode == 1) {
        PRINTF(("WFSND: 距離チェックします\n"));
        task->Ewaterfall_sound_min_volume = 0;
        (*tsk_chg)(stage_effects_wfsnd_wait_cam);
    } else {
        task->Ewaterfall_sound_min_volume = 0x70;
        (*tsk_chg)(stage_effects_wfsnd_wait_start);
    }
}

void stage_effects_wfsnd_wait_start(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*SdSet2)(task->Ewaterfall_sound_sound);
    task->Etimer = 0;
    (*tsk_chg)(stage_effects_wfsnd_play);
}

void stage_effects_wfsnd_play(Task *task, ObjSolid *obj)
{
    if (!(task->Etimer++ & 1)) {
        stage_effects_wfsnd_volume_pan(task, task->Ewaterfall_sound_sound,
                                       task->Ewaterfall_sound_range);
    }

    if (task->Ewaterfall_sound_mode == 1
        && !stage_effects_wfsnd_is_cam_in_range(task, task->Ewaterfall_sound_range)) {
        PRINTF(("WFSND: サウンドフェードアウト\n"));
        (*SdSet2)(task->Ewaterfall_sound_sound + SD_SE_FADE_OUT);
        (*tsk_chg)(stage_effects_wfsnd_wait_cam);
        return;
    }

    if ((*flag_test)(SAVE_FLAG_MERMAID_JINGLE)) {
        PRINTF(("WFSND: 修行効果音がなったのでとストップ\n"));
        task->Etimer = 150;
        (*flag_clear)(SAVE_FLAG_MERMAID_JINGLE);
        (*tsk_chg)(stage_effects_wfsnd_pause);
    }
}

void stage_effects_wfsnd_wait_cam(Task *task, ObjSolid *obj)
{
    if (stage_effects_wfsnd_is_cam_in_range(task, task->Ewaterfall_sound_range)) {
        PRINTF(("WFSND: サウンドオン\n"));
        task->Etimer = 2;
        (*tsk_chg)(stage_effects_wfsnd_wait_start);
    }
}

void stage_effects_wfsnd_pause(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(stage_effects_wfsnd_play);
}

void stage_effects_wfsnd_volume_pan(Task *task, unsigned short sound, float range)
{
    float dx;
    float dy;
    float dz;
    float dist;
    float volume;
    float pan;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    ObjSolid *model = (ObjSolid *)task->obj_head;
    unsigned short side;
    unsigned short view;
    float dist_sq;

    dx = model->tx - key->eye.x;
    dy = model->ty - key->eye.y;

    dz = model->tz - key->eye.z;
    dist_sq = SQ(dx) + SQ(dy) + SQ(dz);
    dist = sqrtf(dist_sq) / range;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    if (dist > 1.0) {
        dist = 1.0f;
    }

    volume = 255.0f - (255 - task->Ewaterfall_sound_min_volume) * dist;
    view = (*okutani_angle_to)(key->at.x, key->at.z, key->eye.x, key->eye.z);
    side = ((*okutani_angle_to)(model->tx, model->tz, key->eye.x, key->eye.z) - view) & 0x3FF;
    pan = (*trig_sin)(side) * 64.0f + 64.0f;
    if (pan < 1.0f) {
        pan = 1.0f;
    }
    if (pan > 127.0f) {
        pan = 127.0f;
    }
    if (side > 0x100 && side < 0x300) {
        volume = 255.0 - (255 - task->Ewaterfall_sound_min_volume) * (dist * 1.1);
    }
    if (volume <= 0.0) {
        volume = 0.0f;
    }

    PRINTF(("EWf_Snd_on\n"));
    (*SdParamChange)(sound, volume, pan);
}

int stage_effects_wfsnd_is_cam_in_range(Task *task, float range)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dx = model->tx - key->eye.x;
    float dy = model->ty - key->eye.y;
    float dz = model->tz - key->eye.z;

    if (dx * dx + dy * dy + dz * dz < range * range) {
        return 1;
    }

    return 0;
}

void stage_effects_belcon_init(Task *task, ObjSolid *obj)
{
    PRINTF(("ベルコンをセットします。\n"));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE | ENE_FLAG_RIDEABLE;
    task->Etype2 = WATERS_SPAWN(task)->model;
    task->Ecol_entry = 0;

    (*ene_util_set_model_scaled)(task, 0);
    WATERS_WORK(task)->flags = WATERS_SPAWN(task)->flags;
    WATERS_WORK(task)->kind = WATERS_SPAWN(task)->kind;
    (*stage_effects_waters_set_scroll_speed)(
        task, WATERS_SPAWN(task)->speed_x, WATERS_SPAWN(task)->speed_y,
        WATERS_SPAWN(task)->speed_x2, WATERS_SPAWN(task)->speed_y2);

    if (WATERS_WORK(task)->kind & 8) {
        WATERS_WORK(task)->image =
            obj->SegWave[0].data - 0x08000000 + (unsigned int)g_water_341_tex_1;
    } else {
        WATERS_WORK(task)->image = obj->SegWave[1].data - 0x09000000 + (unsigned int)g_water_tex_1;
        PRINTF(("水:共通テクスチャ使用\n"));
    }

    WATERS_SET_SIZE(task);

    if (!(WATERS_WORK(task)->kind & 0x400)) {
        obj->sx = obj->sy = obj->sz = 1.0f;
    } else {
        obj->sx = obj->sy = 1.0f;
        obj->sz = 0.125f;
    }

    WATERS_WORK(task)->dl = (*ene_util_2_scroll_dl_alloc)();
    if (WATERS_WORK(task)->dl == NULL) {
        PRINTF(("........メモリ確保に失敗しました。\n"));
        (*tsk_kill_self)();
        return;
    }

    PRINTF(("........メモリ確保に成功しました。\n"));
    obj->init_glist =
        (Gfx *)((unsigned int)WATERS_WORK(task)->dl | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*tsk_chg)(stage_effects_belcon_main);
}

void stage_effects_belcon_main(Task *task, ObjSolid *obj)
{
    int step_x = WATERS_WORK(task)->speed_x - 0x80;
    int step_y = WATERS_WORK(task)->speed_y - 0x80;
    int push_x;
    int push_z;

    WATERS_WORK(task)->scroll_x =
        WATERS_WORK(task)->wrap_s & (WATERS_WORK(task)->scroll_x + step_x);
    WATERS_WORK(task)->scroll_y =
        WATERS_WORK(task)->wrap_t & (WATERS_WORK(task)->scroll_y + step_y);
    push_x = WATERS_WORK(task)->speed_x2 - 0x80;
    push_z = WATERS_WORK(task)->speed_y2 - 0x80;

    if (obj == g_pl_1->Pfloor_solid) {
        g_pl_1->Ppush_x = push_x * 0.25;
        g_pl_1->Ppush_z = push_z * 0.25;
    }

    (*ene_util_2_scroll_dl_make)(1, 0, 0, 0, 0xFF, g_gfx_data_decal_tex_edge_dl,
                                 WATERS_WORK(task)->dl, 0, WATERS_WORK(task)->image, G_IM_FMT_RGBA,
                                 G_IM_SIZ_16b, WATERS_WORK(task)->width, WATERS_WORK(task)->height,
                                 WATERS_WORK(task)->scroll_x, WATERS_WORK(task)->scroll_y, 0, 0,
                                 WATERS_WORK(task)->cm_s, WATERS_WORK(task)->cm_t,
                                 WATERS_WORK(task)->mask_s, WATERS_WORK(task)->mask_t, 0, 0);
}

void stage_effects_sand_gen_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    PRINTF(("Set [Sand_gen]\n"));
    task->Etimer = 300;
    (*tsk_chg)(stage_effects_sand_gen_wait);
}

void stage_effects_sand_gen_wait(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;

    if (--task->Etimer) {
        return;
    }

    (*ene_talk_cam_to_world)(g_cam_obj, -250.0f, 0.0f, -800.0f, &x, &y, &z);
    obj->tx = x;
    obj->ty = task->Eplayer->ty + 100.0f;
    obj->tz = z;
    (*stage_effects_obj_create)(task, stage_effects_sand_smoke_init);
    task->Etimer = (*ene_util_rand)(30) + 40;
    (*tsk_chg)(stage_effects_sand_gen_wait_front);
}

void stage_effects_sand_gen_wait_front(Task *task, ObjSolid *obj)
{
    float x;
    float y;
    float z;

    if (--task->Etimer) {
        return;
    }

    (*ene_talk_cam_to_world)(g_cam_obj, 0.0f, 0.0f, -800.0f, &x, &y, &z);
    obj->tx = x;
    obj->ty = task->Eplayer->ty + 100.0f;
    obj->tz = z;
    (*stage_effects_obj_create)(task, stage_effects_sand_smoke_init);
    task->Etimer = (*ene_util_rand)(30) + 300;
    (*tsk_chg)(stage_effects_sand_gen_wait);
}

void stage_effects_sand_smoke_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_STAGE_COLLIDE
                    | ENE_FLAG_MOVE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Ecol_mask = ENE_COL_GROUND | ENE_COL_EDGE_FRONT | ENE_COL_EDGE_BACK;
    task->Etype2 = 1;
    task->Egravity = 0x19;
    task->Edrift_alpha = 0x30;

    obj->header.pri = 7;
    (*ene_util_set_model_scaled)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f / 3, 1);
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Edrift_alpha, 0, 0, 0)
                | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    (*ene_util_set_col_size)(task, 10, 10, 10, 20);
    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    obj->sx = obj->sy = obj->sz = 0.003f;
    task->Etimer = 100;
    PRINTF(("Sand smoke init\n"));
    (*tsk_chg)(stage_effects_sand_smoke_fall);
}

void stage_effects_sand_smoke_fall(Task *task, ObjSolid *obj)
{
    if (task->Etimer-- <= 0) {
        (*tsk_kill_self_and_children)();
        return;
    }

    if (task->Eflags_0c & ENE_STATE_IN_AIR) {
        return;
    }

    (*ene_util_face_cam)(task);
    task->Eflags_04 |= ENE_FLAG_VISIBLE;
    (*ene_move_stop)(task);
    (*tsk_chg)(stage_effects_sand_smoke_land);
}

void stage_effects_sand_smoke_land(Task *task, ObjSolid *obj)
{
    float x0;
    float y0;
    float z0;
    float x1;
    float y1;
    float z1;

    (*ene_talk_cam_to_world)(g_cam_obj, 0.0f, 0.0f, 0.0f, &x0, &y0, &z0);
    (*ene_talk_cam_to_world)(g_cam_obj, 1.0f, 0.0f, 0.0f, &x1, &y1, &z1);
    task->Evx = (x1 - x0) * 2.0;
    task->Evz = (z1 - z0) * 2.0;
    task->Etimer = 50;
    (*tsk_chg)(stage_effects_sand_smoke_grow);
}

void stage_effects_sand_smoke_grow(Task *task, ObjSolid *obj)
{
    obj->sx += 0.003;
    obj->sy += 0.003;
    obj->sz += 0.003;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 50;
    (*tsk_chg)(stage_effects_sand_smoke_hold);
}

void stage_effects_sand_smoke_hold(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    task->Etimer = 20;
    (*tsk_chg)(stage_effects_sand_smoke_grow_fast);
}

void stage_effects_sand_smoke_grow_fast(Task *task, ObjSolid *obj)
{
    obj->sx += 0.006;
    obj->sy += 0.006;
    obj->sz += 0.006;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 10;
    (*tsk_chg)(stage_effects_sand_smoke_slow);
}

void stage_effects_sand_smoke_slow(Task *task, ObjSolid *obj)
{
    Task *object = task;
    int alpha;

    object->Evx *= 0.95;
    object->Evz *= 0.95;
    obj->sx += 0.006;
    obj->sy += 0.006;
    obj->sz += 0.006;

    alpha = --task->Edrift_alpha;
    if (alpha < 2) {
        alpha = task->Edrift_alpha = 1;
    }

    (*ene_util_env_color_dl)(object, alpha, 0xFF, 0xFF, 0xFF);

    if (object->Etimer--) {
        return;
    }

    object->Etimer = 200;
    (*tsk_chg)(stage_effects_sand_smoke_fade);
}

void stage_effects_sand_smoke_fade(Task *task, ObjSolid *obj)
{
    int alpha;

    alpha = --task->Edrift_alpha;
    if (alpha < 2) {
        alpha = task->Edrift_alpha = 1;
    }

    (*ene_util_env_color_dl)(task, alpha, 0xFF, 0xFF, 0xFF);

    if (--task->Etimer <= 0) {
        (*tsk_kill_self_and_children)();
    }
}

void stage_effects_sand_smoke_idle(Task *task, ObjSolid *obj) {}

void stage_effects_snow_gen_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Set [Snow_gen]\n"));
    STAGE_EFFECTS_SNOW_GEN_WORK(task)->flakes =
        (*amem_alloc)(g_sys->memory_blocks, 18 * sizeof(StageEffectsSnowFlake));
    if (STAGE_EFFECTS_SNOW_GEN_WORK(task)->flakes == NULL) {
        PRINTF(("SNOW BUFF: No memory.\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 652;
    STAGE_EFFECTS_SNOW_GEN_WORK(task)->top = STAGE_EFFECTS_SNOW_GEN_SPAWN(task)->top;
    STAGE_EFFECTS_SNOW_GEN_WORK(task)->bottom = STAGE_EFFECTS_SNOW_GEN_SPAWN(task)->bottom;
    (*tsk_chg)(stage_effects_snow_gen_start);
}

void stage_effects_snow_gen_start(Task *task, ObjSolid *obj)
{
    StageEffectsSnowFlake *flakes = STAGE_EFFECTS_SNOW_GEN_WORK(task)->flakes;
    int i;
    int j;

    PRINTF(("Set [Snow_gen_1]\n"));
    stage_effects_snow_centre(task);

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            flakes[i * 3 + j].timer = i * (50.0 / 6);
            flakes[i * 3 + j].r = (*ene_util_rand)(2) + 1;
            flakes[i * 3 + j].dir = (*ene_util_rand)(0x3FF);
        }

        stage_effects_snow_add_row(task, i);
    }

    if (STAGE_EFFECTS_SNOW_GEN_WORK(task)->top == 0.0f
        && STAGE_EFFECTS_SNOW_GEN_WORK(task)->bottom == 0.0f) {
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->life = 50;
    } else {
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->life =
            (STAGE_EFFECTS_SNOW_GEN_WORK(task)->top - STAGE_EFFECTS_SNOW_GEN_WORK(task)->bottom)
            / 1.2;
    }

    (*tsk_chg)(stage_effects_snow_gen_fall);
}

void stage_effects_snow_gen_fall(Task *task, ObjSolid *obj)
{
    ObjSolid *flake = (ObjSolid *)obj->header.next;
    int kind = 0;
    int n = 0;
    StageEffectsSnowFlake *flakes = STAGE_EFFECTS_SNOW_GEN_WORK(task)->flakes;

    if (flake != NULL) {
        stage_effects_snow_centre(task);

        do {
            (*stage_effects_snow_flake_circle)(flake, flakes[n].r, flakes[n].dir);
            flakes[n].dir = (flakes[n].dir + 5) & 0x3FF;
            flake->ty -= 1.2;

            if (++flakes[n].timer >= STAGE_EFFECTS_SNOW_GEN_WORK(task)->life) {
                flakes[n].timer = 0;
                stage_effects_snow_place_flake(task, flake, kind);
            }

            kind++;
            if (kind >= 6) {
                kind = 0;
            }

            flake = (ObjSolid *)flake->header.next;
            n++;
        } while (flake != NULL);
    }
}

void stage_effects_snow_add_row(Task *task, int row)
{
    int i;
    ObjSolid *flake;

    for (i = 0; i < 3; i++) {
        flake = (*ene_util_add_model)(task, 1);
        if (flake != NULL) {
            stage_effects_snow_place_flake(task, flake, i);
            flake->ty -= row * 10.0f;
            PRINTF_DEAD(("SNOW Y [%f]\n", flake->ty));
            flake->sx = flake->sy = flake->sz = 0.3f;
            flake->rx = ANGLE_BILLBOARD;
            flake->ry = ANGLE_BILLBOARD;
            flake->rz = ANGLE_BILLBOARD;

#ifndef JAPAN_0
            flake->cull = 0;
#endif
        }
    }
}

void stage_effects_snow_place_flake(Task *task, ObjSolid *obj, int kind)
{
    PRINTF(("SNOW[%d]: STEP[%d] KIND[%d] timer[%d] r[%d] dir[0x%x]\n"));

    switch (kind) {
        case 0:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x + 100.0f);
            obj->tz = (*ene_util_rand)(30) + STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z;
            break;
        case 1:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x - 70.0f);
            obj->tz = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z + 70.0f);
            break;
        case 2:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x - 70.0f);
            obj->tz = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z - 70.0f);
            break;
        case 3:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x + 70.0f);
            obj->tz = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z + 70.0f);
            break;
        case 4:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x - 100.0f);
            obj->tz = (*ene_util_rand)(30) + STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z;
            break;
        case 5:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x + 70.0f);
            obj->tz = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z - 70.0f);
            break;
        default:
            obj->tx = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x - 70.0f);
            obj->tz = (*ene_util_rand)(30) + (STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z - 70.0f);
            break;
    }

    if (!(*flag_test_temp)(0) && STAGE_EFFECTS_SNOW_GEN_WORK(task)->top != 0.0f) {
        obj->ty = STAGE_EFFECTS_SNOW_GEN_WORK(task)->top;
    } else {
        obj->ty = STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.y + 130.0f;
    }
}

void stage_effects_snow_flake_circle(ObjSolid *obj, unsigned char radius, unsigned short angle)
{
    obj->tx = (*trig_cos)(angle)*radius / 10 + obj->tx;
    obj->tz = (*trig_sin)(angle)*radius / 10 + obj->tz;
}

void stage_effects_snow_centre(Task *task)
{
    unsigned char flag;
    float x;
    float y;
    float z;
    Vec3f pos;

    flag = (*flag_test_temp)(0);
    if (flag) {
        stage_effects_cam_view_point(&pos, 200.0f);
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x = x = pos.x;
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.y = y = pos.y - 30.0f;
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z = z = pos.z;
        PRINTF(("X [%f] Y [%f] Z [%f]\n", x, y, z));
    } else {
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.x = task->Eplayer->tx;
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.y = task->Eplayer->ty;
        STAGE_EFFECTS_SNOW_GEN_WORK(task)->center.z = task->Eplayer->tz;
    }
}

void stage_effects_cam_view_point(Vec3f *out, float dist)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Vec3f dir;

    PRINTF(("err: enemy_vram_add_set\n"));
    dir.x = key->at.x - key->eye.x;
    dir.y = key->at.y - key->eye.y;
    dir.z = key->at.z - key->eye.z;

    (*math_normalize)(&dir);
    out->x = dir.x * dist + key->eye.x;
    out->y = dir.y * dist + key->eye.y;
    out->z = dir.z * dist + key->eye.z;
}

void stage_effects_water_smoke_init(Task *task, ObjSolid *obj)
{
    int i;
    Task *puff;
    ObjSolid *node;
    ObjSolid *parent;

    PRINTF(("Set [Water smoke]\n"));
    parent = (ObjSolid *)task->obj_head;

    for (i = 0; i < 2; i++) {
        puff = (*stage_effects_obj_create)(task, stage_effects_water_smoke_puff);
        if (puff == NULL) {
            PRINTF(("Water smoke tsk over\n"));
            break;
        }

        puff->wave.wave_no = WAVE_STAGE_EFFECTS_TLB;
        puff->wave.data = (*wave_uty_get_addr)(WAVE_STAGE_EFFECTS_TLB);
        node = (ObjSolid *)puff->obj_head;

        puff->Eflags_04 =
            ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_WAVE_2 | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
        puff->Eflags_08 |= ENE_ATTR_KEEP_RUNNING;
        puff->Etype2 = 1;

        (*ene_util_set_model_scaled)(puff, 6);
        (*ocs_player_tex_anim_set)(puff, 2, 0.5f, 1);
        node->header.pri = 4;
        puff->Ewater_smoke_alpha = (2 - i) * 17;
        node->init_glist = (Gfx *)((unsigned int)(*ene_move_fade_dl)(puff, puff->Ewater_smoke_alpha,
                                                                     0xFF, 0xFF, 0xFF)
                                   | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        puff->Ewater_smoke_parent = task;

        if (task->Ewater_smoke_gen_way == 0) {
            puff->Evx = 4.5f;
            puff->Evz = -6.0f;
            node->rx = 0x3E0;
            node->ry = 0x275;
        } else if (task->Ewater_smoke_gen_way == 1) {
            puff->Evx = -4.5f;
            puff->Evz = -4.0f;
            node->rx = 0x3DD;
            node->ry = 0x17B;
        }

        puff->Evy = 4.0f;
        node->tx = puff->Evx * ((i + 1) * 17) + parent->tx;
        node->ty = puff->Evy * ((i + 1) * 17) + parent->ty;
        node->tz = puff->Evz * ((i + 1) * 17) + parent->tz;
        node->sx = node->sy = node->sz = (i + 1) * 17 * -0.1 + 3.0;

        (*tsk_chg_before_for)(puff, ene_util_before);
        (*tsk_chg_after_for)(puff, ene_util_after);
        PRINTF(("i [%d] alpha [%d]\n", i, puff->Ewater_smoke_alpha));
    }

    (*tsk_chg)(stage_effects_water_smoke_idle);
}

void stage_effects_water_smoke_idle(Task *task, ObjSolid *obj) {}

void stage_effects_water_smoke_puff(Task *task, ObjSolid *obj)
{
    Task *source = task->Ewater_smoke_parent;
    ObjSolid *parent = (ObjSolid *)source->obj_head;

    obj->sx = obj->sy = obj->sz = obj->sx - -0.1;
    if (obj->sx < 0.0) {
        obj->sx = 0.0f;
    }
    if (obj->sy < 0.0) {
        obj->sy = 0.0f;
    }
    if (obj->sz < 0.0) {
        obj->sz = 0.0f;
    }

    task->Ewater_smoke_alpha = (task->Ewater_smoke_alpha - 2) & 0xFF;
    if (task->Ewater_smoke_alpha >= 54 || task->Ewater_smoke_alpha <= 0) {
        task->Ewater_smoke_alpha = 1;
    }

    (*ene_util_env_color_dl)(task, task->Ewater_smoke_alpha, 0xFF, 0xFF, 0xFF);

    if (task->Ewater_smoke_alpha < 2) {
        obj->tx = parent->tx;
        obj->ty = parent->ty;
        obj->tz = parent->tz;
        obj->ry = ((*ene_util_rand)(48) + parent->ry) & 0x3FF;
        obj->sx = obj->sy = obj->sz = 3.0f;

        task->Evy = (*ene_util_rand)(10) / 10 + 4.0;
        task->Ewater_smoke_alpha = 53;
        (*ene_util_env_color_dl)(task, task->Ewater_smoke_alpha, 0xFF, 0xFF, 0xFF);
    }
}

void stage_effects_water_ring_gen_init(Task *task, ObjSolid *obj)
{
    StageEffectsWaterRing *rings;
    ObjSolid *node;
    int i;
    float wring_scl;
    float wring_rt;

    PRINTF(("Set [Water_ring_gen]\n"));
    wring_scl = task->Earg00U;
    wring_rt = task->Earg01U;

    rings = STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->rings =
        (*amem_alloc)(g_sys->memory_blocks, 3 * sizeof(StageEffectsWaterRing));
    if (rings == NULL) {
        PRINTF(("WATER HAMON BUFF: No memory.\n"));
        (*tsk_kill_self_and_children)();
        return;
    }

    PRINTF(("wring_scl [%f] wring_rt [%f]\n", wring_scl, wring_rt));
    STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale1 = wring_scl / 100.0f;
    STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale_ratio2 = wring_rt / 100.0f;
    PRINTF(("WRING_SCALE1 [%f] WRING_SCALE_RATIO2 [%f]\n",
            STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale1,
            STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale_ratio2));
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;

    for (i = 0; i < 3; i++) {
        node = (*ene_util_add_model)(task, 0);
        node->tx = obj->tx;
        node->ty = obj->ty;
        node->tz = obj->tz;
        node->rx = 0x200;
        node->ry = obj->ry;
        node->header.pri = 7;

        rings[i].scale = STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale_ratio2 * ((i + 1) * 60)
                       + STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale1;
        node->sx = node->sy = node->sz = rings[i].scale;
        rings[i].alpha = 180 - i * 60;
        node->init_glist =
            (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(node, rings[i].alpha, 0xFF, 0xFF, 0xFF)
                    | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    }

    (*tsk_chg)(stage_effects_water_ring_gen_main);
}

void stage_effects_water_ring_gen_main(Task *task, ObjSolid *obj)
{
    ObjSolid *node;
    StageEffectsWaterRing *rings;
    int i;

    node = (ObjSolid *)obj->header.next;
    rings = STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->rings;

    for (i = 0; i < 3; i++) {
        rings[i].scale = rings[i].scale + (*STAGE_EFFECTS_WATER_RING_GEN_WORK(task)).scale_ratio2;
        node->sx = node->sy = node->sz = rings[i].scale;

        if (--rings[i].alpha < 2) {
            rings[i].alpha = 1;
        }

        node->init_glist =
            (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(node, rings[i].alpha, 0xFF, 0xFF, 0xFF)
                    | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);

        if (!(rings[i].alpha >= 2)) {
            node->tx = obj->tx;
            node->ty = obj->ty;
            node->tz = obj->tz;

            rings[i].scale = STAGE_EFFECTS_WATER_RING_GEN_WORK(task)->scale1;
            node->sx = node->sy = node->sz = rings[i].scale;
            rings[i].alpha = 0xF0;
            node->init_glist = (Gfx *)((unsigned int)(*ene_util_2_env_color_dl)(
                                           node, rings[i].alpha, 0xFF, 0xFF, 0xFF)
                                       | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
        }

        node = (ObjSolid *)node->header.next;
        if (node == NULL) {
            break;
        }
    }
}

void stage_effects_sakura_init(Task *task, ObjSolid *obj)
{
    int i;
    ObjSolid *node;

    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
    task->Eflags_08 = ENE_ATTR_KEEP_RUNNING;
    task->Etype2 = 650;
    task->Esakura_count = STAGE_EFFECTS_SAKURA_SPAWN(task)->count;
    task->Esakura_set = STAGE_EFFECTS_SAKURA_SPAWN(task)->set;
    task->Esakura_drift_x = STAGE_EFFECTS_SAKURA_SPAWN(task)->drift;
    task->Esakura_drift_z = STAGE_EFFECTS_SAKURA_SPAWN(task)->drift;
    stage_effects_sakura_pick_place(task);

    for (i = 0; i < 3; i++) {
        node = (*ene_util_add_anim_model)(task, 0, 1.0f / 12, 1);
        if (node != NULL) {
            stage_effects_sakura_node_reset(task, node, i);
            node->ry = (i * 3 * 16) & 0x3FF;
            node->sx = node->sy = node->sz = 0.05f;
        }
    }

    task->Etimer = 1200;
    PRINTF(("Set [Sakura]\n"));
    (*tsk_chg)(stage_effects_sakura_main);
}

void stage_effects_sakura_main(Task *task, ObjSolid *obj)
{
    int i = 0;
    ObjSolid *node = (ObjSolid *)obj->header.next;

#ifdef JAPAN_0
    do {
#else
    while (node != NULL) {
#endif

        stage_effects_sakura_node_drift(task, node);
        if (node->ty < obj->ty - 84.0f) {
            stage_effects_sakura_node_reset(task, node, i);
        }
        node = (ObjSolid *)node->header.next;
        i++;

#ifdef JAPAN_0
    } while (node != NULL);
#else
    }
#endif

    if (!(task->Etimer-- > 0)) {
        (*tsk_chg)(stage_effects_sakura_run_out);
    }
}

void stage_effects_sakura_run_out(Task *task, ObjSolid *obj)
{
    ObjSolid *node = (ObjSolid *)obj->header.next;
    int running = 0;

#ifdef JAPAN_0
    do {
#else
    while (node != NULL) {
#endif

        if (obj->ty - 84.0f < node->ty) {
            stage_effects_sakura_node_drift(task, node);
            running = 1;
        }
        node = (ObjSolid *)node->header.next;

#ifdef JAPAN_0
    } while (node != NULL);
#else
    }
#endif

    if (!running) {
        (*tsk_chg)(stage_effects_sakura_restart);
    }
}

void stage_effects_sakura_restart(Task *task, ObjSolid *obj)
{
    ObjSolid *node = (ObjSolid *)obj->header.next;
    int i = 0;

    stage_effects_sakura_pick_place(task);

    do {
        stage_effects_sakura_node_reset(task, node, i);
        node = (ObjSolid *)node->header.next;
        i++;
    } while (node != NULL);

    task->Etimer = 1200;
    (*tsk_chg)(stage_effects_sakura_main);
}

void stage_effects_sakura_pick_place(Task *task)
{
    int count;
    int place;
    int set;
    ObjSolid *model;

    model = (ObjSolid *)task->obj_head;
    count = task->Esakura_count;
    set = task->Esakura_set;
    place = (*ene_util_rand)(count);
    model->tx = g_stage_effects_sakura_paths[set][place].x;
    model->ty = g_stage_effects_sakura_paths[set][place].y;
    model->tz = g_stage_effects_sakura_paths[set][place].z;
}

void stage_effects_sakura_node_reset(Task *task, ObjSolid *obj, int i)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    obj->tx = model->tx + (task->Esakura_drift_z * 3 - 0x300) * 1.5
            - (task->Esakura_drift_z - 0x100) * i * 1.5;
    obj->ty = model->ty + i * -0.3 * 100.0;
    obj->tz = model->tz + (task->Esakura_drift_x * 3 - 0x300) * 1.5
            - (task->Esakura_drift_x - 0x100) * i * 1.5;
    obj->ry = (i * 3 * 16) & 0x3FF;
}

void stage_effects_sakura_node_drift(Task *task, ObjSolid *obj)
{
    obj->tx = (task->Esakura_drift_x - 0x100) * 0.05 + obj->tx;
    obj->ty += -0.3;
    obj->tz = (task->Esakura_drift_z - 0x100) * 0.05 + obj->tz;
}

void stage_effects_water_ef_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = ENE_FLAG_VISIBLE;
    task->Etype2 = task->Ewater_ef_model;
    (*ene_util_set_model_scaled)(task, 0);

    obj->header.pri = 5;
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_fade_dl)(task, 0xFF, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg)(stage_effects_water_ef_idle);
}

void stage_effects_water_ef_idle(Task *task, ObjSolid *obj) {}

void stage_effects_swing_head(Task *task, unsigned short max, unsigned short step)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (!task->Eswing_back && model->ry >= max) {
        task->Eswing_back = 1;
    }

    if (!task->Eswing_back) {
        model->ry = (model->ry + step) & 0x3FF;
    } else {
        model->ry = (model->ry - step) & 0x3FF;
    }

    if (model->ry == 0) {
        task->Eswing_back = 0;
    }
}

void stage_effects_follow_view(Task *task, float dist, Vec3f *dir)
{
    AnimeCamera *key;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (g_sys->pl_exists == 1 && g_pl_1 != NULL) {
        key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
        dir->x = key->at.x - key->eye.x;
        dir->y = key->at.y - key->eye.y;
        dir->z = key->at.z - key->eye.z;

        (*math_normalize)(dir);
        model->tx = dir->x * dist + key->eye.x;
        model->ty = dir->y * dist + key->eye.y;
        model->tz = dir->z * dist + key->eye.z;
    }
}

Task *stage_effects_obj_create(Task *task, TaskFunc func)
{
    ObjSolid *child_model;
    Task *child;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float x = model->tx;
    float y = model->ty;
    float z = model->tz;

    child = (*tsk_create_model_last_from)(
        task, func, 0, (Gfx *)((unsigned int)g_gfx_data_lit_tex_edge_dl | ANIME_GLIST_RELOAD), 0.0f,
        1.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    if (child == NULL) {
        PRINTF(("effect work over.\n"));
        return child;
    }

    child_model = (ObjSolid *)child->obj_head;
    child_model->tx = x;
    child_model->ty = y;
    child_model->tz = z;
    (*tsk_chg_before_for)(child, ene_util_before);
    (*tsk_chg_after_for)(child, ene_util_after);

    return child;
}

void stage_effects_idle(Task *task, ObjSolid *obj) {}

void stage_effects_nop(void) {}
