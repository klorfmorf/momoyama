#ifndef ENEMY_ENE_UTIL_2_H
#define ENEMY_ENE_UTIL_2_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

#define TALK_START_ANIM g_ene_mgr.buf05.fl
#define TALK_REPLY_ANIM g_ene_mgr.buf06.fl

#define Ethrow_speed    work.E.buf[6].fl
#define Ethrow_time     work.E.buf[7].fl

void ene_util_2_orbit(Task *task, unsigned short angle, Vec3f *center, Vec3f *axis);
void ene_util_2_rotate_about_axis(unsigned short angle, Vec3f *center, Vec3f *axis, Vec3f *point);
void ene_util_2_get_lean(unsigned short *rot, float length, float *xz, unsigned short *base);
void ene_util_2_lean_to_pl(Task *task, float length, int side);
void ene_util_2_tilt_more(Task *task, unsigned short angle);
void ene_util_2_throw_at(Task *task, float gravity, int frames, float x, float z, float y);
void ene_util_2_throw_at_pl(Task *task, float gravity, int frames, float y);
void ene_util_2_get_backdrop_pos(float *out, float *dir, float width, float height);
int ene_util_2_fade_in(Task *task);
int ene_util_2_fade_in_by(Task *task, unsigned char amount);
int ene_util_2_fade_out(Task *task);
int ene_util_2_fade_out_by(Task *task, unsigned char amount);
void ene_util_2_fade_create(Task *task, unsigned char r, unsigned char g, unsigned char b);
void ene_util_2_fade_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b,
                               unsigned char a);
void ene_util_2_cam_debug(AnimeCamera *key);
void ene_util_2_cam_debug_main(Task *task, Obj *obj);
Task *ene_util_2_effect_create(Task *parent, TaskFunc func, float x, float y, float z,
                               unsigned short rot_y);
void ene_util_2_lip_sync(Task *task, int style);
int ene_util_2_talk_anims(Task *task, int start_anim, int reply_anim);
int ene_util_2_talk_anims_locked(Task *task, int start_anim, int reply_anim);
void ene_util_2_talk_start(Task *task, ObjSolid *obj);
void ene_util_2_talk_wait(Task *task, ObjSolid *obj);
void ene_util_2_talk_end(Task *task, ObjSolid *obj);
Gfx *ene_util_2_scroll_dl_alloc(void);
Gfx *ene_util_2_scroll_dl_make(int mode, int r, int g, int b, int alpha, Gfx *dl, Gfx *gfx,
                               int tmem, unsigned int image, int fmt, int siz, unsigned int width,
                               unsigned int height, int s, int t, int s2, int t2, int cms, int cmt,
                               int masks, int maskt, int shifts, int shiftt);
int ene_util_2_scroll_dl_free(Task *task, Gfx *dl);
Gfx *ene_util_2_env_color_dl(ObjSolid *obj, int alpha, int r, int g, int b);
#ifdef EUROPE
void ene_util_2_set_anim(Task *task, int index, float scale, int loop);
#endif

extern Gfx g_ene_util_2_scroll_dl[];

#endif  // ENEMY_ENE_UTIL_2_H
