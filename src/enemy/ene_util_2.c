/*
 * Author: Osamu Maruyama
 */

#include "enemy/ene_util_2.h"
#include "douchu/pl_init.h"
#include "enemy/ene_common.h"
#include "enemy/ene_move.h"
#include "enemy/ene_spawn.h"
#include "enemy/ene_talk.h"
#include "enemy/ene_util.h"
#include "sys/amem.h"
#include "sys/fade.h"
#include "sys/gfx_data.h"
#include "sys/math.h"
#include "sys/obj.h"
#include "sys/obj_alloc.h"
#include "sys/scenario.h"
#include "sys/solid_atari.h"
#include "sys/sys.h"
#include "sys/trig.h"
#include "sys/tsk.h"

void ene_util_2_orbit(Task *task, unsigned short angle, Vec3f *center, Vec3f *axis)
{
    Vec3f pos;
    Vec3f up;
    unsigned short rot[3];
    Vec3f origin = { 0.0f, 0.0f, 0.0f };
    ObjSolid *model = (ObjSolid *)task->obj_head;

    pos.x = model->tx;
    pos.y = model->ty;
    pos.z = model->tz;

    ene_util_2_rotate_about_axis(angle, center, axis, &pos);
    model->tx = pos.x;
    model->ty = pos.y;
    model->tz = pos.z;

    VEC3F_SET(up, 0.0f, 1.0f, 0.0f);
    solid_atari_rotate(model->rx, model->ry, model->rz, &up.x, &up.y, &up.z);
    ene_util_2_rotate_about_axis(angle, &origin, axis, &up);
    math_tilt_rotation(rot, &up, 0, 0, 0);

    model->rx = rot[0] & ANGLE_MASK;
    model->ry = rot[1] & ANGLE_MASK;
    model->rz = rot[2] & ANGLE_MASK;
}

void ene_util_2_rotate_about_axis(unsigned short angle, Vec3f *center, Vec3f *axis, Vec3f *point)
{
    float x;
    float y;
    float z;
    float u;
    float v;
    float w;
    float dir[3];
    unsigned short yaw;
    unsigned short pitch;

    dir[0] = axis->x;
    dir[1] = axis->y;
    dir[2] = axis->z;
    math_normalize((Vec3f *)dir);

    if (dir[0] == 0.0f && dir[2] == 0.0f) {
        yaw = 0;
        pitch = 0;
    } else {
        if (dir[0] / sqrtf(dir[0] * dir[0] + dir[2] * dir[2]) == 1.0) {
            yaw = 0x100;
        } else {
            yaw = ene_move_atan2(dir[0], dir[2]);
        }

        if (dir[1] == 1.0) {
            pitch = 0;
        } else {
            pitch = ene_move_atan2(sqrtf(dir[0] * dir[0] + dir[2] * dir[2]), dir[1]);
        }
    }

    x = point->x - center->x;
    y = point->y - center->y;
    z = point->z - center->z;
    u = x * trig_cos(0x400 - yaw) + trig_sin(0x400 - yaw) * z;
    v = x * trig_sin(0x400 - pitch) * trig_sin(0x400 - yaw) + y * trig_cos(0x400 - pitch)
      - z * trig_sin(0x400 - pitch) * trig_cos(0x400 - yaw);
    w = -x * trig_cos(0x400 - pitch) * trig_sin(0x400 - yaw) + y * trig_sin(0x400 - pitch)
      + z * trig_cos(0x400 - pitch) * trig_cos(0x400 - yaw);
    x = u * trig_cos(angle) + trig_sin(angle) * w;
    y = v;
    z = -u * trig_sin(angle) + trig_cos(angle) * w;
    u = x * trig_cos(yaw) + y * trig_sin(pitch) * trig_sin(yaw)
      + z * trig_cos(pitch) * trig_sin(yaw);
    v = y * trig_cos(pitch) - z * trig_sin(pitch);
    w = -x * trig_sin(yaw) + y * trig_sin(pitch) * trig_cos(yaw)
      + z * trig_cos(pitch) * trig_cos(yaw);
    x = center->x + u;
    y = center->y + v;
    z = center->z + w;

    point->x = x;
    point->y = y;
    point->z = z;
}

void ene_util_2_get_lean(unsigned short *rot, float length, float *xz, unsigned short *base)
{
    Vec3f dir;
    float sq;

    dir.x = xz[0];
    sq = xz[0] * xz[0] + xz[1] * xz[1];
    if (sq < length * length) {
        dir.y = sqrtf(length * length - sq);
        dir.z = xz[1];
        math_normalize(&dir);
        math_tilt_rotation(rot, &dir, base[0], base[1], base[2]);
        PRINTF(("nx %f ny %f nz %f\n", dir.x, dir.y, dir.z));
        PRINTF(("rx %x ry %x rz %x\n", rot[0], rot[1], rot[2]));
    }
}

void ene_util_2_lean_to_pl(Task *task, float length, int side)
{
    float xz[3];
    unsigned short base[3] = { 0, 0, 0 };
    unsigned short rot[3];
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (side == 0) {
        xz[0] = task->Eplayer->tx - model->tx;
        xz[1] = task->Eplayer->tz - model->tz;
    }

    if (side == 1) {
        xz[0] = model->tx - task->Eplayer->tx;
        xz[1] = model->tz - task->Eplayer->tz;
    }

    ene_util_2_get_lean(rot, length, xz, base);
    model->rx = rot[0] & ANGLE_MASK;
    model->rz = rot[2] & ANGLE_MASK;
}

void ene_util_2_tilt_more(Task *task, unsigned short angle)
{
    Vec3f up = { 0.0f, 1.0f, 0.0f };
    Vec3f origin = { 0.0f, 0.0f, 0.0f };
    Vec3f side;
    unsigned short rot[3];
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (model->rx != 0 || model->rz != 0) {
        solid_atari_rotate(model->rx, model->ry, model->rz, &up.x, &up.y, &up.z);
        VEC3F_SET(side, -up.z, 0.0f, up.x);
        ene_util_2_rotate_about_axis(angle, &origin, &side, &up);
        math_tilt_rotation(rot, &up, 0, 0, 0);
        model->rx = rot[0] & ANGLE_MASK;
        model->rz = rot[2] & ANGLE_MASK;
    }
}

void ene_util_2_throw_at(Task *task, float gravity, int frames, float x, float z, float y)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;
    float dist;
    unsigned short angle;

    if (task->Ethrow_time == 0.0) {
        dist = sqrtf(SQ(model->tx - x) + SQ(model->tz - z));
        angle = ene_move_atan2(x - model->tx, z - model->tz);
        task->Ethrow_speed = sqrtf(gravity * dist) - y / 50.0f;
        task->Evx = task->Ethrow_speed * trig_cos(0x80) * trig_sin(angle) / frames;
        task->Evz = task->Ethrow_speed * trig_cos(0x80) * trig_cos(angle) / frames;
    }

    model->ty = task->Ethrow_speed * (task->Ethrow_time * 2) * trig_sin(0x80)
              - SQ(task->Ethrow_time * 2) * gravity / 2 + y;
    task->Ethrow_time += 1.0 / frames;
}

void ene_util_2_throw_at_pl(Task *task, float gravity, int frames, float y)
{
    ene_util_2_throw_at(task, gravity, frames, task->Eplayer->tx, task->Eplayer->tz, y);
}

void ene_util_2_get_backdrop_pos(float *out, float *dir, float width, float height)
{
    unsigned short pitch;
    unsigned short yaw;

    if (dir[0] == 0.0f && dir[2] == 0.0f) {
        yaw = 0;
    } else {
        yaw = ene_move_atan2(dir[0], dir[2]) & ANGLE_MASK;
    }

    pitch = ene_move_atan2(dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2]));
    out[0] = width - width / 1024 * yaw;
    pitch &= 0x3FF;

    if (pitch <= 0x100) {
        out[1] = height / 2 - (height / 4 - height / 4 / 256 * pitch);
    } else {
        out[1] = height / 2 - (height / 4 + height / 4 / 256 * (0x400 - pitch));
    }
}

int ene_util_2_fade_in(Task *task)
{
#ifdef EUROPE
    return ene_util_2_fade_in_by(task, 19);
#else
    return ene_util_2_fade_in_by(task, 16);
#endif
}

int ene_util_2_fade_in_by(Task *task, unsigned char amount)
{
    ObjSprite *fade = g_sys->color_fade;
    int alpha;

    if (fade != NULL) {
        alpha = fade->a - amount;
        if (alpha > 0) {
            fade->a = alpha;
            return 1;
        }

        fade->a = 0;
        (*obj_alloc_free_from)(task, &g_sys->color_fade->header, 1);
        return 0;
    }
}

int ene_util_2_fade_out(Task *task)
{
    return ene_util_2_fade_out_by(task, 16);
}

int ene_util_2_fade_out_by(Task *task, unsigned char amount)
{
    ObjSprite *fade = g_sys->color_fade;
    int alpha;

    if (fade != NULL) {
        alpha = fade->a + amount;
        if (alpha < 0xFF) {
            fade->a = alpha;
            return 1;
        }

        fade->a = 0xFF;
        return 0;
    }
}

void ene_util_2_fade_create(Task *task, unsigned char r, unsigned char g, unsigned char b)
{
    (*fade_create_color)(task);
    g_sys->color_fade->r = r;
    g_sys->color_fade->g = g;
    g_sys->color_fade->b = b;
    g_sys->color_fade->a = 0;
}

void ene_util_2_fade_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b,
                               unsigned char a)
{
    g_sys->color_fade->r = r;
    g_sys->color_fade->g = g;
    g_sys->color_fade->b = b;
    g_sys->color_fade->a = a;
}

void ene_util_2_cam_debug(AnimeCamera *key)
{
    if (g_sys->controller[1].btn_held_down & R_CBUTTONS) {
        key->fovy += 2;
    }
    if (g_sys->controller[1].btn_held_down & L_CBUTTONS) {
        key->fovy -= 2;
    }

    if (g_sys->controller[1].btn_pressed & D_CBUTTONS) {
        PRINTF(("(*dracam_set_view)(L->cam,0x%x);\n(*dracam_set_pos)(L->cam,%d,%d,%d);\n"
                "(*dracam_set_ipos)(L->cam,%d,%d,%d);\n",
                key->fovy, (int)key->eye.x, (int)key->eye.y, (int)key->eye.z, (int)key->at.x,
                (int)key->at.y, (int)key->at.z));
    }
}

void ene_util_2_cam_debug_main(Task *task, Obj *obj)
{
    (*ene_util_2_cam_debug)((AnimeCamera *)(g_cam_obj->AModel & ANIME_REF_MASK));
}

Task *ene_util_2_effect_create(Task *parent, TaskFunc func, float x, float y, float z,
                               unsigned short rot_y)
{
    Task *task = (*tsk_create_model_last_from)(parent, func, 0, g_gfx_data_lit_tex_edge_dl, 0.0f,
                                               1.0f, 0.0f, 0, 0, 0, 1.0f, 1.0f, 1.0f, 0, 0);
    ObjSolid *model;

    if (task == NULL) {
        PRINTF(("effect work over.\n"));
        return task;
    }

    model = (ObjSolid *)task->obj_head;
    model->tx = x;
    model->ty = y;
    model->tz = z;
    model->ry = rot_y;
    model->sx = model->sy = model->sz = 0.1f;

    (*tsk_chg_before_for)(task, ene_util_before);
    (*tsk_chg_after_for)(task, ene_util_after);
    return task;
}

void ene_util_2_lip_sync(Task *task, int style)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    if (scenario_get_last_char(style) != -1) {
        model->ani_tm = (float)task->Etalk_speed * 3;
    } else {
        model->ani_tm = (float)task->Etalk_speed * 1;
    }
}

int ene_util_2_talk_anims(Task *task, int start_anim, int reply_anim)
{
    TALK_START_ANIM = start_anim;
    TALK_REPLY_ANIM = reply_anim;

    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    ene_talk_save_model(task);
    task->Evx = task->Evy = task->Evz = 0.0f;
    ene_talk_set_anim(task, TALK_START_ANIM, 0.5f, 1);
    ENE_TALK_SEQUENCE(task, turn_to_player, ene_util_2_talk_start);

    return 1;
}

int ene_util_2_talk_anims_locked(Task *task, int start_anim, int reply_anim)
{
    ObjSolid *model;

    if (ene_talk_get_talker(task) == NULL) {
        return 0;
    }

    TALK_START_ANIM = start_anim;
    TALK_REPLY_ANIM = reply_anim;
    g_sys->event_input_locked = 1;
    task->Etalk_resume = task->exec[1];
    model = (ObjSolid *)task->obj_head;
    g_ene_mgr.talk_angle = model->ry;
    task->Evx = task->Evy = task->Evz = 0.0f;
    ene_talk_set_anim(task, 0, 0.5f, 1);

    ENE_TALK_SEQUENCE(task, turn_to_player, ene_board_talk_tsk);
    return 1;
}

void ene_util_2_talk_start(Task *task, ObjSolid *obj)
{
    Task *talker = task->Etalker;

    if (talker->Ptalk_fg == 3) {
        talker->Ptalk_fg = 4;
        ene_talk_set_anim(task, TALK_REPLY_ANIM, 0.5f, 1);
        scTalkStartPl(task->Emessage, talker == g_pl_1 ? 1 : 2);
        tsk_chg(ene_util_2_talk_wait);
    }
}

void ene_util_2_talk_wait(Task *task, ObjSolid *obj)
{
    if (scenario_is_running() == 0) {
        task->Eflags_0c &= ~ENE_STATE_TALKING;
        task->Eflags_0c &= ~ENE_STATE_CAN_TALK;
        g_sys->pl_attach_task = NULL;
        task->Estep_angle = g_ene_mgr.talk_angle;

        obj->AModel = g_ene_mgr.talk_model;
        obj->ani_tm = g_ene_mgr.talk_speed;
        obj->ani_fg = g_ene_mgr.talk_ani_fg;
        obj->time = 0.0f;

        if (g_ene_mgr.buf07.fl == 0.0f) {
            ENE_TALK_SEQUENCE(task, ene_talk_turn_back, ene_util_2_talk_end);
        } else if (g_ene_mgr.buf07.fl == 1.0f) {
            tsk_chg(ene_util_2_talk_end);
        }
    } else {
        ene_talk_lip_sync(task);
    }
}

void ene_util_2_talk_end(Task *task, ObjSolid *obj)
{
    task->Eflags_0c |= ENE_STATE_CAN_TALK | ENE_STATE_TALK_ENDED;
    tsk_chg(task->Etalk_resume);
}

Gfx *ene_util_2_scroll_dl_alloc(void)
{
    Gfx *gfx = (*amem_alloc)(g_sys->memory_blocks, 20 * sizeof(Gfx));

    if (gfx == NULL) {
        PRINTF(("SCROLL DISPLAY_LIST: No memory.\n"));
        return gfx;
    }

    gSPEndDisplayList(gfx);
    (*osWritebackDCache)(gfx, 17 * sizeof(Gfx));
    return gfx;
}

Gfx *ene_util_2_scroll_dl_make(int mode, int r, int g, int b, int alpha, Gfx *dl, Gfx *gfx,
                               int tmem, unsigned int image, int fmt, int siz, unsigned int width,
                               unsigned int height, int s, int t, int s2, int t2, int cms, int cmt,
                               int masks, int maskt, int shifts, int shiftt)
{
    Gfx *list = gfx;

    gSPDisplayList(list++, dl);
    gDPSetPrimColor(list++, 0, 0, r, g, b, alpha);
    GDP_LOAD_SCROLLED_BLOCK(list++, image, 0, G_TX_RENDERTILE, G_IM_FMT_RGBA, G_IM_SIZ_16b, width,
                            height, s, t, cms, cmt, masks, maskt, shifts, shiftt);

    if (mode == 2) {
        GDP_LOAD_SCROLLED_BLOCK(list++, image, tmem, G_TX_RENDERTILE + 1, G_IM_FMT_RGBA,
                                G_IM_SIZ_16b, width, height, s2, t2, cms, cmt, masks, maskt, shifts,
                                shiftt);
    }

    gSPEndDisplayList(list++);
    (*osWritebackDCache)(gfx, list - gfx);
    return list;
}

int ene_util_2_scroll_dl_free(Task *task, Gfx *dl)
{
    ObjSolid *model = (ObjSolid *)task->obj_head;

    model->AModel = 0;
    PRINTF(("free scroll displaylist\n"));
    (*amem_free)(g_sys->memory_blocks, dl);
}

Gfx *ene_util_2_env_color_dl(ObjSolid *obj, int alpha, int r, int g, int b)
{
    Gwords *start = (Gwords *)obj->work;
    Gwords *dl = start;

    gSPDisplayList(dl++, g_ene_move_xlu_dl);
    gDPSetEnvColor(dl++, r, g, b, alpha);
    gSPEndDisplayList(dl++);
    (*osWritebackDCache)(start, (unsigned int)start - (unsigned int)dl);

    return (Gfx *)start;
}

// Defined here to match the order of .data
Gfx g_ene_util_2_lit_dl[] = {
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
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING
                          | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsDPSetRenderMode(AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_OPA
                          | FORCE_BL | GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA),
                      AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_OPA
                          | FORCE_BL | GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetEnvColor(0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx g_ene_util_2_scroll_dl[] = {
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
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING
                          | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_LIGHTING),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                       PRIMITIVE, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsSPEndDisplayList(),
};

#ifdef EUROPE
void ene_util_2_set_anim(Task *task, int index, float scale, int loop)
{
    (*ene_util_set_anim)(task, index, scale * 6.0f / 5.0f, loop);
}
#endif
