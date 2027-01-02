/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/shugyo1.h"
#include "math_types.h"
#include "save_flags.h"
#include "tfade_work.h"
#include "enemy_tlb/door.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ocs_player.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/gfx_data.h"
#include "sys/obj.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/shugyo_uni_tex/shugyo_uni_tex.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

typedef enum Shugyo1State {
    SHUGYO1_SET = 0,
    SHUGYO1_TALK = 3,
    SHUGYO1_TALK_WAIT = 4,
    SHUGYO1_PLAY = 1,
    SHUGYO1_THROW = 2,
    SHUGYO1_CLEAR = 5,
    SHUGYO1_FAILED = 6,
    SHUGYO1_END = 7
} Shugyo1State;

typedef enum BalloonStep { BALLOON_INIT = 0, BALLOON_WAIT = 1, BALLOON_POP = 2 } BalloonStep;

typedef enum OyakataStep {
    OYAKATA_INIT_STEP = 0,
    OYAKATA_RISE_STEP = 1,
    OYAKATA_HIT_STEP = 3,
    OYAKATA_HIT_AGAIN_STEP = 4,
    OYAKATA_STOP_STEP = 7
} OyakataStep;

typedef enum OyakataState {
    OYAKATA_NONE = 0,
    OYAKATA_AT_TOP = 1,
    OYAKATA_STOP = 3,
    OYAKATA_POP = 4
} OyakataState;

// clang-format off

// <<<<< data >>>>>
unsigned short g_shugyo1_waves[] = { WAVE_SHUGYO_UNI_TEX, 0 };
// clang-format on

AnimeCamera *g_shugyo1_cam;

int g_shugyo1_tex_0;
int g_shugyo1_tex_1;
int g_shugyo1_tex_2;
int g_shugyo1_tex_3;
int g_shugyo1_tex_4;
int g_shugyo1_tex_5;
int g_shugyo1_tex_6;
int g_shugyo1_tex_7;
int g_shugyo1_tex_8;

Task *shugyo1_start_task(Task *parent, TaskFunc func, unsigned char category,
                         unsigned short wave_no)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->wave.wave_no = wave_no;
        task->wave.data = (*wave_uty_get_addr)(wave_no);
    }

    return task;
}

void shugyo1_load_waves(void)
{
    (*wave_uty_load_list)(g_shugyo1_waves);
}

void shugyo1_tinfo_load_sprites(void)
{
    g_shugyo1_tex_0 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_1, WAVE_SHUGYO_UNI_TEX);
    g_shugyo1_tex_1 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_2, WAVE_SHUGYO_UNI_TEX);
    g_shugyo1_tex_2 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_3, WAVE_SHUGYO_UNI_TEX);
    g_shugyo1_tex_3 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_silver, WAVE_STATUS_UNI_TEX);
    g_shugyo1_tex_4 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_gold, WAVE_STATUS_UNI_TEX);
    g_shugyo1_tex_5 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_koban, WAVE_STATUS_UNI_TEX);
    g_shugyo1_tex_6 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_katana, WAVE_STATUS_UNI_TEX);
    g_shugyo1_tex_7 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_bazooka, WAVE_STATUS_UNI_TEX);
    g_shugyo1_tex_8 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kunai, WAVE_STATUS_UNI_TEX);
}

void shugyo1_tinfo_free_sprites(void)
{
    (*yamamoto_free_tex)(g_shugyo1_tex_0);
    (*yamamoto_free_tex)(g_shugyo1_tex_1);
    (*yamamoto_free_tex)(g_shugyo1_tex_2);
    (*yamamoto_free_tex)(g_shugyo1_tex_3);
    (*yamamoto_free_tex)(g_shugyo1_tex_4);
    (*yamamoto_free_tex)(g_shugyo1_tex_5);
    (*yamamoto_free_tex)(g_shugyo1_tex_6);
    (*yamamoto_free_tex)(g_shugyo1_tex_7);
}

void shugyo1_tfade_main(Task *task, ObjSolid *obj)
{
    TfadeWork *L = TFADE_WORK(task);
    float diff;
    Gfx *gfx;

    if (L->step > 0.001) {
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
        (*yamamoto_fill_rect)(gfx, 0, 0, 320, 240, L->r, L->g, L->b, (int)L->alpha);
    }
}

int shugyo1_tfade_delete(Task *task)
{
    TfadeWork *L = TFADE_WORK(task);

    if (L->dl != NULL) {
        (*amem_free)(g_sys->memory_blocks, L->dl);
    }

    (*tsk_kill_with_children)(task);
    return 0;
}

void shugyo1_nop(void) {}

void shugyo1_tfade_set_alpha(Task *task, float alpha)
{
    TfadeWork *L = TFADE_WORK(task);

    L->alpha = alpha;
}

void shugyo1_nop_2(void) {}

void shugyo1_tfade_start(Task *task, float target)
{
    TfadeWork *L = TFADE_WORK(task);

    L->target = target;
    L->step = ABS_DIFF(L->target, L->alpha) / L->duration;
}

Task *shugyo1_tfade_create(Task *parent)
{
    Task *task = (*tsk_create_last_from)(parent, shugyo1_tfade_main, WAVE_SHUGYO1_TLB);
    Gfx *dl;
    Task *header;
    TfadeWork *L;

    if (task == NULL) {
        return NULL;
    }

    header = task;
    header->status = 0;
    L = TFADE_WORK(task);
    dl = (*amem_alloc)(g_sys->memory_blocks, 0x20);
    L->dl = dl;

    if (dl == NULL) {
        PRINTF(("Error: not enough memory in tfade_create\n"));
        (*shugyo1_tfade_delete)(task);
        return NULL;
    }

    (*yamamoto_alloc_solid_front)(header, 11);
    L->duration = 16.0f;
    L->alpha = 255.0f;
    return task;
}

void shugyo1_nop_3(void) {}

void shugyo1_tinfo_task(Task *task, ObjSolid *obj)
{
    Shugyo1TinfoWork *L = SHUGYO1_TINFO_WORK(task);
    Gfx *gfx;
    int x;
    int y;

    (*link2D_update)(task);
    x = L->link.offset_x;
    y = L->link.offset_y;
    (*yamamoto_clear_sp_screen)(L->sprite);
    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_shugyo1_tex_0, 0, 0);
    (*yamamoto_finish_sp_screen)(L->sprite);
    gfx = L->dl;
    L->model->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);

    (*yamamoto_set_font_pal)(gfx, 3);
    gfx = (*yamamoto_begin_text)(gfx);
    (*yamamoto_set_font_size)(12, 16, 0, 4);
    (*yamamoto_draw_number)(gfx, x + 132, y + 20, L->time / 30, 2);

    if (--L->time < 0) {
        L->time = 0;
    }
}

void shugyo1_tinfo_delete(Task *task)
{
    Shugyo1TinfoWork *L = SHUGYO1_TINFO_WORK(task);

    if (task != NULL) {
        (*shugyo1_tinfo_free_sprites)();
        (*yamamoto_free_sp_screen)(L->sprite);

        if (L->dl != NULL) {
            (*amem_free)(g_sys->memory_blocks, L->dl);
        }
    }
}

void shugyo1_tinfo_set_time(Task *task, int seconds)
{
    Shugyo1TinfoWork *L = SHUGYO1_TINFO_WORK(task);

    L->time = seconds * 30;
}

int shugyo1_tinfo_get_time(Task *task)
{
    Shugyo1TinfoWork *L = SHUGYO1_TINFO_WORK(task);

    return L->time / 30;
}

void shugyo1_nop_4(void) {}

Task *shugyo1_tinfo_create(Task *parent, int x, int y, int draw_list)
{
    Task *task;
    Shugyo1TinfoWork *L;
    ObjSolid *model;
    int frame_sprite;
    int sprite;
    ObjSprite *node;

    task = (*tsk_create_last_from)(parent, shugyo1_tinfo_task, WAVE_SHUGYO1_TLB);
    if (task == NULL) {
        return NULL;
    }

    L = SHUGYO1_TINFO_WORK(task);
    (*link2D_set_parent)(task, NULL);
    (*link2D_set_pos)(task, x, y);
    L->link.destroy = (void (*)(Task *))shugyo1_tinfo_delete;
    (*init_sp_screen)();
    (*shugyo1_tinfo_load_sprites)();

    L->model = model = (*yamamoto_alloc_solid_front)(task, draw_list + 1);
    if (model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        (*shugyo1_tinfo_delete)(task);
        return NULL;
    }

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 500);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        (*shugyo1_tinfo_delete)(task);
        return NULL;
    }

    L->frame_sprite = frame_sprite = (*yamamoto_create_sp_screen)(task, 2, draw_list - 1);
    if (frame_sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo1_tinfo_delete)(task);
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 160;

    L->sprite = sprite = (*yamamoto_create_sp_screen)(task, 5, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo1_tinfo_delete)(task);
        return NULL;
    }

    (*write_sprite)(L->frame_sprite, 112, 19, 32, 16, g_shugyo1_tex_1, 32, 0);
    (*write_sprite)(L->frame_sprite, 144, 19, 32, 16, g_shugyo1_tex_1, 32, 0);
    (*yamamoto_finish_sp_screen)(L->frame_sprite);
    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_shugyo1_tex_0, 0, 0);
    (*yamamoto_finish_sp_screen)(L->sprite);

    return task;
}

void shugyo1_explosion_fade(Task *task, ObjSolid *obj)
{
    Shugyo1ExplosionWork *L = SHUGYO1_EXPLOSION_WORK(task);

    (*ene_util_env_color_dl)(task, L->alpha -= 248.0 / 30, 0, 0, 0);

    if (L->alpha < 248.0 / 30) {
        (*tsk_kill_self_and_children)();
    }
}

void shugyo1_explosion_wait(Task *task, ObjSolid *obj)
{
    Shugyo1ExplosionWork *L = SHUGYO1_EXPLOSION_WORK(task);

    if (task->Etimer--) {
        return;
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_MOVE;
    L->alpha = 248;
    (*ene_util_set_model)(task, 4);
    (*ene_util_face_cam)(task);
    (*ocs_player_tex_anim_set)(task, 1, 1.2f, 0);
    (*tsk_chg)(shugyo1_explosion_fade);
}

void shugyo1_explosion_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xB4, 0, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Eflags_04 = ENE_FLAG_MOVE;
    (*tsk_chg)(shugyo1_explosion_wait);
}

void shugyo1_box_main(Task *task, ObjSolid *obj)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);
    Task *piece;
    int i;
    int angle;

    switch (L->step) {
        case 0:
            task->Etype = task->Etype2 = 444;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
            task->Egravity = 0;
            task->hit_kind = HIT_KIND_BODY;

            obj->sx = obj->sy = obj->sz = 0.1f;
            (*ene_util_set_model_scaled)(task, 2);
            (*ene_util_set_atk_sphere)(task, 0, 0, 0);
            L->state = 1;
            L->step = 1;
            break;

        case 1:
            if (!(task->Eflags_0c & ENE_STATE_HELD)) {
                (*ene_util_set_atk_sphere)(task, 20, 0, 0);
                task->Egravity = 10;
            }

            if (task->Eflags_0c & (ENE_STATE_TOUCHED | ENE_STATE_ON_FLOOR | ENE_STATE_AT_WALL)) {
                (*sd_location_play_pos_range)(0x106, g_shugyo1_cam, obj->tx, obj->ty, obj->tz,
                                              1000.0f);
                piece = (*shugyo1_start_task)(task, shugyo1_explosion_init, ENE_CATEGORY_EFFECT,
                                              WAVE_SHUGYO1_TLB);
                if (piece != NULL) {
                    (*ene_util_scale_by)(piece, 1.5f);

                    for (i = 0; i < 4; i++) {
                        piece = (*ene_util_create_child)(task, ene_common_smoke_init,
                                                         ENE_CATEGORY_EFFECT);
                        if (piece != NULL) {
                            (*ene_util_scale_by)(piece, (float)(*ene_util_rand)(5) / 10.0 + 0.5);
                            angle = i * 0x400 / 3;
                            (*ene_move_set_vel)(piece, (float)(*ene_util_rand)(2) / 10.0 + 0.5,
                                                0x3F0, angle);
                        }
                    }
                }

                L->state = 0;
            }

            if (obj->ty < 0.0f) {
                L->state = 0;
            }
            break;
    }
}

signed char shugyo1_box_get_state(Task *task)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);

    return L->state;
}

void shugyo1_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void shugyo1_balloon_main(Task *task, ObjSolid *obj)
{
    Task *piece;
    int i;
    int angle;

    switch (SHUGYO1_SCRIPT_OBJECT_WORK(task)->step) {
        case BALLOON_INIT:
            task->Eflags_04 = ENE_FLAG_VISIBLE;
            (*ene_util_set_model_scaled)(task, 3);
            (*ene_util_face_cam)(task);

            obj->init_glist = g_gfx_data_lit_tex_edge_dl;
            obj->sx = obj->sy = obj->sz = 0.5f;
            obj->ty = 150.0f;

            SHUGYO1_SCRIPT_OBJECT_WORK(task)->step = BALLOON_WAIT;
            break;

        case BALLOON_WAIT:
            break;

        case BALLOON_POP:
            (*sd_location_play_pos_range)(0x291, g_shugyo1_cam, obj->tx, obj->ty, obj->tz, 1000.0f);
            piece = (*shugyo1_start_task)(task, shugyo1_explosion_init, ENE_CATEGORY_EFFECT,
                                          WAVE_SHUGYO1_TLB);
            if (piece != NULL) {
                (*ene_util_scale_by)(piece, 3.0f);

                for (i = 0; i < 5; i++) {
                    piece =
                        (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
                    if (piece != NULL) {
                        (*ene_util_scale_by)(piece, (float)(*ene_util_rand)(5) / 10.0 + 2.0);
                        angle = i * 0x400 / 3;
                        (*ene_move_set_vel)(piece, (float)(*ene_util_rand)(2) / 10.0 + 2.0, 0x3F0,
                                            angle);
                    }
                }

                for (i = 0; i < 3; i++) {
                    (*ene_util_debris_create)(task);
                }
            }

            (*tsk_kill_self_and_children)();
            break;
    }
}

void shugyo1_balloon_pop(Task *task)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);

    L->step++;
}

void shugyo1_oyakata_main(Task *task, ObjSolid *obj)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);
    float dist;
    int angle;
    float fade;
    Task *base = task;

    if (L->speed > 0.001) {
        if (L->target_y < L->y) {
            dist = -(L->target_y - L->y);
        } else {
            dist = L->target_y - L->y;
        }

        if (dist < L->speed) {
            L->y = L->target_y;
            L->speed = 0.0f;
        } else if (L->target_y < L->y) {
            L->y -= L->speed;
        } else {
            L->y += L->speed;
        }
    }

    switch (L->state) {
        case OYAKATA_STOP:
            L->step = OYAKATA_STOP_STEP;
            break;
        case OYAKATA_POP:
            shugyo1_balloon_pop(L->balloon);
            L->step = OYAKATA_STOP_STEP;
            break;
        default:
            break;
    }

    switch (L->step) {
        case OYAKATA_INIT_STEP:
            base->Etype = base->Etype2 = 444;
            base->Eflags_04 =
                ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG;
            (*ene_util_set_hit_cylinder)(base, 50, 120, 0);
            (*ene_util_set_model_scaled)(base, 0);
            obj->sx = obj->sy = obj->sz = 1.0f;

            L->balloon = (*shugyo1_start_task)(base, shugyo1_balloon_main, ENE_CATEGORY_MAIN,
                                               WAVE_SHUGYO1_TLB);
            L->step = OYAKATA_RISE_STEP;
            L->y = -130.0f;
            break;

        case OYAKATA_RISE_STEP:
            if (base->Eflags_0c & ENE_STATE_GOT_HIT) {
                L->y -= 8.0f;

                if (g_shugyo1_cam != NULL) {
                    (*sd_location_play_pos_range)(0x13B, g_shugyo1_cam, obj->tx, obj->ty, obj->tz,
                                                  1000.0f);
                }

                if (L->y < -130.0f) {
                    L->y = -130.0f;
                }

                L->timer = 0;
                L->step = OYAKATA_HIT_STEP;
            }

            if (L->next_rise < L->timer) {
                L->y += 0.4;

                if (L->next_rise + L->rise_time < L->timer) {
                    L->next_rise = (*ene_util_rand)(400) + L->timer;
                    L->rise_time = (*ene_util_rand)(240) + 10;
                }
            } else {
                L->y += 0.05;
            }
            break;

        case OYAKATA_HIT_STEP:
            L->state = OYAKATA_NONE;

            if (base->Eflags_0c & ENE_STATE_GOT_HIT) {
                L->y -= 16.0f;

                if (g_shugyo1_cam != NULL) {
                    (*sd_location_play_pos_range)(0x13B, g_shugyo1_cam, obj->tx, obj->ty, obj->tz,
                                                  1000.0f);
                }

                L->timer = 0;
                L->step = OYAKATA_HIT_AGAIN_STEP;
            }

            if (L->timer < 60) {
                angle = L->timer * 15 * 0x400 / 60;
                fade = (60 - L->timer) / 60.0f;
                obj->sx = obj->sy = obj->sz = (*trig_sin)(angle) * 0.1 * fade * fade + 1.0;
            }

            if (L->timer > 60) {
                L->step = OYAKATA_RISE_STEP;
            }
            break;

        case OYAKATA_HIT_AGAIN_STEP:
            L->state = OYAKATA_NONE;

            if (base->Eflags_0c & ENE_STATE_GOT_HIT) {
                if (g_shugyo1_cam != NULL) {
                    (*sd_location_play_pos_range)(0x13B, g_shugyo1_cam, obj->tx, obj->ty, obj->tz,
                                                  1000.0f);
                }

                L->timer = 0;
                L->y = -130.0f;
            }

            if (L->timer < 60) {
                angle = L->timer * 15 * 0x400 / 60;
                fade = (60 - L->timer) / 60.0f;
                obj->sx = obj->sy = obj->sz = (*trig_sin)(angle) * 0.1 * fade * fade + 1.0;
            }

            if (L->timer > 60) {
                L->step = OYAKATA_RISE_STEP;
            }
            break;

        case OYAKATA_STOP_STEP:
            break;
    }

    if (L->y > -10.0f) {
        L->state = OYAKATA_AT_TOP;
    }

    obj->ty = L->y;
    L->timer++;
}

signed char shugyo1_oyakata_get_state(Task *task)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);

    return L->state;
}

void shugyo1_oyakata_set_state(Task *task, int state)
{
    Shugyo1ScriptObjectWork *L = SHUGYO1_SCRIPT_OBJECT_WORK(task);

    L->state = state;
}

void shugyo1_nop_5(void) {}

void shugyo1_nop_6(void) {}

void shugyo1_place_at_angle(Task *task, unsigned short angle)
{
    float radius = 185.0f;
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tz = (*trig_cos)(angle)*radius;
    model->tx = (*trig_sin)(angle)*radius;
    model->ry = angle;
}

void shugyo1_main(Task *task, ObjSolid *obj)
{
    Shugyo1SubWork *work = SHUGYO1_WORK(task)->work;
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    short stick_x = g_sys->controller[0].stick_raw_x;
    int i;
    int j;
    Task *fade;
    unsigned int held = g_sys->controller[0].btn_held_down;
    Task *oyakata;
    Task *hud;

    if (held == work->last_held) {
        work->held_frames++;
    } else {
        work->held_frames = 1;
    }

    for (i = 0; i < 3; i++) {
        if (work->boxes[i] != NULL && !(*shugyo1_box_get_state)(work->boxes[i])) {
            (*tsk_kill_with_children)(work->boxes[i]);
            work->boxes[i] = NULL;
        }
    }

    switch (work->state) {
        case SHUGYO1_SET:
            if (work->timer < 2) {
                break;
            }

            task->Eflags_04 = ENE_FLAG_VISIBLE;
            (*ene_util_set_model_scaled)(task, 1);
            obj->sx = obj->sy = obj->sz = 0.1f;
            obj->tx = obj->ty = obj->tz = 0.0f;
            (*shugyo1_load_waves)();
            (*gauge_hide)();
            g_cam_obj->hidden = 1;

            work->cam = (*dracam_create)(task, 0);
            (*dracam_set_view)(work->cam, 0x12C0);
            (*dracam_set_ipos)(work->cam, 0.0f, 45.0f, 0.0f);
            (*dracam_set_steps)(work->cam, 6.0f);
            g_shugyo1_cam = (*dracam_get_cam)(work->cam);

            (*stage_setup_light_color)(0, 0, 0);
            work->light = (*dralig_create)(task, 0);
            (*dralig_set_ambient)(work->light, 0x40, 0x40, 0x40);
            g_sys->event_input_locked = 1;
            g_sys->pl_event_mode = 1;
            (*pl_act_set)(g_pl_1, PL_STATE_DEMO_STAND);
            g_ene_mgr.limits[0] = 40;
            work->timer = 0;
            work->state = SHUGYO1_TALK;
            break;

        case SHUGYO1_TALK:
            if (work->timer < 6) {
                break;
            }

            (*scTalkStart)(SC_SYUGYO_371);
            work->state = SHUGYO1_TALK_WAIT;
            break;

        case SHUGYO1_TALK_WAIT:
            if ((*scenario_is_running)()) {
                break;
            }

#ifdef JAPAN_0
            hud = (*shugyo1_tinfo_create)(task, 24, 8, 10);
#else
            hud = (*shugyo1_tinfo_create)(task, 24, 8, 9);
#endif
            work->hud = hud;
            (*shugyo1_tinfo_set_time)(hud, 100);

            for (i = 0; i < 6; i++) {
                oyakata = (*shugyo1_start_task)(task, shugyo1_oyakata_main, ENE_CATEGORY_TARGET,
                                                WAVE_SHUGYO1_TLB);
                work->oyakatas[i] = oyakata;
                (*shugyo1_place_at_angle)(oyakata, i * 0x400 / 6);
                PRINTF((" Eballoon start %x\n", oyakata));
            }

            work->state = SHUGYO1_PLAY;
            break;

        case SHUGYO1_PLAY:
            PRINTF(("一触即発のステージ本体 \n"));
            work->angle -= stick_x / 8;
            work->angle &= 0x3FF;

            if (!(*pl_interact_lift_get_held)(g_pl_1)) {
                for (i = 0; i < 3; i++) {
                    if (work->boxes[i] == NULL) {
                        work->boxes[i] = (*shugyo1_start_task)(
                            task, shugyo1_box_main, ENE_CATEGORY_ATTACK, WAVE_SHUGYO1_TLB);
                        (*shugyo1_set_pos)(work->boxes[i], 0.0f, 0.0f, 0.0f);
                        (*pl_interact_lift_hold)(g_pl_1, work->boxes[i]);
                        (*pl_act_set)(g_pl_1, PL_STATE_DEMO_PICK_UP);
                        break;
                    }
                }
            }

            if ((held & B_BUTTON) && work->held_frames == 1
                && (*pl_interact_lift_get_held)(g_pl_1)) {
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_THROW_START);
                work->state = SHUGYO1_THROW;
            }
            break;

        case SHUGYO1_THROW:
            work->angle -= stick_x / 8;
            work->angle &= 0x3FF;

            if ((*anime_get_frame_count)(g_pl_1_sld)-1.0f <= g_pl_1_sld->time) {
                (*SdSet)(0x20A);
                (*pl_se_play_rand_sd)(g_pl_1, 4);
                (*pl_interact_lift_throw)(g_pl_1, 0.0f, 4.4f, 1.8f);
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_THROW_END);
                work->state = SHUGYO1_PLAY;
            }
            break;

        case SHUGYO1_CLEAR:
            if (work->timer == 1) {
                PRINTF(("修行クリア \n"));
                (*flag_set)(SAVE_FLAG_SUDDEN_IMPACT_TRAINING_PASSED);

                for (i = 0; i < 3; i++) {
                    if (work->boxes[i] != NULL) {
                        (*tsk_kill_with_children)(work->boxes[i]);
                        work->boxes[i] = NULL;
                    }
                }

                (*pl_interact_lift_hold)(g_pl_1, NULL);

                if (work->hud != NULL) {
                    work->hud = (*link2D_destroy)(work->hud);
                }

                (*pl_act_set)(g_pl_1, PL_STATE_ITEM_GET);
                g_pl_1_sld->ry = ANGLE_BILLBOARD;
            } else if (work->timer == 90) {
                work->timer = 0;
                work->state = SHUGYO1_END;
            }

            work->timer++;
            return;

        case SHUGYO1_FAILED:
            if (work->timer == 1) {
                PRINTF(("修行失敗 \n"));
                (*flag_set)(SAVE_FLAG_SUDDEN_IMPACT_TRAINING_FAILED);

                for (i = 0; i < 3; i++) {
                    if (work->boxes[i] != NULL) {
                        (*tsk_kill_with_children)(work->boxes[i]);
                        work->boxes[i] = NULL;
                    }
                }

                (*pl_interact_lift_hold)(g_pl_1, NULL);

                if (work->hud != NULL) {
                    work->hud = (*link2D_destroy)(work->hud);
                }

                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_FAINT);
                (*SdSet)(0x157);
                (*pl_se_play_voice)(g_pl_1, 7);
            } else if (work->timer == 60) {
                (*SdSet)(0x202);
            } else if (work->timer == 120) {
                work->timer = 0;
                work->state = SHUGYO1_END;
            }

            work->timer++;
            return;

        case SHUGYO1_END:
            if (g_pl_1->Pstate == PL_STATE_IDLE) {
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_STAND);
            }

            if (work->timer == 1) {
                fade = shugyo1_tfade_create(task);
                shugyo1_tfade_set_alpha(fade, 0.0f);
                shugyo1_tfade_start(fade, 255.0f);
            } else if (work->timer == 20) {
                (*ene_talk_unlock_input)();
                (*stage_setup_light_color)(0xFF, 0xFF, 0xFF);
                g_sys_real.no_enter_walk = 1;
                (*flag_set)(SAVE_FLAG_TRAINING_ENDED);
                (*stage_setup_go_back_mode)(1);
            }

            work->timer++;
            return;
    }

    if (work->hud != NULL) {
        if (!(*shugyo1_tinfo_get_time)(work->hud)) {
            work->timer = 0;
            work->state = SHUGYO1_CLEAR;
        }
    }

    for (i = 0; i < 6; i++) {
        if (work->oyakatas[i] != NULL
            && (*shugyo1_oyakata_get_state)(work->oyakatas[i]) == OYAKATA_AT_TOP) {
            for (j = 0; j < 6; j++) {
                shugyo1_oyakata_set_state(work->oyakatas[j], OYAKATA_STOP);
            }

            shugyo1_oyakata_set_state(work->oyakatas[i], OYAKATA_POP);
            work->timer = 0;
            work->state = SHUGYO1_FAILED;
            work->angle = i * 0x400 / 6 + 0x200;
        }
    }

    if (work->light != NULL) {
        (*dralig_move_dir)(work->light, (*trig_sin)(work->angle) * 80.0f, 100.0f,
                           (*trig_cos)(work->angle) * 80.0f);
    }

    if (work->cam != NULL) {
        (*dracam_move_pos)(work->cam, (*trig_sin)(work->angle) * 80.0f, 40.0f,
                           (*trig_cos)(work->angle) * 80);
        (*dracam_copy_cam)(work->cam, key);
    }

    obj->ry = work->angle;

#if !defined(JAPAN_0) && !defined(JAPAN_1)
    g_pl_1->Pcontrol->forced_move = 0;
    g_pl_1->Pcontrol->forced_angle = 0;
#endif

    g_pl_1->Pangle = (work->angle + 0x200) & 0x3FF;
    g_pl_1_sld->ry = (work->angle + 0x200) & 0x3FF;
    g_pl_1_sld->tx = 0.0f;
    g_pl_1_sld->ty = 25.0f;
    g_pl_1_sld->tz = 0.0f;

    g_pl_shadow_obj->sy = 0.0f;
    g_pl_shadow_obj->ry = (work->angle + 0x200) & 0x3FF;
    g_pl_shadow_obj->tx = 0.0f;
    g_pl_shadow_obj->ty = 25.0f;
    g_pl_shadow_obj->tz = 0.0f;

    work->timer++;
    work->last_held = held;
}

void Egoe_angry(Task *task, ObjSolid *obj)
{
    Shugyo1SubWork *work = (*amem_alloc)(g_sys->memory_blocks, sizeof(Shugyo1SubWork));
    int i;

    if (work == NULL) {
        PRINTF(("Error: Not enough memory in Egoe_angry! \n"));
        return;
    }

    SHUGYO1_WORK(task)->work = work;
    for (i = 0; i < 15; i++) {
    }
    (*tsk_chg)(shugyo1_main);
}
