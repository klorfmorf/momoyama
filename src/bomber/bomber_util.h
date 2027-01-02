#ifndef BOMBER_BOMBER_UTIL_H
#define BOMBER_BOMBER_UTIL_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"

typedef struct BomberSegStepSolidWork {
    struct {
        /* 0x00 */ unsigned int base;
        /* 0x04 */ unsigned char frame;
        /* 0x05 */ unsigned char count;
        /* 0x06 */ unsigned char timer;
        /* 0x07 */ unsigned char delay;
    } step[2];
} BomberSegStepSolidWork;  // size = 0x10

#define BOMBER_SEG_STEP_SOLID_WORK(obj)   ((BomberSegStepSolidWork *)(obj)->work)

#define BOMBER_SEG_STEP_BASE(obj, index)  (((WorkBuf *)(obj)->work)[(index) * 2].u)
#define BOMBER_SEG_STEP_FRAME(obj, index) (((WorkBuf *)(obj)->work)[(index) * 2 + 1].b0)
#define BOMBER_SEG_STEP_COUNT(obj, index) (((WorkBuf *)(obj)->work)[(index) * 2 + 1].b1)
#define BOMBER_SEG_STEP_TIMER(obj, index) (((WorkBuf *)(obj)->work)[(index) * 2 + 1].b2)
#define BOMBER_SEG_STEP_DELAY(obj, index) (((WorkBuf *)(obj)->work)[(index) * 2 + 1].b3)

void bomber_util_create_course(BomberGame *game);
void bomber_util_add_tile(Task *task, unsigned int addr, float z, unsigned short wave);
float bomber_util_get_ground_y(float z, float margin);
float bomber_util_get_ground_y_scaled(float z, float margin);
void bomber_util_create_cam(BomberGame *game);
void bomber_util_cam_save_dist(BomberGame *game);
void bomber_util_cam_follow(BomberGame *game);
void bomber_util_cam_shake(BomberGame *game);
void bomber_util_set_pl_pitch(Task *task, BomberGame *game);
void bomber_util_cam_update(BomberGame *game);
unsigned short bomber_util_cam_get_slope(BomberGame *game);
void bomber_util_cam_set_eye_offset(BomberGame *game);
void bomber_util_cam_set_eye(BomberGame *game);
void bomber_util_create_backdrop(BomberGame *game);
void bomber_util_create_lights(BomberGame *game);
void bomber_util_add_light(Task *task, BomberLight *light);
unsigned char bomber_util_get_faded(unsigned char value, short level, short length,
                                    unsigned char mode);
void bomber_util_create_shots(BomberGame *game);
void bomber_util_create_enemies(BomberGame *game);
void bomber_util_create_balls(BomberGame *game);
void bomber_util_create_props(BomberGame *game);
void bomber_util_create_bigs(BomberGame *game);
void bomber_util_create_effects(BomberGame *game);
void bomber_util_create_hit(BomberGame *game);
void bomber_util_create_gauge(BomberGame *game);
short bomber_util_stick_to_step(short value, unsigned short dead, unsigned short max,
                                unsigned short steps);
int bomber_util_get_scroll_speed(BomberGame *game, float z);
float bomber_util_stick_to_pos(BomberGame *game, short value);
float bomber_util_step_to_pos(BomberGame *game, int step);
void bomber_util_steer(Task *task, BomberGame *game);
void bomber_util_steer_by_stick(Task *task, BomberGame *game, short stick_x, short stick_y);
int bomber_util_stick_to_speed(short value);
int bomber_util_step_to_speed(int step);
int bomber_util_stick_to_lane_dir(int current, short value);
int bomber_util_step_to_lane_dir(int current, int step);
void bomber_util_splash(Task *task, BomberGame *game);
unsigned short bomber_util_get_slope_angle(float from, float to);
int bomber_util_is_out(Task *task);
void bomber_util_place_models(Task *task);
unsigned char bomber_util_get_depth_pri(float z, Task *task);
void bomber_util_set_depth_pri(float z, Task *task);
void bomber_util_seg_anim_start(ObjSolid *obj, unsigned int *images, unsigned char index,
                                unsigned char count, unsigned char delay,
                                unsigned char *default_delay, unsigned short wave_no,
                                unsigned char seg);
unsigned char bomber_util_seg_anim_step(ObjSolid *obj, unsigned int *images, short index,
                                        unsigned char *delay, unsigned char seg);
void bomber_util_seg_anim_load(ObjSolid *obj, unsigned int image, unsigned char index,
                               unsigned short wave_no, unsigned char seg);
float bomber_util_get_pl_dist(Task *task, unsigned char along_z);
unsigned char bomber_util_get_pl_lane(Task *task);
float bomber_util_get_dist_to_front(Task *task);
Task *bomber_util_create_burst(Task *task, Task *burst, float size, unsigned char count,
                               unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                               float x, float y, float z, float speed, unsigned short yaw_range,
                               unsigned short yaw, unsigned short pitch_range,
                               unsigned short pitch);
Gfx *bomber_util_alloc_dl(Task *task);
void bomber_util_free_dl(Task *task, ObjSolid *obj);
void bomber_util_set_water_pri(Task *task, ObjSolid *obj);

extern unsigned short *g_bomber_util_waves[4];

#endif  // BOMBER_BOMBER_UTIL_H
