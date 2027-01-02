#ifndef SYS_OKUTANI_H
#define SYS_OKUTANI_H

#include "common.h"
#include "task.h"

#define Oseg_timer  work[3].b
#define Oseg_index  work[4].b
#define Oseg_frames work[5].fl

ObjSolid *okutani_add_solid(Task *task, unsigned int id, Gfx *gfx, float x, float y, float z,
                            unsigned short rot_x, unsigned short rot_y, unsigned short rot_z,
                            float scale_x, float scale_y, float scale_z, unsigned short wave0,
                            unsigned short wave1);
void okutani_copy_solid_transform(ObjSolid *src, ObjSolid *dst);
int okutani_rand(int range);
int okutani_rand_bool(void);
Gfx *okutani_set_prim_color(Task *task, Gfx *dl, int r, int g, int b, int a);
Gfx *okutani_set_prim_color_2(Task *task, Gfx *dl, int r, int g, int b, int a);
Gfx *okutani_set_env_color(Task *task, Gfx *dl, int r, int g, int b, int a);
Gfx *okutani_set_env_color_2(Task *task, Gfx *dl, int r, int g, int b, int a);
Gfx *okutani_set_prim_env_color(Task *task, Gfx *dl, int prim_r, int prim_g, int prim_b, int prim_a,
                                int env_r, int env_g, int env_b, int env_a);
void okutani_set_anim(ObjSolid *obj, unsigned int id, unsigned char frame_count,
                      unsigned short wave_no);
void okutani_init_tex_anim(ObjSolid *obj, unsigned int *images, int i);
int okutani_step_tex_anim(ObjSolid *obj, unsigned int *images, int i, unsigned char count,
                          unsigned char delay);
void okutani_set_tex_anim_frame(ObjSolid *obj, unsigned int *images, int i, unsigned char frame);
unsigned short okutani_angle_to(float x1, float y1, float x2, float y2);
int okutani_set_vel(float speed, unsigned short pitch, unsigned short yaw, Task *task);
int okutani_set_vel_to(float length, float x, float y, float z, Task *task);
int okutani_calc_vel_to(float length, float x, float y, float z, float *out_x, float *out_y,
                        float *out_z);
int okutani_polar_to_xy(float radius, unsigned short angle, float *out_cos, float *out_sin);
int okutani_polar_to_xyz(float radius, unsigned short yaw, unsigned short pitch, float *out_x,
                         float *out_y, float *out_z);
int okutani_set_solid_polar(float radius, unsigned short yaw, unsigned short pitch, ObjSolid *obj);
int okutani_rotate_xz(unsigned short angle, float x, float z, float *out_x, float *out_z);
int okutani_rotate_xyz(unsigned short rot_x, unsigned short rot_y, unsigned short rot_z, float *x,
                       float *y, float *z);
unsigned short okutani_solid_pitch_to(float y, float z, ObjSolid *obj);
unsigned short okutani_solid_yaw_to(float x, float z, ObjSolid *obj);
unsigned short okutani_solid_roll_to(float x, float y, ObjSolid *obj);
unsigned short okutani_roll_to(float x1, float y1, float x2, float y2);
unsigned short okutani_pitch_to(float x1, float y1, float x2, float y2);
unsigned short okutani_yaw_to(float x1, float y1, float x2, float y2);
void okutani_turn_solid_to(float x, float y, float z, ObjSolid *obj);
void okutani_pitch_yaw_to(float x1, float y1, float z1, float x2, float y2, float z2,
                          unsigned short *pitch, unsigned short *yaw);
void okutani_reverse_pitch_yaw(unsigned short *pitch, unsigned short *yaw);
float okutani_task_dist(Task *a, Task *b);
float okutani_solid_dist(ObjSolid *a, ObjSolid *b);
float okutani_solid_dist_xz(ObjSolid *a, ObjSolid *b);
float okutani_dist(float x1, float y1, float z1, float x2, float y2, float z2);
void okutani_align_solid(ObjSolid *obj, float x, float y, float z, unsigned short roll);
int okutani_create_kiran(Task *parent, float x, float y, float z, float growth, float scale,
                         unsigned char priority, unsigned char priority_2);
void okutani_kiran_main(Task *task, ObjSolid *obj);
void okutani_set_kiran_alpha(Task *task, unsigned char alpha);

extern Gfx g_okutani_kiran_dl[];
extern int g_okutani_rand_state[4];

#endif  // SYS_OKUTANI_H
