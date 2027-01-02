#ifndef DOUCHU_CAM_LOOK_H
#define DOUCHU_CAM_LOOK_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"

typedef struct LookLimits {
    /* 0x0 */ unsigned short pitch_low;
    /* 0x2 */ unsigned short pitch_high;
    /* 0x4 */ unsigned short yaw_limit;
    /* 0x6 */ unsigned short back_pitch;
    /* 0x8 */ unsigned short back_low;
    /* 0xA */ unsigned short back_high;
    /* 0xC */ unsigned short back_yaw;
} LookLimits;  // size = 0xE

#define Olook_yaw         work[0].hu0
#define Olook_pitch       work[0].hu1
#define Ostart_view_x     work[1].fl
#define Ostart_view_y     work[2].fl
#define Ostart_view_z     work[3].fl
#define Ostart_yaw        work[4].hu0
#define Ostart_look_scale work[4].hu1

void cam_look_after(Task *task, ObjSolid *obj);
void cam_look_key_orbit(Task *task, unsigned short angle, float offset, float depth);
void cam_look_check_btns(Task *task, AnimeCamera *key);
int cam_look_joy_cam_is_allowed(Task *task);
void cam_look_joy_cam_enter(Task *task);
void cam_look_joy_cam_exit(Task *task);
void cam_look_turn_pl_objs(Task *task, AnimeCamera *key);
void cam_look_joy_cam_show_model(void);
void cam_look_joy_cam_get_angles(unsigned short *yaw, unsigned short *pitch);
void cam_look_joy_cam_ease_angles(unsigned short yaw, unsigned short pitch);
void cam_look_joy_cam_turn_head(unsigned short yaw, unsigned short pitch);
void cam_look_joy_cam_hide_model(void);

#endif  // DOUCHU_CAM_LOOK_H
