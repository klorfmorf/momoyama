#ifndef SYS_DRACAM_H
#define SYS_DRACAM_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"
#include "sys/spline.h"

#define DRACAM_MOVING_POS_X  0x01
#define DRACAM_MOVING_POS_Y  0x02
#define DRACAM_MOVING_POS_Z  0x04
#define DRACAM_MOVING_IPOS_X 0x08
#define DRACAM_MOVING_IPOS_Y 0x10
#define DRACAM_MOVING_IPOS_Z 0x20
#define DRACAM_MOVING_VIEW   0x40
#define DRACAM_STEP(value, target, speed)            \
    if (1e-05 < (speed)) {                           \
        if (ABS_DIFF((target), (value)) < (speed)) { \
            (value) = (target);                      \
            (speed) = 0.0f;                          \
        } else if ((target) < (value)) {             \
            (value) -= (speed);                      \
        } else {                                     \
            (value) += (speed);                      \
        }                                            \
    }

typedef struct DracamWork {
    /* 0x00 */ unsigned char shake_timer;
    /* 0x01 */ unsigned char shake_period;
    /* 0x02 */ unsigned char pad_02[2];
    /* 0x04 */ float shake_x;
    /* 0x08 */ float shake_y;
    /* 0x0C */ float shake_z;
    /* 0x10 */ AnimeCam *camera;
    /* 0x14 */ float steps;
    /* 0x18 */ float fovy;
    /* 0x1C */ float fovy_target;
    /* 0x20 */ float fovy_speed;
    /* 0x24 */ float eye_x;
    /* 0x28 */ float eye_y;
    /* 0x2C */ float eye_z;
    /* 0x30 */ float at_x;
    /* 0x34 */ float at_y;
    /* 0x38 */ float at_z;
    /* 0x3C */ float eye_x_target;
    /* 0x40 */ float eye_x_speed;
    /* 0x44 */ float eye_z_target;
    /* 0x48 */ float eye_z_speed;
    /* 0x4C */ float eye_y_target;
    /* 0x50 */ float eye_y_speed;
    /* 0x54 */ float at_x_target;
    /* 0x58 */ float at_x_speed;
    /* 0x5C */ float at_z_target;
    /* 0x60 */ float at_z_speed;
    /* 0x64 */ float at_y_target;
    /* 0x68 */ float at_y_speed;
    /* 0x6C */ short path_frame;
    /* 0x6E */ short path_frames;
    /* 0x70 */ SplinePath *path;
} DracamWork;  // size = 0x74

#define DRACAM_WORK(task) ((DracamWork *)(task)->work.words)

typedef struct DemoLightWork {
    /* 0x00 */ float steps;
    /* 0x04 */ float dir_x;
    /* 0x08 */ float dir_x_target;
    /* 0x0C */ float dir_x_speed;
    /* 0x10 */ float dir_y;
    /* 0x14 */ float dir_z_target;
    /* 0x18 */ float dir_z_speed;
    /* 0x1C */ float dir_z;
    /* 0x20 */ float dir_y_target;
    /* 0x24 */ float dir_y_speed;
    /* 0x28 */ float r;
    /* 0x2C */ float r_target;
    /* 0x30 */ float r_speed;
    /* 0x34 */ float g;
    /* 0x38 */ float g_target;
    /* 0x3C */ float g_speed;
    /* 0x40 */ float b;
    /* 0x44 */ float b_target;
    /* 0x48 */ float b_speed;
    /* 0x4C */ float ambient_r;
    /* 0x50 */ float ambient_r_target;
    /* 0x54 */ float ambient_r_speed;
    /* 0x58 */ float ambient_g;
    /* 0x5C */ float ambient_g_target;
    /* 0x60 */ float ambient_g_speed;
    /* 0x64 */ float ambient_b;
    /* 0x68 */ float ambient_b_target;
    /* 0x6C */ float ambient_b_speed;
    /* 0x70 */ signed char light_dir[3];
    /* 0x73 */ unsigned char light_col[3];
    /* 0x76 */ unsigned char ambient_col[3];
    /* 0x79 */ unsigned char pad_79[27];
} DemoLightWork;  // size = 0x94

#define DEMO_LIGHT_WORK(task) ((DemoLightWork *)(task)->work.words)

void dracam_hide_pl_cam(void);
void dracam_show_pl_cam(void);
void dracam_hide_stage_light(void);
void dracam_show_stage_light(void);
void dracam_main(Task *task, Obj *obj);
Task *dracam_destroy(Task *task);
int dracam_is_moving(Task *task);
void dracam_stop(Task *task);
void dracam_set_steps(Task *task, float steps);
void dracam_move_view(Task *task, float target);
void dracam_set_view(Task *task, int value);
void dracam_move_pos(Task *task, float x, float y, float z);
void dracam_set_shake(Task *task, int period, float x, float y, float z);
void dracam_move_pos_path(Task *task, int count, Vec3f *points, float tension, short steps);
void dracam_move_ipos(Task *task, float x, float y, float z);
void dracam_move_ipos_xz(Task *task, float x, float z);
void dracam_move_ipos_y(Task *task, float y);
void dracam_set_pos(Task *task, float x, float y, float z);
void dracam_set_pos_y(Task *task, float y);
void dracam_get_pos(Task *task, float *x, float *y, float *z);
void dracam_set_ipos(Task *task, float x, float y, float z);
void dracam_set_ipos_y(Task *task, float y);
void dracam_get_ipos(Task *task, float *x, float *y, float *z);
void dracam_set_cam(Task *task, AnimeCam *key);
void dracam_copy_cam(Task *task, AnimeCam *out);
AnimeCam *dracam_get_cam(Task *task);
Task *dracam_create(Task *task, int priority);
void dralig_main(Task *task, Obj *obj);
void dralig_set_steps(Task *task, float steps);
void dralig_set_dir(Task *task, float x, float y, float z);
void dralig_set_color(Task *task, unsigned char r, unsigned char g, unsigned char b);
void dralig_set_ambient(Task *task, unsigned char r, unsigned char g, unsigned char b);
void dralig_hide(Task *task);
void dralig_move_dir(Task *task, float x, float y, float z);
void dralig_move_color(Task *task, unsigned char r, unsigned char g, unsigned char b);
void dralig_move_ambient(Task *task, unsigned char r, unsigned char g, unsigned char b);
Task *dralig_create(Task *task, int priority);

#endif  // SYS_DRACAM_H
