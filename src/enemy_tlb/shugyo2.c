/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/shugyo2.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_se.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/fade.h"
#include "sys/flag.h"
#include "sys/obj.h"
#include "sys/save.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "waves/enums.h"
#include "gfx/shugyo_uni_tex/shugyo_uni_tex.h"
#include "gfx/status_uni_tex/status_uni_tex.h"

typedef enum Shugyo2State {
    SHUGYO2_SET = 0,
    SHUGYO2_WAIT = 1,
    SHUGYO2_OMEN = 2,
    SHUGYO2_APPEAR = 3,
    SHUGYO2_LOOK = 4,
    SHUGYO2_LEAVE = 5,
    SHUGYO2_FOUND = 6,
    SHUGYO2_CLEAR = 7,
    SHUGYO2_FAILED = 8,
    SHUGYO2_END = 9,
    SHUGYO2_ERROR = 10
} Shugyo2State;

typedef enum ManjuuState { MANJUU_INIT = 0, MANJUU_WAIT = 1, MANJUU_EATEN = 2 } ManjuuState;

// clang-format off

// <<<<< data >>>>>
unsigned short g_shugyo2_wave_ids[] = { WAVE_SHUGYO_UNI_TEX, 0 };

Gfx g_shugyo2_dl[] = {
    gsSPDisplayList(g_yamamoto_fill_dl),
    gsDPSetPrimColor(0, 0, 0xFF, 0xFF, 0xFF, 0xFF),
    gsDPFillRectangle(0, 0, 319, 239),
    gsSPEndDisplayList(),
};

BlindSpot g_shugyo2_blind_spots[4] = { { 80, -49 }, { 49, 48 }, { -96, 99 }, { -62, -23 } };

// <<<<< bss >>>>>
AnimeCamera  *g_shugyo2_cam;
int           g_shugyo2_tex_0;
int           g_shugyo2_tex_1;
int           g_shugyo2_tex_2;
int           g_shugyo2_tex_3;
int           g_shugyo2_tex_4;
int           g_shugyo2_tex_5;
int           g_shugyo2_tex_6;
int           g_shugyo2_tex_7;
unsigned char g_shugyo2_manjuu_eaten;

// clang-format on

void shugyo2_nop(void) {}

void shugyo2_load_waves(void)
{
    (*wave_uty_load_list)(g_shugyo2_wave_ids);
}

void shugyo2_tinfo_load_sprites(void)
{
    g_shugyo2_tex_0 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_1, WAVE_SHUGYO_UNI_TEX);
    g_shugyo2_tex_1 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_2, WAVE_SHUGYO_UNI_TEX);
    g_shugyo2_tex_2 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_silver, WAVE_STATUS_UNI_TEX);
    g_shugyo2_tex_3 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kiseru_gold, WAVE_STATUS_UNI_TEX);
    g_shugyo2_tex_4 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_koban, WAVE_STATUS_UNI_TEX);
    g_shugyo2_tex_5 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_katana, WAVE_STATUS_UNI_TEX);
    g_shugyo2_tex_6 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_bazooka, WAVE_STATUS_UNI_TEX);
    g_shugyo2_tex_7 = (*yamamoto_alloc_tex)(64, 32, 16, 0, g_status_tex_kunai, WAVE_STATUS_UNI_TEX);
}

void shugyo2_tinfo_free_sprites(void)
{
    (*yamamoto_free_tex)(g_shugyo2_tex_0);
    (*yamamoto_free_tex)(g_shugyo2_tex_1);
    (*yamamoto_free_tex)(g_shugyo2_tex_2);
    (*yamamoto_free_tex)(g_shugyo2_tex_3);
    (*yamamoto_free_tex)(g_shugyo2_tex_4);
    (*yamamoto_free_tex)(g_shugyo2_tex_5);
    (*yamamoto_free_tex)(g_shugyo2_tex_6);
}

int shugyo2_count_kind_tasks(unsigned char category, unsigned short model)
{
    Task *node = (*ene_util_get_parent)(0, category);
    int depth = node->level;
    int count = 0;

    for (node = node->next; node != NULL && depth < node->level; node = node->next) {
        if (node->Etype == model) {
            count++;
        }
    }

    return count;
}

void enemy_splash(unsigned char category)
{
    Task *holder = (*ene_util_get_parent)(0, category);
    Task *node = holder->next;
    unsigned short depth = holder->level;

    PRINTF(("enemy_splash: in \n"));

    if (node != NULL && depth < node->level) {
        (*tsk_kill_with_children)(node);
    }

    PRINTF(("enemy_splash: out \n"));
}

void shugyo2_nop_2(void)
{
    PRINTF(("ENEMY enemy_vram_set kind %d wChr wave error! Undecoded wave %d.\n"));
    PRINTF(("ENEMY enemy_vram_set kind %d wUni wave error!\n"));
}

void shugyo2_white_screen_draw(Task *task, ObjSolid *obj)
{
    Shugyo2WhiteScreenWork *L = SHUGYO2_WHITE_SCREEN_WORK(task);

    obj->init_glist = (Gfx *)((unsigned int)L->dl | ANIME_GLIST_COPY);
    (*yamamoto_fill_rect)((*yamamoto_begin_fill)((Gfx *)L->dl), 0, 0, 320, 240, 255, 255, 255, 255);
}

void shugyo2_nop_3(void)
{
    PRINTF((" Error: not create dummy3D \n"));
}

void shugyo2_tinfo_draw_number(int sprite, int x, int y, int value, int place)
{
    int zeros = 0;
    int image;
    int t;
    int digit;

    if (place == 2) {
        zeros = 1;
        place = 10;
    }

    for (; place > 0; place /= 10, x += 16) {
        digit = value / place;
        value %= place;

        switch (digit) {
            default:
            case 0:
                if (!zeros && place != 1) {
                    continue;
                }

                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_2, 0);

            case 1:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_2, 16);

            case 2:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_3, 0);

            case 3:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_3, 16);

            case 4:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_4, 0);

            case 5:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_4, 16);

            case 6:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_5, 0);

            case 7:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_5, 16);

            case 8:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_6, 0);

            case 9:
                SHUGYO2_DIGIT_TEX(g_shugyo2_tex_6, 16);
        }

        (*write_sprite)(sprite, x, y, 16, 16, image, 48, t);
    }
}

void shugyo2_tinfo_task(Task *task, ObjSolid *obj)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);
    Gfx *gfx;
    int x;
    int y;
    int i;

    (*link2D_update)(task);
    x = L->link.offset_x;
    y = L->link.offset_y;
    (*yamamoto_clear_sp_screen)(L->sprite);

    for (i = 0; i < L->icons; i++) {
        (*write_sprite)(L->sprite, 195 + i * 16, 19, 16, 16, g_shugyo2_tex_1, 32, 16);
    }

    (*write_sprite)(L->sprite, 37, 15, 32, 24, g_shugyo2_tex_1, 0, 0);
    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_shugyo2_tex_0, 0, 0);
    (*write_sprite)(L->sprite, 64, 22, 16, 16, g_shugyo2_tex_7, 48, 16);

    (*shugyo2_tinfo_draw_number)(L->sprite, 77, 19, L->number, 1);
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

void shugyo2_tinfo_delete(Task *task)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);

    if (task != NULL) {
        (*shugyo2_tinfo_free_sprites)();
        (*yamamoto_free_sp_screen)(L->sprite);

        if (L->dl != NULL) {
            (*amem_free)(g_sys->memory_blocks, L->dl);
        }
    }
}

void shugyo2_tinfo_set_time(Task *task, int seconds)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);

    L->time = seconds * 30;
}

int shugyo2_tinfo_get_time(Task *task)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);

    return L->time / 30;
}

void shugyo2_tinfo_set_icons(Task *task, int icons)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);

    L->icons = icons;
}

void shugyo2_tinfo_set_number(Task *task, int number)
{
    Shugyo2TinfoWork *L = SHUGYO2_TINFO_WORK(task);

    L->number = number;
}

Task *shugyo2_tinfo_create(Task *parent, int x, int y, int draw_list)
{
    Task *task;
    Shugyo2TinfoWork *L;
    ObjSolid *model;
    int frame_sprite;
    int sprite;
    ObjSprite *node;

    task = (*tsk_create_last_from)(parent, shugyo2_tinfo_task, WAVE_SHUGYO2_TLB);
    if (task == NULL) {
        return NULL;
    }

    L = SHUGYO2_TINFO_WORK(task);
    (*link2D_set_parent)(task, NULL);
    (*link2D_set_pos)(task, x, y);
    L->link.destroy = (void (*)(Task *))shugyo2_tinfo_delete;
    (*init_sp_screen)();
    (*shugyo2_tinfo_load_sprites)();

    L->model = model = (*yamamoto_alloc_solid_front)(task, draw_list + 1);
    if (model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        (*shugyo2_tinfo_delete)(task);
        return NULL;
    }

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 500);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        (*shugyo2_tinfo_delete)(task);
        return NULL;
    }

    L->frame_sprite = frame_sprite = (*yamamoto_create_sp_screen)(task, 2, draw_list - 1);
    if (frame_sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo2_tinfo_delete)(task);
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 160;

    L->sprite = sprite = (*yamamoto_create_sp_screen)(task, 8, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*shugyo2_tinfo_delete)(task);
        return NULL;
    }

    (*write_sprite)(L->frame_sprite, 112, 19, 32, 16, g_shugyo2_tex_1, 32, 0);
    (*write_sprite)(L->frame_sprite, 144, 19, 32, 16, g_shugyo2_tex_1, 32, 0);
    (*yamamoto_finish_sp_screen)(L->frame_sprite);
    return task;
}

void shugyo2_blast(Task *task, ObjSolid *obj)
{
    Task *object = task;
    Task *base = object;
    Shugyo2BlastWork *L = SHUGYO2_BLAST_WORK(task);

    switch (L->state) {
        case 0:
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                            | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
            task->Etype2 = 126;
            (*ene_util_set_model)(task, 8);

            if (task->Ebuf06U & 1) {
                L->alpha = 90;
                obj->init_glist =
                    (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, L->alpha, 0, 0, 0)
                            | ANIME_GLIST_COPY);
                task->hit_kind = HIT_KIND_NONE;
                task->Etimer = 30;
                (*ene_move_explosions_create)(task, 0, 0, 0, 40, 40, 40, 1, 60, 1);
            }

            if (task->Ebuf06U & 4) {
                L->alpha = 90;
                obj->init_glist =
                    (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, L->alpha, 0, 0, 0)
                            | ANIME_GLIST_COPY);
                task->Etimer = 30;
                task->Eatk_power = 1;
            }

            PRINTF(("爆風をセットします\n "));
            L->state = 1;
            break;

        case 1:
            L->alpha -= 2;

            if (task->Ebuf06U & 1) {
                (*ene_util_env_color_dl)(task, L->alpha, 0, 0, 0);
                obj->sx += 0.03;
                obj->sy += 0.03;
                obj->sz += 0.03;
                obj->ry = (obj->ry + 0x40) & 0x3FF;
            }

            if (task->Ebuf06U & 4) {
                (*ene_move_dither_dl)(task, L->alpha, 0, 0, 0);
                obj->sx += 0.02;
                obj->sy += 0.02;
                obj->sz += 0.02;
                obj->ry = (obj->ry + 0x40) & 0x3FF;
                (*ene_util_set_atk_sphere)(task, 1200, 0, 0);
                task->hit_kind = HIT_KIND_BODY;
            }

            if (task->Etimer--) {
                break;
            }

            (*tsk_kill_with_children)(task);
            break;
    }
}

void shugyo2_bomb(Task *task, ObjSolid *obj)
{
    unsigned int hit;
    Task *burst;
    AnimeCamera *camera;

    switch (SHUGYO2_TARGET_WORK(task)->state) {
        case 0:
            PRINTF(("おやかたさま爆弾をセットします。\n "));
            (*sd_location_play_pos_range)(0x293, g_shugyo2_cam, obj->tx, obj->ty, obj->tz, 1000.0f);
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY
                            | ENE_FLAG_STAGE_PUSH;
            task->Eflags_08 |= ENE_ATTR_NO_DROP;

            (*ene_util_set_model_scaled)(task, 0);
            (*ene_util_shadow_create)(task, 10, 0);
            (*ene_util_face_cam)(task);

            SHUGYO2_TARGET_WORK(task)->state = 1;
            break;

        case 1:
            hit = task->Eflags_0c;
            PRINTF(("爆弾は攻撃されました。\n"));

            if (hit & 0x20) {
                break;
            }

            camera = g_shugyo2_cam;
            if (camera != NULL) {
                (*sd_location_play_pos_range)(0x107, camera, obj->tx, obj->ty, obj->tz, 1000.0f);
            }

            PRINTF(("爆弾は地面に到着しました。\n"));
            burst = (*ene_move_bullet_create)(task, shugyo2_blast, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                              0.0f, 0);
            if (burst != NULL) {
                burst->Ebuf06U |= 1;
                burst->wave.wave_no = WAVE_SHUGYO2_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_SHUGYO2_TLB);
            }

            burst = (*ene_move_bullet_create)(task, shugyo2_blast, ENE_CATEGORY_TOUCH, 0.0f, 0.0f,
                                              0.0f, 0);
            if (burst != NULL) {
                burst->Ebuf06U |= 4;
                burst->wave.wave_no = WAVE_SHUGYO2_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_SHUGYO2_TLB);
            }

            (*tsk_kill_self_and_children)();
            break;
    }
}

void shugyo2_manjuu(Task *task, ObjSolid *obj)
{
    Task *object = task;
    Task *base = object;
    Shugyo2ManjuuWork *L = SHUGYO2_MANJUU_WORK(task);

    switch (L->state) {
        case MANJUU_INIT:
            base->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
            (*ene_util_set_model_scaled)(base, 0);
            (*ene_util_shadow_create)(base, 10, 0);
            (*ene_util_set_atk_sphere)(base, 1000, 100, 0);

            obj->init_glist = (Gfx *)((unsigned int)obj->init_glist | ANIME_GLIST_RELOAD);
            base->hit_kind = HIT_KIND_PICKUP;
            object->Egravity = 10;
            (*ene_util_face_cam)(base);
            object->Etimer = 270;
            PRINTF(("おやかたさままんじゅうをセットします。\n "));
            L->state = MANJUU_WAIT;
            break;

        case MANJUU_WAIT:
            if (!L->sounded && !(base->Eflags_0c & ENE_STATE_IN_AIR)) {
                (*sd_location_play_pos_range)(0x2A5, g_shugyo2_cam, obj->tx, obj->ty, obj->tz,
                                              400.0f);
                L->sounded = 1;
                PRINTF(("だんごが地面に到着しました。\n"));
            }

            if (base->Eflags_0c & ENE_STATE_TOUCHED) {
                L->state = MANJUU_EATEN;
            }

            if (object->Etimer-- < 120) {
                if (object->Etimer % 2 <= 0) {
                    base->Eflags_04 &= ~ENE_FLAG_VISIBLE;
                } else {
                    base->Eflags_04 |= ENE_FLAG_VISIBLE;
                }

                if (object->Etimer == 0) {
                    (*tsk_kill_with_children)(base);
                }
            }
            break;

        case MANJUU_EATEN:
            g_shugyo2_manjuu_eaten++;
            (*SdSet)(0x26C);
            (*ene_util_sparkle_create)(base, 0);
            (*tsk_kill_self_and_children)();
            break;
    }
}

void shugyo2_mizuya_shadow(Task *task, ObjSolid *obj)
{
    Shugyo2ShadowWork *L = SHUGYO2_SHADOW_WORK(task);

    switch (L->state) {
        case 0:
            (*ene_util_set_anim)(task, 0, 0.25f, 2);
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE;
            obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xA0, 0, 0, 0)
                                      | ANIME_GLIST_COPY);

#ifdef JAPAN_0
            obj->header.pri = 8;
#else
            obj->header.pri = 5;
#endif

            obj->tx = 0.0f;
            obj->ty = 0.0f;
            obj->tz = 0.0f;
            obj->sx = obj->sy = obj->sz = 1.0f;
            PRINTF(("水屋の影をセットします。\n "));
            L->state = 1;
            break;

        case 1:
            break;
    }
}

void shugyo2_mizuya_shadow_open(Task *task)
{
    task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 0.5f, 0);
}

void shugyo2_mizuya_shadow_close(Task *task)
{
    task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
    (*ene_util_set_anim)(task, 0, 0.5f, 0);
}

void shugyo2_door(Task *task, ObjSolid *obj)
{
    Shugyo2DoorWork *L = SHUGYO2_DOOR_WORK(task);
    float diff;

    switch (L->state) {
        case 0:
            task->Eflags_04 = ENE_FLAG_VISIBLE;
            (*ene_util_set_model_scaled)(task, 0);
            obj->tx = 0.0f;
            obj->ty = 0.0f;
            obj->tz = 144.0f;
            obj->init_glist = (Gfx *)((unsigned int)obj->init_glist | ANIME_GLIST_RELOAD);

            L->light = (*dralig_create)(task, 0);
            (*dralig_set_color)(L->light, 0x60, 0x60, 0x60);
            (*dralig_set_ambient)(L->light, 0, 0, 0);
            (*dralig_set_dir)(L->light, 50.0f, 100.0f, -100.0f);

            L->shadow = (*apper_set)(task, 0x1B1, ENE_CATEGORY_MAIN);
            L->shaking = 0;
            PRINTF(("おやかたさまドアをセットします。\n "));
            L->state = 1;
            break;

        case 1:
            if (L->shaking == 1) {
                obj->rz ^= 2;
            }

            if (L->speed > 0.001) {
                if (L->target < obj->tx) {
                    diff = -(L->target - obj->tx);
                } else {
                    diff = L->target - obj->tx;
                }

                if (diff < L->speed) {
                    obj->tx = L->target;
                    L->speed = 0.0f;
                } else if (L->target < obj->tx) {
                    obj->tx -= L->speed;
                } else {
                    obj->tx += L->speed;
                }
            }
            break;
    }
}

void shugyo2_door_open(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Shugyo2DoorWork *L;

    SHUGYO2_DOOR_WORK(task)->target = 280.0f;
    L = SHUGYO2_DOOR_WORK(task);
#ifdef EUROPE
    L->speed = ABS_DIFF(L->target, model->tx) / 17.0f;
    (*dralig_set_steps)(L->light, 17.0f);
#else
    L->speed = ABS_DIFF(L->target, model->tx) / 20.0;
    (*dralig_set_steps)(L->light, 20.0f);
#endif
    (*dralig_move_color)(L->light, 0xFF, 0xFF, 0xFF);

    if (L->shadow != NULL) {
        (*shugyo2_mizuya_shadow_open)(L->shadow);
    }

    (*SdSet)(SD_BGM_OFF);
}

void shugyo2_door_close(Task *task)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    Shugyo2DoorWork *L;

    SHUGYO2_DOOR_WORK(task)->target = 0.0f;
    L = SHUGYO2_DOOR_WORK(task);
#ifdef EUROPE
    L->speed = ABS_DIFF(L->target, model->tx) / 17.0f;
    (*dralig_set_steps)(L->light, 17.0f);
#else
    L->speed = ABS_DIFF(L->target, model->tx) / 20.0;
    (*dralig_set_steps)(L->light, 20.0f);
#endif
    (*dralig_move_color)(L->light, 0x60, 0x60, 0x60);

    if (L->shadow != NULL) {
        (*shugyo2_mizuya_shadow_close)(L->shadow);
    }

    (*SdSet)(0x295);
    (*SdSet)(0x12);
}

void shugyo2_door_shake_start(Task *task)
{
    Shugyo2DoorWork *L = SHUGYO2_DOOR_WORK(task);

    (*SdSet)(0x294);
    L->shaking = 1;
}

void shugyo2_door_shake_stop(Task *task)
{
    Shugyo2DoorWork *L = SHUGYO2_DOOR_WORK(task);

    (*SdSet)(0x251 | SD_SE_FADE_OUT);
    L->shaking = 0;
}

int shugyo2_door_is_sliding(Task *task)
{
    Shugyo2DoorWork *L = SHUGYO2_DOOR_WORK(task);

    if (L->speed > 0.001) {
        return 1;
    }

    return 0;
}

int shugyo2_find_blind_spot(float x, float y, float z)
{
    int i;
    int dx;
    int dz;

    for (i = 0; i < 4; i++) {
        dx = (int)x - g_shugyo2_blind_spots[i].x;
        dz = (int)z - g_shugyo2_blind_spots[i].z;
        if (dx >= -11 && dx < 12 && dz >= 13 && y < -30.0f) {
            PRINTF(("sikaku: dx=%d dz=%d y=%f \n", dx, dz, y));
            PRINTF(("カメラの死角にいます: %d", i + 1));
            return i + 1;
        }
    }

    PRINTF(("カメラに死角なし:"));
    return 0;
}

void shugyo2_oyakata(Task *task, ObjSolid *model)
{
    Shugyo2OyakataWork *L = SHUGYO2_OYAKATA_WORK(task);
    AnimeCamera *key;
    Task *obj;
    ObjSolid *head;
    float x;
    float y;
    float z;
    float rx;
    int wobble;
    float rz;
    int i;

    key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    x = g_pl_1_sld->tx;
    y = g_pl_1_sld->ty + 15.0f;
    z = g_pl_1_sld->tz;

    if (x < -112.0f) {
        x = -112.0f;
    } else if (112.0f < x) {
        x = 112.0f;
    }

    switch (L->state) {
        case SHUGYO2_ERROR:
            PRINTF(("おやかた様タスクでエラーが発生しました\n "));
            return;

        case SHUGYO2_SET:
            if (L->timer >= 2) {
                PRINTF(("Set [Oyakata.]\n "));
                task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                | ENE_FLAG_BREAK_BY_PLACE | ENE_FLAG_HITTABLE;
                L->next = (*ene_util_rand)(200) + 50;
                (*shugyo2_load_waves)();

                model->init_glist = (Gfx *)((unsigned int)model->init_glist | ANIME_GLIST_RELOAD
                                            | ANIME_GLIST_COPY);
                model->tx = 0.0f;
                model->ty = -160.0f;
                model->tz = 300.0f;

                g_shugyo2_manjuu_eaten = 0;
                L->frames = 1;
                g_sys->pl_event_mode = 4;
                g_save.stats = g_stats;

                g_stats.character = CHR_EBI;
                g_stats.max_health = 20;
                g_stats.health = 20;
                g_stats.money = 0;
                g_stats.healing_item = HEALING_ITEM_NONE;
                g_stats.helmet = 0;
                g_stats.armor = 0;

                (*dracam_hide_stage_light)();
                (*dracam_hide_pl_cam)();
                (*ene_talk_unlock_input)();
                g_pl_1_sld->init_glist =
                    (Gfx *)((unsigned int)g_pl_1_sld->init_glist | ANIME_GLIST_RELOAD);
                (*gauge_hide)();

                L->cam = (*dracam_create)(task, 0);
                (*dracam_set_pos)(L->cam, 0.0f, -20.0f, -186.0f);
                (*dracam_set_steps)(L->cam, 10.0f);
                g_shugyo2_cam = (*dracam_get_cam)(L->cam);

                ((ObjSolid *)L->cam->obj_head)->init_glist =
                    (Gfx *)((unsigned int)g_shugyo2_dl | ANIME_GLIST_COPY);
#ifdef JAPAN_0
                L->hud = (*shugyo2_tinfo_create)(task, 24, 8, 10);
#else
                L->hud = (*shugyo2_tinfo_create)(task, 24, 8, 9);
#endif
                (*shugyo2_tinfo_set_time)(L->hud, 99);

                L->door = (Task *)(*apper_set)(task, 0x1AE, ENE_CATEGORY_MAIN);
                if (L->door == NULL) {
                    L->state = SHUGYO2_ERROR;
                } else {
                    L->timer = 0;
                    L->state = SHUGYO2_WAIT;
                }
            }
            break;

        case SHUGYO2_WAIT:
            (*dracam_set_steps)(L->cam, ABS_DIFF(10.0, z / -186.0f * 9.0));
            (*dracam_move_view)(L->cam, 2560.0f);
            (*dracam_move_ipos)(L->cam, x, y, z);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 50.0, -186.0f);

            if (L->next < L->timer) {
                L->next = (*ene_util_rand)(200) + 40;
                PRINTF(("\n おやかた登場の予兆: "));
                (*shugyo2_door_shake_start)(L->door);
                L->timer = 0;
                L->state = SHUGYO2_OMEN;
            }

            if (L->frames % 201 == 10
                && (*shugyo2_count_kind_tasks)(ENE_CATEGORY_ENEMY, 0xFB) < 2) {
                obj = (Task *)(*apper_set)(task, 0xFB, ENE_CATEGORY_ENEMY);
                if (obj != NULL) {
                    PRINTF(("\n 敵の発生 "));
                    (*ene_util_set_defaults)(obj);
                    obj->Eflags_08 |= ENE_ATTR_NO_DROP;
                    head = (ObjSolid *)obj->obj_head;

#ifdef JAPAN_0
                    do {
                        rx = (*ene_util_rand)(220) - 110;
                        rz = (*ene_util_rand)(180) - 70;
                    } while ((*_nsqrtf)((head->tx - rx) * (head->tx - rx)
                                        + (head->tz - rz) * (head->tz - rz))
                             < 20.0f);
#else
                    for (i = 0; i < 20; i++) {
                        rx = (*ene_util_rand)(220) - 110;
                        rz = (*ene_util_rand)(180) - 70;
                        if ((*_nsqrtf)((head->tx - rx) * (head->tx - rx)
                                       + (head->tz - rz) * (head->tz - rz))
                            > 20.0f) {
                            break;
                        }
                    }
#endif

                    OBJ_SET_POS(head, rx, 50.0f, rz);
                }
            }
            break;

        case SHUGYO2_OMEN:
            (*dracam_set_steps)(L->cam, ABS_DIFF(10.0, z / -186.0f * 9.0));
            (*dracam_move_ipos)(L->cam, x, y, z);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 50.0, -186.0f);

#ifdef EUROPE
            if (L->timer > 67) {
#else
            if (L->timer > 80) {
#endif
                (*ene_util_set_anim)(task, 0, 0.125f, 1);
                (*shugyo2_door_shake_stop)(L->door);
                PRINTF(("\n おやかた登場: "));
                (*shugyo2_door_open)(L->door);
                L->state = SHUGYO2_APPEAR;
            }
            break;

        case SHUGYO2_APPEAR:
            x /= 1.2;
            (*dracam_set_steps)(L->cam, 20.0f);
            (*dracam_move_view)(L->cam, 5120.0f);
            (*dracam_move_ipos)(L->cam, x, -40.0f, 0.0f);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 20.0, -186.0f);

            if (!(*shugyo2_door_is_sliding)(L->door)) {
                (*ene_util_set_anim)(task, 1, 0.25f, 1);
                L->timer = 0;
                L->state = SHUGYO2_LOOK;
            }
            break;

        case SHUGYO2_LOOK:
            x /= 1.2;
            (*dracam_move_ipos)(L->cam, x, -40.0f, 0.0f);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 20.0, -186.0f);
            x = g_pl_1_sld->tx;
            y = g_pl_1_sld->ty + 15.0f;
            z = g_pl_1_sld->tz;

            for (i = 0; i < 4; i++) {
                if ((*_nsqrtf)((g_shugyo2_blind_spots[i].x - x) * (g_shugyo2_blind_spots[i].x - x)
                               + (g_shugyo2_blind_spots[i].z - z)
                                     * (g_shugyo2_blind_spots[i].z - z))
                        < 14.0f
                    && y < -40.0f) {
                    goto hidden;
                }
            }

            (*ene_util_set_anim)(task, 2, 0.25f, 1);
            L->timer = 0;
            L->state = SHUGYO2_FOUND;
            break;
        hidden:
            if (L->timer % 60 == 2) {
                (*SdSet)(0x296);
            }

            if (L->timer > 120) {
                task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
#ifdef EUROPE
                (*ene_util_set_anim)(task, 0, 0.15f, 1);
#else
                (*ene_util_set_anim)(task, 0, 0.125f, 1);
#endif
                (*shugyo2_door_close)(L->door);
                L->state = SHUGYO2_LEAVE;
            }
            break;

        case SHUGYO2_FOUND:
            if (L->timer % 20 == 12) {
                (*SdSet)(0x163);
            }

            wobble = L->timer & 4;
            x /= 1.2;
            (*dracam_set_steps)(L->cam, 20.0f);
            (*dracam_move_ipos)(L->cam, x, -40.0f, 0.0f);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 20.0, -186.0f);
            (*dracam_set_steps)(L->cam, 2.0f);

            wobble *= 4;
            (*dracam_move_ipos_y)(L->cam, wobble - 40);

            if (L->timer > 120) {
                task->Eflags_04 |= ENE_FLAG_ANIMATE_BACKWARDS;
                (*ene_util_set_anim)(task, 0, 0.125f, 1);
                (*shugyo2_door_close)(L->door);
                L->state = SHUGYO2_LEAVE;
            }

            if (L->timer % 40 == 1) {
                obj = (Task *)(*apper_set)(task, 0x1AC, ENE_CATEGORY_ENEMY);
                if (obj != NULL) {
                    PRINTF(("\n 爆弾Ａ投下: "));
                    (*ene_util_set_defaults)(obj);
                    head = (ObjSolid *)obj->obj_head;
                    rx = (*ene_util_rand)(20) - 10;
                    rz = (*ene_util_rand)(20) - 10;
                    x = g_pl_1_sld->tx;
                    z = g_pl_1_sld->tz;

                    head->tx = x + rx;
                    head->ty = 50.0f;
                    head->tz = z + rz;
                }
            } else if (L->timer % 40 == 21) {
                obj = (Task *)(*apper_set)(task, 0x1AC, ENE_CATEGORY_ENEMY);
                if (obj != NULL) {
                    PRINTF(("\n 爆弾Ｂ投下: "));
                    (*ene_util_set_defaults)(obj);
                    head = (ObjSolid *)obj->obj_head;
                    rx = (*ene_util_rand)(200) - 100;
                    rz = (*ene_util_rand)(200) - 100;

                    head->tx = x + rx;
                    head->ty = 50.0f;
                    head->tz = z + rz;
                }
            }
            break;

        case SHUGYO2_LEAVE:
            x /= 1.2;
            (*dracam_move_view)(L->cam, 2560.0f);
            (*dracam_move_ipos)(L->cam, x, -40.0f, 0.0f);
            (*dracam_move_pos)(L->cam, x, -20.0 - z / -186.0f * 20.0, -186.0f);

            if (!(*shugyo2_door_is_sliding)(L->door)) {
                task->Eflags_04 &= ~ENE_FLAG_ANIMATE_BACKWARDS;
                L->timer = 0;
                L->state = SHUGYO2_WAIT;
            }
            break;

        case SHUGYO2_CLEAR:
#ifndef JAPAN_0
            (*dracam_set_steps)(L->cam, 40.0f);
            (*dracam_move_ipos)(L->cam, x, y - 10.0f, z);
#endif

            if (L->timer == 1) {
                PRINTF(("修行クリア \n"));
                (*flag_set)(SAVE_FLAG_MINI_EBISU_TRAINING_PASSED);
                (*dracam_set_steps)(L->cam, 80.0f);
                (*dracam_move_view)(L->cam, 1280.0f);

#ifdef JAPAN_0
                (*dracam_move_ipos)(L->cam, x, y - 10.0f, z);
#endif

                switch ((*shugyo2_find_blind_spot)(x, y, z)) {
                    case 1:
                    case 2:
                        (*dracam_move_pos)(L->cam, x - 80.0f, y + 10.0f, z - 100.0f);
                        break;
                    case 3:
                    case 4:
                        (*dracam_move_pos)(L->cam, x + 80.0f, y + 10.0f, z - 100.0f);
                        break;
                    default:
                        (*dracam_move_pos)(L->cam, x, y + 10.0f, z - 100.0f);
                        break;
                }

                (*SdSet)(0x294 | SD_SE_FADE_OUT);
                (*enemy_splash)(ENE_CATEGORY_ENEMY);
                (*ene_talk_lock_input)();
                (*pl_input_stop_vel)(g_pl_1);
                (*pl_act_set)(g_pl_1, PL_STATE_ITEM_GET);
                g_pl_1->Pangle = 0x200;
            } else if (L->timer == 120) {
                L->timer = 0;
                L->state = SHUGYO2_END;
            }

            L->timer++;
            return;

        case SHUGYO2_FAILED:
#ifndef JAPAN_0
            (*dracam_set_steps)(L->cam, 40.0f);
            (*dracam_move_ipos)(L->cam, x, y - 10.0f, z);
#endif

            if (L->timer == 1) {
                PRINTF(("修行失敗 \n"));
                (*flag_set)(SAVE_FLAG_MINI_EBISU_TRAINING_FAILED);
                (*dracam_set_steps)(L->cam, 80.0f);
                (*dracam_move_view)(L->cam, 1280.0f);

#ifdef JAPAN_0
                (*dracam_move_ipos)(L->cam, x, y - 10.0f, z);
#endif

                switch ((*shugyo2_find_blind_spot)(x, y, z)) {
                    case 1:
                    case 2:
                        (*dracam_move_pos)(L->cam, x - 80.0f, y + 10.0f, z - 100.0f);
                        break;
                    case 3:
                    case 4:
                        (*dracam_move_pos)(L->cam, x + 80.0f, y + 10.0f, z - 100.0f);
                        break;
                    default:
                        (*dracam_move_pos)(L->cam, x, y + 10.0f, z - 100.0f);
                        break;
                }

                (*SdSet)(0x294 | SD_SE_FADE_OUT);
                (*enemy_splash)(ENE_CATEGORY_ENEMY);
                (*ene_talk_lock_input)();
                (*pl_input_stop_vel)(g_pl_1);
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_FAINT);
                (*SdSet)(0x156);
                (*pl_se_play_voice)(g_pl_1, 7);
            } else if (L->timer == 60) {
                (*SdSet)(0x202);
            } else if (L->timer == 120) {
                L->timer = 0;
                L->state = SHUGYO2_END;
            }

            L->timer++;
            return;

        case SHUGYO2_END:
            if (L->timer == 1) {
                (*fade_start_color)(task, 0, 0, 0, 8);
            } else if (L->timer == 10) {
                (*ene_talk_unlock_input)();
                (*dracam_show_stage_light)();
                (*dracam_show_pl_cam)();
                g_stats = g_save.stats;
                (*flag_set)(SAVE_FLAG_TALK_CUE_1);
                (*stage_setup_set_pos_cam)(0x16D, 0, 7, 1, 0x100, 0xA0, 0);
            }

            L->timer++;
            return;
    }

    if (L->cam != NULL) {
#ifndef JAPAN_0
        // clang-format off
        if (!head) {}
        // clang-format on
#endif
        (*dracam_copy_cam)(L->cam, key);
    }

    if (L->hud != NULL) {
        if (g_shugyo2_manjuu_eaten >= 8) {
            L->timer = 0;
            L->state = SHUGYO2_CLEAR;
        }

        if (g_stats.health - 17 <= 0 || (*shugyo2_tinfo_get_time)(L->hud) <= 0) {
            L->timer = 0;
            L->state = SHUGYO2_FAILED;
        }

        if (L->frames % 240 == 5) {
            obj = (Task *)(*apper_set)(task, 0x1AD, ENE_CATEGORY_ITEM);
            if (obj == NULL) {
                return;
            }

            PRINTF(("\n まんじゅうセット: "));
            head = (ObjSolid *)obj->obj_head;

#ifdef JAPAN_0
            do {
                rx = (*ene_util_rand)(220) - 110;
                rz = (*ene_util_rand)(180) - 70;
            } while (
                (*_nsqrtf)((head->tx - rx) * (head->tx - rx) + (head->tz - rz) * (head->tz - rz))
                < 40.0f);
#else
            for (i = 0; i < 20; i++) {
                rx = (*ene_util_rand)(220) - 110;
                rz = (*ene_util_rand)(180) - 70;
                if ((*_nsqrtf)((head->tx - rx) * (head->tx - rx)
                               + (head->tz - rz) * (head->tz - rz))
                    > 40.0f) {
                    break;
                }
            }
#endif

            OBJ_SET_POS(head, rx, 50.0f, rz);
        }

        wobble = g_stats.health;
        (*shugyo2_tinfo_set_icons)(L->hud, wobble - 17);
        (*shugyo2_tinfo_set_number)(L->hud, g_shugyo2_manjuu_eaten);
    }

    L->frames++;
    L->timer++;
}
