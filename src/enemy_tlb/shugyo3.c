/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/shugyo3.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/atk_main.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_se.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/obj.h"
#include "sys/save.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/shugyo_uni_tex/shugyo_uni_tex.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

typedef enum Shugyo3State {
    SHUGYO3_SET = 0,
    SHUGYO3_TALK = 1,
    SHUGYO3_TALK_WAIT = 2,
    SHUGYO3_PLAY = 3,
    SHUGYO3_CLEAR = 6,
    SHUGYO3_FAILED = 5,
    SHUGYO3_END = 7,
    SHUGYO3_ERROR = 4
} Shugyo3State;

// clang-format off

// <<<<< data >>>>>
unsigned short g_shugyo3_waves[] = { WAVE_SHUGYO_UNI_TEX, 0 };

unsigned short g_shugyo3_unused_times[] = { 3200, 6400, 9600, 0 };

float g_shugyo3_cam_dists[3] = { 50.0f, 200.0f, 400.0f };
// clang-format on

int g_shugyo3_tex_0;
int g_shugyo3_tex_1;
int g_shugyo3_tex_2;
int g_shugyo3_tex_3;
int g_shugyo3_tex_4;
int g_shugyo3_tex_5;
int g_shugyo3_tex_6;
int g_shugyo3_tex_7;

Task *shugyo3_start_task(Task *parent, TaskFunc func, unsigned char category)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->wave.wave_no = WAVE_SHUGYO3_TLB;
        task->wave.data = (*wave_uty_get_addr)(WAVE_SHUGYO3_TLB);
    }

    return task;
}

void shugyo3_load_waves(void)
{
    (*wave_uty_load_list)(g_shugyo3_waves);
}

void shugyo3_tinfo_load_sprites(void)
{
    g_shugyo3_tex_0 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_1, WAVE_SHUGYO_UNI_TEX);
    g_shugyo3_tex_1 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_2, WAVE_SHUGYO_UNI_TEX);
    g_shugyo3_tex_2 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_silver, WAVE_STATUS_UNI_TEX);
    g_shugyo3_tex_3 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_gold, WAVE_STATUS_UNI_TEX);
    g_shugyo3_tex_4 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_koban, WAVE_STATUS_UNI_TEX);
    g_shugyo3_tex_5 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_katana, WAVE_STATUS_UNI_TEX);
    g_shugyo3_tex_6 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_bazooka, WAVE_STATUS_UNI_TEX);
    g_shugyo3_tex_7 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kunai, WAVE_STATUS_UNI_TEX);
}

void shugyo3_tinfo_free_sprites(void)
{
    (*yamamoto_free_tex)(g_shugyo3_tex_0);
    (*yamamoto_free_tex)(g_shugyo3_tex_1);
    (*yamamoto_free_tex)(g_shugyo3_tex_2);
    (*yamamoto_free_tex)(g_shugyo3_tex_3);
    (*yamamoto_free_tex)(g_shugyo3_tex_4);
    (*yamamoto_free_tex)(g_shugyo3_tex_5);
    (*yamamoto_free_tex)(g_shugyo3_tex_6);
}

void shugyo3_nop(void) {}

void shugyo3_tinfo_task(Task *task, ObjSolid *obj)
{
    Shugyo3TinfoWork *L = SHUGYO3_TINFO_WORK(task);
    Gfx *gfx;
    int x;
    int y;

    (*link2D_update)(task);
    x = L->link.offset_x;
    y = L->link.offset_y;
    gfx = L->dl;
    L->model->init_glist = (Gfx *)((unsigned int)gfx | ANIME_GLIST_COPY);

    (*yamamoto_set_font_pal)(gfx, 3);
    gfx = (*yamamoto_begin_text)(gfx);
    (*yamamoto_set_font_size)(12, 16, 0, 4);
    (*yamamoto_draw_number)(gfx, x + 132, y + 20, L->time / 40, 2);

    if (--L->time < 0) {
        L->time = 0;
    }
}

void shugyo3_tinfo_delete(Task *task)
{
    Shugyo3TinfoWork *L = SHUGYO3_TINFO_WORK(task);

    if (task != NULL) {
        (*shugyo3_tinfo_free_sprites)();
        (*yamamoto_free_sp_screen)(L->sprite);

        if (L->dl != NULL) {
            (*amem_free)(g_sys->memory_blocks, L->dl);
        }
    }
}

void shugyo3_tinfo_set_time(Task *task, int seconds)
{
    Shugyo3TinfoWork *L = SHUGYO3_TINFO_WORK(task);

    L->time = seconds * 40;
}

int shugyo3_tinfo_get_time(Task *task)
{
    Shugyo3TinfoWork *L = SHUGYO3_TINFO_WORK(task);

    return L->time / 40;
}

Task *shugyo3_tinfo_create(Task *parent, int x, int y, int draw_list)
{
    Task *task;
    Shugyo3TinfoWork *L;
    ObjSolid *model;
    int frame_sprite;
    int sprite;
    ObjSprite *node;

    task = (*tsk_create_last_from)(parent, shugyo3_tinfo_task, WAVE_SHUGYO3_TLB);
    if (task == NULL) {
        return NULL;
    }

    L = SHUGYO3_TINFO_WORK(task);
    (*link2D_set_parent)(task, NULL);
    (*link2D_set_pos)(task, x, y);
    L->link.destroy = shugyo3_tinfo_delete;
    (*init_sp_screen)();
    (*shugyo3_tinfo_load_sprites)();

    L->model = model = (*yamamoto_alloc_solid_front)(task, draw_list + 1);
    if (model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        (*shugyo3_tinfo_delete)(task);
        return NULL;
    }

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 500);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        (*shugyo3_tinfo_delete)(task);
        return NULL;
    }

    L->frame_sprite = frame_sprite = (*yamamoto_create_sp_screen)(task, 2, draw_list - 1);
    if (frame_sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo3_tinfo_delete)(task);
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 160;

    L->sprite = sprite = (*yamamoto_create_sp_screen)(task, 1, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo3_tinfo_delete)(task);
        return NULL;
    }

    (*write_sprite)(L->frame_sprite, 112, 19, 32, 16, g_shugyo3_tex_1, 32, 0);
    (*write_sprite)(L->frame_sprite, 144, 19, 32, 16, g_shugyo3_tex_1, 32, 0);
    (*yamamoto_finish_sp_screen)(L->frame_sprite);
    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_shugyo3_tex_0, 0, 0);
    (*yamamoto_finish_sp_screen)(L->sprite);

    return task;
}

void shugyo3_retract_main(Task *task, ObjSolid *obj)
{
    Shugyo3RetractWork *L = SHUGYO3_RETRACT_WORK(task);
    Task *base = task;
    unsigned short phase;
    float dist;

    switch (SHUGYO3_RETRACT_WORK(task)->state) {
        case 0:
            PRINTF(("ひっこむ足場をセットします。\n "));
            base->Etype = base->Etype2 = 434;
            base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
            base->Eflags_08 |= ENE_ATTR_CARRY_PL;

            (*ene_util_set_model_scaled)(base, 0);
            base->Ecol_entry = 0;
            obj->sx = obj->sy = obj->sz = 0.1f;
            SHUGYO3_RETRACT_WORK(task)->state = 1;
            break;

        case 1:
            if (L->frame % L->period == 0) {
                base->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
            } else {
                base->Eflags_04 |= ENE_FLAG_RIDEABLE;
            }

            phase = (L->frame << 10) / L->period;
            dist = (*trig_sin)(phase)*L->radius + L->offset;
            obj->ry = (L->angle - 0x100) & 0x3FF;
            obj->tz = (*trig_cos)(L->angle) * dist;
            obj->tx = (*trig_sin)(L->angle) * dist;
            obj->ty = L->y;
            L->frame++;

            if (ABS(g_pl_1_sld->ty - obj->ty) < 30.0f) {
                base->Eflags_04 |= ENE_FLAG_RIDEABLE;
            } else {
                base->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
            }
    }
}

void shugyo3_retract_setup(Task *task, float y, unsigned short angle, float offset, float radius,
                           float period, float frame)
{
    Shugyo3RetractWork *L = SHUGYO3_RETRACT_WORK(task);

    L->angle = angle;
    L->y = y;
    L->period = period;
    L->offset = offset;
    L->radius = radius;
    L->frame = frame;
}

void shugyo3_turn_main(Task *task, ObjSolid *obj)
{
    Shugyo3TurnWork *L = SHUGYO3_TURN_WORK(task);

    switch (L->state) {
        case 0:
            PRINTF(("回転足場をセットします。\n "));
            task->Etype = task->Etype2 = 434;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_RIDEABLE;
            task->Eflags_08 |= ENE_ATTR_CARRY_PL;

            (*ene_util_set_model_scaled)(task, 1);
            task->Ecol_entry = 1;
            obj->sx = obj->sy = obj->sz = 0.1f;
            L->state = 1;
            break;

        case 1:
            obj->ry += L->spin;
            obj->ty = L->y;
            if (ABS(g_pl_1_sld->ty - obj->ty) < 30.0f) {
                task->Eflags_04 |= ENE_FLAG_RIDEABLE;
            } else {
                task->Eflags_04 &= ~ENE_FLAG_RIDEABLE;
            }
            break;
    }
}

void shugyo3_turn_setup(Task *task, float y, unsigned short yaw, unsigned short spin)
{
    Shugyo3TurnWork *L = SHUGYO3_TURN_WORK(task);
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->ry = yaw;
    L->spin = spin;
    L->y = y;
}

void shugyo3_nop_2(void) {}

void shugyo3(Task *task, ObjSolid *obj)
{
    Shugyo3Shugyo3Work *L = SHUGYO3_SHUGYO3_WORK(task);
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    Task *ride;
    Task *hud;
    float x;
    float y;
    float z;
    float dist_sq;
    float eye_y;
    float lift;
    int time;
    unsigned short angle;
    float dist;
    float cam_dist;
    unsigned int held;

    held = g_sys->controller[0].btn_held_down;

    if (g_sys->controller[0].stick_raw_x < -40) {
        held |= L_JPAD;
    } else if (g_sys->controller[0].stick_raw_x > 40) {
        held |= R_JPAD;
    }

    if (g_sys->controller[0].stick_raw_y < -40) {
        held |= D_JPAD;
    } else if (g_sys->controller[0].stick_raw_y > 40) {
        held |= U_JPAD;
    }

    if (held == L->last_held) {
        L->held_frames++;
    } else {
        L->held_frames = 1;
    }

    x = g_pl_1_sld->tx;
    y = g_pl_1_sld->ty + 15.0f;
    z = g_pl_1_sld->tz;
    angle = (*trig_atan2)(x, z);
    dist_sq = x * x + z * z;
    dist = (*_nsqrtf)(dist_sq);
    PRINTF(("calc_cpos: %d,%d \n", angle, (int)dist));

    switch (L->state) {
        case SHUGYO3_ERROR:
            PRINTF(("サスケ飛行術: エラーが発生しました\n "));
            return;

        case SHUGYO3_SET:
            if (L->timer < 2) {
                break;
            }

            (*gauge_hide)();
            (*shugyo3_load_waves)();
            g_sys->pl_event_mode = 4;
            g_save.stats = g_stats;

            g_stats.character = 1;
            g_stats.max_health = 20;
            g_stats.health = 20;
            g_stats.money = 0;
            g_stats.healing_item = HEALING_ITEM_NONE;
            g_stats.helmet = 0;
            g_stats.armor = 0;

            (*dracam_hide_pl_cam)();
            L->cam = (*dracam_create)(task, 0);
            L->cam_level = 0;

            (*dracam_set_view)(L->cam, 0xC80);
            (*dracam_set_steps)(L->cam, 10.0f);
            (*dracam_set_ipos)(L->cam, x, y, z);
            (*dracam_set_pos)(L->cam, (*trig_sin)(angle) * (dist + 50.0f), y - 10.0f,
                              (*trig_cos)(angle) * (dist + 50.0f));
            (*dracam_hide_stage_light)();

            L->light = (*dralig_create)(task, 0);
            (*dralig_set_ambient)(L->light, 0x40, 0x40, 0x40);
            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 70.0f, 0x255, 30.0f, 20.0f, 360.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 120.0f, 0x3AA, 30.0f, 20.0f, 360.0f, 90.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 145.0f, 0x55, 30.0f, 20.0f, 360.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 195.0f, 0x1AA, 30.0f, 20.0f, 360.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 260.0f, 0x1AA, 2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 285.0f, 0x100, -2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 309.0f, 0x100, 2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 335.0f, 0x1AA, -2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 360.0f, 0x55, 2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 420.0f, 0x3AA, 30.0f, 20.0f, 240.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
#if defined(JAPAN_0) || defined(JAPAN_1)
            (*shugyo3_turn_setup)(ride, 470.0f, 0x100, -2);
#else
            (*shugyo3_turn_setup)(ride, 477.0f, 0x100, -2);
#endif

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 495.0f, 0x55, 30.0f, 20.0f, 240.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 520.0f, 0x55, -2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 540.0f, 0x255, 30.0f, 20.0f, 240.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_turn_main, ENE_CATEGORY_COL);
            (*shugyo3_turn_setup)(ride, 570.0f, 0x1AA, 2);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 595.0f, 0x3AA, 30.0f, 20.0f, 240.0f, 0.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            ride = (*shugyo3_start_task)(task, shugyo3_retract_main, ENE_CATEGORY_COL);
            (*shugyo3_retract_setup)(ride, 540.0f, 0x55, 30.0f, 20.0f, 240.0f, 120.0f);

            if (ride == NULL) {
                L->state = SHUGYO3_ERROR;
                break;
            }

            PRINTF(("shugyo3: サスケ飛行術の修行場をセットします。\n "));
            g_sys->event_input_locked = 1;
            L->state = SHUGYO3_TALK;
            break;

        case SHUGYO3_TALK:
            if (L->timer < 6) {
                break;
            }

            (*scTalkStart)(SC_SYUGYO_377);
            L->state = SHUGYO3_TALK_WAIT;
            break;

        case SHUGYO3_TALK_WAIT:
            if ((*scenario_is_running)()) {
                break;
            }

#ifdef JAPAN_0
            hud = (*shugyo3_tinfo_create)(task, 24, 8, 10);
#else
            hud = (*shugyo3_tinfo_create)(task, 24, 8, 9);
#endif
            L->hud = hud;
            (*shugyo3_tinfo_set_time)(hud, 99);
            g_sys->event_input_locked = 0;
            L->state = SHUGYO3_PLAY;
            break;

        case SHUGYO3_PLAY:
            if ((held & U_CBUTTONS) && L->held_frames == 1) {
                L->cam_level--;
                if (L->cam_level < 0) {
                    L->cam_level = 0;
                }
            }

            if ((held & D_CBUTTONS) && L->held_frames == 1) {
                L->cam_level++;
                if (L->cam_level > 2) {
                    L->cam_level = 2;
                }
            }

            cam_dist = g_shugyo3_cam_dists[L->cam_level];
            (*dracam_set_steps)(L->cam, 6.0f);
            (*dracam_move_ipos)(L->cam, x, y, z);
            (*dracam_set_steps)(L->cam, 10.0f);

            lift = 2000.0 / dist;
            eye_y = y + lift;
            if (eye_y > 680.0f) {
                eye_y = 680.0f;
            }

            (*dracam_move_pos)(L->cam, (*trig_sin)(angle) * (dist + lift + cam_dist), eye_y,
                               (*trig_cos)(angle) * (dist + lift + cam_dist));
            (*dracam_copy_cam)(L->cam, key);
            (*dralig_move_dir)(L->light, (*trig_sin)(angle + 0xC0) * 400.0f, y + 50.0f,
                               (*trig_cos)(angle + 0xC0) * 400.0f);
            break;

        case SHUGYO3_FAILED:
            (*flag_set)(SAVE_FLAG_SUPER_JUMP_TRAINING_FAILED);

            if (L->timer == 1) {
                PRINTF(("修行失敗 \n"));
                (*ene_talk_lock_input)();

#ifndef JAPAN_0
                (*atk_main_end_marked)(g_pl_1, 1);
#endif

                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_FAINT);
                (*SdSet)(0x158);
                (*pl_se_play_voice)(g_pl_1, 7);
            } else if (L->timer == 30) {
                (*SdSet)(0x202);
            } else if (L->timer == 60) {
                L->timer = 0;
                L->state = SHUGYO3_END;
            }

            L->timer++;
            return;

        case SHUGYO3_CLEAR:
            (*flag_set)(SAVE_FLAG_SUPER_JUMP_TRAINING_PASSED);

            if (L->timer == 1) {
                PRINTF(("修行成功 \n"));
                (*ene_talk_lock_input)();

#ifndef JAPAN_0
                (*atk_main_end_marked)(g_pl_1, 1);
#endif

                (*pl_act_set)(g_pl_1, PL_STATE_ITEM_GET);
            } else if (L->timer == 60) {
                L->timer = 0;
                L->state = SHUGYO3_END;
            }

            L->timer++;
            return;

        case SHUGYO3_END:
            if (L->timer == 1) {
                (*fade_start_color)(task, 0, 0, 0, 8);
            } else if (L->timer == 10) {
                (*ene_talk_unlock_input)();
                (*dracam_show_pl_cam)();
                (*dracam_show_stage_light)();
                g_stats = g_save.stats;
                g_sys_real.no_enter_walk = 1;
                (*flag_set)(SAVE_FLAG_TRAINING_ENDED);
                (*stage_setup_go_back_mode)(1);
            }

            L->timer++;
            return;
    }

    if (g_pl_1_sld->ty > 620.0f && dist_sq > 10000.0f) {
        if (L->hud != NULL) {
            (*tsk_kill_with_children)(L->hud);
            L->hud = NULL;
        }

        L->timer = 0;
        L->state = SHUGYO3_CLEAR;
    }

    if (L->hud != NULL) {
        switch (L->warnings) {
            case 0:
                if ((*shugyo3_tinfo_get_time)(L->hud) == 40) {
                    (*SdSet)(SD_TEMPO_UP);
                    L->warnings++;
                }
                break;

            case 1:
                if ((*shugyo3_tinfo_get_time)(L->hud) == 20) {
                    (*SdSet)(SD_TEMPO_UP);
                    L->warnings++;
                }
                break;
        }

        if ((*shugyo3_tinfo_get_time)(L->hud) <= 0) {
            time = (*shugyo3_tinfo_get_time)(L->hud);
            PRINTF(("time=%d \r", time));
            L->timer = 0;
            L->state = SHUGYO3_FAILED;
        }
    }

    L->timer++;
    L->last_held = held;
}
