#ifndef SYS_MATH_H
#define SYS_MATH_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

void math_copy_transform(ObjSolid *dst, ObjSolid *src);
void math_copy_pos(ObjSolid *dst, ObjSolid *src);
void math_add_pos(ObjSolid *dst, ObjSolid *src);
unsigned short math_atan2(float y, float x);
float math_project_to_view(AnimeCamera *camera, float x, float y, float z, float *view_x,
                           float *view_y);
float math_project_to_screen(AnimeCamera *camera, float x, float y, float z, float *screen_x,
                             float *screen_y);
unsigned short math_slide_along(Vec3f *out, Vec3f *v, Vec3f *dir, Vec3f *target, float scale);
int math_move_onto_plane(Vec3f *out, Vec3f *v, Vec3f *dir, Vec3f *target, float scale);
int math_angle_to_point(ObjSolid *obj, Vec3f *dir, float x, float y, float z);
int math_tilt_vector(Vec3f *v, float x, float y, float z, unsigned short angle);
int math_normalize(Vec3f *v);
int math_world_to_dir(Vec3f *in, Vec3f *out, Vec3f *dir);
int math_dir_to_world(Vec3f *in, Vec3f *out, Vec3f *dir);
int math_plane_to_world(Vec3f *in, Vec3f *out, Vec3f *dir);
int math_world_to_plane(Vec3f *in, Vec3f *out, Vec3f *dir);
unsigned short math_rand(int range);
void math_tilt_rotation(unsigned short *rot, Vec3f *dir, unsigned short angle_x,
                        unsigned short angle_y, unsigned short angle_z);
void math_tilt_rotation_pos_z(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                              float sin1, float cos1, float sin2, float cos2, float sin3,
                              float cos3);
void math_tilt_rotation_neg_z(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                              float sin1, float cos1, float sin2, float cos2, float sin3,
                              float cos3);
void math_tilt_rotation_any(unsigned short *rot, float y, float length, float z_sin, float z_cos,
                            float sin1, float cos1, float sin2, float cos2, float sin3, float cos3,
                            Vec3f *dir, float dir_len, float sign);
void math_solid_to_mtx(float m[4][4], ObjSolid *obj);
void math_solid_to_inverse_mtx(float m[4][4], ObjSolid *obj);
void math_mtx_scale(float m[4][4], float x, float y, float z);
void math_mtx_translate(float m[4][4], float x, float y, float z);
void math_mtx_rotate(float (*mf)[4], unsigned short rx, unsigned short ry, unsigned short rz);
void math_mtx_rotate_inverse(float (*mf)[4], unsigned short rx, unsigned short ry,
                             unsigned short rz);
void math_mtx_rotate_x(float m[4][4], unsigned short angle);
void math_mtx_rotate_y(float m[4][4], unsigned short angle);
void math_mtx_rotate_z(float m[4][4], unsigned short angle);
void math_mtx_transform(float m[4][4], float x, float y, float z, unsigned short rot_x,
                        unsigned short rot_y, unsigned short rot_z, float scale_x, float scale_y,
                        float scale_z);
void math_mtx_transform_inverse(float m[4][4], float x, float y, float z, unsigned short rot_x,
                                unsigned short rot_y, unsigned short rot_z, float scale_x,
                                float scale_y, float scale_z);
void math_mtx_decompose(float *x, float *y, float *z, unsigned short *rot_x, unsigned short *rot_y,
                        unsigned short *rot_z, float *scale_x, float *scale_y, float *scale_z,
                        float m[4][4]);
void math_mtx_get_rotation(unsigned short *rot_x, unsigned short *rot_y, unsigned short *rot_z,
                           float length, float m[4][4]);
void math_mtx_multiply(float a[4][4], float b[4][4]);
void math_mtx_to_fixed(float mf[4][4], Mtx *m);
void math_pick_nearest_rotation(unsigned short *x, unsigned short *y, unsigned short *z,
                                unsigned short tx, unsigned short ty, unsigned short tz);
void math_flip_rotation(unsigned short *x, unsigned short *y, unsigned short *z);

extern unsigned short g_math_solid_rx;
extern unsigned short g_math_solid_ry;
extern unsigned short g_math_solid_rz;
extern int g_math_rand_state;

#endif  // SYS_MATH_H
