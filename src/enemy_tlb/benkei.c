/*
 * Author: Masahiro Yamamoto
 */

#include "enemy_tlb/benkei.h"
#include "save_flags.h"
#include "stage_object_types.h"
#include "douchu/gauge.h"
#include "douchu/pl_act.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/pl_interact.h"
#include "douchu/pl_se.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/obj.h"
#include "sys/scenario.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/tsk.h"
#include "sys/wave_uty.h"
#include "sys/yamamoto.h"
#include "files/enums.h"
#include "gfx/benkei/benkei.h"
#include "gfx/shugyo_uni_tex/shugyo_uni_tex.h"

typedef enum BowlingState {
    BOWLING_INIT = 0,
    BOWLING_DONE = 1,
    BOWLING_WAIT = 2,
    BOWLING_TALK = 3,
    BOWLING_REFUSED = 4,
    BOWLING_SET = 5,
    BOWLING_HOLD = 6,
    BOWLING_THROW = 7,
    BOWLING_WON = 8,
    BOWLING_WON_TALK = 9,
    BOWLING_WON_WALK = 10,
    BOWLING_WON_CAMERA = 11,
    BOWLING_WON_TALK_2 = 12,
    BOWLING_WON_WAIT = 13,
    BOWLING_WON_END = 14,
    BOWLING_LOST = 18,
    BOWLING_LOST_FALL = 19
} BowlingState;

typedef enum KoroStep { KORO_INIT = 0, KORO_HELD = 1, KORO_THROWN = 2 } KoroStep;

typedef enum BenkeiStep {
    BENKEI_INIT_STEP = 0,
    BENKEI_WAIT_STEP = 1,
    BENKEI_JUMP_STEP = 2,
    BENKEI_JUMP_FAST_STEP = 5,
    BENKEI_JUMP_GUARD_STEP = 6,
    BENKEI_HIT_STEP = 3,
    BENKEI_GUARD_STEP = 4,
    BENKEI_CHARGE_STEP = 7,
    BENKEI_LOST_STEP = 8,
    BENKEI_LAND_STEP = 9,
    BENKEI_TALK_STEP = 10,
    BENKEI_GIVE_SASUKE_STEP = 11
} BenkeiStep;

typedef enum BenkeiState {
    BENKEI_NONE = 0,
    BENKEI_PLAY = 1,
    BENKEI_CHARGE = 2,
    BENKEI_LOST = 3,
    BENKEI_TALK = 4,
    BENKEI_CHARGE_DONE = 5,
    BENKEI_GIVE_SASUKE = 6
} BenkeiState;

// clang-format off

// <<<<< data >>>>>
unsigned short g_benkei_waves[] = { FILE_SHUGYO_UNI_TEX, 0 };
// clang-format on

int g_benkei_vram_tex_0;
int g_benkei_vram_tex_1;
int g_benkei_vram_tex_2;

Task *benkei_start_task(Task *parent, TaskFunc func, unsigned char category, unsigned short file_id)
{
    Task *task = (*ene_util_create_child)(parent, func, category);

    if (task != NULL) {
        task->file.file_id = file_id;
        task->file.data = (*wave_uty_get_addr)(file_id);
    }

    return task;
}

void benkei_load_files(void)
{
    (*wave_uty_load_list)(g_benkei_waves);
}

void benkei_tinfo_load_sprites(void)
{
    g_benkei_vram_tex_0 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_1, FILE_SHUGYO_UNI_TEX);
    g_benkei_vram_tex_1 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_2, FILE_SHUGYO_UNI_TEX);
    g_benkei_vram_tex_2 =
        (*yamamoto_alloc_tex)(64, 32, 16, 0, g_shugyo_uni_tex_tex_3, FILE_SHUGYO_UNI_TEX);
}

void benkei_tinfo_free_sprites(void)
{
    (*yamamoto_free_tex)(g_benkei_vram_tex_0);
    (*yamamoto_free_tex)(g_benkei_vram_tex_1);
    (*yamamoto_free_tex)(g_benkei_vram_tex_2);
}

void benkei_tinfo_task(Task *task, ObjSolid *obj)
{
    BenkeiTinfoWork *L = BENKEI_TINFO_WORK(task);
    Gfx *gfx;
    int x;
    int y;
    int i;

    (*link2D_update)(task);
    x = L->link.offset_x;
    y = L->link.offset_y;
    (*yamamoto_clear_sp_screen)(L->sprite);

    for (i = 0; i < L->icons; i++) {
        (*write_sprite)(L->sprite, 185 + i * 32, 8, 32, 32, g_benkei_vram_tex_2, 32, 0);
    }

    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_benkei_vram_tex_0, 0, 0);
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

void benkei_tinfo_delete(Task *task)
{
    BenkeiTinfoWork *L = BENKEI_TINFO_WORK(task);

    if (task != NULL) {
        (*benkei_tinfo_free_sprites)();
        (*yamamoto_free_sp_screen)(L->sprite);

        if (L->dl != NULL) {
            (*amem_free)(g_sys->memory_blocks, L->dl);
        }
    }
}

void benkei_tinfo_set_time(Task *task, int seconds)
{
    BenkeiTinfoWork *L = BENKEI_TINFO_WORK(task);

    L->time = seconds * 30;
}

int benkei_tinfo_get_time(Task *task)
{
    BenkeiTinfoWork *L = BENKEI_TINFO_WORK(task);

    return L->time / 30;
}

void benkei_tinfo_set_icons(Task *task, int icons)
{
    BenkeiTinfoWork *L = BENKEI_TINFO_WORK(task);

    L->icons = icons;
}

Task *benkei_tinfo_create(Task *parent, int x, int y, int draw_list)
{
    Task *task;
    BenkeiTinfoWork *L;
    ObjSolid *model;
    int frame_sprite;
    int sprite;
    ObjSprite *node;

    task = (*tsk_create_last_from)(parent, benkei_tinfo_task, FILE_BENKEI_TLB);
    if (task == NULL) {
        return NULL;
    }

    L = BENKEI_TINFO_WORK(task);
    (*link2D_set_parent)(task, NULL);
    (*link2D_set_pos)(task, x, y);
    L->link.destroy = (void (*)(Task *))benkei_tinfo_delete;
    (*init_sp_screen)();
    (*benkei_tinfo_load_sprites)();

    L->model = model = (*yamamoto_alloc_solid_front)(task, draw_list + 1);
    if (model == NULL) {
        PRINTF((" Error: not create dummy3D \n"));
        (*benkei_tinfo_delete)(task);
        return NULL;
    }

    L->dl = (*amem_alloc)(g_sys->memory_blocks, 500);
    if (L->dl == NULL) {
        PRINTF(("Error: not enough memory in tinfo_create\n"));
        (*benkei_tinfo_delete)(task);
        return NULL;
    }

    L->frame_sprite = frame_sprite = (*yamamoto_create_sp_screen)(task, 2, draw_list - 1);
    if (frame_sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*benkei_tinfo_delete)(task);
        return NULL;
    }

    node = (ObjSprite *)task->obj_tail;
    node->flags.mode = 2;
    node->r = 255;
    node->g = 255;
    node->b = 255;
    node->a = 160;

    L->sprite = sprite = (*yamamoto_create_sp_screen)(task, 4, draw_list);
    if (sprite == -1) {
        PRINTF(("Error: not create sprite screen!\n"));
        (*benkei_tinfo_delete)(task);
        return NULL;
    }

    (*write_sprite)(L->frame_sprite, 112, 19, 32, 16, g_benkei_vram_tex_1, 32, 0);
    (*write_sprite)(L->frame_sprite, 144, 19, 32, 16, g_benkei_vram_tex_1, 32, 0);
    (*yamamoto_finish_sp_screen)(L->frame_sprite);
    (*write_sprite)(L->sprite, 119, 9, 56, 32, g_benkei_vram_tex_0, 0, 0);
    (*yamamoto_finish_sp_screen)(L->sprite);

    return task;
}

void benkei_talker_setup(Task *task, unsigned int flags)
{
    task->Eflags_04 = flags;
    task->Eflags_08 = ENE_ATTR_SHADOW_ON_FLOOR;
    task->Emessage = task->Ebuf01I;
    task->hit_kind = HIT_KIND_TALK;
    task->Eflags_0c = ENE_STATE_CAN_TALK;
    (*ene_util_set_atk_sphere)(task, 1200, 100, 0);
    task->Ecol_width = 10;

    if (flags & ENE_FLAG_GRAVITY) {
        (*ene_move_ground_set)(task);
    }

    (*ene_util_shadow_create)(task, 5, 0);
}

void benkei_talker_main(Task *task, ObjSolid *obj)
{
    (*ene_talk_person_check)(task);
}

void benkei_talker_init(Task *task, ObjSolid *obj)
{
    (*benkei_talker_setup)(task, ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK
                                     | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                                     | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH
                                     | ENE_FLAG_SOLID_BODY);
    (*ene_talk_set_anim)(task, 0, 0.125f, 1);
    (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_4, 3, 2);

    obj->ry = 0x100;
    obj->tx = -60.0f;
    obj->ty = 7.0f;
    obj->tz = 0.0f;
    (*tsk_chg)(benkei_talker_main);
}

void benkei_idle(Task *task, ObjSolid *obj) {}

void benkei_koro_main(Task *task, ObjSolid *obj)
{
    BenkeiScriptObjectWork *L = BENKEI_SCRIPT_OBJECT_WORK(task);

    switch (L->step) {
        case KORO_INIT:
            task->Etype2 = 451;
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                            | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
            task->Egravity = 0;
            task->hit_kind = HIT_KIND_BODY;

            obj->sx = obj->sy = obj->sz = 0.1f;
            (*ene_util_set_anim)(task, 0, 1.0f, 2);
            (*ene_util_shadow_create)(task, 6, 0);
            (*ene_util_set_atk_sphere)(task, 0, 0, 0);

            L->state = 1;
            L->step = KORO_HELD;
            break;

        case KORO_HELD:
            if (!(task->Eflags_0c & ENE_STATE_HELD)) {
                task->Egravity = 10;
                (*ene_util_set_atk_sphere)(task, 20, 0, 0);
                (*ene_util_set_anim)(task, 0, 0.5f, 1);
                obj->ry = 0x300;
                L->step = KORO_THROWN;
            }
            break;

        case KORO_THROWN:
            if (task->Eflags_0c & (ENE_STATE_TOUCHED | ENE_STATE_AT_WALL)) {
                (*ene_util_explosion_create)(task, EXPLOSION_GROUND);
                L->state = 0;
            }

            if (obj->ty < 0.0f) {
                L->state = 0;
            }
            break;
    }
}

signed char benkei_koro_get_state(Task *task)
{
    BenkeiScriptObjectWork *L = BENKEI_SCRIPT_OBJECT_WORK(task);

    return L->state;
}

void benkei_koro_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void benkei_atari_main(Task *task, ObjSolid *obj)
{
    BenkeiScriptObjectWork *L = BENKEI_SCRIPT_OBJECT_WORK(task);

    switch (L->step) {
        case 0:
            task->Etype = task->Etype2 = 448;
            task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80 | ENE_FLAG_STAGE_COLLIDE
                            | ENE_FLAG_MOVE | ENE_FLAG_HITTABLE | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY
                            | ENE_FLAG_STAGE_PUSH;
            (*ene_util_set_hit_cylinder)(task, 100, 200, 0);

            obj->tx = -150.0f;
            obj->ty = 7.0f;
            obj->tz = 0.0f;

            L->step = 1;
            break;

        case 1:
            break;
    }
}

void benkei_sasuke_main(Task *task, ObjSolid *obj)
{
    BenkeiScriptObjectWork *L = BENKEI_SCRIPT_OBJECT_WORK(task);

    switch (L->step) {
        case 0:
            (*wave_uty_load)(FILE_SASUKE_BATTERY);
            task->Etype2 = 963;
            task->Eflags_04 = ENE_FLAG_VISIBLE;
            task->hit_kind = HIT_KIND_NONE;

            (*ene_util_set_model_scaled)(task, 0);
            obj->sx = obj->sy = obj->sz = 0.0f;
            L->step = 1;
            break;

        case 1:
            obj->sz += 0.001;

            if (obj->sz > 0.1) {
                obj->sz = 0.2f;
            }

            obj->sx = obj->sy = obj->sz;
            break;
    }
}

void benkei_chara_main(Task *task, ObjSolid *obj)
{
    BenkeiScriptCharaWork *L = BENKEI_SCRIPT_CHARA_WORK(task);
    Task *object;
    ObjSolid *object_model;
    ObjSolid hand;

    if (L->state == BENKEI_NONE) {
    } else if (L->state == BENKEI_CHARGE && !(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        task->Evy = 2.5f;
        task->Evx = 1.5f;
        (*ene_util_set_anim)(task, 3, 1.0f / 3, 0);
        L->timer = 0;
        L->step = BENKEI_CHARGE_STEP;
    } else if (L->state == BENKEI_LOST) {
        (*ene_util_set_anim)(task, 5, 0.125f, 0);
        L->timer = 0;
        L->step = BENKEI_LOST_STEP;
    } else if (L->state == BENKEI_TALK) {
        (*ene_util_set_anim)(task, 6, 0.125f, 0);
        L->timer = 0;
        L->step = BENKEI_TALK_STEP;
    } else if (L->state == BENKEI_GIVE_SASUKE) {
        L->sasuke =
            (*benkei_start_task)(task, benkei_sasuke_main, ENE_CATEGORY_MAIN, FILE_BENKEI_TLB);
        (*ene_util_set_anim)(task, 4, 0.125f, 0);
        L->timer = 0;
        L->step = BENKEI_GIVE_SASUKE_STEP;
    }

    switch (L->step) {
        case BENKEI_INIT_STEP:
            task->Etype = task->Etype2 = 448;
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_UNK_80
                            | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_HITTABLE
                            | ENE_FLAG_NO_DMG | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
            task->Egravity = 10;

            (*ene_util_set_anim)(task, 0, 0.125f, 1);
            (*ene_util_shadow_create)(task, 10, 0);
            (*ene_util_set_hit_cylinder)(task, 100, 200, 0);
            (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_4, 3, 2);

            obj->ry = 0x100;
            obj->sx = obj->sy = obj->sz = 0.1f;
            obj->tx = -60.0f;
            obj->tz = 0.0f;
            obj->ty = 7.0f;

            L->icons_left = 3;
            L->timer = 0;
            L->step = BENKEI_WAIT_STEP;
            break;

        case BENKEI_WAIT_STEP:
            if (L->state == BENKEI_PLAY) {
                L->step = BENKEI_JUMP_STEP;
            }
            break;

        case BENKEI_JUMP_STEP:
            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                (*ene_util_set_anim)(task, 2, 0.25f, 0);
                (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_1, 3, 2);
                L->icons_left--;
                L->step = BENKEI_HIT_STEP;
                L->next_step = BENKEI_JUMP_FAST_STEP;
            }

            if (task->Eflags_0c & ENE_STATE_IN_AIR) {
                break;
            }
            if (L->timer == 20) {
                (*ene_util_set_anim)(task, 1, 0.25f, 0);
            }

            if (L->timer == 30) {
                task->Evy = 2.5f;
                L->timer = 0;
            }

            L->timer++;
            break;

        case BENKEI_HIT_STEP:
            (*ene_util_set_hit_cylinder)(task, 0, 0, 0);

            if (obj->ani_fg == ANI_FG_END) {
                (*ene_util_set_hit_cylinder)(task, 100, 200, 0);
                (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_4, 3, 2);
                L->timer = 0;
                L->step = L->next_step;
            }
            break;

        case BENKEI_GUARD_STEP:
            (*ene_util_set_hit_cylinder)(task, 350, 200, 0);

            if (obj->ani_fg == ANI_FG_END) {
                (*ene_util_set_hit_cylinder)(task, 100, 200, 0);
                L->timer = 0;
                L->step = L->next_step;
            }
            break;

        case BENKEI_JUMP_FAST_STEP:
            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                (*ene_util_set_anim)(task, 2, 0.25f, 0);
                (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_1, 3, 2);
                L->icons_left--;
                L->step = BENKEI_HIT_STEP;
                L->next_step = BENKEI_JUMP_GUARD_STEP;
            }

            if (task->Eflags_0c & ENE_STATE_IN_AIR) {
                break;
            }
            if (L->timer == 10) {
                (*ene_util_set_anim)(task, 1, 0.25f, 0);
            }

            if (L->timer == 20) {
                task->Evy = 3.0f;
                L->timer = 0;
            }

            L->timer++;
            break;

        case BENKEI_JUMP_GUARD_STEP:
            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                (*ene_util_set_anim)(task, 2, 0.25f, 0);
                (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_1, 3, 2);
                L->icons_left--;
                L->step = BENKEI_HIT_STEP;
                L->next_step = BENKEI_JUMP_GUARD_STEP;
            }

            if (task->Eflags_0c & ENE_STATE_IN_AIR) {
                break;
            }

            if (L->timer > 0 && L->timer < 20) {
                object = (Task *)(*ene_util_get_parent)(task, ENE_CATEGORY_ATTACK)->next;
                if (object->Etype == OBJECT_benkei) {
                    object_model = (ObjSolid *)object->obj_head;
                    if (object_model->tx < obj->tx + 70.0f && obj->tx + 50.0f <= object_model->tx) {
                        (*ene_util_set_anim)(task, 3, 2.0f / 3, 0);
                        L->step = BENKEI_GUARD_STEP;
                        L->next_step = BENKEI_JUMP_GUARD_STEP;
                    } else if (object_model->tx < obj->tx + 50.0f
                               && obj->tx + 20.0f < object_model->tx) {
                        (*ene_util_set_anim)(task, 3, 1.0f, 0);
                        L->step = BENKEI_GUARD_STEP;
                        L->next_step = BENKEI_JUMP_GUARD_STEP;
                    }
                }
            }

            if (L->timer == 20) {
                (*ene_util_set_anim)(task, 1, 0.25f, 0);
            }

            if (L->timer == 30) {
                task->Evy = 2.5f;
                L->timer = 0;
            }

            L->timer++;
            break;

        case BENKEI_CHARGE_STEP:
            L->state = BENKEI_NONE;
            (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_4, 3, 2);

            if (!(task->Eflags_0c & ENE_STATE_IN_AIR) && L->timer >= 5) {
                task->Evy = 0.0f;
                task->Evx = 0.0f;
                L->state = BENKEI_CHARGE_DONE;
            }

            L->timer++;
            break;

        case BENKEI_LOST_STEP:
            L->state = BENKEI_NONE;
            (*ene_util_set_tex)(task, (unsigned int)g_benkei_tex_4, 3, 2);
            break;

        case BENKEI_LAND_STEP:
            if (obj->ty < 10.0f) {
                task->Evy = 0.0f;
                task->Evx = 0.0f;
                obj->ty = 10.0f;
            }
            break;

        case BENKEI_TALK_STEP:
            L->state = BENKEI_NONE;
            break;

        case BENKEI_GIVE_SASUKE_STEP:
            L->state = BENKEI_NONE;

            if (L->sasuke != NULL) {
                (*anime_locate_joint)(&hand, obj, (unsigned int)g_benkei_dl_4CE8);
                object_model = (ObjSolid *)L->sasuke->obj_head;
                object_model->tx = object_model->sx * 2 * 10.0f + hand.tx;
                object_model->ty = hand.ty - object_model->sy * 15 * 10.0f;
                object_model->tz = hand.tz;

                if (obj->ani_fg == ANI_FG_END) {
                    (*SdSet)(0x26C);
                    (*ene_util_sparkle_create)(L->sasuke, 0);
                    (*tsk_kill_with_children)(L->sasuke);
                    L->sasuke = NULL;
                }
            }
            break;
    }
}

int benkei_chara_is_done(Task *task)
{
    BenkeiScriptCharaWork *L = BENKEI_SCRIPT_CHARA_WORK(task);

    if (L->state == BENKEI_CHARGE_DONE) {
        return 1;
    }
}

void benkei_chara_restart(Task *task)
{
    BenkeiScriptCharaWork *L = BENKEI_SCRIPT_CHARA_WORK(task);

    L->step = BENKEI_INIT_STEP;
}

void benkei_get_pos(Task *task, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    *x = model->tx;
    *y = model->ty;
    *z = model->tz;
}

void benkei_chara_set_state(Task *task, int state)
{
    BenkeiScriptCharaWork *L = BENKEI_SCRIPT_CHARA_WORK(task);

    L->state = state;
}

signed char benkei_chara_get_icons_left(Task *task)
{
    BenkeiScriptCharaWork *L = BENKEI_SCRIPT_CHARA_WORK(task);

    return L->icons_left;
}

void benkei_bowling_main(Task *header, ObjSolid *model)
{
    BenkeiEbenkeiSubWork *work;
    Task *chara;
    int done;
    unsigned int held;
    float x;
    float y;
    float z;
    float benkei_x;
    float benkei_y;
    float benkei_z;
    int i;
    Task *task = header;
    AnimeCam *key;

    work = BENKEI_EBENKEI_WORK(task)->work;
    key = (AnimeCam *)(g_cam_obj->AModel & ANIME_REF_MASK);
    x = g_pl_1_sld->tx;
    y = g_pl_1_sld->ty;
    z = g_pl_1_sld->tz;

    held = g_sys->controller[0].btn_held_down;
    if (held == work->last_held) {
        work->held_frames++;
    } else {
        work->held_frames = 1;
    }

    if (g_sys->controller[1].btn_held_down & START_BUTTON) {
        (*flag_set)(SAVE_FLAG_GOT_ACHILLES_HEEL);
    }

    switch (work->state) {
        case BOWLING_INIT:
            if ((*flag_test)(SAVE_FLAG_BENKEI_GAME_WON)) {
                work->benkei = (*benkei_start_task)(task, benkei_talker_init, ENE_CATEGORY_TOUCH,
                                                    FILE_BENKEI_TLB);
                work->benkei->Earg00I = 0x23;
                work->benkei->Earg01I = SC_GOJYO_780;
                work->benkei->Earg02I = 0;
                work->state = BOWLING_DONE;
            } else {
                chara = (*benkei_start_task)(task, benkei_chara_main, ENE_CATEGORY_TARGET,
                                             FILE_BENKEI_TLB);
                work->benkei = chara;
                PRINTF(("sasuke_parts start %x\n", chara));
                work->timer = 0;
                work->state = BOWLING_WAIT;
            }
            break;

        case BOWLING_DONE:
            break;

        case BOWLING_WAIT:
            if (x > -150.0f && x < 60.0f && y >= 0 && z > -30.0f && z < 30.0f) {
                PRINTF(("Set [弁慶]\n"));
                g_cam_obj->hidden = 1;

                if (work->cam == NULL) {
                    work->cam = (*dracam_create)(task, 0);
                }

                (*dracam_set_cam)(work->cam, key);
                (*dracam_set_steps)(work->cam, 40.0f);
                (*benkei_get_pos)(work->benkei, &benkei_x, &benkei_y, &benkei_z);

                (*dracam_move_ipos)(work->cam, benkei_x, benkei_y + 20.0f, benkei_z);
                (*dracam_move_pos)(work->cam, benkei_x + 100.0f, benkei_y + 10.0f, benkei_z);
                (*dracam_move_view)(work->cam, 2816.0f);

                (*ene_talk_lock_input)();
                (*pl_input_stop_vel)(g_pl_1);
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*scTalkStart)(SC_GOJYO_780);
                work->timer = 0;
                work->state = BOWLING_TALK;
            }
            break;

        case BOWLING_TALK:
            PRINTF_DEAD(("Ebenkei:%d \n", work->state));

            if ((*scenario_is_running)()) {
                break;
            }

            if ((*flag_test)(SAVE_FLAG_GOT_ACHILLES_HEEL)
                && (*flag_test)(SAVE_FLAG_CHALLENGE_START)) {
                PRINTF(("Set [弁慶ボーリング]\n"));
                (*benkei_load_files)();
                g_sys->pl_event_mode = 1;

                g_pl_1_sld->tx = 40.0f;
                g_pl_1_sld->ty = 6.0f;
                g_pl_1_sld->tz = 0;

                g_pl_1->Pangle = 0x300;
                g_pl_1_sld->ry = 0x300;
                (*dracam_set_steps)(work->cam, 40.0f);
                (*dracam_move_ipos)(work->cam, -20.0f, 30.0f, 0);
                (*dracam_move_pos)(work->cam, 140.0f, 50.0f, 60.0f);
                work->state = BOWLING_SET;
            } else {
                g_pl_1_sld->tx = 70.0f;
                g_pl_1_sld->ty = 6.0f;
                g_pl_1_sld->tz = 0;

                g_pl_1->Pangle = 0x300;
                g_pl_1_sld->ry = 0x300;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                work->timer = 0;
                work->state = BOWLING_REFUSED;
            }
            break;

        case BOWLING_REFUSED:
            if (work->timer == 1) {
                (*dracam_set_steps)(work->cam, 40.0f);
                (*benkei_get_pos)(work->benkei, &benkei_x, &benkei_y, &benkei_z);
                (*dracam_move_pos)(work->cam, benkei_x + 100.0f, benkei_y + 40.0f,
                                   benkei_z + 100.0f);
                (*dracam_move_ipos)(work->cam, x, y + 15.0f, z);
            } else if (work->timer == 40) {
                (*ene_talk_unlock_input)();
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 0;
                g_cam_obj->hidden = 0;

                if (work->cam != NULL) {
                    work->cam = (*dracam_destroy)(work->cam);
                }

                work->state = BOWLING_WAIT;
            }
            break;

        case BOWLING_SET:
            g_sys_real.pause_disabled = 1;
            (*wave_uty_load)(FILE_KORO);
            (*gauge_hide)();

            if (work->hud == NULL) {
#ifdef JAPAN_0
                work->hud = (*benkei_tinfo_create)(task, 24, 8, 10);
#else
                work->hud = (*benkei_tinfo_create)(task, 24, 8, 9);
#endif
            }

            (*benkei_tinfo_set_time)(work->hud, 50);
            (*benkei_chara_set_state)(work->benkei, BENKEI_PLAY);

            if (work->atari == NULL) {
                work->atari = (*benkei_start_task)(task, benkei_atari_main, ENE_CATEGORY_TARGET,
                                                   FILE_BENKEI_TLB);
            }

            work->state = BOWLING_HOLD;
            break;

        case BOWLING_HOLD:
            for (i = 0; i < 1; i++) {
                if (work->koro[i] != NULL && !(*benkei_koro_get_state)(work->koro[i])) {
                    (*tsk_kill_with_children)(work->koro[i]);
                    work->koro[i] = NULL;
                }
            }

            if (!(*pl_interact_lift_get_held)(g_pl_1)) {
                for (i = 0; i < 1; i++) {
                    if (work->koro[i] == NULL) {
                        work->koro[i] = (*benkei_start_task)(task, benkei_koro_main,
                                                             ENE_CATEGORY_ATTACK, FILE_BENKEI_TLB);
                        (*benkei_koro_set_pos)(work->koro[i], 0, 0, 0);
                        (*pl_interact_lift_hold)(g_pl_1, work->koro[i]);
                        (*pl_act_set)(g_pl_1, PL_STATE_DEMO_PICK_UP);
                        break;
                    }
                }
            }

            if ((held & B_BUTTON) && work->held_frames == 1
                && (*pl_interact_lift_get_held)(g_pl_1)) {
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_THROW_START);
                work->state = BOWLING_THROW;
            }
            break;

        case BOWLING_THROW:
            if (g_pl_1_sld->time >= (*anime_get_frame_count)(g_pl_1_sld)-1.0f) {
                (*pl_se_play_rand_sd)(g_pl_1, 4);
                (*pl_interact_lift_throw)(g_pl_1, 0, 1.0f, 2.0f);
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_THROW_END);
                work->state = BOWLING_HOLD;
            }
            break;

        case BOWLING_WON:
            if (work->hud != NULL) {
                (*tsk_kill_with_children)(work->hud);
                work->hud = NULL;
                (*wave_uty_clear_file)(FILE_SHUGYO_UNI_TEX);
            }

            for (i = 0; i < 1; i++) {
                if (work->koro[i] != NULL) {
                    (*tsk_kill_with_children)(work->koro[i]);
                    work->koro[i] = NULL;
                }
            }

            (*pl_interact_lift_release)(g_pl_1);
            (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
            (*benkei_chara_set_state)(work->benkei, BENKEI_LOST);
            (*flag_set)(SAVE_FLAG_BENKEI_GAME_WON);
            (*scTalkStart)(SC_GOJYO_780);
            work->state = BOWLING_WON_TALK;
            break;

        case BOWLING_WON_TALK:
            if (!(*scenario_is_running)()) {
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_RUN_FAST);
                (*scTalkStart)(SC_GOJYO_781);
                work->state = BOWLING_WON_WALK;
            }
            break;

        case BOWLING_WON_WALK:
            g_pl_1_sld->tx -= 2.0;

            if (g_pl_1_sld->tx < -32.0f) {
                (*dracam_set_steps)(work->cam, 20.0f);
                (*dracam_move_ipos)(work->cam, -38.0f, 30.0f, 18.0f);
                (*dracam_move_pos)(work->cam, 2.0f, 50.0f, 100.0f);
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                work->timer = 0;
                work->state = BOWLING_WON_CAMERA;
            }
            break;

        case BOWLING_WON_CAMERA:
            if (work->timer == 20) {
                (*benkei_chara_set_state)(work->benkei, BENKEI_TALK);
                work->state = BOWLING_WON_TALK_2;
            }
            break;

        case BOWLING_WON_TALK_2:
            if (!(*scenario_is_running)()) {
                (*benkei_chara_set_state)(work->benkei, BENKEI_GIVE_SASUKE);
                work->timer = 0;
                work->state = BOWLING_WON_WAIT;
            }
            break;

        case BOWLING_WON_WAIT:
            if (work->timer == 120) {
                (*scTalkStart)(SC_GOJYO_782);
                work->state = BOWLING_WON_END;
            }
            break;

        case BOWLING_WON_END:
            if (!(*scenario_is_running)()) {
                g_sys_real.pause_disabled = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                g_cam_obj->hidden = 0;

#ifdef JAPAN_0
                g_cam_task->Ctarget_blend_frames = 30;
#else
                g_cam_task->Ctarget_blend_frames = 60;
#endif

                if (work->cam != NULL) {
                    work->cam = (*dracam_destroy)(work->cam);
                }

                (*gauge_show)();
                (*ene_talk_unlock_input)();
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                (*tsk_kill_with_children)(work->benkei);
                work->benkei = NULL;
                work->benkei = (*benkei_start_task)(task, benkei_talker_init, ENE_CATEGORY_TOUCH,
                                                    FILE_BENKEI_TLB);
                work->benkei->Earg00I = 0x23;
                work->benkei->Earg01I = SC_GOJYO_780;
                work->benkei->Earg02I = 0;
                work->state = BOWLING_DONE;
            }
            break;

        case BOWLING_LOST:
            if (work->timer == 1) {
                (*SdSet)(0x2B2);
                (*flag_set)(SAVE_FLAG_BENKEI_GAME_LOST);

                if (work->hud != NULL) {
                    (*tsk_kill_with_children)(work->hud);
                    work->hud = NULL;
                    (*wave_uty_clear_file)(FILE_SHUGYO_UNI_TEX);
                }

                for (i = 0; i < 1; i++) {
                    if (work->koro[i] != NULL) {
                        (*tsk_kill_with_children)(work->koro[i]);
                        work->koro[i] = NULL;
                    }
                }

                (*pl_interact_lift_release)(g_pl_1);
                (*pl_act_set)(g_pl_1, PL_STATE_DEMO_STAND);
                (*benkei_chara_set_state)(work->benkei, BENKEI_CHARGE);
                (*scTalkStart)(SC_GOJYO_780);
            } else {
                done = (*benkei_chara_is_done)(work->benkei);
                if (done == 1) {
                    (*SdSet)(0x262);
                    (*pl_act_set)(g_pl_1, PL_STATE_DEMO_BURNT);
                    work->pos.x = g_pl_1_sld->tx;
                    work->pos.y = g_pl_1_sld->ty;
                    work->pos.z = g_pl_1_sld->tz;
                    work->timer = 0;
                    work->state = BOWLING_LOST_FALL;
                    work->vel.y = 3.0f;
                    work->vel.x = 0;
                    work->vel.z = 2.0f;
                }
            }
            break;

        case BOWLING_LOST_FALL:
            PRINTF_DEAD(("pl[%4.0f][%4.0f][%4.0f] \n", x, y, z));
            (*dracam_set_steps)(work->cam, 2.0f);
            (*dracam_move_ipos)(work->cam, x, y + 15.0f, z);

            if (work->timer == 5) {
                (*dracam_set_steps)(work->cam, 20.0f);
                (*dracam_move_pos)(work->cam, 80.0f, 40.0f, -20.0f);
            }

            if (y > -40.0f) {
                work->pos.x += work->vel.x;
                work->pos.y += work->vel.y;
                work->pos.z += work->vel.z;
                work->vel.y -= 0.2;
            } else {
                (*benkei_chara_restart)(work->benkei);
                g_sys_real.pause_disabled = 0;
                g_cam_obj->hidden = 0;

                if (work->cam != NULL) {
                    work->cam = (*dracam_destroy)(work->cam);
                }

                (*gauge_show)();
                (*ene_talk_unlock_input)();
                g_pl_1->Pcontrol->forced_move = 0;
                g_sys->pl_event_mode = 0;
                (*pl_act_set)(g_pl_1, PL_STATE_IDLE);
                work->state = BOWLING_WAIT;
            }

            g_pl_1_sld->tx = work->pos.x;
            g_pl_1_sld->ty = work->pos.y;
            g_pl_1_sld->tz = work->pos.z;
            break;
    }

    if (work->cam != NULL) {
        (*dracam_copy_cam)(work->cam, key);
    }

    if (work->hud != NULL) {
        switch (work->warnings) {
            case 0:
                if ((*benkei_tinfo_get_time)(work->hud) == 20) {
                    (*SdSet)(SD_TEMPO_UP);
                    work->warnings++;
                }
                break;

            case 1:
                if ((*benkei_tinfo_get_time)(work->hud) == 10) {
                    (*SdSet)(SD_TEMPO_UP);
                    work->warnings++;
                }
                break;
        }

        if ((*benkei_tinfo_get_time)(work->hud) <= 0) {
            work->timer = 0;
            work->state = BOWLING_LOST;
        }

        i = (*benkei_chara_get_icons_left)(work->benkei);
        (*benkei_tinfo_set_icons)(work->hud, i);

        if (i <= 0) {
            work->timer = 0;
            work->state = BOWLING_WON;
        }
    }

    work->last_held = held;
    work->timer++;
}

void Ebenkei(Task *task, ObjSolid *obj)
{
    BenkeiEbenkeiSubWork *work = (*amem_alloc)(g_sys->memory_blocks, sizeof(BenkeiEbenkeiSubWork));
    int i;

    if (work == NULL) {
        PRINTF(("Error: Not enough memory in Ebenkei! \n"));
        return;
    }

    BENKEI_EBENKEI_WORK(task)->work = work;
    for (i = 0; i < 14; i++) {
    }
    (*tsk_chg)(benkei_bowling_main);
}
