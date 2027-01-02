/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/shugyo4.h"
#include "math_types.h"
#include "save_flags.h"
#include "tfade_work.h"
#include "enemy_tlb/door.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_se.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/obj.h"
#include "sys/okutani.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/atlas_face/atlas_face.h"
#include "gfx/shugyo_uni_tex/shugyo_uni_tex.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

typedef enum Shugyo4State {
    SHUGYO4_INIT = 0,
    SHUGYO4_WAIT = 1,
    SHUGYO4_TALK = 2,
    SHUGYO4_TALK_WAIT = 3,
    SHUGYO4_SET = 4,
    SHUGYO4_RULES = 5,
    SHUGYO4_START = 6,
    SHUGYO4_PLAY = 7,
    SHUGYO4_CLEAR = 9,
    SHUGYO4_FAILED = 10,
    SHUGYO4_END = 11,
    SHUGYO4_TALK_END = 12,
    SHUGYO4_ERROR = 8
} Shugyo4State;

typedef enum SoyakataState {
    SOYAKATA_INIT = 0,
    SOYAKATA_ROLL = 1,
    SOYAKATA_BOUNCE = 2
} SoyakataState;

typedef enum YaeninState {
    YAENIN_INIT = 0,
    YAENIN_SWIM = 1,
    YAENIN_WAIT = 2,
    YAENIN_JUMP = 3,
    YAENIN_STOP = 4,
    YAENIN_START_STOP = 0xFE,
    YAENIN_START_JUMP = 0xFF
} YaeninState;

#ifdef JAPAN_0
#define LANE_DIVISOR 8
#else
#define LANE_DIVISOR 6
#endif

// clang-format off

// <<<<< data >>>>>
Gfx g_shugyo4_tinfo_dl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetAlphaDither(G_AD_DISABLE),
    gsDPSetColorDither(G_CD_MAGICSQ),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsSPClearGeometryMode(G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK),
    gsDPSetRenderMode(G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};

unsigned short g_shugyo4_waves[] = { WAVE_SHUGYO_UNI_TEX, WAVE_ATLAS_FACE, WAVE_D_KTE_B_BOMB, 0 };
// clang-format on

AnimeCamera *g_shugyo4_cam;

int g_shugyo4_tex_0;
int g_shugyo4_tex_1;
int g_shugyo4_tex_2;
int g_shugyo4_tex_3;
int g_shugyo4_tex_4;
int g_shugyo4_tex_5;
int g_shugyo4_tex_6;
int g_shugyo4_tex_7;

Task *shugyo4_start_task(Task *parent, TaskFunc func, unsigned char category)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->wave.wave_no = WAVE_SHUGYO4_TLB;
        task->wave.data = (*wave_uty_get_addr)(WAVE_SHUGYO4_TLB);
    }

    return task;
}

void shugyo4_load_waves(void)
{
    (*wave_uty_load_list)(g_shugyo4_waves);
}

void shugyo4_tinfo_load_sprites(void)
{
    g_shugyo4_tex_0 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_1, WAVE_SHUGYO_UNI_TEX);
    g_shugyo4_tex_1 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_2, WAVE_SHUGYO_UNI_TEX);
    g_shugyo4_tex_2 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_silver, WAVE_STATUS_UNI_TEX);
    g_shugyo4_tex_3 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_gold, WAVE_STATUS_UNI_TEX);
    g_shugyo4_tex_4 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_koban, WAVE_STATUS_UNI_TEX);
    g_shugyo4_tex_5 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_katana, WAVE_STATUS_UNI_TEX);
    g_shugyo4_tex_6 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_bazooka, WAVE_STATUS_UNI_TEX);
    g_shugyo4_tex_7 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kunai, WAVE_STATUS_UNI_TEX);
}

void shugyo4_tinfo_free_sprites(void)
{
    (*yamamoto_free_tex)(g_shugyo4_tex_0);
    (*yamamoto_free_tex)(g_shugyo4_tex_1);
    (*yamamoto_free_tex)(g_shugyo4_tex_2);
    (*yamamoto_free_tex)(g_shugyo4_tex_3);
    (*yamamoto_free_tex)(g_shugyo4_tex_4);
    (*yamamoto_free_tex)(g_shugyo4_tex_5);
    (*yamamoto_free_tex)(g_shugyo4_tex_6);
}

void shugyo4_nop(void) {}

void shugyo4_tinfo_task(Task *task, ObjSolid *obj)
{
    Shugyo4TinfoWork *L = SHUGYO4_TINFO_WORK(task);
    Gfx *gfx;
    int x;
    int y;
    int bar;
    Link2DWork *link = &L->link;

#ifndef JAPAN_0
    PRINTF(("tinfo_task: in \n"));
#endif

    bar = (820 - L->progress) * 150 / 820;
    (*link2D_set_solid_pos)(L->marker, 30, bar + 56);
    (*link2D_update)(task);
    x = link->x;
    y = link->y;
    gfx = L->dl;
    L->marker->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gSPDisplayList(gfx++, (*GetAddress)((int)g_shugyo4_tinfo_dl, WAVE_SHUGYO4_TLB));
    gSPEndDisplayList(gfx++);
    L->model->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);

    (*yamamoto_set_font_pal)(gfx, 3);
    gfx = (*yamamoto_begin_text)(gfx);
    (*yamamoto_set_font_size)(12, 16, 0, 4);
    gfx = (*yamamoto_draw_number)(gfx, x + 20, y + 20, L->time / 30, 2);

    gfx = (*yamamoto_begin_fill)(gfx);
    gfx = (*yamamoto_fill_rect)(gfx, x + 26, y + 48, 12, bar, 0, 0, 0, 160);
    gfx = (*yamamoto_fill_rect)(gfx, x + 26, y + bar + 48, 12, 150 - bar, 0, 255, 0, 160);
#ifndef JAPAN_0
    PRINTF(("tinfo: dlp=%d \n", gfx - L->dl));
#endif

    if (--L->time < 0) {
        L->time = 0;
    }
}

void shugyo4_tinfo_delete(Task *task)
{
    Shugyo4TinfoWork *L = SHUGYO4_TINFO_WORK(task);

    if (task != NULL) {
        (*shugyo4_tinfo_free_sprites)();
        (*yamamoto_free_sp_screen)(L->sprite);

        if (L->dl != NULL) {
            (*amem_free)(g_sys->memory_blocks, L->dl);
        }
    }
}

void shugyo4_tinfo_set_time(Task *task, int seconds)
{
    Shugyo4TinfoWork *L = SHUGYO4_TINFO_WORK(task);

    L->time = seconds * 30;
}

void shugyo4_tinfo_set_progress(Task *task, int progress)
{
    Shugyo4TinfoWork *L = SHUGYO4_TINFO_WORK(task);

    L->progress = progress;
}

int shugyo4_tinfo_get_time(Task *task)
{
    Shugyo4TinfoWork *L = SHUGYO4_TINFO_WORK(task);

    return L->time / 30;
}

Task *shugyo4_tinfo_create(Task *parent, int x, int y, int draw_list)
{
    Task *task;
    Shugyo4TinfoWork *L;
    ObjSolid *model;
    int frame_sprite;
    int sprite;
    ObjSprite *node;

    task = (*tsk_create_last_from)(parent, shugyo4_tinfo_task, WAVE_SHUGYO4_TLB);
    if (task == NULL) {
        return NULL;
    }

    L = SHUGYO4_TINFO_WORK(task);
    (*link2D_set_parent)(task, NULL);
    (*link2D_set_pos)(task, x, y);
    L->link.destroy = (void (*)(Task *))shugyo4_tinfo_delete;
    (*init_sp_screen)();
    (*shugyo4_tinfo_load_sprites)();

    L->model = model = (*yamamoto_alloc_solid_front)(task, draw_list + 1);
    if (model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        (*shugyo4_tinfo_delete)(task);
        return NULL;
    }

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 500);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        (*shugyo4_tinfo_delete)(task);
        return NULL;
    }

    L->frame_sprite = frame_sprite = (*yamamoto_create_sp_screen)(task, 2, draw_list);
    if (frame_sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo4_tinfo_delete)(task);
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->header.s_pri = 0;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 160;

    L->sprite = sprite = (*yamamoto_create_sp_screen)(task, 1, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo4_tinfo_delete)(task);
        return NULL;
    }

    task->obj_tail->s_pri = 1;
    L->marker = (*okutani_add_solid)(task, ANIME_MODEL(g_atlas_face_yae_dl),
                                     g_gfx_data_lit_tex_edge_dl, 0.0f, 0.0f, 0.0f, 0x8000, 0x8000,
                                     0x8000, 3.0f, 3.0f, 3.0f, WAVE_ATLAS_FACE, 0);
    L->marker->header.pri = 10;
    (*link2D_set_solid_pos)(L->marker, 30, 200);
    (*write_sprite)(L->frame_sprite, 0, 19, 32, 16, g_shugyo4_tex_1, 32, 0);
    (*write_sprite)(L->frame_sprite, 32, 19, 32, 16, g_shugyo4_tex_1, 32, 0);
    (*yamamoto_finish_sp_screen)(L->frame_sprite);
    (*write_sprite)(L->sprite, 7, 9, 56, 32, g_shugyo4_tex_0, 0, 0);
    (*yamamoto_finish_sp_screen)(L->sprite);

    return task;
}

void shugyo4_tfade_main(Task *task, ObjSolid *obj)
{
    TfadeWork *L = TFADE_WORK(task);
    float diff;
    Gfx *gfx;

#ifndef JAPAN_0
    PRINTF(("tfade: in "));
#endif

    if (L->step > 0.0001) {
        if (L->target < L->alpha) {
            diff = -(L->target - L->alpha);
        } else {
            diff = L->target - L->alpha;
        }

        if (diff < L->step) {
            L->alpha = L->target;
            L->step = 0.0f;
        } else if (L->target < L->alpha) {
            L->alpha -= L->step;
        } else {
            L->alpha += L->step;
        }
    }

    gfx = L->dl;
    obj->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);
    gfx = (*yamamoto_begin_fill)(gfx);

    if (L->alpha >= 1.0) {
        gfx = (*yamamoto_fill_rect)(gfx, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }

#ifndef JAPAN_0
    PRINTF(("tfade: dlp=%d \n", gfx - L->dl));
#endif
}

Task *shugyo4_tfade_delete(Task *task)
{
    TfadeWork *L = TFADE_WORK(task);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
    }

    (*tsk_kill_with_children)(task);
    return NULL;
}

void shugyo4_nop_2(void) {}

void shugyo4_tfade_set_alpha(Task *task, float alpha)
{
    TfadeWork *L = TFADE_WORK(task);

    L->alpha = alpha;
}

void shugyo4_nop_3(void) {}

void shugyo4_tfade_start(Task *task, float target)
{
    TfadeWork *L = TFADE_WORK(task);

    L->target = target;
    L->step = ABS_DIFF(L->target, L->alpha) / L->duration;
}

Task *shugyo4_tfade_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, shugyo4_tfade_main, WAVE_SHUGYO4_TLB);
    Gfx *dl;
    Task *header;
    TfadeWork *L;

    if (task == NULL) {
        return NULL;
    }

    header = task;
    L = TFADE_WORK(task);
    dl = (*amem_alloc)(g_sys->memory_blocks, 0x20);
    L->dl = dl;

    if (dl == NULL) {
        PRINTF(("Error: not enough memory in tfade_create\n"));
        (*shugyo4_tfade_delete)(task);
        return NULL;
    }

    (*yamamoto_alloc_solid_front)(header, 11);
    L->duration = 16.0f;
    L->alpha = 255.0f;
    return task;
}

void mizupasha(Task *task, ObjSolid *obj)
{
    Shugyo4MizupashaWork *L = SHUGYO4_MIZUPASHA_WORK(task);

#ifndef JAPAN_0
    PRINTF(("mizupasha: in "));
#endif

    if (obj != NULL) {
        switch (L->state) {
            case 0:
#ifdef JAPAN_0
                PRINTF(("Set [Mizupasha]\n"));
#endif

                task->Etype2 = 269;
                task->Eflags_04 = ENE_FLAG_VISIBLE;
                (*ene_util_set_model_scaled)(task, 0);

                obj->ty -= 25.0f;
                obj->rx = g_pl_1_sld->rx;
                obj->ry = g_pl_1_sld->ry;
                obj->rz = g_pl_1_sld->rz;
                obj->sx = obj->sz = 0.005f;
                obj->sy = 0.03f;
                obj->header.pri = 7;
                obj->init_glist =
                    (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xC0, 0xFF, 0xFF, 0xFF)
                            | ANIME_GLIST_COPY);

                L->timer = 0;
                L->state = 1;
                task->Etimer = 0;
                break;

            case 1:
                obj->sx += 0.002;
                obj->sz += 0.002;

                if (L->timer < 4.5) {
                    obj->sy += 0.03;
                }
                if (L->timer > 4.5) {
                    obj->sy -= 0.02;
                }

                if (obj->sy <= 0.0) {
                    (*tsk_kill_self_and_children)();
                    return;
                }
                break;
        }

        obj->ty -= 0.18;
        L->timer++;
    }

#ifndef JAPAN_0
    PRINTF(("mizupasha: out \n"));
#endif
}

void soyakata(Task *task, ObjSolid *obj)
{
    Shugyo4SoyakataWork *L = SHUGYO4_SOYAKATA_WORK(task);
    Task *burst;
    ObjSolid *burst_model;

#ifndef JAPAN_0
    PRINTF(("soyakata:[%d]", L->state));
#endif

    if (obj != NULL) {
        switch (L->state) {
            case SOYAKATA_INIT:
                task->Etype = task->Etype2 = 826;
                task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY;
                task->Egravity = 10;
                task->hit_kind = HIT_KIND_BODY;

                (*ene_util_set_anim)(task, 0, 0.5f, 1);
                (*ene_util_set_atk_sphere)(task, 600, 0, 0);
                obj->init_glist = (Gfx *)((unsigned int)obj->init_glist | ANIME_GLIST_RELOAD);
                obj->ry = 0x200;
                obj->sz = 0.3f;
                obj->sy = 0.3f;
                obj->sx = 0.3f;

                L->rolling = 1;
                L->state = SOYAKATA_ROLL;
                break;

            case SOYAKATA_ROLL:
                obj->rx += 8;
                obj->ry += 1;

                if (task->Eflags_0c & (ENE_STATE_TOUCHED | ENE_STATE_AT_WALL)) {
                    (*sd_location_play_pos_range)(0x13B, g_shugyo4_cam, obj->tx, obj->ty, obj->tz,
                                                  1000.0f);
                    L->rolling = 0;
                    L->timer = 0;
                    L->state = SOYAKATA_BOUNCE;
                }

                if (obj->ty < -468.0f) {
                    L->rolling = 0;
                    (*tsk_kill_self_and_children)();
                    return;
                }
                break;

            case SOYAKATA_BOUNCE:
                if (L->timer == 1) {
                    task->Evz = -4.0f;
                    task->Evy = 4.0f;
                } else if (L->timer == 30) {
                    burst =
                        (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                    if (burst != NULL) {
                        burst_model = (ObjSolid *)burst->obj_head;
                        burst_model->sx = burst_model->sy = burst_model->sz = 0.2f;
                    }

                    (*tsk_kill_self_and_children)();
                    return;
                }
                break;
        }

        L->timer++;
    }

#ifndef JAPAN_0
    PRINTF(("soyakata: out \n"));
#endif
}

void shugyo4_nop_4(void) {}

void shugyo4_soyakata_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void yaenin_task(Task *task, ObjSolid *obj)
{
    float player_x;
    float player_y;
    float player_z;
    float x;
    float y;
    float z;
    int lane;
    int other_lane;
    float dist_sq;
    int time;
    int angle;
    float dist;
    unsigned int held = g_sys->controller[0].btn_held_down;
    short stick_x = g_sys->controller[0].stick_raw_x;
    Shugyo4YaeninWork *L = SHUGYO4_YAENIN_WORK(task);

#ifndef JAPAN_0
    PRINTF(("yaenin_task:[%d]", L->state));
#endif

    if (L->buttons == held) {
        L->held++;
    } else {
        L->held = 1;
    }

    L->buttons = held;

    if (L->state == YAENIN_START_JUMP) {
        L->timer = 1;
        L->state = YAENIN_JUMP;
        L->vel_y = 10.0f;
    } else if (L->state == YAENIN_START_STOP) {
        L->state = YAENIN_STOP;
    }

    switch (L->state) {
        case YAENIN_INIT:
            PRINTF(("やえ人魚制御用タスク start \n"));
            task->Etype = task->Etype2 = 826;
            task->Eflags_04 =
                ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;

            (*ene_util_set_hit_cylinder)(task, 100, 400, -20);
            g_pl_1_sld->sx = g_pl_1_sld->sy = g_pl_1_sld->sz = 0.2f;
            g_pl_1_sld->rx = 0x300;
            g_pl_1->hit_flags &= ~HIT_FLAG_HITTABLE;
            (*pl_act_set)(g_pl_1, PL_STATE_DEMO_MERMAID_SWIM);
            L->state = YAENIN_SWIM;
            break;

        case YAENIN_SWIM:
#ifdef JAPAN_0
            PRINTF(("\r Estinfo=%08X ", task->Eflags_0c));
#endif

            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                PRINTF(("やえちゃん、ダメージ！ \n"));
                L->push = -48.0f;
            }

            if (held & A_BUTTON) {
                if (L->held == 1) {
                    (*shugyo4_start_task)(task, mizupasha, ENE_CATEGORY_EFFECT);
                    L->vel_y += 1.0f;
                }
            }

            obj->tx -= stick_x / 20.0;

            if (obj->tx < -80.0f) {
                obj->tx = -80.0f;
            } else if (80.0f < obj->tx) {
                obj->tx = 80.0f;
            }
            break;

        case YAENIN_WAIT:
            if (L->timer == 30) {
                L->timer = 0;
                L->state = YAENIN_SWIM;
            }
            break;

        case YAENIN_JUMP:
            if (L->timer % 10 == 0) {
                (*ene_util_sparkle_create)(task, 0);
            }
            break;

        case YAENIN_STOP:
            break;
    }

    if (L->state != YAENIN_JUMP) {
        L->push /= 2;
        L->vel_y -= 0.18;

        if (L->vel_y < -2) {
            L->vel_y = -2;
        } else if (2 < L->vel_y) {
            L->vel_y = 2;
        }

        obj->ty += L->vel_y + L->push;
    } else {
        L->vel_y -= 0.4;

        if (L->vel_y < -4.0f) {
            L->vel_y = -4.0f;
        }

        obj->ty += L->vel_y;
        obj->tz -= 4.0f;
        g_pl_1_sld->rx -= 0x20;
    }

    g_pl_1_sld->tx = obj->tx;
    g_pl_1_sld->ty = obj->ty + 15.0f;
    g_pl_1_sld->tz = obj->tz + 16.0f;
    g_pl_1_sld->ry = 0;
    L->timer++;

#ifndef JAPAN_0
    PRINTF(("yaenin_task: out \n"));
#endif
}

void shugyo4_yaenin_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void shugyo4_yaenin_get_pos(Task *task, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    *x = model->tx;
    *y = model->ty;
    *z = model->tz;
}

void shugyo4_yaenin_jump(Task *task)
{
    Shugyo4YaeninWork *L = SHUGYO4_YAENIN_WORK(task);

    L->state = YAENIN_START_JUMP;
}

void shugyo4_yaenin_stop(Task *task)
{
    Shugyo4YaeninWork *L = SHUGYO4_YAENIN_WORK(task);

    L->state = YAENIN_START_STOP;
}

void Egyonin_task(Task *task, ObjSolid *obj)
{
    Shugyo4SubWork *work = SHUGYO4_TALK_WORK(task)->work;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Task *talker;
    Task *roller;
    float player_x;
    float player_y;
    float player_z;
    float x;
    float y;
    float z;
    int lane;
    int other_lane;
#ifndef JAPAN_0
    int tries;
#endif
    float dist_sq;
    int time;
    int angle;
    float dist;
    unsigned int held;

#ifndef JAPAN_0
    PRINTF((" Egyonin_task:[%d] ", work->state));
#endif

    held = g_sys->controller[0].btn_held_down;
    if (held == work->buttons) {
        work->held++;
    } else {
        work->held = 1;
    }

    if (g_sys->controller[1].btn_held_down & START_BUTTON) {
        (*flag_set)(SAVE_FLAG_MET_WISE_MAN_GHOST);
    }

    player_x = g_pl_1_sld->tx;
    player_z = g_pl_1_sld->tz;
    angle = (*trig_atan2)(player_x, player_z);
    dist_sq = player_x * player_x + player_z * player_z;
    dist = (*_nsqrtf)(dist_sq);

    switch (work->state) {
        case SHUGYO4_ERROR:
            PRINTF(("人魚変化の術: エラーが発生しました\n "));
            return;

        case SHUGYO4_INIT:
            task->Etype2 = 807;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_STAGE_COLLIDE
                            | ENE_FLAG_FALL_OUT | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                            | ENE_FLAG_SOLID_BODY | ENE_FLAG_RIDEABLE;
            task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
            task->Ecol_entry = 0;
            task->Emessage = SC_SYUGYO_374;
            task->hit_kind = HIT_KIND_TALK;
            task->Eflags_0c = ENE_STATE_CAN_TALK;

            (*ene_util_set_atk_sphere)(task, 200, 0, 0);
            (*ene_util_set_model_scaled)(task, 0);
            obj->sx = obj->sy = obj->sz = 1.0f;
            obj->tx = 5.0f;
            obj->ty = -320.0f;
            obj->tz = -460.0f;

            work->cam_level = 2;
            work->holder = (*ene_util_get_parent)(task, ENE_CATEGORY_MAIN);
            (*gauge_show)();
            work->state = SHUGYO4_WAIT;
            break;

        case SHUGYO4_WAIT:
            if ((*ene_talk_get_talker)(task)) {
                work->state = SHUGYO4_TALK;
            }
            break;

        case SHUGYO4_TALK:
            talker = task->Etalker;
            if (talker->Ptalk_fg == 3) {
                talker->Ptalk_fg = 4;
                (*ene_talk_lock_input)(talker);
                (*scTalkStartPl)(task->Emessage, talker == g_pl_1 ? 1 : 2);
                work->state = SHUGYO4_TALK_WAIT;
            }
            break;

        case SHUGYO4_TALK_WAIT:
            if ((*scenario_is_running)()) {
                break;
            }

            task->Eflags_0c &= ~ENE_STATE_TALKING;
            task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
            work->timer = 0;

            if ((*flag_test)(SAVE_FLAG_MET_WISE_MAN_GHOST)
                && !(*flag_test)(SAVE_FLAG_MERMAID_TRAINING_PASSED) && g_stats.character == CHR_YAE
                && (*flag_test)(SAVE_FLAG_CHALLENGE_START)) {
                work->state = SHUGYO4_SET;
            } else {
                work->state = SHUGYO4_TALK_END;
            }
            break;

        case SHUGYO4_SET:
            if (work->timer == 1) {
                PRINTF(("shugyo4: 人魚変化の修行場をセットします。\n "));
                work->fade = shugyo4_tfade_create(work->holder);
                shugyo4_tfade_set_alpha(work->fade, 0.0f);
                shugyo4_tfade_start(work->fade, 255.0f);
            } else if (work->timer == 20) {
                (*shugyo4_load_waves)();
                g_sys->pl_event_mode = 1;
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_STAND);

                x = 0.0f, y = -454.0f, z = 190.0f;
                g_pl_1_sld->tx = 0.0f;
                g_pl_1_sld->ty = y;
                g_pl_1_sld->tz = z;
                g_pl_1_sld->ry = 0;
                g_pl_1->Pangle = 0;

#if !defined(JAPAN_0) && !defined(JAPAN_1)
                g_pl_1->Pcontrol->forced_move = 0;
                g_pl_1->Pcontrol->forced_angle = 0;
#endif

                g_cam_obj->hidden = 1;

                if (work->cam == NULL) {
                    work->cam = (*dracam_create)(work->holder, 0);
                }

                (*dracam_set_cam)(work->cam, key);
                (*dracam_set_view)(work->cam, 0xA00);
                (*dracam_set_ipos)(work->cam, x, y + 50.0f, z);
                (*dracam_set_pos)(work->cam, x, y + 100.0f, z - 300.0f);
                g_shugyo4_cam = (*dracam_get_cam)(work->cam);
                (*SdSet)(100);
                shugyo4_tfade_start(work->fade, 0.0f);
            } else if (work->timer == 40) {
                (*scTalkStart)(SC_SYUGYO_375);
                work->state = SHUGYO4_RULES;
            }
            break;

        case SHUGYO4_RULES:
            PRINTF(("ene_board_talk_tsk: D: %08x, Emessage: %d\n", task, work->state));

            if ((*scenario_is_running)()) {
                break;
            }

            work->timer = 0;
            work->state = SHUGYO4_START;
            break;

        case SHUGYO4_START:
            if (work->timer == 1) {
                g_sys_real.pause_disabled = 1;
                (*gauge_hide)();

                if (work->hud == NULL) {
                    work->hud = (*shugyo4_tinfo_create)(work->holder, 24, 8, 9);
                }

                (*shugyo4_tinfo_set_time)(work->hud, 50);
                (*link2D_create_camera)(work->cam, 0, 9);
                work->player = (*shugyo4_start_task)(task, yaenin_task, ENE_CATEGORY_TARGET);
                PRINTF(("やえ人魚制御タスク:%08X \n", work->player));
                (*shugyo4_yaenin_set_pos)(work->player, 0.0f, -350.0f, 264.0f);
                (*shugyo4_yaenin_get_pos)(work->player, &x, &y, &z);

                (*dracam_set_steps)(work->cam, 20.0f);
                (*dracam_move_view)(work->cam, 3840.0f);
                (*dracam_move_ipos)(work->cam, 0.0f, y + 50.0f, z);
                (*dracam_move_pos)(work->cam, 0.0f, 190.0f, -315.0f);
            } else if (work->timer == 20) {
                work->cam_level = 2;
                work->state = SHUGYO4_PLAY;
            }
            break;

        case SHUGYO4_PLAY:
            if ((held & U_CBUTTONS) && work->held == 1) {
                work->cam_level--;
                if (work->cam_level < 0) {
                    work->cam_level = 0;
                }
            }

            if ((held & D_CBUTTONS) && work->held == 1) {
                work->cam_level++;
                if (work->cam_level > 2) {
                    work->cam_level = 2;
                }
            }

            (*shugyo4_yaenin_get_pos)(work->player, &x, &y, &z);
            (*dracam_set_steps)(work->cam, 4.0f);

            switch (work->cam_level) {
                case 0:
                    (*dracam_move_ipos)(work->cam, x, y + 50.0f, z);
                    (*dracam_move_pos)(work->cam, x, y - 100.0f, z - 20.0f);
                    break;
                case 1:
                    (*dracam_move_ipos)(work->cam, x, y + 50.0f, z);
                    (*dracam_move_pos)(work->cam, x, y - 100.0f, z - 200.0f);
                    break;
                case 2:
                    (*dracam_move_ipos)(work->cam, 0.0f, y + 50.0f, z);
                    (*dracam_move_pos)(work->cam, 0.0f, 190.0f, -315.0f);
                    break;
            }

            if (work->timer % 40 == 0) {
                lane = (*ene_util_rand)(7);

#ifdef JAPAN_0
                do {
                    other_lane = (*ene_util_rand)(7);
                } while (ABS(lane - other_lane) < 2);
#else
                tries = 0;
                do {
                    other_lane = (*ene_util_rand)(7);
                    tries++;
                } while (ABS(lane - other_lane) < 2 && tries != 20);
#endif

                x = lane * 160 / LANE_DIVISOR - 80;
                y = 400.0f;

                roller = (*shugyo4_start_task)(task, soyakata, ENE_CATEGORY_ATTACK);
                if (roller != NULL) {
                    (*shugyo4_soyakata_set_pos)(roller, x, y, z);
                }

                x = other_lane * 160 / LANE_DIVISOR - 80;
                y = 400.0f;

                roller = (*shugyo4_start_task)(task, soyakata, ENE_CATEGORY_ATTACK);
                if (roller != NULL) {
                    (*shugyo4_soyakata_set_pos)(roller, x, y, z);
                }
            }
            break;

        case SHUGYO4_CLEAR:
            (*shugyo4_yaenin_get_pos)(work->player, &x, &y, &z);

            if (work->timer == 1) {
                (*flag_set)(SAVE_FLAG_MERMAID_TRAINING_PASSED);
                PRINTF(("修行成功 \n"));
                (*SdSet)(0x13A);
                (*SdSet)(0x39);

                (*shugyo4_yaenin_jump)(work->player);
                (*dracam_set_steps)(work->cam, 40.0f);
                (*dracam_move_pos)(work->cam, x - 100.0f, y - 50.0f, z - 50.0f);
                (*dracam_move_view)(work->cam, 2560.0f);
            } else if (work->timer == 40) {
                work->timer = 0;
                work->state = SHUGYO4_END;
            }

            (*dracam_set_steps)(work->cam, 5.0f);
            (*dracam_move_ipos)(work->cam, x, y, z);
            work->timer++;
            return;

        case SHUGYO4_FAILED:
            if (work->timer == 1) {
                (*flag_set)(SAVE_FLAG_MERMAID_TRAINING_FAILED);
                PRINTF(("修行失敗 \n"));
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_MERMAID_FAINT);
                (*pl_se_play_voice)(g_pl_1, 7);
                shugyo4_yaenin_stop(work->player);
            } else if (work->timer == 60) {
                work->timer = 0;
                work->state = SHUGYO4_END;
            }

            work->timer++;
            return;

        case SHUGYO4_END:
            if (work->timer == 1) {
                shugyo4_tfade_start(work->fade, 255.0f);
            } else if (work->timer == 20) {
                if (work->cam != NULL) {
                    work->cam = (*dracam_destroy)(work->cam);
                }

                if (work->player != NULL) {
                    (*tsk_kill_with_children)(work->player);
                    work->player = NULL;
                }

                if (work->hud != NULL) {
                    work->hud = (*link2D_destroy)(work->hud);
                }

                g_sys_real.pause_disabled = 0;
                g_pl_1_sld->sx = g_pl_1_sld->sy = g_pl_1_sld->sz = 0.1f;
                g_pl_1_sld->tx = 4.0f;
                g_pl_1_sld->ty = -320.0f;
                g_pl_1_sld->tz = -480.0f;

                g_pl_1->hit_flags |= HIT_FLAG_HITTABLE;
                g_sys->pl_event_mode = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                g_cam_obj->hidden = 0;

                key->eye.x = 4.0f;
                key->eye.y = -296.0f;
                key->eye.z = -566.0f;
                key->at.x = 4.0f;
                key->at.y = -296.0f;
                key->at.z = -477.0f;

                if (!(*flag_test)(SAVE_FLAG_MERMAID_TRAINING_PASSED)) {
                    (*SdSet)(SD_ALL_OFF);
                    (*ene_talk_unlock_input)();
                    (*stage_setup_set_pos_cam)(0x154, g_pl_1_sld->tx, g_pl_1_sld->ty,
                                               g_pl_1_sld->tz, 0, 100, 0x200);
                } else {
                    (*gauge_show)();
                    shugyo4_tfade_start(work->fade, 0.0f);
                }
            } else if (work->timer == 40) {
                if ((*flag_test)(SAVE_FLAG_MERMAID_TRAINING_PASSED)) {
                    (*scTalkStart)(SC_SYUGYO_374);

                    if (work->fade != NULL) {
                        work->fade = shugyo4_tfade_delete(work->fade);
                    }

                    work->timer = 0;
                    work->state = SHUGYO4_TALK_END;
                }
            }

            work->timer++;
            return;

        case SHUGYO4_TALK_END:
            if ((*scenario_is_running)()) {
                return;
            }

            (*ene_talk_unlock_input)();
            (*pl_input_talk_wait_end)(g_pl_1);
            work->timer = 0;
            work->state = SHUGYO4_WAIT;
            return;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, key);
    }

    if (work->hud != NULL) {
        switch (work->warnings) {
            case 0:
                if ((*shugyo4_tinfo_get_time)(work->hud) == 20) {
                    (*SdSet)(SD_TEMPO_UP);
                    work->warnings++;
                }
                break;

            case 1:
                if ((*shugyo4_tinfo_get_time)(work->hud) == 10) {
                    (*SdSet)(SD_TEMPO_UP);
                    work->warnings++;
                }
                break;
        }

        (*shugyo4_yaenin_get_pos)(work->player, &x, &y, &z);
        (*shugyo4_tinfo_set_progress)(work->hud, y - (-440.0f));

        if ((*shugyo4_tinfo_get_time)(work->hud) <= 0) {
            time = (*shugyo4_tinfo_get_time)(work->hud);
            PRINTF(("time=%d \r", time));
            work->timer = 0;
            work->state = SHUGYO4_FAILED;
        }

        if (y < (-440.0f)) {
            work->timer = 0;
            work->state = SHUGYO4_FAILED;
        }

        if (380.0f < y) {
            work->timer = 0;
            work->state = SHUGYO4_CLEAR;
        }
    }

    work->timer++;
    work->buttons = held;

#ifndef JAPAN_0
    PRINTF(("Egyonin_task: out \n"));
#endif
}

void shugyo4_init(Task *task, ObjSolid *obj)
{
    Shugyo4SubWork *work = (*amem_alloc)(g_sys->memory_blocks, sizeof(Shugyo4SubWork));
    int i;

    if (work == NULL) {
        PRINTF(("Error: Not enough memory in Ebenkei! \n"));
        return;
    }

    SHUGYO4_TALK_WORK(task)->work = work;
    for (i = 0; i < 8; i++) {
    }
    (*tsk_chg)(Egyonin_task);
}
