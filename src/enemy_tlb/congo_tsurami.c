/*
 * Author: Katsuma Kashiwagi (likely)
 */

#include "enemy_tlb/congo_tsurami.h"
#include "math_types.h"
#include "save_flags.h"
#include "douchu/cam_main.h"
#include "douchu/pl_init.h"
#include "douchu/pl_input.h"
#include "douchu/stage_setup.h"
#include "enemy/ene_common.h"
#include "enemy/ene_ctrl.h"
#include "enemy/ene_move.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "enemy/ene_util_2.h"
#include "enemy/ocs_player.h"
#include "sys/anime.h"
#include "sys/dracam.h"
#include "sys/flag.h"
#include "sys/scenario.h"
#include "sys/sd_location.h"
#include "sys/sd_main.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"
#include "sys/vram.h"
#include "sys/wave_uty.h"
#include "waves/enums.h"

typedef enum GhostDemoStep {
    GHOST_DEMO_INIT_STEP = 0,
    GHOST_DEMO_WAIT1_STEP = 1,
    GHOST_DEMO_WAIT2_STEP = 2,
    GHOST_DEMO_SOUND_STEP = 3,
    GHOST_DEMO_TALK_STEP = 4,
    GHOST_DEMO_OPEN_STEP = 5,
    GHOST_DEMO_VS_STEP = 6,
    GHOST_DEMO_DEAD1_STEP = 7,
    GHOST_DEMO_DEAD_WAIT_STEP = 8,
    GHOST_DEMO_DEAD2_STEP = 9
} GhostDemoStep;

typedef enum BaronDemoStep {
    BARON_DEMO_INIT_STEP = 0,
    BARON_DEMO_WAIT_STEP = 1,
    BARON_DEMO_FALL_STEP = 2,
    BARON_DEMO_SET_STEP = 3,
    BARON_DEMO_TALK_STEP = 5,
    BARON_DEMO_TALK_WAIT_STEP = 6,
    BARON_DEMO_LEAVE_STEP = 7,
    BARON_DEMO_END_STEP = 8
} BaronDemoStep;

void gaze_marker_init(Task *task, ObjSolid *obj)
{
    PRINTF(("デモカメラ作成用視線マーカーをセットします。\n"));
}

void congo_after(Task *task, ObjSolid *obj)
{
    int i = 0;
    unsigned int hit;
    Task *piece;
    ObjSolid *piece_model;
    Task *hitter;
    ObjSolid *hitter_model;
    Task *puff;
    ObjSolid *puff_model;

    if (g_stats.health) {
        g_sys->stage_lighting_task->status = TASK_STATUS_GAME_UPDATE;

        if ((*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
            (*stage_setup_light_color)(255, 255, 255);
        } else {
            (*stage_setup_light_color)(0, 0, 0);
        }

        hit = task->Eflags_0c;
        (*ene_util_update)(task);
        (*boss_check)(task);

        if (task->obj_head == NULL) {
            return;
        }
        if (task->Econgo_se_wait != 0.0f) {
            task->Econgo_se_wait -= 1.0f;
        }

        if ((hit & 1) && task->Econgo_se_wait == 0.0f && (hit & 0x80)) {
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 800.0f);
            task->Econgo_se_wait = 10.0f;
        }

        if (task->Eflags_0c & ENE_STATE_HIT) {
            if (task->Ehit_timer == 59) {
                (*sd_location_play_solid_yaw_range)(0x250, g_cam_main_cam, obj, 800.0f);
                task->Econgo_se_wait = 10.0f;

                for (; i != 8; i++) {
                    piece = (*apper_set)(task, 0x36C, ENE_CATEGORY_MAIN);
                    if (piece != NULL) {
                        piece->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                        piece->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                        piece->Eheading = i * 0x80;
                        piece_model = (ObjSolid *)piece->obj_head;
                        piece_model->tx = g_pl_1_sld->tx;
                        piece_model->ty = g_pl_1_sld->ty + 5.0f;
                        piece_model->tz = g_pl_1_sld->tz;
                    }
                }
            }

            hitter = task->hit_by;
            if (hitter != NULL) {
                hitter_model = (ObjSolid *)hitter->obj_head;

                if (hitter == g_pl_1) {
                    if (g_sys->game_loops_count % 4 == 0) {
                        puff = (*ene_util_create_child)(task, ene_common_smoke_init,
                                                        ENE_CATEGORY_EFFECT);
                        if (puff != NULL) {
                            puff->Eflags_08 = ENE_ATTR_SMOKE_RED;
                            puff_model = (ObjSolid *)puff->obj_head;
                            puff_model->sx = puff_model->sy = puff_model->sz = 0.3f;
                            puff_model->tx = hitter_model->tx;
                            puff_model->ty = hitter_model->ty + 5.0f;
                            puff_model->tz = hitter_model->tz;
                        }
                    } else if (g_sys->game_loops_count % 4 == 2) {
                        puff = (*ene_util_create_child)(task, ene_common_smoke_init,
                                                        ENE_CATEGORY_EFFECT);
                        if (puff != NULL) {
                            puff->Eflags_08 = ENE_ATTR_SMOKE_BLACK;
                            puff_model = (ObjSolid *)puff->obj_head;
                            puff_model->sx = puff_model->sy = puff_model->sz = 0.3f;
                            puff_model->tx = hitter_model->tx;
                            puff_model->ty = hitter_model->ty - 5.0f;
                            puff_model->tz = hitter_model->tz;
                        }
                    }
                }

                task->hit_by = NULL;
                task->hit = NULL;
            }
        }
    }
}

void sara_after(Task *task, ObjSolid *obj)
{
    Task *hitter;
    int pad[7];

    if (g_stats.health) {
        if ((*flag_test)(SAVE_FLAG_SARA_ROOM_LIT)) {
            g_sys->stage_lighting_task->status = 0;
            (*stage_setup_light_color)(255, 255, 255);
        } else {
            g_sys->stage_lighting_task->status = TASK_STATUS_GAME_UPDATE;
            (*stage_setup_light_color)(0, 0, 100);
        }

#ifndef JAPAN_0
        hitter = task->hit_by;
        if (hitter != NULL && hitter->hit_kind == HIT_KIND_PL_ICE) {
            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                task->Eflags_0c &= ~ENE_STATE_GOT_HIT;
            }
        }
        if (hitter != NULL && hitter->hit_kind == HIT_KIND_PL_BOMB) {
            if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
                task->Eflags_0c &= ~ENE_STATE_GOT_HIT;
            }
        }
#endif

        (*ene_util_update)(task);

        if (g_ene_mgr.boss_hit_sd_wait) {
            g_ene_mgr.boss_hit_sd_wait--;
        }

        if (task->Eflags_0c & ENE_STATE_HIT) {
            if ((!(*flag_test)(SAVE_FLAG_SARA_DEAD) || !(*flag_test)(SAVE_FLAG_SARA_PLATE_BLOWN))
                && !g_ene_mgr.boss_hit_sd_wait) {
                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                (*sd_location_play_solid_yaw_range)(0x26E, g_cam_main_cam, obj, 800.0f);
                g_ene_mgr.boss_hit_sd_wait = 50;
            }
        }

        (*boss_check)(task);
        task->hit_by = NULL;
        task->hit = NULL;
    }
}

void boss_spin(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 0x40) & 0x3FF;
}

void boss_spin_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model_scaled)(task, 1);
    obj->sx = obj->sy = obj->sz = 1.0f;
    (*tsk_chg)(boss_spin);
}

void congo_laser_beam_init(Task *task, ObjSolid *obj)
{
    task->Etype2 = 803;
    task->Elaser_alpha = 64;
    task->Eatk_power = 1;

    if (task->Eboss_flags & LASER_DECAL) {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_decal_dl)(task, task->Elaser_alpha, 0, 0xFF, 0)
                    | ANIME_GLIST_COPY);
    } else if (task->Eboss_flags & LASER_GLOW) {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Elaser_alpha / 4, 0, 0xFF, 0)
                    | ANIME_GLIST_COPY);
    } else {
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Elaser_alpha, 0, 0xFF, 0)
                    | ANIME_GLIST_COPY);
    }

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_SHOT;
    (*ene_util_set_model_scaled)(task, 0x12);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);

    if (task->Eboss_flags & LASER_GLOW) {
        obj->sx = obj->sy = obj->sz = 1.1f;
    } else {
        obj->sx = obj->sy = obj->sz = 1.0f;
    }

    (*tsk_chg)(congo_laser_beam_main);
}

void congo_laser_beam_main(Task *task, ObjSolid *obj)
{
    Task *congo = task->Elaser_congo;
    Task *hit;
    ObjSolid *congo_model = (ObjSolid *)congo->obj_head;

    obj->sz += 1.0f;

    if (obj->sz > 30.0f) {
        obj->sz = 30.0f;
    }
    if (task->Eboss_flags & LASER_FRONT) {
        obj->ry = congo_model->ry;
    }
    if (task->Eboss_flags & LASER_LEFT) {
        obj->ry = (congo_model->ry - 0x100) & 0x3FF;
    }
    if (task->Eboss_flags & LASER_RIGHT) {
        obj->ry = (congo_model->ry + 0x100) & 0x3FF;
    }
    if (task->Eboss_flags & LASER_BACK) {
        obj->ry = (congo_model->ry + 0x200) & 0x3FF;
    }
    if (congo->Eboss_flags & CONGO_LASER_STOP) {
        (*tsk_chg)(congo_laser_beam_fade);
    }

    if (task->Eboss_flags & LASER_DECAL) {
        (*ene_move_decal_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    } else if (task->Eboss_flags & LASER_GLOW) {
        (*ene_move_dither_dl)(task, task->Elaser_alpha / 4, 0, 0xFF, 0);
    } else {
        (*ene_util_env_color_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    }

    (*congo_laser_beam_check_hit)(task);

    if (!(congo->Eboss_flags & CONGO_LASER_STOP) && !(task->Eboss_flags & LASER_DECAL)
        && !(task->Eboss_flags & LASER_GLOW) && (congo->Eboss_flags & CONGO_LASER_HIT)) {
        hit = (*ene_move_bullet_create)(task, congo_laser_beam_hit_init, ENE_CATEGORY_BULLET,
                                        g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz, 0);
        if (hit != NULL) {
            hit->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
            hit->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            hit->Elaser_congo = congo;
            hit->Elaser_hit_owner = task;
        }
    }
}

void congo_laser_beam_fade(Task *task, ObjSolid *obj)
{
    Task *congo = task->Elaser_congo;
    ObjSolid *congo_model = (ObjSolid *)congo->obj_head;

    if (task->Eboss_flags & LASER_DECAL) {
        (*ene_move_decal_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    } else if (task->Eboss_flags & LASER_GLOW) {
        (*ene_move_dither_dl)(task, task->Elaser_alpha / 4, 0, 0xFF, 0);
    } else {
        (*ene_util_env_color_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    }

    congo->Eboss_flags &= ~CONGO_LASER_STOP;

    if (task->Eboss_flags & LASER_FRONT) {
        obj->ry = congo_model->ry;
    }
    if (task->Eboss_flags & LASER_LEFT) {
        obj->ry = (congo_model->ry - 0x100) & 0x3FF;
    }
    if (task->Eboss_flags & LASER_RIGHT) {
        obj->ry = (congo_model->ry + 0x100) & 0x3FF;
    }
    if (task->Eboss_flags & LASER_BACK) {
        obj->ry = (congo_model->ry + 0x200) & 0x3FF;
    }

    task->Elaser_alpha -= 2;

    if (task->Elaser_alpha < 4) {
        task->Elaser_alpha = 4;
    }

    if (task->Eboss_flags & LASER_DECAL) {
        (*ene_move_decal_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    } else if (task->Eboss_flags & LASER_GLOW) {
        (*ene_move_dither_dl)(task, task->Elaser_alpha / 3, 0, 0xFF, 0);
    } else {
        (*ene_util_env_color_dl)(task, task->Elaser_alpha, 0, 0xFF, 0);
    }

    if (task->Elaser_alpha == 4) {
        (*tsk_kill_self_and_children)();
    }
}

void congo_laser_beam_hit_init(Task *task, ObjSolid *obj)
{
    Task *congo = task->Elaser_congo;

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_flags |= HIT_FLAG_HITTABLE | HIT_FLAG_ATK;
    (*ene_util_set_atk_sphere)(task, 5, 5, 0);
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->hit_kind = HIT_KIND_BODY;

    if (congo->Eboss_flags & CONGO_LASER_HIT) {
        obj->tx = g_pl_1_sld->tx;
        obj->ty = g_pl_1_sld->ty;
        obj->tz = g_pl_1_sld->tz;
        (*congo_laser_beam_push)(task);
    }

    if (congo->Eboss_flags & CONGO_LASER_HIT) {
        congo->Eboss_flags &= ~CONGO_LASER_HIT;
    }
    if (congo->Eboss_flags & CONGO_LASER_HIT_2) {
        congo->Eboss_flags &= ~CONGO_LASER_HIT_2;
    }

    (*tsk_chg)(congo_laser_beam_hit_end);
}

void congo_laser_beam_hit_end(Task *task, ObjSolid *obj)
{
    Task *congo = task->Elaser_congo;

    task->hit_flags = 0;

    if (congo->Eboss_flags & CONGO_LASER_HIT) {
        congo->Eboss_flags &= ~CONGO_LASER_HIT;
    }
    if (congo->Eboss_flags & CONGO_LASER_HIT_2) {
        congo->Eboss_flags &= ~CONGO_LASER_HIT_2;
    }

    if (!g_pl_1->Pinvincible_frames) {
        PRINTF(("Laser-Hit.\n"));
        (*sd_location_play_solid_yaw_range)(0x244, g_cam_main_cam, obj, 800.0f);
    }

    (*tsk_kill_self_and_children)();
}

void boss_nop(void) {}

void congo_flame_init(Task *task, ObjSolid *obj)
{
    Task *congo = task->Econgo_flame_boss;
    ObjSolid *congo_model = (ObjSolid *)congo->obj_head;

    task->Econgo_flame_alpha = 120;
    task->Eatk_power = 1;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Econgo_flame_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    obj->header.pri = 10;
    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_atk_sphere)(task, 600, 50, 0);
    obj->sx = obj->sy = obj->sz = 0.02f;
    (*ene_util_set_model_scaled)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 1);
    (*ene_util_face_cam)(task);

    task->hit_kind = HIT_KIND_SHOT;
    task->Evx = (*trig_sin)(congo_model->ry) * 2.2;
    task->Evz = (*trig_cos)(congo_model->ry) * 2.2;
    task->Etimer = 15;
    (*tsk_chg)(congo_flame_drop);
}

void congo_flame_drop(Task *task, ObjSolid *obj)
{
    task->Econgo_flame_alpha--;
    obj->ty -= 2.0;

    if (task->Econgo_flame_alpha < 10) {
        task->Econgo_flame_alpha = 10;
    }

    (*ene_util_env_color_dl)(task, task->Econgo_flame_alpha, 0, 0, 0);

    if (task->Eboss_flags & FLAME_1) {
        obj->sx += 0.0054;
        obj->sy += 0.006;
        obj->sz += 0.0054;
    }

    if (task->Eboss_flags & FLAME_2) {
        obj->sx += 0.0048;
        obj->sy += 0.009;
        obj->sz += 0.0048;
    }

    if (task->Eboss_flags & FLAME_3) {
        obj->sx += 0.006;
        obj->sy += 0.0075;
        obj->sz += 0.006;
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(congo_flame_main);
}

void congo_flame_main(Task *task, ObjSolid *obj)
{
    task->Econgo_flame_alpha--;
    if (task->Econgo_flame_alpha < 10) {
        task->Econgo_flame_alpha = 10;
    }

    (*ene_util_env_color_dl)(task, task->Econgo_flame_alpha, 0, 0, 0);

    if (task->Eboss_flags & FLAME_1) {
        obj->sx += 0.0054;
        obj->sy += 0.006;
        obj->sz += 0.0054;
    }

    if (task->Eboss_flags & FLAME_2) {
        obj->sx += 0.0048;
        obj->sy += 0.009;
        obj->sz += 0.0048;
    }

    if (task->Eboss_flags & FLAME_3) {
        obj->sx += 0.006;
        obj->sy += 0.0075;
        obj->sz += 0.006;
    }

    if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz) || (task->Eflags_0c & ENE_STATE_TOUCHED)
        || task->Econgo_flame_alpha == 10) {
        (*tsk_kill_self_and_children)();
    }
}

void congo_smoke_init(Task *task, ObjSolid *obj)
{
    task->Econgo_smoke_alpha = 200;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Econgo_smoke_alpha, 0, 0, 0)
                | ANIME_GLIST_COPY);
    task->Etype2 = 1;
    task->Eflags_04 = ENE_FLAG_TEX_ANIMATE | ENE_FLAG_TEX_LOOP | ENE_FLAG_TEX_WAVE_2
                    | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    task->hit_kind = HIT_KIND_NONE;

    (*ene_util_set_model_scaled)(task, 6);
    (*ocs_player_tex_anim_set)(task, 2, 1.0f, 0);
    (*ene_util_set_atk_sphere)(task, 0, 0, 0);
    (*ene_util_face_cam)(task);
    task->Etimer = 60;
    task->Evy = 0.75f;
    (*tsk_chg)(congo_smoke_main);
}

void congo_smoke_main(Task *task, ObjSolid *obj)
{
    task->Econgo_smoke_alpha -= 6;

    if (task->Econgo_smoke_alpha < 10) {
        task->Econgo_smoke_alpha = 10;
    }

    (*ene_util_env_color_dl)(task, task->Econgo_smoke_alpha, 0, 0, 0);
    obj->sx += 0.003;
    obj->sy += 0.003;
    obj->sz += 0.003;

    if (task->Etimer-- == 0) {
        (*tsk_kill_self_and_children)();
    }
}

void congo_piece_init(Task *task, ObjSolid *obj)
{
    obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0xFF, 120, 0, 0)
                              | ANIME_GLIST_RELOAD | ANIME_GLIST_COPY);
    task->Etype2 = 126;
    (*ene_util_set_model_scaled)(task, 0);

    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_GRAVITY;
    task->Epiece_alpha = 240;
    task->Evy = (float)(*ene_util_rand)(15) / 10.0 + 1.5;
    task->Egravity = 10;

    task->Epiece_turn_x = (*ene_util_rand)(40) & 0x3FF;
    task->Epiece_turn_y = (*ene_util_rand)(40) & 0x3FF;
    task->Epiece_turn_z = (*ene_util_rand)(40) & 0x3FF;
    obj->sx = ((float)(*ene_util_rand)(15) / 10.0 + 1.0) / 2.2;
    obj->sy = ((float)(*ene_util_rand)(15) / 10.0 + 1.0) / 2.2;
    obj->sz = ((float)(*ene_util_rand)(15) / 10.0 + 1.0) / 2.2;
    (*ene_move_at_angle)(task, task->Eheading, 1.0f);
    (*tsk_chg)(congo_piece_main);
}

void congo_piece_main(Task *task, ObjSolid *obj)
{
    Task *puff;
    float size;

    obj->rx = (task->Epiece_turn_x + obj->rx) & 0x3FF;
    obj->ry = (task->Epiece_turn_y + obj->ry) & 0x3FF;
    obj->rz = (task->Epiece_turn_z + obj->rz) & 0x3FF;
    (*ene_util_scale_add)(task, -0.012f);
    (*ene_util_env_color_dl)(task, task->Epiece_alpha, 120, 0, 0);

    if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz)) {
        puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (puff != NULL) {
            size = (*ene_util_rand)(10);
            (*ene_util_scale_by)(puff, size / 10.0 + 0.1);
        }

        (*tsk_kill_self_and_children)();
    }
}

void sara_init(Task *task, ObjSolid *obj)
{
    Task *base = task;
    Task *torso;
    Task *part;

    (*flag_clear)(SAVE_FLAG_SARA_DEMO_DONE);
    (*flag_clear)(SAVE_FLAG_SARA_LID_SHAKE);
    (*flag_clear)(SAVE_FLAG_SARA_LID_BROKEN);
    (*flag_clear)(SAVE_FLAG_SARA_UNUSED);
    (*flag_clear)(SAVE_FLAG_SARA_START);
    (*flag_clear)(SAVE_FLAG_SARA_DEAD_SPIN_DONE);
    (*flag_clear)(SAVE_FLAG_SARA_DEAD);

    if ((*flag_test)(SAVE_FLAG_SARA_CAM_DONE)) {
        PRINTF(("幽霊ボスは死んでいます。\n"));
        return;
    }

    PRINTF(("幽霊ボスをセットします。[%d]\n", task->Earg_program));
    task->Eboss_flags |= BOSS_SARA;
    task->Ehealth = 12;
    task->Ehit_timer = 180;

    base->Eflags_08 |= ENE_ATTR_NO_DROP;
    base->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Esara_alpha = 90;
    task->Ebuf07B[1] = 90;
    task->Esara_turn = 250;

    base->hit_kind = HIT_KIND_BODY;
    task->Ehit_exec = sara_dmg;
    g_ene_mgr.limits[1] = 50;
    g_ene_mgr.limits[0] = 50;
    (*ene_util_set_hit_cylinder)(base, 0, 0, 0);
    obj->init_glist = (Gfx *)((unsigned int)(*ene_move_fade_dl)(base, task->Esara_alpha, 0, 0, 0)
                              | ANIME_GLIST_COPY);
    (*ene_util_set_anim)(base, 0, 1.0f / 6, 1);
    (*ene_ctrl_set)(task, task->Earg_program);

    torso =
        (*ene_move_bullet_create)(base, sara_body_init, ENE_CATEGORY_MAIN, 0.0f, -15.0f, 0.0f, 0);
    if (torso != NULL) {
        torso->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        torso->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        torso->Esara_boss = task;
    }

    part = (*ene_move_bullet_create)(base, sara_lid_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f, 0.0f, 0);
    if (part != NULL) {
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Ebuf00P = task;
    }

    (*tsk_chg_after_for)(base, sara_after);
    (*tsk_chg)(sara_wait);
}

void sara_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_SARA_LID_BROKEN)) {
        (*flag_set)(SAVE_FLAG_SARA_APPEARED);
        (*tsk_chg)(sara_appear_init);
    }
}

void sara_appear_init(Task *task, ObjSolid *obj)
{
    task->Eflags_04 |= ENE_FLAG_VISIBLE;
    (*ene_util_set_anim)(task, 0, 1.0f / 9, 1);
    obj->sx = obj->sz = 0.0f;
    obj->sy = 5.0f;
    task->Eboss_flags |= SARA_AFTERIMAGE;
    (*tsk_chg)(sara_appear);
}

void sara_appear(Task *task, ObjSolid *obj)
{
    obj->sx += 0.001;
    obj->sy -= 0.1;
    obj->sz += 0.001;
    obj->ty += 1.0;

    if (obj->sx >= 0.1) {
        obj->sx = obj->sz = 0.1f;
        task->Eboss_flags |= SARA_HOVER;
    }

    if (obj->sy <= 0.1) {
        obj->sy = 0.1f;
    }

    obj->ry = (task->Esara_turn + obj->ry) & 0x3FF;
    task->Esara_turn -= 2;

    if (task->Esara_turn < 4) {
        (*tsk_chg)(sara_appear_turn);
    }
}

void sara_appear_turn(Task *task, ObjSolid *obj)
{
    obj->sx += 0.001;
    obj->sz += 0.001;

    if (obj->sx >= 0.1) {
        obj->sx = obj->sz = 0.1f;
    }

    obj->ry = (obj->ry + 2) & 0x3FF;
    if (obj->ry == 0x200) {
        obj->ry = 0x200;
        (*tsk_chg)(sara_start_wait);
    }
}

void sara_start_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_SARA_START)) {
        (*tsk_chg)(sara_rest_init);
    }
}

void sara_rest_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 0, 1.0f / 6, 1);
    task->Etimer = 30;
    (*tsk_chg)(sara_rest);
}

void sara_rest(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_aim);
}

void sara_aim(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);

    if ((*ene_util_turn_to_pl)(task, 8) == 0) {
#ifdef EUROPE
        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz, 5.0f);
#else
        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz, 3.0f);
#endif
        BOSS_RUSH_VY = task->Evy;
        BOSS_TARGET_X = g_pl_1_sld->tx;
        BOSS_TARGET_Y = g_pl_1_sld->ty;
        BOSS_TARGET_Z = g_pl_1_sld->tz;
        (*tsk_chg)(sara_rush);
    }
}

void sara_rush(Task *task, ObjSolid *obj)
{
    task->Evy = BOSS_RUSH_VY;

#ifdef EUROPE
    if ((*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz, 5.0f) == 0) {
#else
    if ((*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty, g_pl_1_sld->tz, 3.0f) == 0) {
#endif
        task->Etimer = 10;
        (*tsk_chg)(sara_rush_end);
    }
}

void sara_rush_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_return);
}

void sara_return(Task *task, ObjSolid *obj)
{
    (*ene_util_turn_to_pl)(task, 8);

#ifdef EUROPE
    if (!(*ene_move_to_point)(task, 0.0f, -120.0f, 0.0f, 2.5f)) {
#else
    if (!(*ene_move_to_point)(task, 0.0f, -120.0f, 0.0f, 1.5f)) {
#endif
        task->Etimer = 10;
        (*tsk_chg)(sara_return_end);
    }
}

void sara_return_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_select_atk);
}

void sara_select_atk(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_util_turn_to_pl)(task, 8);

    if (task->Ehealth >= 9) {
        (*tsk_chg)(sara_plate_1_init);
    } else if (task->Ehealth >= 5) {
        (*tsk_chg)(sara_plate_2_init);
    } else if (task->Ehealth >= 2) {
        (*tsk_chg)(sara_plate_3_init);
    }
}

void sara_plate_1_init(Task *task, ObjSolid *obj)
{
    BOSS_THROW_COUNT = 0;
    (*ene_util_set_hit_cylinder)(task, 400, 400, 200);
    (*tsk_chg)(sara_plate_1_turn);
}

void sara_plate_1_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*ene_util_set_anim)(task, 1, 1.0f / 6, 0);
        (*tsk_chg)(sara_plate_1_throw);
    }
}

void sara_plate_1_throw(Task *task, ObjSolid *obj)
{
    Task *plate;

    if (obj->ani_fg & ANI_FG_END) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 330.0f);

        if (BOSS_THROW_COUNT == 3) {
            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, -30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eplate_boss = task;
                plate->Eboss_flags |= PLATE_RED;
            }

            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, 30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eplate_boss = task;
                plate->Eboss_flags |= PLATE_RED | PLATE_HAND_2;
            }
        } else {
            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, -30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eboss_flags |= PLATE_BLUE;
            }

            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, 30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eboss_flags |= PLATE_BLUE | PLATE_HAND_2;
            }
        }

        (*ene_util_set_anim)(task, 2, 0.25f, 0);
        (*tsk_chg)(sara_plate_1_next);
    }
}

void sara_plate_1_next(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        if (++BOSS_THROW_COUNT < 4) {
            (*tsk_chg)(sara_plate_1_turn);
        } else {
            task->Etimer = 10;
            (*tsk_chg)(sara_plate_1_end);
        }
    }
}

void sara_plate_1_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_atk_end_init);
}

void sara_plate_2_init(Task *task, ObjSolid *obj)
{
    BOSS_THROW_COUNT = 0;
    (*ene_util_set_hit_cylinder)(task, 400, 400, 200);
    (*tsk_chg)(sara_plate_2_turn);
}

void sara_plate_2_turn(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_turn_to_pl)(task, 8)) {
        (*tsk_chg)(sara_plate_2_ready);
    }
}

void sara_plate_2_ready(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 1.0f, 0);
    (*tsk_chg)(sara_plate_2_throw);
}

void sara_plate_2_throw(Task *task, ObjSolid *obj)
{
    Task *plate;

    (*ene_util_turn_to_pl)(task, 16);

    if (obj->ani_fg & ANI_FG_END) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 330.0f);

        if (BOSS_THROW_COUNT == 19) {
            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, -30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eplate_boss = task;
                plate->Eboss_flags |= PLATE_RED;
            }

            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, 30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eplate_boss = task;
                plate->Eboss_flags |= PLATE_RED | PLATE_HAND_2;
            }
        } else {
            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, 30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eboss_flags |= PLATE_GREEN;
            }

            plate = (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ENEMY, -30.0f,
                                              60.0f, 50.0f, 0);
            if (plate != NULL) {
                plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                plate->Eboss_flags |= PLATE_GREEN | PLATE_HAND_2;
            }
        }

        (*ene_util_set_anim)(task, 2, 5.0f / 6, 0);
        (*tsk_chg)(sara_plate_2_next);
    }
}

void sara_plate_2_next(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        if (++BOSS_THROW_COUNT < 20) {
            (*tsk_chg)(sara_plate_2_ready);
        } else {
            task->Etimer = 2;
            (*tsk_chg)(sara_plate_2_end);
        }
    }
}

void sara_plate_2_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_atk_end_init);
}

void sara_plate_3_init(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, 1, 1.0f / 3, 1);
    (*ene_util_set_hit_cylinder)(task, 400, 400, 200);
    BOSS_SPIN = 0;
    (*tsk_chg)(sara_plate_3_spin_up);
}

void sara_plate_3_spin_up(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry - BOSS_SPIN) & 0x3FF;
    BOSS_SPIN++;

    if (!(g_sys->game_loops_count & 7)) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 330.0f);
    }

    if (BOSS_SPIN >= 64) {
        BOSS_SPIN = 64;
        task->Etimer = 340;
        (*tsk_chg)(sara_plate_3_throw);
    }
}

void sara_plate_3_throw(Task *task, ObjSolid *obj)
{
    Task *base = task;
    unsigned short angle;
    Task *plate;

    obj->ry = (obj->ry - BOSS_SPIN) & 0x3FF;

    if (!(g_sys->game_loops_count & 7)) {
        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 330.0f);
    }
    if (--base->Etimer >= 311) {
        return;
    }

    if (!(base->Etimer & 7)) {
        angle = task->Esara_plate_idx * 85;

        if (++task->Esara_plate_idx >= 13) {
            task->Esara_plate_idx -= 12;
        }

        (*sd_location_play_solid_yaw_range)(0x261, g_cam_main_cam, obj, 330.0f);
        plate = (*ene_move_bullet_create)(base, sara_plate_init, ENE_CATEGORY_ENEMY, 0.0f, 30.0f,
                                          0.0f, angle);
        if (plate != NULL) {
            plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
            plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            plate->Eboss_flags |= PLATE_YELLOW;
        }
    }

    if (base->Etimer > 0) {
        return;
    }

    plate = (*ene_move_bullet_create)(base, sara_plate_init, ENE_CATEGORY_ENEMY, -30.0f, 60.0f,
                                      50.0f, 0);
    if (plate != NULL) {
        plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        plate->Eplate_boss = base;
        plate->Eboss_flags |= PLATE_RED;
    }

    plate = (*ene_move_bullet_create)(base, sara_plate_init, ENE_CATEGORY_ENEMY, 30.0f, 60.0f,
                                      50.0f, 0);
    if (plate != NULL) {
        plate->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        plate->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        plate->Eplate_boss = base;
        plate->Eboss_flags |= PLATE_RED | PLATE_HAND_2;
    }

    (*tsk_chg)(sara_plate_3_spin_down);
}

void sara_plate_3_spin_down(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry - BOSS_SPIN) & 0x3FF;

    if (--BOSS_SPIN == 0) {
        (*ene_util_set_anim)(task, 0, 1.0f / 6, 1);
#ifdef EUROPE
        task->Etimer = 60;
        (*tsk_chg)(sara_plate_3_turn);
#else
        (*tsk_chg)(sara_plate_3_turn);
        task->Etimer = 120;
#endif
    }
}

void sara_plate_3_turn(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry - 1) & 0x3FF;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 10;
    (*tsk_chg)(sara_plate_3_end);
}

void sara_plate_3_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_atk_end_init);
}

void sara_atk_end_init(Task *task, ObjSolid *obj)
{
    task->Etimer = 60;
    (*tsk_chg)(sara_atk_end);
}

void sara_atk_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*tsk_chg)(sara_rest_init);
}

void sara_dmg(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(sara_dmg_init);
}

void sara_dmg_init(Task *task, ObjSolid *obj)
{
    PRINTF(("Damage..Life[%d]\n", task->Ehealth));

    if (task->Ehealth == 1) {
        (*tsk_chg)(sara_dead_init);
    } else {
        (*ene_util_set_anim)(task, 3, 1.0f / 3, 0);
        PRINTF(("画面フラッシュ開始\n"));
        (*ene_util_2_fade_create)(task, 0x80, 0x80, 0xFF);
        (*tsk_chg)(sara_dmg_flash_out);
    }
}

void sara_dmg_flash_out(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 80)) {
        (*tsk_chg)(sara_dmg_flash_in);
    }
}

void sara_dmg_flash_in(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 80)) {
        (*tsk_chg)(sara_dmg_anim);
    }
}

void sara_dmg_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*ene_util_set_anim)(task, 3, 1.0f / 3, 0);
        (*tsk_chg)(sara_dmg_end);
    }
}

void sara_dmg_end(Task *task, ObjSolid *obj)
{
    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*tsk_chg)(sara_rest_init);
}

void sara_dead_init(Task *task, ObjSolid *obj)
{
    PRINTF(("幽霊ボスは死亡しました。\n"));
    (*flag_set)(SAVE_FLAG_SARA_DEAD);
    task->Eboss_flags |= SARA_DEAD;
    BOSS_SPIN = 0;
    (*tsk_chg)(sara_dead_spin_up);
}

void sara_dead_spin_up(Task *task, ObjSolid *obj)
{
    obj->ry = (BOSS_SPIN + obj->ry) & 0x3FF;

    if (++BOSS_SPIN >= 64) {
        BOSS_SPIN = 64;
        task->Eboss_flags |= SARA_SWAY;
        PRINTF(("幽霊ボスdead0\n"));
        (*tsk_chg)(sara_dead_move);
    }
}

void sara_dead_move(Task *task, ObjSolid *obj)
{
    Task *piece;
    float size;
    ObjSolid *piece_model;

    PRINTF(("幽霊ボスdead0a\n"));
    task->Eflags_0c &= ~ENE_STATE_HIT;

    if (!(g_sys->game_loops_count & 1)) {
        piece = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
        if (piece != NULL) {
            size = (*ene_util_rand)(10);
            (*ene_util_scale_by)(piece, size / 5.0 + 2.0);
        }
    }

    if (!(g_sys->game_loops_count % ((*ene_util_rand)(10) + 10))) {
        if ((*ene_util_rand)(100) > 50) {
            piece = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                piece->Eflags_08 |= ENE_ATTR_SOUND_106;
                PRINTF(("ぼこーん\n"));
                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                piece_model = (ObjSolid *)piece->obj_head;
                piece_model->sx = piece_model->sy = piece_model->sz = 0.2f;
            }
        } else {
            piece = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (piece != NULL) {
                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                piece->Eflags_08 |= ENE_ATTR_SOUND_10B;
                piece_model = (ObjSolid *)piece->obj_head;
                piece_model->sx = 0.4f;
                piece_model->sy = 0.4f;
                piece_model->sz = 0.4f;
            }
        }
    }

    obj->ry = (BOSS_SPIN + obj->ry) & 0x3FF;

    if ((*enemy_control)(task) == 100) {
        (*tsk_chg)(sara_dead_spin_down);
    }
}

void sara_dead_spin_down(Task *task, ObjSolid *obj)
{
    obj->ry = (BOSS_SPIN + obj->ry) & 0x3FF;

    if (--BOSS_SPIN > 0) {
        BOSS_SPIN = 0;
        obj->rx = 0;
        obj->rz = 0;
        task->Eboss_flags &= ~(SARA_SWAY | SARA_AFTERIMAGE);
        task->Etimer = 90;
        (*flag_set)(SAVE_FLAG_SARA_DEAD_SPIN_DONE);
        task->Evx = task->Evy = task->Evz = 0.0f;
        PRINTF(("幽霊ボスdead0b\n"));
        (*tsk_chg)(sara_dead_explosion);
    }
}

void sara_dead_explosion(Task *task, ObjSolid *obj)
{
    Task *blast;
    ObjSolid *blast_head;

    PRINTF(("幽霊ボスdead0c\n"));

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 10) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            blast = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (blast != NULL) {
                blast->Eflags_08 |= ENE_ATTR_SOUND_106;
                blast_head = (ObjSolid *)blast->obj_head;
                blast_head->sx = blast_head->sy = blast_head->sz = 1.5f;
                PRINTF(("ぼかーん[%f][%f][%f]\n", blast_head->tx, blast_head->ty, blast_head->tz));
            }
        } else {
            blast =
                (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
            if (blast != NULL) {
                blast->Eflags_08 |= ENE_ATTR_SOUND_10B;
                blast_head = (ObjSolid *)blast->obj_head;
                blast_head->sx = blast_head->sy = blast_head->sz = 1.5f;
                PRINTF(("ぼこーん\n"));
                PRINTF(("ぼこーん[%f][%f][%f]\n", blast_head->tx, blast_head->ty, blast_head->tz));
            }
        }
    }

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 7) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            if ((*ene_util_rand)(100) > 50) {
                blast =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                    PRINTF(("ばかーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_106;

                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 0.0f;
                    blast_head->tz = 0.0f;
                    blast_head->ty = -130.0f;
                }
            } else {
                blast = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
                    PRINTF(("びきーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_10B;

                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 0.0f;
                    blast_head->tz = 0.0f;
                    blast_head->ty = -130.0f;
                }
            }
        } else {
            if ((*ene_util_rand)(100) > 50) {
                blast =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
                    PRINTF(("いやーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_106;

                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->ty = -100.0f;
                    blast_head->tx = 0.0f;
                    blast_head->tz = 50.0f;
                }
            } else {
                blast = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
                    PRINTF(("だめーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_10B;

                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->ty = -100.0f;
                    blast_head->tx = 0.0f;
                    blast_head->tz = 50.0f;
                }
            }
        }
    }

    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(sara_dead_wait_init);
}

void boss_nop_2(void) {}

void sara_dead_wait_init(Task *task, ObjSolid *obj)
{
    PRINTF(("幽霊ボスdead0d\n"));
    task->Etimer = 30;
    (*tsk_chg)(sara_dead_wait);
}

void sara_dead_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("幽霊ボスdead1\n"));
    (*SdSet)(0x10A);
    task->Etimer = 30;
    (*tsk_chg)(sara_dead_flash_init);
}

void sara_dead_flash_init(Task *task, ObjSolid *obj)
{
    PRINTF(("幽霊ボスdead1a\n"));
    g_sys_real.pause_disabled = 1;
    (*ene_util_2_fade_create)(task, 255, 255, 255);
    (*tsk_chg)(sara_dead_flash_out);
}

void sara_dead_flash_out(Task *task, ObjSolid *obj)
{
    PRINTF(("sara_boss_timer[%d]\n", task->Etimer));

    if (task->Etimer-- == 0) {
        (*SdSet)(0x181);
    }

    if (!(*ene_util_2_fade_out_by)(task, 4)) {
        PRINTF(("幽霊ボスdead1b\n"));
        (*SdSet)(SD_FADE_OUT);
        (*flag_set)(SAVE_FLAG_SARA_ROOM_LIT);
        task->Eflags_04 &= ~ENE_FLAG_VISIBLE;
        (*tsk_chg)(sara_dead_flash_in);
    }
}

void sara_dead_flash_in(Task *task, ObjSolid *obj)
{
    PRINTF(("sara_boss_timer2[%d]\n", task->Etimer));

    if (!(*ene_util_2_fade_in_by)(task, 20)) {
        PRINTF(("幽霊ボスdead1c\n"));
        g_sys_real.pause_disabled = 0;
        (*tsk_chg)(sara_dead_end);
    }
}

void sara_dead_end(Task *task, ObjSolid *obj)
{
    PRINTF(("Cat!\n"));
    (*tsk_kill_self_and_children)();
}

void boss_nop_3(void) {}

void boss_nop_4(void) {}

void boss_nop_5(void) {}

void sara_shrink(Task *task, ObjSolid *obj)
{
    obj->sx -= 0.05;
    obj->sy -= 0.05;
    obj->sz -= 0.05;

    if (obj->sx > 0.0f) {
        return;
    }

    obj->sx = obj->sy = obj->sz = 0.0f;
    task->Evx = task->Evy = task->Evz = 0.0f;
    task->Eflags_04 &= ~(ENE_FLAG_ANIMATE | ENE_FLAG_MOVE);
    task->Eboss_flags &= ~(SARA_AFTERIMAGE | SARA_HOVER);
    (*tsk_chg)(well_lid_init);
}

void boss_nop_6(Task *task, ObjSolid *obj) {}

void well_lid_init(Task *task, ObjSolid *obj)
{
    PRINTF(("井戸のフタをセットします。\n"));
    task->Etype2 = 725;
    task->Eflags_04 |= ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                     | ENE_FLAG_STAGE_COLLIDE | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT
                     | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY | ENE_FLAG_STAGE_PUSH;
    task->Evx = task->Evy = task->Evz = 0.0f;

    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Egravity = 40;
    task->hit_kind = HIT_KIND_TALK;
    task->Eflags_0c = ENE_STATE_CAN_TALK;
    (*tsk_chg)(well_lid_fall);
}

void well_lid_fall(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        obj->ry = 0;
        (*ene_move_bounce)(task, 10.0f);
        task->Etimer = 30;
        (*tsk_chg)(well_lid_flip);
    }
}

void well_lid_flip(Task *task, ObjSolid *obj)
{
    obj->rx += 0x40;

    if (task->Etimer--) {
        return;
    }

    obj->rx = 0;
    (*tsk_chg)(well_lid_land);
}

void well_lid_land(Task *task, ObjSolid *obj)
{
    if (!(task->Eflags_0c & ENE_STATE_IN_AIR)) {
        (*tsk_chg)(well_lid_anim);
    }
}

void well_lid_anim(Task *task, ObjSolid *obj)
{
    if (obj->ani_fg & ANI_FG_END) {
        (*tsk_chg)(well_lid_ready);
    }
}

void well_lid_ready(Task *task, ObjSolid *obj)
{
    (*ene_util_set_pl)(task);
    (*ene_util_set_atk_sphere)(task, 100, 0, 0);
    (*tsk_chg)(well_lid_wait);
}

void well_lid_wait(Task *task, ObjSolid *obj)
{
#ifndef JAPAN_0
    PRINTF(("板待機中...\n"));
#endif

    (*ene_talk_check_locked)(task);

    if (task->Eflags_0c & ENE_STATE_TALK_ENDED) {
        (*flag_set)(SAVE_FLAG_LORD_DEMO_DONE);
        (*stage_setup_set_pos)(0x28, -110, -70, 39, 0x100);
    }
}

void sara_lid_init(Task *task, ObjSolid *obj)
{
    PRINTF(("固定胴体をセットします。\n"));
    task->Etype2 = 203;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;

    (*ene_util_set_model)(task, 6);
    (*ene_util_set_col_size)(task, 50, 50, 10, 0);
    obj->sx = obj->sy = obj->sz = 1.0f;
    task->hit_kind = HIT_KIND_NONE;

    obj->tx = 0.0f;
    obj->tz = 0.0f;
    obj->ty = -186.0f;

    task->Etimer = 50;
    (*tsk_chg)(sara_lid_wait);
}

void sara_lid_wait(Task *task, ObjSolid *obj)
{
#ifdef JAPAN_0
    if ((g_sys->controller[1].btn_held_down & A_BUTTON)
        && !(g_sys->controller[1].btn_held_down & B_BUTTON)) {
#else
    if ((g_sys->controller[2].btn_held_down & A_BUTTON)
        && (g_sys->controller[2].btn_held_down & Z_TRIG)) {
#endif

        obj->ry = (obj->ry + 0x40) & 0x3FF;
    }

#ifdef JAPAN_0
    if (!(g_sys->controller[1].btn_held_down & A_BUTTON)
        && (g_sys->controller[1].btn_held_down & B_BUTTON)) {
#else
    if ((g_sys->controller[2].btn_held_down & B_BUTTON)
        && (g_sys->controller[2].btn_held_down & Z_TRIG)) {
#endif

        obj->ry = (obj->ry - 0x40) & 0x3FF;
    }

    if ((*flag_test)(SAVE_FLAG_SARA_LID_SHAKE)) {
        (*tsk_chg)(sara_lid_shake);
    }
}

void sara_lid_shake(Task *task, ObjSolid *obj)
{
    int phase = g_ene_mgr.frame % 4;

    if (phase < 2) {
        obj->ty += 1.0f;
        obj->rx += 5;
        obj->rz += 5;
    } else if (phase < 4) {
        obj->ty -= 1.0f;
        obj->rx -= 5;
        obj->rz -= 5;
    }

    obj->ry += 1;

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 15;
    (*tsk_chg)(sara_lid_break);
}

void sara_lid_break(Task *task, ObjSolid *obj)
{
    ObjSolid *model = obj;
    Task *puff;
    float size;
    Task *header = task;

    if (task->Etimer--) {
        return;
    }

    model->tx = model->tz = model->rz = 0;
    (*flag_set)(SAVE_FLAG_SARA_LID_BROKEN);
    task->Eflags_04 |= ENE_FLAG_GRAVITY;
    (*SdSet)(0x17A);

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, -20.0f, -195.0f, 20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, 0.0f, -195.0f, 20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, 20.0f, -195.0f, 20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, -20.0f, -195.0f, 0.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, 20.0f, -195.0f, 0.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, -20.0f, -195.0f, -20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, 0.0f, -195.0f, -20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    puff = (*ene_util_create_child)(header, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        OBJ_SET_POS(model, 20.0f, -195.0f, -20.0f);
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 10.0 + 3.0);
    }

    task->Evy = 10.0f;
    (*tsk_chg)(sara_lid_shrink);
}

void sara_lid_shrink(Task *task, ObjSolid *obj)
{
    Task *debris;
    float size;

    debris = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (debris != NULL) {
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(debris, size / 5.0 + 3.0);
    }

    obj->sx -= 0.04;
    obj->sy -= 0.04;
    obj->sz -= 0.04;

    if (obj->sx >= 0.0f) {
        return;
    }

    obj->sx = 0.0f;
    (*tsk_kill_self_and_children)();
}

void sara_body_init(Task *task, ObjSolid *obj)
{
    task->Esara_alpha = 90;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Esara_alpha, 120, 120, 120)
                | ANIME_GLIST_COPY);
    task->Etype2 = 203;
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    (*ene_util_set_anim)(task, 4, 1.0f, 1);
    task->hit_kind = HIT_KIND_NONE;

    obj->sx = 0.12f;
    obj->sy = 0.12f;
    obj->sz = 0.12f;
    (*tsk_chg)(sara_body_wait);
}

void sara_body_wait(Task *task, ObjSolid *obj)
{
    Task *boss = task->Esara_boss;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    (*ene_util_env_color_dl)(task, task->Esara_alpha, 120, 120, 120);
    obj->tx = boss_model->tx;
    obj->ty = boss_model->ty - 16.0f;
    obj->tz = boss_model->tz;

    if ((*flag_test)(SAVE_FLAG_SARA_APPEARED)) {
        task->Eflags_04 |= ENE_FLAG_VISIBLE;
        (*tsk_chg)(sara_body_main);
    }
}

void sara_body_main(Task *task, ObjSolid *obj)
{
    Task *boss = task->Esara_boss;
    ObjSolid *boss_model = (ObjSolid *)boss->obj_head;

    (*ene_util_env_color_dl)(task, task->Esara_alpha, 120, 120, 120);
    obj->tx = boss_model->tx;
    obj->ty = boss_model->ty - 16.0f;
    obj->tz = boss_model->tz;

    if (boss->Eboss_flags & SARA_DEAD) {
        (*tsk_kill_self_and_children)();
    }
}

void sara_afterimage_init(Task *task, ObjSolid *obj)
{
    task->Eafterimage_alpha = 90;
    obj->init_glist =
        (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eafterimage_alpha, 200, 200, 200)
                | ANIME_GLIST_COPY);
    task->Etype2 = 203;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_FALL_OUT;
    (*ene_util_set_anim)(task, 4, 1.0f, 0);
    task->hit_kind = HIT_KIND_NONE;
    (*ene_move_to_point)(task, 0.0f, -250.0f, 0.0f, 0.75f);
    task->Etimer = 60;
    (*tsk_chg)(sara_afterimage_main);
}

void sara_afterimage_main(Task *task, ObjSolid *obj)
{
    (*sara_afterimage_move)(task, -250.0f);

    if (task->Eafterimage_alpha < 5) {
        task->Eafterimage_alpha = 5;
    }

    task->Eafterimage_alpha -= 2;
    (*ene_util_env_color_dl)(task, task->Eafterimage_alpha, 200, 200, 200);

    if (task->Etimer-- == 0 || obj->ty < -250.0) {
        (*tsk_kill_self_and_children)();
    }
}

void sara_plate_init(Task *task, ObjSolid *obj)
{
    if (task->Eboss_flags & PLATE_RED) {
        PRINTF(("ボス残り体力[%d]...Sara_sara0\n", task->Eplate_boss->Ehealth));
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0x80, 0, 0)
                                  | ANIME_GLIST_COPY);
        (*ene_util_set_hit_cylinder)(task, 160, 160, -80);
        (*ene_util_set_atk_sphere)(task, 400, 0, 0);

        task->Ehit_exec = sara_plate_dmg;
        task->Ehealth = 20;
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND
                        | ENE_FLAG_HITTABLE;
        task->Eflags_08 |= ENE_ATTR_NO_DROP;
        (*ene_util_set_pl)(task);

        if (task->Eboss_flags & PLATE_HAND_2) {
            (*ene_util_nop)(task);
        }

        task->Etimer = 200;
        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz, 1.0f);
    } else if (task->Eboss_flags & PLATE_BLUE) {
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0, 0, 0x80)
                                  | ANIME_GLIST_COPY);
        (*ene_util_set_hit_cylinder)(task, 160, 160, -80);
        (*ene_util_set_atk_sphere)(task, 400, 0, 0);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND
                        | ENE_FLAG_HITTABLE;
        task->Eflags_08 |= ENE_ATTR_NO_DROP;
        (*ene_util_set_pl)(task);

        if (task->Eboss_flags & PLATE_HAND_2) {
            (*ene_util_nop)(task);
        }

#ifdef EUROPE
        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz, 3.0f);
#else
        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz, 2.0f);
#endif
    } else if (task->Eboss_flags & PLATE_GREEN) {
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0, 0x80, 0)
                                  | ANIME_GLIST_COPY);
        (*ene_util_set_hit_cylinder)(task, 160, 160, -80);
        (*ene_util_set_atk_sphere)(task, 400, 0, 0);
        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND
                        | ENE_FLAG_HITTABLE;
        task->Eflags_08 |= ENE_ATTR_NO_DROP;
        (*ene_util_set_pl)(task);

        if (task->Eboss_flags & PLATE_HAND_2) {
            (*ene_util_nop)(task);
        }

        (*ene_move_to_point)(task, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz, 4.0f);
    } else if (task->Eboss_flags & PLATE_YELLOW) {
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0x80, 0x80, 0)
                                  | ANIME_GLIST_COPY);
        (*ene_util_set_hit_cylinder)(task, 160, 160, -80);
        (*ene_util_set_atk_sphere)(task, 400, 0, 0);

        task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                        | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_BREAK_GROUND
                        | ENE_FLAG_HITTABLE | ENE_FLAG_GRAVITY;
        task->Eflags_08 |= ENE_ATTR_NO_DROP;
#ifdef EUROPE
        task->Egravity = 20;
        task->Evy = 6.0f;
#else
        task->Egravity = 10;
        task->Evy = 3.0f;
#endif
        (*ene_move_at_angle)(task, task->Eheading, (float)(*ene_util_rand)(12) / 10.0 + 0.8);
    } else if (task->Eboss_flags & PLATE_DMG) {
        PRINTF(("弱点お皿ダメージタスク。\n"));
        obj->init_glist = (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, 0x80, 0x80, 0, 0)
                                  | ANIME_GLIST_COPY);
        task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                        | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
        (*ene_util_set_atk_sphere)(task, 40, 0, 0);
    }

    task->Etype2 = 203;
    (*ene_util_set_model)(task, 7);
    (*ene_util_face_cam)(task);
    (*ene_util_shadow_create)(task, 20, 0);

    task->hit_kind = HIT_KIND_SHOT;
    task->Eatk_power = 1;
    obj->sx = obj->sy = obj->sz = 0.1f;
    task->Etimer = 300;
    (*tsk_chg)(sara_plate_main);
}

void sara_plate_main(Task *task, ObjSolid *obj)
{
    Task *puff;
    Task *burst;
    float size;
    Task *face;
    ObjSolid *face_model;

    if (task->Eboss_flags & PLATE_RED) {
        (*ene_util_env_color_dl)(task, 0x80, 0x80, 0, 0);
        (*ene_move_chase_pl)(task, 2.0f);

        if (task->Etimer-- == 0 || (*vram_is_inside)(obj->tx, obj->ty, obj->tz) != 0
            || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
            puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (puff != NULL) {
                size = (*ene_util_rand)(10);
                (*ene_util_scale_by)(puff, size / 10.0 + 1.0);
            }

            (*sd_location_play_solid_yaw_range)(0x21A, g_cam_main_cam, obj, 800.0f);
            (*tsk_kill_self_and_children)();
            return;
        }

        if (task->Eflags_0c & ENE_STATE_GOT_HIT) {
            (*sd_location_play_solid_yaw_range)(0x24F, g_cam_main_cam, obj, 800.0f);
            puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (puff != NULL) {
                size = (*ene_util_rand)(10);
                (*ene_util_scale_by)(puff, size / 10.0 + 1.0);
            }
        }
    }

    if (task->Eboss_flags & PLATE_BLUE) {
        (*ene_util_env_color_dl)(task, 0x80, 0, 0, 0x80);

        if (task->Etimer-- == 0 || (task->Eflags_0c & ENE_STATE_TOUCHED)
            || (*vram_is_inside)(obj->tx, obj->ty, obj->tz) != 0) {
            puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (puff != NULL) {
                (*sd_location_play_solid_yaw_range)(0x21A, g_cam_main_cam, obj, 800.0f);
                size = (*ene_util_rand)(10);
                (*ene_util_scale_by)(puff, size / 10.0 + 1.0);
            }

            (*tsk_kill_self_and_children)();
            return;
        }
    }

    if (task->Eboss_flags & PLATE_GREEN) {
        (*ene_util_env_color_dl)(task, 0x80, 0, 0x80, 0);

        if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz) != 0
            || (task->Eflags_0c & ENE_STATE_TOUCHED)) {
            puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
            if (puff != NULL) {
                (*sd_location_play_solid_yaw_range)(0x21A, g_cam_main_cam, obj, 800.0f);
                size = (*ene_util_rand)(10);
                (*ene_util_scale_by)(puff, size / 10.0 + 1.0);
            }

            (*tsk_kill_self_and_children)();
            return;
        }
    }

    if (task->Eboss_flags & PLATE_YELLOW) {
        (*ene_util_env_color_dl)(task, 0x80, 0x80, 0x80, 0);

        if ((*vram_is_inside)(obj->tx, obj->ty, obj->tz) != 0) {
            if (g_ene_mgr.plate_hit_sd_alt++ & 1) {
                (*sd_location_play_solid_yaw_range)(0x106, g_cam_main_cam, obj, 800.0f);
            } else {
                (*sd_location_play_solid_yaw_range)(0x10B, g_cam_main_cam, obj, 800.0f);
            }

            burst = (*ene_move_bullet_create)(task, sara_plate_blast_init, ENE_CATEGORY_BULLET,
                                              0.0f, 0.0f, 0.0f, 0);
            if (burst != NULL) {
                burst->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                burst->Eboss_flags |= PLATE_BLAST_WIDE;
            }

            burst = (*ene_move_bullet_create)(task, sara_plate_blast_init, ENE_CATEGORY_BULLET,
                                              0.0f, 0.0f, 0.0f, 0);
            if (burst != NULL) {
                burst->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            }

            (*tsk_kill_self_and_children)();
            return;
        }
    }

    if (task->Eboss_flags & PLATE_DMG) {
        face = task->Eplate_boss;
        face_model = (ObjSolid *)face->obj_head;
        (*ene_util_env_color_dl)(task, 0x80, 0x80, 0, 0);

        if (!(task->Eboss_flags & PLATE_AIMED)) {
            BOSS_TARGET_X = (*ene_util_rand)(10) + (face_model->tx - 5.0f);
            BOSS_TARGET_Y = (*ene_util_rand)(10) + (face_model->ty + 10.0f) + 30.0f;
            BOSS_TARGET_Z = (*ene_util_rand)(10) + (face_model->tz - 5.0f);
            task->Eboss_flags |= PLATE_AIMED;
        }

        if ((*ene_move_to_point)(task, BOSS_TARGET_X, BOSS_TARGET_Y, BOSS_TARGET_Z, 5.0f) == 0) {
            burst = (*ene_move_bullet_create)(task, sara_plate_blast_init, ENE_CATEGORY_EFFECT,
                                              0.0f, 0.0f, 0.0f, 0);
            if (burst != NULL) {
                burst->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                burst->Eboss_flags |= PLATE_BLAST_DMG;
            }

            burst = (*ene_move_bullet_create)(task, sara_plate_blast_init, ENE_CATEGORY_EFFECT,
                                              0.0f, 0.0f, 0.0f, 0);
            if (burst != NULL) {
                burst->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                burst->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                burst->Eboss_flags |= PLATE_BLAST_DMG_2;
            }

            if (face->Ehealth == 8 || face->Ehealth == 4) {
                (*flag_set)(SAVE_FLAG_SARA_PLATE_BLOWN);
            }

            (*tsk_kill_self_and_children)();
        }
    }
}

void boss_nop_7(void) {}

void sara_plate_blast_init(Task *task, ObjSolid *obj)
{
    if (task->Eboss_flags & PLATE_BLAST_WIDE) {
        task->Etimer = 60;
        task->Eplate_blast_alpha = 180;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Eplate_blast_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    } else if ((task->Eboss_flags & PLATE_BLAST_DMG) || (task->Eboss_flags & PLATE_BLAST_DMG_2)) {
        task->Etimer = 60;
        task->Eplate_blast_alpha = 180;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_move_dither_dl)(task, task->Eplate_blast_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    } else {
        task->Etimer = 60;
        task->Eplate_blast_alpha = 90;
        obj->init_glist =
            (Gfx *)((unsigned int)(*ene_util_env_color_dl)(task, task->Eplate_blast_alpha, 0, 0, 0)
                    | ANIME_GLIST_COPY);
    }

    task->Etype2 = 126;
    task->Eflags_04 = ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80 | ENE_FLAG_MOVE
                    | ENE_FLAG_FALL_OUT | ENE_FLAG_NO_DMG;
    (*ene_util_set_model)(task, 8);
    task->hit_kind = HIT_KIND_BODY;
    (*ene_util_set_atk_sphere)(task, 700, 35, 0);

    if (task->Eboss_flags & PLATE_BLAST_DMG_2) {
        obj->rx = 0x200;
    }

    (*tsk_chg)(sara_plate_blast_main);
}

void sara_plate_blast_main(Task *task, ObjSolid *obj)
{
    int alpha;

    if ((task->Eboss_flags & PLATE_BLAST_DMG) || (task->Eboss_flags & PLATE_BLAST_DMG_2)) {
        task->Eplate_blast_alpha -= 3;
    } else {
        task->Eplate_blast_alpha -= 3;
    }

    alpha = task->Eplate_blast_alpha;
    if (alpha < 5) {
        task->Eplate_blast_alpha = 5;
        alpha = task->Eplate_blast_alpha;
    }

    if (task->Eboss_flags & PLATE_BLAST_DMG) {
        (*ene_move_dither_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.004;
        obj->ry = (obj->ry - 0x20) & 0x3FF;
        obj->sy += 0.004;
        obj->sz += 0.004;
    } else if (task->Eboss_flags & PLATE_BLAST_DMG_2) {
        (*ene_move_dither_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.004;
        obj->ry = (obj->ry + 0x20) & 0x3FF;
        obj->sy += 0.004;
        obj->sz += 0.004;
    } else if (task->Eboss_flags & PLATE_BLAST_WIDE) {
        (*ene_move_dither_dl)(task, alpha / 2, 0, 0, 0);
        obj->sx += 0.006;
        obj->ry = (obj->ry + 0x20) & 0x3FF;
        obj->sy += 0.006;
        obj->sz += 0.006;
    } else {
        (*ene_util_env_color_dl)(task, alpha, 0, 0, 0);
        obj->sx += 0.01;
        obj->ry = (obj->ry - 0x20) & 0x3FF;
        obj->sy += 0.01;
        obj->sz += 0.01;
    }

    if (task->Eplate_blast_alpha == 5) {
        (*tsk_kill_self_and_children)();
    }
}

void sara_plate_dmg(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(sara_plate_break);
}

void sara_plate_break(Task *task, ObjSolid *obj)
{
    Task *strike;
    Task *face = task->Eplate_boss;
    Task *puff;
    float size;

    strike =
        (*ene_move_bullet_create)(task, sara_plate_init, ENE_CATEGORY_ATTACK, 0.0f, 0.0f, 0.0f, 0);
    if (strike != NULL) {
        strike->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        strike->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        strike->Eplate_boss = face;
        strike->Eboss_flags = PLATE_DMG;
    }

    puff = (*ene_util_create_child)(task, ene_common_smoke_init, ENE_CATEGORY_EFFECT);
    if (puff != NULL) {
        size = (*ene_util_rand)(10);
        (*ene_util_scale_by)(puff, size / 5.0 + 2.0);
    }

    (*tsk_kill_self_and_children)();
}

void boss_anim_test_set(Task *task, ObjSolid *obj)
{
    (*ene_util_set_anim)(task, BOSS_TEST_ANIM, 1.0f / 6, 1);
    (*tsk_chg)(boss_anim_test);
}

void boss_anim_test(Task *task, ObjSolid *obj)
{
    task->Evx = task->Evy = task->Evz = 0.0f;

    if (g_sys->controller[0].btn_pressed & A_BUTTON) {
        BOSS_TEST_ANIM += 1.0f;
        (*tsk_chg)(boss_anim_test_set);
    } else if (g_sys->controller[0].btn_pressed & B_BUTTON) {
        BOSS_TEST_ANIM -= 1.0f;
        (*tsk_chg)(boss_anim_test_set);
    }
}

void boss_nop_8(void) {}

void congo_wall_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王背後の壁をセットします。\n"));
}

void congo_wall_dead(Task *task, ObjSolid *obj)
{
    PRINTF(("お、既に大仏を殺りましたね。\n"));
}

void congo_wall_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
        PRINTF(("仁王背後の壁の行動を開始します。\n"));
        task->Etimer = 64;
        (*tsk_chg)(congo_wall_lean);
    }
}

void congo_wall_lean(Task *task, ObjSolid *obj)
{
    obj->rx++;

    if (task->Etimer--) {
        return;
    }

    task->Ewall_speed = 0.0f;
    (*tsk_chg)(congo_wall_fall);
}

void congo_wall_fall(Task *task, ObjSolid *obj)
{
    task->Ewall_speed += 0.5;
    obj->rx += (int)task->Ewall_speed;

    if (obj->rx > 0x100) {
        PRINTF(("仁王背後の壁の行動は終了しました。\n"));
        obj->rx = 0x100;
        (*tsk_chg)(boss_nop_9);
    }
}

void boss_nop_9(Task *task, ObjSolid *obj) {}

void congo_wall_set_down(Task *task, ObjSolid *obj)
{
    obj->rx = 0x100;
}

void boss_nop_10(void) {}

void congo_init(Task *task, ObjSolid *obj)
{
    Task *part;
    ObjSolid *part_model;

    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        PRINTF(("仁王大仏本体は死んでいる。[%d]\n", (*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)));
        task->Eflags_0c |= ENE_STATE_DEAD;
        return;
    }

    (*flag_clear)(SAVE_FLAG_CONGO_RAISE_HEAD);
    (*flag_clear)(SAVE_FLAG_CONGO_ATTACK);
    (*flag_clear)(SAVE_FLAG_CONGO_TURN);
    (*flag_clear)(SAVE_FLAG_CONGO_DOOR_CLOSE);
    (*flag_clear)(SAVE_FLAG_CONGO_VS_START);
    (*flag_clear)(SAVE_FLAG_CONGO_UNUSED);
    (*flag_clear)(SAVE_FLAG_CONGO_GONE);

    task->Eboss_flags |= BOSS_CONGO;
    task->Ehealth = 30;
    PRINTF(("仁王大仏零式をセットします。[%d]\n", task->Ehealth));
    task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                    | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;
    task->Eflags_08 |= ENE_ATTR_NO_DROP;

    (*ene_util_set_hit_cylinder)(task, 10, 80, 0);
    task->offset_z = 60;
    obj->sx = obj->sy = obj->sz = 0.8f;
    (*tsk_chg_after_for)(task, congo_after);

    part = (*ene_util_create_child)(task, congo_col_main, ENE_CATEGORY_COL);
    if (part != NULL) {
        part_model = (ObjSolid *)part->obj_head;
        part->Eflags_04 = ENE_FLAG_RIDEABLE;
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_base_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 0, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_head_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 1, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_right_eye_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 2, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_nose_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 3, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_right_ear_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 4, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    part = (*ene_util_create_child)(task, congo_left_ear_init, ENE_CATEGORY_MAIN);
    if (part != NULL) {
        (*ene_util_set_anim)(part, 5, 0.05f, 0);
        part_model = (ObjSolid *)part->obj_head;
        part_model->init_glist = (*ene_move_tint_dl)(part, 0, 0, 0, 0);
        part_model->sx = part_model->sy = part_model->sz = 0.8f;
        part_model->header.pri = 2;

        part->Eflags_04 = ENE_FLAG_VISIBLE;
        part->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        part->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        part->Econgo_parts_boss = task;
    }

    (*tsk_chg)(congo_raise_head_wait);
}

void congo_raise_head_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_RAISE_HEAD)) {
        PRINTF(("首あげ指令ごー\n"));
        (*flag_set_temp)(6);
        (*tsk_chg)(congo_raise_head);
    }
}

void congo_raise_head(Task *task, ObjSolid *obj)
{
    (*flag_clear_temp)(6);
    (*tsk_chg)(congo_turn_wait);
}

void congo_turn_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_TURN)) {
        if (++obj->ry == 41) {
            (*tsk_chg)(congo_start_wait);
        }
    }
}

void congo_start_wait(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_ATTACK)) {
        PRINTF(("攻撃開始命令ごー\n"));
        (*tsk_chg)(congo_start);
    }
}

void congo_start(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(congo_turn);
}

void congo_col_main(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
        task->Eflags_0c |= ENE_STATE_DEAD;
    }
}

void congo_base_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏基礎パーツをセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_base_main);
}

void congo_base_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 0);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(0)) {
        PRINTF(("仁王大仏基礎パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_hide);
    }
}

void congo_head_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏零式頭部をセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_head_main);
}

void congo_head_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 1);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(1)) {
        PRINTF(("仁王大仏頭部パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_flash_init);
    }
}

void congo_right_eye_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏零式右目をセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_right_eye_main);
}

void congo_right_eye_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 2);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(2)) {
        PRINTF(("仁王大仏右目パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_flash_init);
    }
}

void congo_nose_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏零式鼻をセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_nose_main);
}

void congo_nose_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 3);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(3)) {
        PRINTF(("仁王大仏鼻パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_flash_init);
    }
}

void congo_right_ear_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏零式右耳をセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_right_ear_main);
}

void congo_right_ear_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 4);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(4)) {
        PRINTF(("仁王大仏右耳パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_flash_init);
    }
}

void congo_left_ear_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王大仏零式左耳をセットします。[%d]\n", task->Econgo_parts_boss->Ehealth));
    obj->sx = 0.8f;
    obj->sy = 0.8f;
    obj->sz = 0.8f;
    (*tsk_chg)(congo_left_ear_main);
}

void congo_left_ear_main(Task *task, ObjSolid *obj)
{
    Task *debris;
    Task *parent = task->Econgo_parts_boss;
    ObjSolid *debris_model;
    ObjSolid *parent_model = (ObjSolid *)parent->obj_head;

    (*congo_parts_set_anim)(task, 5);
    obj->ry = parent_model->ry;

    if ((*flag_test_temp)(6)) {
        task->Eflags_04 |= ENE_FLAG_ANIMATE;
    }

    if (parent->Eflags_0c & ENE_STATE_HIT) {
        if (!(parent->Ehit_timer % 4)) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (parent->Ehit_timer % 4 == 2) {
            (*ene_move_tint_dl)(task, 0xFF, 0xFF, 0, 0);
        } else {
            (*ene_move_tint_dl)(task, 0, 0, 0, 0);
        }
    } else {
        (*ene_move_tint_dl)(task, 0, 0, 0, 0);
    }

    if ((*flag_test_temp)(5)) {
        PRINTF(("仁王大仏左耳パーツは破壊されました。[%d]\n", parent->Ehealth));
        debris = (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
        if (debris != NULL) {
            debris_model = (ObjSolid *)debris->obj_head;
            debris_model->sx = debris_model->sy = debris_model->sz = 2.0f;
        }

        (*tsk_chg)(congo_parts_flash_init);
    }
}

void congo_parts_flash_init(Task *task, ObjSolid *obj)
{
    PRINTF(("画面フラッシュ開始\n"));
    (*ene_util_2_fade_create)(task, 0xFF, 0xFF, 0xFF);
    (*SdSet)(0x301);
    (*tsk_chg)(congo_parts_flash_out);
}

void congo_parts_flash_out(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_out_by)(task, 80)) {
        (*SdSet)(0x106);
        (*tsk_chg)(congo_parts_flash_in);
    }
}

void congo_parts_flash_in(Task *task, ObjSolid *obj)
{
    if (!(*ene_util_2_fade_in_by)(task, 50)) {
        (*tsk_chg)(congo_parts_hide);
    }
}

void congo_parts_hide(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = 0;
}

void boss_nop_11(void) {}

void boss_nop_12(void) {}

void boss_nop_13(void) {}

void boss_nop_14(void) {}

void congo_turn(Task *task, ObjSolid *obj)
{
    (*flag_clear_temp)(11);

    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
    } else if ((*ene_util_turn_to_pl)(task, 1) == 0) {
        (*tsk_chg)(congo_open_mouth);
    }
}

void congo_open_mouth(Task *task, ObjSolid *obj)
{
    PRINTF(("口開けアニメ指定\n"));
    (*flag_set_temp)(7);
    (*tsk_chg)(congo_fire_ready);
}

void congo_fire_ready(Task *task, ObjSolid *obj)
{
    (*flag_clear_temp)(7);
    task->Etimer = 180;
    (*tsk_chg)(congo_fire_wait);
}

void congo_fire_wait(Task *task, ObjSolid *obj)
{
    Task *fire;

    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
        return;
    }

    if (task->Etimer--) {
        return;
    }

    PRINTF(("ファイヤー！\n"));
#ifdef EUROPE
    task->Etimer = 140;
#else
    task->Etimer = 180;
#endif

    fire = (*ene_util_create_child)(task, congo_fire_sd_init, ENE_CATEGORY_MAIN);
    if (fire != NULL) {
        PRINTF(("炎音の管理敵が発生しました。\n"));
        fire->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        fire->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        fire->Efire_sd_congo = task;
    }

    (*tsk_chg)(congo_fire);
}

void congo_fire(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
        return;
    }

    (*congo_flame_create)(task);
    (*ene_util_turn_to_pl)(task, 1);

    if (task->Etimer--) {
        return;
    }

    (*SdSet)(0x203 | SD_SE_FADE_OUT);
    (*tsk_chg)(congo_fire_end);
}

void congo_fire_end(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
    } else if ((*ene_move_turn_to_angle)(task, 0x360, 1)) {
        PRINTF(("吐いてから戻るまで指定\n"));
        (*flag_set_temp)(8);
        (*tsk_chg)(congo_rest_init);
    }
}

void congo_rest_init(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
    } else {
        PRINTF(("休憩\n"));
        (*flag_clear_temp)(8);
        task->Etimer = 60;
        (*tsk_chg)(congo_rest);
    }
}

void congo_rest(Task *task, ObjSolid *obj)
{
    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
        return;
    }

    if (task->Etimer--) {
        return;
    }

    PRINTF(("休憩おわり\n"));
    (*tsk_chg)(congo_rest_end);
}

void congo_rest_end(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(congo_turn);
}

void congo_fire_sd_init(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = BOSS_CAM;

    task->Etimer = 180;
    task->Efire_sd_task = (*sd_location_create)(task, 0x203, key, obj, 800.0f);
    (*tsk_chg)(congo_fire_sd_main);
}

void congo_fire_sd_main(Task *task, ObjSolid *obj)
{
    Task *congo = task->Efire_sd_congo;
    ObjSolid *congo_model = (ObjSolid *)congo->obj_head;

    obj->tx = (*trig_sin)(congo_model->ry) * 300.0f - 94.0f;
    obj->tz = (*trig_cos)(congo_model->ry) * 300.0f;

    if (task->Etimer--) {
        return;
    }
    if (task->Efire_sd_task != NULL) {
        (*sd_location_stop)(task->Efire_sd_task);
    }

    (*tsk_chg)(congo_fire_sd_end);
}

void congo_fire_sd_end(Task *task, ObjSolid *obj)
{
    (*tsk_kill_self_and_children)();
}

void congo_laser_start(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(congo_laser_init);
}

void congo_laser_init(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x243 | SD_SE_FADE_OUT);
    task->Eboss_flags |= CONGO_LASER_STOP;
    (*flag_set_temp)(8);
    (*ene_util_set_hit_cylinder)(task, 0, 0, 0);
    (*tsk_chg)(congo_laser_shout);
}

void congo_laser_shout(Task *task, ObjSolid *obj)
{
    (*SdSet)(0x203 | SD_SE_FADE_OUT);
    (*SdSet)(0x251);
    (*flag_clear_temp)(8);
    (*tsk_chg)(congo_laser_turn);
}

void congo_laser_turn(Task *task, ObjSolid *obj)
{
    if ((*ene_move_turn_to_angle)(task, 0x360, 2)) {
        task->Eboss_flags &= ~CONGO_LASER_STOP;
        (*congo_laser_beam_create)(task);
        (*SdSet)(0x243);
#ifdef EUROPE
        task->Etimer = 30;
#else
        task->Etimer = 90;
#endif
        (*tsk_chg)(congo_laser_wait);
    }
}

void congo_laser_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*ene_util_set_hit_cylinder)(task, 10, 80, 0);
    (*tsk_chg)(congo_laser_sweep);
}

void congo_laser_sweep(Task *task, ObjSolid *obj)
{
    obj->ry = (obj->ry + 4) & 0x3FF;
    task->Eboss_flags &= ~(CONGO_LASER_PUSH_BACK | CONGO_LASER_PUSH);
    task->Eboss_flags |= CONGO_LASER_PUSH;

    if (obj->ry == 0x360) {
        task->Etimer = 60;
        (*tsk_chg)(congo_laser_stop);
    }
}

void congo_laser_stop(Task *task, ObjSolid *obj)
{
    if (--task->Etimer < 31) {
        task->Eboss_flags |= CONGO_LASER_STOP;

        if (task->Etimer == 0) {
            (*tsk_chg)(congo_laser_end_init);
        }
    }
}

void congo_laser_end_init(Task *task, ObjSolid *obj)
{
#ifdef EUROPE
    task->Etimer = 30;
#else
    task->Etimer = 60;
#endif
    (*SdSet)(0x251 | SD_SE_FADE_OUT);
    (*tsk_chg)(congo_laser_end);
}

void congo_laser_end(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    PRINTF(("仁王Ｘのレーザー攻撃終了。\n"));

    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_laser_start);
    }

    (*tsk_chg)(congo_turn);
}

void congo_dead_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王Ｘ死亡タスク\n"));
    task->Eflags_0c &= ~ENE_STATE_HIT;
    (*SdSet)(0x243 | SD_SE_FADE_OUT);
    (*SdSet)(0x203 | SD_SE_FADE_OUT);
    (*SdSet)(0x251 | SD_SE_FADE_OUT);

    task->Eboss_flags |= CONGO_LASER_STOP;
    (*flag_set)(SAVE_FLAG_CONGO_BEATEN);
    (*flag_set_temp)(1);
    (*flag_set_temp)(2);
    (*flag_set_temp)(3);
    (*flag_set_temp)(4);
    (*flag_set_temp)(5);

    task->Etimer = 120;
    (*tsk_chg)(congo_dead_explosion);
}

void congo_dead_explosion(Task *task, ObjSolid *obj)
{
    Task *blast;
    ObjSolid *blast_head;

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 10) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            blast = (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
            if (blast != NULL) {
                PRINTF(("ぼかーん\n"));
                blast->Eflags_08 |= ENE_ATTR_SOUND_106;
                blast_head = (ObjSolid *)blast->obj_head;
                blast_head->sx = blast_head->sy = blast_head->sz = 1.5f;
            }
        } else {
            blast =
                (*ene_util_create_child)(task, ene_common_big_explosion_init, ENE_CATEGORY_EFFECT);
            if (blast != NULL) {
                PRINTF(("ぼこーん\n"));
                blast->Eflags_08 |= ENE_ATTR_SOUND_10B;
                blast_head = (ObjSolid *)blast->obj_head;
                blast_head->sx = blast_head->sy = blast_head->sz = 1.5f;
            }
        }
    }

    if (g_sys->game_loops_count % ((*ene_util_rand)(10) + 7) == 0) {
        if ((*ene_util_rand)(100) > 50) {
            if ((*ene_util_rand)(100) > 50) {
                blast =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    PRINTF(("ばかーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_106;
                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 26.0f;
                    blast_head->ty = -70.0f;
                    blast_head->tz = 15.0f;
                }
            } else {
                blast = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    PRINTF(("びきーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_10B;
                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 26.0f;
                    blast_head->ty = -70.0f;
                    blast_head->tz = 15.0f;
                }
            }
        } else {
            if ((*ene_util_rand)(100) > 50) {
                blast =
                    (*ene_util_create_child)(task, ene_common_explosion_init, ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    PRINTF(("いやーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_106;
                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 70.0f;
                    blast_head->tz = 70.0f;
                    blast_head->ty = -40.0f;
                }
            } else {
                blast = (*ene_util_create_child)(task, ene_common_big_explosion_init,
                                                 ENE_CATEGORY_EFFECT);
                if (blast != NULL) {
                    PRINTF(("だめーん\n"));
                    blast->Eflags_08 |= ENE_ATTR_SOUND_10B;
                    blast_head = (ObjSolid *)blast->obj_head;
                    blast_head->sx = blast_head->sy = blast_head->sz = 0.5f;
                    blast_head->tx = 70.0f;
                    blast_head->tz = 70.0f;
                    blast_head->ty = -40.0f;
                }
            }
        }
    }

    if (task->Etimer--) {
        return;
    }

    task->Etimer = 30;
    (*tsk_chg)(congo_dead_wait);
}

void congo_dead_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*SdSet)(0x10A);
    (*flag_set_temp)(0);
    task->Etimer = 15;
    (*tsk_chg)(congo_dead_flash_init);
}

void congo_dead_flash_init(Task *task, ObjSolid *obj)
{
    PRINTF(("仁王は完全に消滅しました\n"));
    (*ene_util_2_fade_create)(task, 255, 255, 255);
    (*SdSet)(SD_FADE_OUT_FAST);
    task->Etimer = 30;
    g_sys_real.pause_disabled = 1;
    (*tsk_chg)(congo_dead_flash_out);
}

void congo_dead_flash_out(Task *task, ObjSolid *obj)
{
    PRINTF(("boss_timer[%d]\n", task->Etimer));

    if (task->Etimer-- == 0) {
        (*SdSet)(0x181);
    }
    if (!(*ene_util_2_fade_out_by)(task, 4)) {
        (*tsk_chg)(congo_dead_flash_in);
    }
}

void congo_dead_flash_in(Task *task, ObjSolid *obj)
{
    PRINTF(("boss_timer2[%d]\n", task->Etimer));

    if (!(*ene_util_2_fade_in_by)(task, 5)) {
        (*tsk_chg)(congo_dead_end);
    }
}

void congo_dead_end(Task *task, ObjSolid *obj)
{
    task->Eflags_04 = 0;
    (*flag_set)(SAVE_FLAG_CONGO_GONE);
    (*flag_set)(SAVE_FLAG_CONGO_ROOM_LIT);
    g_sys_real.pause_disabled = 0;
    (*tsk_chg)(boss_nop_15);
}

void boss_nop_15(Task *task, ObjSolid *obj) {}

void boss_nop_16(void) {}

void boss_nop_17(void) {}

void congo_cam_init(Task *task, ObjSolid *obj)
{
    EneCutCam *L = BOSS_CUT_CAM(task);
    AnimeCamera *key;

    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON)) {
        PRINTF(("....仁王大仏は死んでいる。現在ノーマルカメラです。\n"));
        return;
    }

    PRINTF(("▼仁王ボスカメラスタート▼\n"));
    (*flag_set)(SAVE_FLAG_CONGO_EXIT_CAM);
    (*flag_set)(SAVE_FLAG_CONGO_DEAD_CAM);

    (*ene_talk_lock_input)();
    g_cam_obj->hidden = 1;
    L->camera = (*dracam_create)(task, 0);
    (*dracam_set_view)(L->camera, 0xD00);
    (*dracam_set_pos)(L->camera, -65.0f, -70.0f, 140.0f);
    (*dracam_set_ipos)(L->camera, 50.0f, -50.0f, 190.0f);

    L->light = (*dralig_create)(task, 0);
    (*dralig_set_dir)(L->light, 0.0f, -100.0f, 0.0f);
    (*dralig_set_color)(L->light, 0xFF, 0x30, 0x30);
    (*dralig_set_ambient)(L->light, 0x30, 0x30, 0x30);

    key = (*dracam_get_cam)(L->camera);
    key->scissor0 = 0;
    key->scissor1 = 56;
    key->scissor2 = 320;
    key->scissor3 = 184;

    task->Etimer = 30;
    BOSS_CAM = key;
    (*tsk_chg)(congo_cam_wait);
}

void congo_cam_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer == 25) {
        (*SdSet)(0x3D);
    }

    g_pl_1_sld->tx = 60.0f;
    g_pl_1_sld->ty = -70.0f;
    g_pl_1_sld->tz = 180.0f;

    if (task->Etimer--) {
        return;
    }

    (*flag_set)(SAVE_FLAG_CONGO_DOOR_CLOSE);
    task->Etimer = 30;
    (*tsk_chg)(congo_cam_raise_head);
}

void congo_cam_raise_head(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*flag_set)(SAVE_FLAG_CONGO_RAISE_HEAD);
#ifdef EUROPE
    task->Etimer = 80;
#else
    task->Etimer = 120;
#endif
    (*tsk_chg)(congo_cam_move);
}

void congo_cam_move(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    EneCutCam *L = BOSS_CUT_CAM(task);
    Task *base = task;

    (*dracam_set_steps)(L->camera, 30.0f);
    (*dracam_move_pos)(L->camera, 166.0f, -60.0f, 227.0f);
    (*dracam_move_ipos)(L->camera, 147.0f, -38.0f, 165.0f);
    (*dracam_copy_cam)(L->camera, node);

    if (base->Etimer--) {
        return;
    }

    base->Etimer = 100;
    (*tsk_chg)(congo_cam_talk);
}

void congo_cam_talk(Task *task, ObjSolid *obj)
{
    if (task->Etimer == 85) {
        (*scTalkStart)(SC_BOSSNAME_669);
    }
    if (task->Etimer == 80) {
        (*flag_set)(SAVE_FLAG_CONGO_TURN);
    }
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(congo_cam_look);
}

void congo_cam_look(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    (*dracam_move_ipos)(task->Econgo_cam, 105.0f, -30.0f, 90.0f);
    (*dracam_copy_cam)(task->Econgo_cam, node);
    (*tsk_chg)(congo_cam_open_init);
}

void congo_cam_open_init(Task *task, ObjSolid *obj)
{
    task->Econgo_cam_letterbox = 56;
    (*tsk_chg)(congo_cam_open);
}

void congo_cam_open(Task *task, ObjSolid *obj)
{
    EneCutCam *L = BOSS_CUT_CAM(task);
    AnimeCamera *key;
    ObjSolid *player;

    key = (*dracam_get_cam)(L->camera);
    key->scissor0 = 0;
    key->scissor1 = task->Econgo_cam_letterbox;
    key->scissor2 = 320;
    key->scissor3 = 240 - task->Econgo_cam_letterbox;

    (*dracam_move_pos)(L->camera, -170.0f, 70.0f, 170.0f);
    player = g_pl_1_sld;
    (*dracam_move_ipos)(L->camera, player->tx, player->ty + 30.0f, player->tz);
    task->Econgo_cam_letterbox -= 2;

    if (task->Econgo_cam_letterbox == 0) {
        key = (*dracam_get_cam)(L->camera);
        key->scissor0 = 0;
        key->scissor1 = 0;
        key->scissor2 = 320;
        key->scissor3 = 240;

        (*ene_talk_unlock_input)();
        (*flag_set)(SAVE_FLAG_CONGO_VS_START);
        (*flag_set)(SAVE_FLAG_CONGO_ATTACK);
        task->Econgo_cam_shot = 0;
        (*tsk_chg)(congo_cam_vs_init);
    }
}

void congo_cam_vs_init(Task *task, ObjSolid *obj)
{
    (*tsk_chg)(congo_cam_vs);
}

void congo_cam_vs(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    EneCutCam *L = BOSS_CUT_CAM(task);
    ObjSolid *player;
    float eye_x;
    float eye_y;
    float eye_z;
    float dist_sq;

    (*dracam_get_pos)(task->Econgo_cam, &eye_x, &eye_y, &eye_z);
    player = g_pl_1_sld;
    dist_sq = SQ(player->tz - eye_z) + (SQ(player->tx - eye_x) + SQ(player->ty - eye_y));

    if (g_stats.health == 0) {
        (*dracam_move_pos)(L->camera, player->tx, player->ty + 30.0f, player->tz);
        (*dracam_move_ipos)(L->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz);
        return;
    }

    if ((*flag_test)(SAVE_FLAG_GOT_MIRACLE_MOON) && (*flag_test)(SAVE_FLAG_CONGO_EXIT_CAM)) {
        task->Etimer = 150;
        (*tsk_chg)(congo_cam_exit);
        return;
    }

    if ((*flag_test)(SAVE_FLAG_CONGO_BEATEN) && (*flag_test)(SAVE_FLAG_CONGO_DEAD_CAM)) {
        PRINTF(("▼仁王ボス死亡カメラ開始▼\n"));
        task->Econgo_cam_letterbox = 0;
        (*tsk_chg)(congo_cam_dead);
    }

    if ((*flag_test_temp)(11)) {
        (*tsk_chg)(congo_cam_quake);
        return;
    }

    if ((g_sys->controller[0].btn_held_down & R_TRIG)
        && (g_sys->controller[0].btn_pressed & U_CBUTTONS)) {
        task->Econgo_cam_shot = 0;
    }

    if ((g_sys->controller[0].btn_held_down & R_TRIG)
        && (g_sys->controller[0].btn_pressed & D_CBUTTONS)) {
        task->Econgo_cam_shot = 1;
    }

    if ((g_sys->controller[0].btn_held_down & R_TRIG)
        && (g_sys->controller[0].btn_pressed & R_CBUTTONS)) {
        task->Econgo_cam_shot = 2;
    }

    if ((g_sys->controller[0].btn_held_down & R_TRIG)
        && (g_sys->controller[0].btn_pressed & L_CBUTTONS)) {
        task->Econgo_cam_shot = 3;
    }

    if (task->Econgo_cam_shot == 0) {
        (*dracam_move_pos)(task->Econgo_cam, -190.0f, 70.0f, 190.0f);
    } else if (task->Econgo_cam_shot == 1) {
        (*dracam_move_pos)(task->Econgo_cam, -180.0f, -60.0f, 180.0f);
    } else if (task->Econgo_cam_shot == 2) {
        (*dracam_move_pos)(task->Econgo_cam, 180.0f, 0.0f, 190.0f);
    } else if (task->Econgo_cam_shot == 3) {
        (*dracam_move_pos)(L->camera, -190.0f, 0.0f, -100.0f);
    }

    if (dist_sq > 10000.0f) {
        (*dracam_move_ipos)(L->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f, g_pl_1_sld->tz);
    } else {
        (*dracam_move_ipos)(L->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f, g_pl_1_sld->tz);
    }

    (*dracam_copy_cam)(L->camera, node);
}

void congo_cam_quake(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    ObjSolid *player;
    int phase;
    float eye_x;
    float eye_y;
    float eye_z;
    float dist_sq;
    float dx;
    float dz;

    (*dracam_get_pos)(task->Econgo_cam, &eye_x, &eye_y, &eye_z);
    player = g_pl_1_sld;
    dz = player->tz - eye_z;
    dx = player->tx - eye_x;
    dist_sq = SQ(dz) + (SQ(dx) + SQ(player->ty - eye_y));

    phase = g_sys->game_loops_count % 4;
    if (phase == 0) {
        if (dist_sq > 10000.0f) {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 30.0f, player->tz);
        } else {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 10.0f, player->tz);
        }
    } else if (phase == 1) {
        if (dist_sq > 10000.0f) {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 33.0f, player->tz);
        } else {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 13.0f, player->tz);
        }
    } else if (phase == 2) {
        if (dist_sq > 10000.0f) {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 30.0f, player->tz);
        } else {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 10.0f, player->tz);
        }
    } else if (phase == 3) {
        if (dist_sq > 10000.0f) {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 27.0f, player->tz);
        } else {
            (*dracam_set_ipos)(task->Econgo_cam, player->tx, player->ty + 7.0f, player->tz);
        }
    }

    (*dracam_copy_cam)(task->Econgo_cam, key);
    task->Econgo_cam_shot = 0;

    if (!(*flag_test_temp)(11)) {
        (*tsk_chg)(congo_cam_vs);
    }
}

void congo_cam_dead(Task *task, ObjSolid *obj)
{
    EneCutCam *L = BOSS_CUT_CAM(task);
    AnimeCamera *key;

    (*ene_talk_lock_input)();
    (*flag_clear)(SAVE_FLAG_CONGO_DEAD_CAM);
    key = (*dracam_get_cam)(L->camera);
    key->scissor0 = 0;
    key->scissor1 = task->Econgo_cam_letterbox;
    key->scissor2 = 320;
    key->scissor3 = 240 - task->Econgo_cam_letterbox;

    (*dracam_move_pos)(L->camera, -170.0f, -60.0f, 170.0f);
    (*dracam_move_ipos)(L->camera, 3.0f, -20.0f, 55.0f);
    task->Econgo_cam_letterbox += 2;

    if (task->Econgo_cam_letterbox == 56) {
        key = (*dracam_get_cam)(L->camera);
        key->scissor0 = 0;
        key->scissor1 = 56;
        key->scissor2 = 320;
        key->scissor3 = 184;
        (*tsk_chg)(congo_cam_dead_light);
    }
}

void congo_cam_dead_light(Task *task, ObjSolid *obj)
{
    if ((*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
        PRINTF(("部屋を明るくします。\n"));
        task->Econgo_cam_letterbox = 56;
        task->Etimer = 90;
        g_sys->stage_lighting_task->status = 0;
        (*tsk_chg)(congo_cam_dead_wait);
    }
}

void congo_cam_dead_wait(Task *task, ObjSolid *obj)
{
    if (task->Etimer--) {
        return;
    }

    (*tsk_chg)(congo_cam_dead_open);
}

void congo_cam_dead_open(Task *task, ObjSolid *obj)
{
    AnimeCamera *key = (*dracam_get_cam)(task->Econgo_cam);

    key->scissor0 = 0;
    key->scissor1 = task->Econgo_cam_letterbox;
    key->scissor2 = 320;
    key->scissor3 = 240 - task->Econgo_cam_letterbox;
    task->Econgo_cam_letterbox -= 2;

    if (task->Econgo_cam_letterbox == 0) {
        AnimeCamera *full = (*dracam_get_cam)(task->Econgo_cam);

        full->scissor0 = 0;
        full->scissor1 = 0;
        full->scissor2 = 320;
        full->scissor3 = 240;
        (*tsk_chg)(congo_cam_dead_end);
    }
}

void congo_cam_dead_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    EneCutCam *L = BOSS_CUT_CAM(task);
    ObjSolid *player;

    (*dracam_move_pos)(L->camera, -170.0f, 70.0f, 170.0f);
    player = g_pl_1_sld;
    (*dracam_move_ipos)(L->camera, player->tx, player->ty + 30.0f, player->tz);
    (*dracam_copy_cam)(L->camera, node);
    task->Econgo_cam_letterbox = 0;
    (*ene_talk_unlock_input)();
    (*tsk_chg)(congo_cam_vs);
}

void congo_cam_exit(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    EneCutCam *L = BOSS_CUT_CAM(task);
    Task *base = task;

    (*flag_clear)(SAVE_FLAG_CONGO_EXIT_CAM);
    (*dracam_move_pos)(L->camera, 90.0f, 0.0f, 20.0f);
    (*dracam_move_ipos)(L->camera, 90.0f, -40.0f, -110.0f);
    (*dracam_copy_cam)(L->camera, node);

    if (base->Etimer--) {
        return;
    }

    base->Etimer = 20;
    (*tsk_chg)(congo_cam_exit_end);
}

void congo_cam_exit_end(Task *task, ObjSolid *obj)
{
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    EneCutCam *L = BOSS_CUT_CAM(task);
    ObjSolid *player;

    (*dracam_move_pos)(L->camera, -170.0f, 70.0f, 170.0f);
    player = g_pl_1_sld;
    (*dracam_move_ipos)(L->camera, player->tx, player->ty + 30.0f, player->tz);
    (*dracam_copy_cam)(L->camera, node);

    if (task->Etimer--) {
        return;
    }

    (*flag_clear)(SAVE_FLAG_CONGO_EXIT_CAM);
    task->Econgo_cam_letterbox = 0;
    (*tsk_chg)(congo_cam_vs);
}

void sara_afterimage_move(Task *task, float top)
{
    float cycle = 40.0f;
    unsigned short period;
    float height;
    float rise;
    float scale;
    float sway_x;
    float sway_z;
    float radius;
    float x;
    float y;
    float z;
    float to_x;
    float to_y;
    float to_z;
    unsigned short angle;
    int phase;
    unsigned short level;
    ObjSolid *model;
    float max_scale = 0.1f;

    model = (ObjSolid *)task->obj_head;
    x = model->tx - task->Eafterimage_sway_x;
    y = model->ty;
    z = model->tz - task->Eafterimage_sway_z;
    height = ABS_DIFF(model->ty, top);

    if (model->ty < top) {
        return;
    }

    rise = height / 300.0f;
    radius = rise * 5.0f * 0.5f;
    if (radius > 5.0f) {
        radius = 5.0f;
    }
    if (radius < 0.0f) {
        radius = 0.0f;
    }

    period = cycle;
    level = height;
    phase = level % period;
    angle = ((phase << 10) / period) & 0x3FF;
    sway_x = (*trig_cos)(angle)*radius;
    task->Eafterimage_sway_x = sway_x;
    sway_z = (*trig_sin)(angle)*radius;
    task->Eafterimage_sway_z = sway_z;
    to_x = x + task->Evx * 2 + task->Eafterimage_sway_x;
    to_y = task->Evy * 2 + y;
    to_z = z + task->Evz * 2 + task->Eafterimage_sway_z;

    task->Eafterimage_move_x = to_x - x;
    task->Eafterimage_move_y = to_y - y;
    task->Eafterimage_move_z = to_z - z;

    model->tx += task->Eafterimage_move_x;
    model->ty += task->Eafterimage_move_y;
    model->tz += task->Eafterimage_move_z;

    scale = rise * 0.1f * 2.5f;
    model->sx = model->sy = model->sz = scale;

    if (scale > max_scale) {
        model->sx = model->sy = model->sz = max_scale;
    }
    if (model->sx < 0.0f) {
        model->sx = model->sy = model->sz = 0.0f;
    }
}

void congo_laser_beam_check_hit(Task *task)
{
    unsigned short yaw;
    Task *player = g_pl_1;
    ObjSolid *pl_model = g_pl_1_sld;
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float y;
    float top;
    float height;
    unsigned short angle;
    Task *congo = task->Elaser_congo;
    float dx;
    float dz;
    int diff;
    int dist;
    Task *pl_header = player;
    Task *congo_header = congo;
    ObjSolid *congo_model = (ObjSolid *)congo_header->obj_head;

    if (congo->Eboss_flags & CONGO_LASER_STOP) {
        return;
    }
    if (task->Eboss_flags & LASER_DECAL) {
        return;
    }
    if (task->Eboss_flags & LASER_GLOW) {
        return;
    }

    y = pl_model->ty;
    top = y + (pl_header->height + pl_header->offset_y) * 0.1;

    height = (pl_header->height + pl_header->offset_y) * 0.1;
    if ((top >= -65.0f && top <= -60.0f + height) || (y <= -60.0f && y >= -65.0f - height)) {
        dx = pl_model->tx - model->tx;
        dz = pl_model->tz - model->tz;
        angle = (*ene_move_atan2)(dx, dz);

        if (task->Eboss_flags & LASER_FRONT) {
            yaw = congo_model->ry;
        }
        if (task->Eboss_flags & LASER_LEFT) {
            yaw = (congo_model->ry - 0x100) & 0x3FF;
        }
        if (task->Eboss_flags & LASER_RIGHT) {
            yaw = (congo_model->ry + 0x100) & 0x3FF;
        }
        if (task->Eboss_flags & LASER_BACK) {
            yaw = (congo_model->ry + 0x200) & 0x3FF;
        }

        diff = angle - yaw;
        dist = ABS(diff);
        if ((dist & 0x3FF) < 4) {
            congo->Eboss_flags |= CONGO_LASER_HIT;
        }
    }
}

void congo_laser_beam_create(Task *task)
{
    Task *beam;

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_FRONT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_LEFT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_RIGHT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_BACK;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_GLOW | LASER_FRONT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_GLOW | LASER_LEFT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_GLOW | LASER_RIGHT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 4.8f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_GLOW | LASER_BACK;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_DECAL | LASER_FRONT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_DECAL | LASER_LEFT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_DECAL | LASER_RIGHT;
    }

    beam = (*ene_move_bullet_create)(task, congo_laser_beam_init, ENE_CATEGORY_MAIN, 0.0f, 0.0f,
                                     0.0f, 0);
    if (beam != NULL) {
        beam->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
        beam->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
        beam->Elaser_congo = task;
        beam->Eboss_flags = LASER_DECAL | LASER_BACK;
    }
}

void congo_flame_create(Task *task)
{
    Task *flame;

    if (g_sys->game_loops_count % 15 == 0) {
        flame = (*ene_move_bullet_create)(task, congo_flame_init, ENE_CATEGORY_BULLET, 0.0f, 35.0f,
                                          60.0f, 0);
        if (flame != NULL) {
            flame->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
            flame->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            flame->Econgo_flame_boss = task;
            flame->Eboss_flags = FLAME_1;
        }
    }

    if (g_sys->game_loops_count % 15 == 5) {
        flame = (*ene_move_bullet_create)(task, congo_flame_init, ENE_CATEGORY_BULLET, 0.0f, 35.0f,
                                          55.0f, 0);
        if (flame != NULL) {
            flame->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
            flame->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            flame->Econgo_flame_boss = task;
            flame->Eboss_flags = FLAME_2;
        }
    }

    if (g_sys->game_loops_count % 15 == 10) {
        flame = (*ene_move_bullet_create)(task, congo_flame_init, ENE_CATEGORY_BULLET, 0.0f, 35.0f,
                                          58.0f, 0);
        if (flame != NULL) {
            flame->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
            flame->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
            flame->Econgo_flame_boss = task;
            flame->Eboss_flags = FLAME_3;
        }
    }
}

void boss_check(Task *task)
{
    ObjSolid *model;
    Task *ghost;
    Task *object = task;
    Task *base = object;
    Task *header = base;
    Task *ghost_header;
    unsigned int wave_addr;

    if (task->Eboss_flags & BOSS_CONGO) {
        if (object->Ehealth == 0 && !(*flag_test)(SAVE_FLAG_CONGO_ROOM_LIT)) {
            base->Eflags_0c &= ~ENE_STATE_DEAD;
            base->Eflags_04 &= ~ENE_FLAG_HITTABLE;
            object->Ehealth = 1;
            PRINTF(("仁王は死亡タスクへひろみゴー。\n"));
            (*flag_set)(SAVE_FLAG_CONGO_DYING);
            (*tsk_chg)(congo_dead_init);

            return;
        }

        if (object->Ehealth == 25) {
            (*flag_set_temp)(1);
            (*flag_set_temp)(11);
        } else if (object->Ehealth == 20) {
            (*flag_set_temp)(2);
            (*flag_set_temp)(11);
        } else if (object->Ehealth == 15) {
            (*flag_set_temp)(5);
            (*flag_set_temp)(11);
        } else if (object->Ehealth == 10) {
            (*flag_set_temp)(4);
            (*flag_set_temp)(11);
        } else if (object->Ehealth == 5) {
            (*flag_set_temp)(3);
            (*flag_set_temp)(11);
        } else if (object->Ehealth == 0) {
            (*flag_set_temp)(0);
            (*flag_set_temp)(11);
        } else {
            (*flag_clear_temp)(11);
        }
    }

    if (task->Eboss_flags & BOSS_SARA) {
        model = (ObjSolid *)header->obj_head;

        if (task->Eboss_flags & SARA_SWAY) {
            if (g_sys->game_loops_count % 20 < 5) {
                model->rx = (model->rx - 5) & 0x3FF;
                model->rz = (model->rz + 5) & 0x3FF;
            }

            if (g_sys->game_loops_count % 20 < 15) {
                model->rx = (model->rx + 5) & 0x3FF;
                model->rz = (model->rz - 5) & 0x3FF;
            }

            if (g_sys->game_loops_count % 20 < 20) {
                model->rx = (model->rx - 5) & 0x3FF;
                model->rz = (model->rz + 5) & 0x3FF;
            }
        }

        if ((task->Eboss_flags & SARA_AFTERIMAGE) && !(g_sys->game_loops_count & 3)) {
            ghost = (*ene_move_bullet_create)(base, sara_afterimage_init, ENE_CATEGORY_MAIN, 0.0f,
                                              -20.0f, 0.0f, 0);
            if (ghost != NULL) {
                ghost_header = ghost;
                ghost_header->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                wave_addr = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                ghost_header->wave.data = wave_addr;
            }
        }

        if (task->Eboss_flags & SARA_HOVER) {
            (*ene_move_hover)(base, 0.4f, 16.0f);
        }
    }
}

void boss_light(Task *task)
{
    int phase;

    if (!(task->Eboss_flags & BOSS_LIGHT)) {
        return;
    }

    if (task->Eboss_flags & BOSS_CONGO) {
        if (g_sys->game_loops_count % 2 == 0) {
            (*ene_move_set_ambient)(0xFF, 0, 0);
        } else if (g_sys->game_loops_count % 2 == 1) {
            (*ene_move_set_ambient)(0, 0, 0);
        }
    }

    if (task->Eboss_flags & BOSS_SARA) {
        phase = g_ene_mgr.frame % 6;
        if (phase < 3) {
            (*stage_setup_light_color)(0x20, 0x20, 0x80);
        } else if (phase < 6) {
            (*stage_setup_light_color)(0, 0, 0xFF);
        }
    }
}

void congo_laser_beam_push(Task *task)
{
    float dx;
    float z;
    float dz;
    float x;
    int forward = 1;
    int back = 0x3FE;
    Task *congo = task->Elaser_congo;
    ObjSolid *congo_model = (ObjSolid *)congo->obj_head;
    Task *header = task;
    ObjSolid *model = (ObjSolid *)header->obj_head;

    dx = model->tx - congo_model->tx;
    dz = model->tz - congo_model->tz;

    if (congo->Eboss_flags & CONGO_LASER_PUSH) {
        x = dx * (*trig_cos)(forward) - (*trig_sin)(forward)*dz;
        z = dx * (*trig_sin)(forward) + (*trig_cos)(forward)*dz;
    } else {
        x = dx * (*trig_cos)(back) - (*trig_sin)(back)*dz;
        z = dx * (*trig_sin)(back) + (*trig_cos)(back)*dz;
    }

    model->tx = congo_model->tx + x;
    model->tz = congo_model->tz + z;
}

void congo_parts_set_anim(Task *task, int animation)
{
    if ((*flag_test_temp)(6)) {
        (*ene_util_set_anim)(task, animation, 0.05f, 0);
    } else if ((*flag_test_temp)(7)) {
        (*ene_util_set_anim)(task, animation + 6, 0.05f, 0);
    } else if ((*flag_test_temp)(8)) {
        (*ene_util_set_anim)(task, animation + 12, 0.05f, 0);
    }
}

void ghost_demo_main(Task *task, ObjSolid *obj)
{
    EneGhostCam *L = BOSS_GHOST_CAM(task);
    AnimeCamera *key;
    float dx;
    float dz;
    float dist;
    float half;
    unsigned short angle;
    unsigned short back;
    float eye_x;
    float eye_y;
    float eye_z;
    float x;
    float y;
    float z;
    float at_x;
    float at_rise;
    float at_z;
    Task *base = task;
    Task *header = base;
    AnimeCamera *node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);

    switch (L->state) {
        case GHOST_DEMO_INIT_STEP:
            if ((*flag_test)(SAVE_FLAG_SARA_DEMO_DONE)) {
                PRINTF(("....ゴーストデモは終っています。\n"));
                return;
            }

            if (g_pl_1_sld->ty < -120.0f) {
                (*SdSet)(SD_FADE_OUT);
            }
            if (-210.0f < g_pl_1_sld->ty) {
                return;
            }

            (*ene_talk_lock_input)();
            g_cam_obj->hidden = 1;
            g_pl_1_sld->tx = 0.0f;
            g_pl_1_sld->ty = -210.0f;
            g_pl_1_sld->tz = 160.0f;
            g_pl_1_sld->ry = 0x100;

            L->camera = (*dracam_create)(header, 0);
            (*dracam_set_cam)(L->camera, node);
            (*dracam_set_view)(L->camera, 0x1600);
            (*dracam_move_pos)(L->camera, 0.0f, -193.0f, 121.0f);
            (*dracam_move_ipos)(L->camera, 0.0f, -173.0f, 60.0f);

            L->light = (*dralig_create)(header, 0);
            (*dralig_set_dir)(L->light, 50.0f, -100.0f, 50.0f);
            (*dralig_set_color)(L->light, 0x10, 0x10, 0xFF);
            (*dralig_set_ambient)(L->light, 0, 0, 0);

            key = (*dracam_get_cam)(L->camera);
            key->scissor0 = 0;
            key->scissor1 = 56;
            key->scissor2 = 320;
            key->scissor3 = 184;

            L->timer = 80;
            (*flag_set)(SAVE_FLAG_SARA_LID_SHAKE);
            PRINTF(("▼ゴーストデモカメラ▼ [INIT_STEP]\n"));
            L->state++;
            break;

        case GHOST_DEMO_WAIT1_STEP:
            if (L->timer--) {
                return;
            }

            (*dracam_move_ipos)(L->camera, 0.0f, -100.0f, 60.0f);
            L->timer = 100;
            PRINTF(("▼ゴーストデモカメラ▼ [WAIT1_STEP]\n"));
            L->state++;
            break;

        case GHOST_DEMO_WAIT2_STEP:
            if (L->timer--) {
                return;
            }

            L->timer = 90;
            L->state++;
            break;

        case GHOST_DEMO_SOUND_STEP:
            if (L->timer == 75) {
                (*SdSet)(0x6A);
            }
            if (L->timer--) {
                return;
            }

#ifdef EUROPE
            L->timer = 115;
#else
            L->timer = 145;
#endif
            L->state++;
            break;

        case GHOST_DEMO_TALK_STEP:
            (*dracam_move_pos)(L->camera, -23.0f, -78.0f, -45.0f);
            (*dracam_move_ipos)(L->camera, 11.0f, -18.0f, 14.0f);

            if (L->timer == 50) {
                (*scTalkStart)(SC_BOSSNAME_671);
            }
            if (L->timer--) {
                return;
            }

            L->letterbox = 56;
            L->state++;
            break;

        case GHOST_DEMO_OPEN_STEP:
            key = (*dracam_get_cam)(L->camera);
            key->scissor0 = 0;
            key->scissor1 = L->letterbox;
            key->scissor2 = 320;
            key->scissor3 = 240 - L->letterbox;
            L->letterbox -= 2;

            if (L->letterbox != 0) {
                return;
            }

            L->letterbox = 0;
            L->timer = 0;
            (*flag_set)(SAVE_FLAG_SARA_START);
            (*ene_talk_unlock_input)();
            L->state++;
            break;

        case GHOST_DEMO_VS_STEP:
            PRINTF(("▼ゴーストデモカメラ▼ [VS_STEP]\n"));

            if (g_stats.health == 0) {
                (*dracam_move_pos)(L->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 30.0f,
                                   g_pl_1_sld->tz);
                (*dracam_move_ipos)(L->camera, g_pl_1_sld->tx, g_pl_1_sld->ty + 10.0f,
                                    g_pl_1_sld->tz);
                return;
            }

            (*dracam_get_pos)(L->camera, &eye_x, &eye_y, &eye_z);
            angle = (*ene_move_atan2)(g_pl_1_sld->tx, g_pl_1_sld->tz);
            dx = g_pl_1_sld->tx;
            dz = g_pl_1_sld->tz;
            dist = (*sqrtf)(dz * dz + dx * dx);
            (*dracam_set_view)(L->camera, 0x2200);
            back = (angle - 0x50) & 0x3FF;
            x = (*trig_sin)(back) * 200.0f;
            z = (*trig_cos)(back) * 200.0f;
            half = dist / 2;
            at_x = (*trig_sin)(angle)*half;
            at_z = (*trig_cos)(angle)*half;
            y = -195.0f;
            (*dracam_move_pos)(L->camera, x, y, z);
            at_rise = 40.0f;
            (*dracam_move_ipos)(L->camera, at_x, g_pl_1_sld->ty + at_rise, at_z);

            if ((*flag_test)(SAVE_FLAG_SARA_PLATE_BLOWN)) {
                L->timer++;
                PRINTF(("▼バイパーカメラ [%d]▼\n", L->timer));
                (*dracam_set_view)(L->camera, 0x1200);

                if (L->timer < 10) {
                    if (L->timer == 1) {
                        (*SdSet)(0x106);
                    }

                    (*dracam_set_pos)(L->camera, -125.0f, -153.0f, 65.0f);
                    (*dracam_set_ipos)(L->camera, -24.0f, -99.0f, 25.0f);
                    return;
                }

                if (L->timer < 20) {
                    if (L->timer == 11) {
                        (*SdSet)(0x10B);
                    }

                    (*dracam_set_pos)(L->camera, 45.0f, -82.0f, -83.0f);
                    (*dracam_set_ipos)(L->camera, -20.0f, -105.0f, 10.0f);
                    return;
                }

                if (L->timer < 30) {
                    if (L->timer == 21) {
                        (*SdSet)(0x106);
                    }

                    (*dracam_set_pos)(L->camera, 54.0f, -17.0f, -42.0f);
                    (*dracam_set_ipos)(L->camera, -4.0f, -106.0f, -5.0f);
                    return;
                }

                L->timer = 0;
                (*flag_clear)(SAVE_FLAG_SARA_PLATE_BLOWN);
            }

            if ((*flag_test)(SAVE_FLAG_SARA_DEAD)) {
                (*dracam_move_pos)(L->camera, -70.0f, -169.0f, 107.0f);
                (*dracam_move_ipos)(L->camera, -37.0f, -127.0f, 59.0f);
                L->letterbox = 0;
                (*dracam_set_view)(L->camera, 0x1600);
                (*ene_talk_lock_input)();
                L->state++;
            }
            break;

        case GHOST_DEMO_DEAD1_STEP:
            PRINTF(("▼ゴーストデモカメラ▼ [DEAD1_STEP]\n"));
            key = (*dracam_get_cam)(L->camera);
            key->scissor0 = 0;
            key->scissor1 = L->letterbox;
            key->scissor2 = 320;
            key->scissor3 = 240 - L->letterbox;
            L->letterbox += 2;

            if (L->letterbox < 56) {
                return;
            }

            L->letterbox = 56;

            if (!(*flag_test)(SAVE_FLAG_SARA_DEAD_SPIN_DONE)) {
                return;
            }

            L->timer = 260;
            L->state++;
            break;

        case GHOST_DEMO_DEAD_WAIT_STEP:
            PRINTF(("9▼ゴーストデモカメラ▼ [VS_STEP]\n"));

            if (L->timer--) {
                return;
            }

            L->state++;
            break;

        case GHOST_DEMO_DEAD2_STEP:
            PRINTF(("▼ゴーストデモカメラ▼ [DEAD2_STEP]\n"));
            key = (*dracam_get_cam)(L->camera);
            key->scissor0 = 0;
            key->scissor1 = L->letterbox;
            key->scissor2 = 320;
            key->scissor3 = 240 - L->letterbox;
            L->letterbox -= 2;

            if (L->letterbox != 0) {
                return;
            }

            L->letterbox = 0;
            PRINTF(("▼ゴーストデモカメラ▼ [END_STEP]\n"));
            (*flag_set)(SAVE_FLAG_SARA_CAM_DONE);
            (*ene_talk_unlock_input)();
            break;
    }

    (*dracam_copy_cam)(L->camera, node);
}

void baron_main(Task *task, ObjSolid *obj)
{
    switch (task->Ebaron_state) {
        case 0:
            PRINTF(("....バロンが設置されました。\n"));
            task->Etype2 = 792;
            task->Eflags_04 = ENE_FLAG_ANIMATE | ENE_FLAG_VISIBLE | ENE_FLAG_ATK | ENE_FLAG_UNK_80
                            | ENE_FLAG_MOVE | ENE_FLAG_FALL_OUT | ENE_FLAG_HITTABLE;

            (*ene_util_set_anim)(task, 4, 0.1f, 1);
            obj->sx = 0.1f;
            obj->sy = 0.1f;
            obj->sz = 0.12f;
            obj->ry = 0x300;

            task->Ebaron_state = 1;
            break;

        case 1:
            break;

        case 2:
            obj->tz -= 2.0f;
            obj->ry += 0x40;
            break;
    }
}

void baron_get_pos(Task *task, float *x, float *y, float *z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    *x = model->tx;
    *y = model->ty;
    *z = model->tz;
}

void baron_set_pos(Task *task, float x, float y, float z)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->tx = x;
    model->ty = y;
    model->tz = z;
}

void baron_leave(Task *task)
{
    EneBaron *L = BOSS_BARON(task);

    (*ene_util_set_anim)(task, 0, 0.1f, 1);
    L->state++;
}

void baron_demo_main(Task *task, ObjSolid *obj)
{
    EneBaronDemo *L = BOSS_BARON_DEMO(task);
    AnimeCamera *node;
    float new_eye_x;
    float new_eye_y;
    float x;
    float y;
    float z;
    float baron_x;
    float baron_y;
    float baron_z;
    float eye_x;
    float eye_z;

    if (g_cam_task->Cfreeze_pl) {
        return;
    }

    node = (AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK);
    x = g_pl_1_sld->tx;
    y = g_pl_1_sld->ty;
    z = g_pl_1_sld->tz;

    switch (L->state) {
        case BARON_DEMO_INIT_STEP:
            if ((*flag_test)(SAVE_FLAG_BARON_DEMO_DONE)) {
                return;
            }

            if (L->timer >= 3) {
                L->timer = 0;
                L->state = BARON_DEMO_WAIT_STEP;
            }
            break;

        case BARON_DEMO_WAIT_STEP:
            if (g_ene_mgr.baron_start_floor == g_pl_1->Pfloor_solid) {
                PRINTF(("▼バロンデモスタート▼\n"));
                (*ene_talk_lock_input)();
                (*pl_input_stop_vel)(g_pl_1);
                L->timer = 0;
                L->state = BARON_DEMO_FALL_STEP;
            }
            break;

        case BARON_DEMO_FALL_STEP:
            if (-150.0f < y) {
                (*SdSet)(SD_FADE_OUT);
                L->timer = 0;
                L->state = BARON_DEMO_SET_STEP;
            }
            break;

        case BARON_DEMO_SET_STEP:
            if (y < -75.0f) {
                return;
            }

            L->baron = (*ene_util_create_child)(task, baron_main, ENE_CATEGORY_MAIN);
            if (L->baron != NULL) {
                L->baron->wave.wave_no = WAVE_CONGO_TSURAMI_TLB;
                L->baron->wave.data = (*wave_uty_get_addr)(WAVE_CONGO_TSURAMI_TLB);
                L->baron->Ebuf03P = task;
                (*baron_set_pos)(L->baron, 30.0f, -75.0f, 260.0f);
            }

            g_pl_1->Pangle = 0x100;
            g_pl_1_sld->ry = 0x100;
            g_pl_1_sld->tx = -50.0f;
            x = g_pl_1_sld->tx;
            g_pl_1_sld->ty = -75.0f;
            g_pl_1_sld->tz = 280.0f;
            z = g_pl_1_sld->tz;
            g_cam_obj->hidden = 1;

            L->camera = (*dracam_create)(task, 0);
            (*dracam_set_cam)(L->camera, node);
            (*dracam_set_view)(L->camera, 0xF00);
            (*dracam_set_ipos)(L->camera, x, -75.0f, z);

            eye_x = x + 100.0f;
            eye_z = z + 100.0f;
            (*dracam_set_pos)(L->camera, eye_x, -25.0f, eye_z);

            L->timer = 0;
            PRINTF(("baron: init step end \n"));
            L->state = BARON_DEMO_TALK_STEP;
            break;

        case BARON_DEMO_TALK_STEP:
            (*SdSet)(0x69);
            (*scTalkStart)(SC_AGITO_200);
            PRINTF(("シナリオスタートしました。\n"));
            (*baron_get_pos)(L->baron, &baron_x, &baron_y, &baron_z);

            (*dracam_set_steps)(L->camera, 60.0f);
            (*dracam_move_view)(L->camera, 2880.0f);
            (*dracam_move_ipos)(L->camera, baron_x, baron_y + 15.0f, baron_z);

            new_eye_x = x - 60.0f;
            new_eye_y = y + 20.0f;
            (*dracam_move_pos)(L->camera, new_eye_x, new_eye_y, z);
            L->state = BARON_DEMO_TALK_WAIT_STEP;
            break;

        case BARON_DEMO_TALK_WAIT_STEP:
            if (!(*scenario_is_running)()) {
                L->timer = 0;
                L->state = BARON_DEMO_LEAVE_STEP;
            }
            break;

        case BARON_DEMO_LEAVE_STEP:
            if (L->timer == 1) {
                (*SdSet)(SD_FADE_OUT);
                (*SdSet)(0x17D);
                (*baron_leave)(L->baron);
            } else if (L->timer == 40) {
                (*SdSet)(0x124);
            } else if (L->timer == 80) {
                (*dracam_stop)(L->camera);
            } else if (L->timer == 100) {
                L->state = BARON_DEMO_END_STEP;
            }

            if (L->timer > 40 && L->timer < 80) {
                (*baron_get_pos)(L->baron, &baron_x, &baron_y, &baron_z);
                (*dracam_set_steps)(L->camera, 20.0f);
                (*dracam_move_ipos)(L->camera, baron_x - 50.0f, baron_y + 15.0f, baron_z);
            }
            break;

        case BARON_DEMO_END_STEP:
            (*flag_set)(SAVE_FLAG_BARON_DEMO_DONE);
            (*ene_talk_unlock_input)();
            g_cam_obj->hidden = 0;

            if (L->baron != NULL) {
                (*tsk_kill_with_children)(L->baron);
                L->baron = NULL;
            }

            if (L->camera != NULL) {
                (*tsk_kill_with_children)(L->camera);
                L->camera = NULL;
            }
            break;
    }

    if (L->camera != NULL) {
        (*dracam_copy_cam)(L->camera, node);
    }

    L->timer++;
}
