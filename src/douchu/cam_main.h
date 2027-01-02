#ifndef DOUCHU_CAM_MAIN_H
#define DOUCHU_CAM_MAIN_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/anime.h"

#define RAIL_MAX     30
#define RAIL_TPT_MAX 10
#define TOU_LENS_MAX 3

typedef enum CamModeId {
    CAM_MODE_SIRO = 0,
    CAM_MODE_DOUCHYU = 1,
    CAM_MODE_MACHI = 2,
    CAM_MODE_SEMAI = 3,
    CAM_MODE_HEIKOU = 4,
    CAM_MODE_TOU = 5,
    CAM_MODE_G_TOU = 6,
    CAM_MODE_TOU2 = 7,
    CAM_MODE_G_TOU2 = 8,
    CAM_MODE_SWIM = 9,
    CAM_MODE_UPDOWN = 10,
    CAM_MODE_KOTEI = 11,
    CAM_MODE_KOTEI2 = 12,
    CAM_MODE_KOTEI3 = 13,
    CAM_MODE_TOU_H = 14,
    CAM_MODE_G_TOU_H = 15,
    CAM_MODE_RAIL = 16,
    CAM_MODE_JOY_CAM = 17,
    CAM_MODE_COUNT = 18,
    CAM_MODE_NONE = 0xFF
} CamModeId;

typedef struct CamZoom {
    /* 0x00 */ float distance;
    /* 0x04 */ unsigned short pitch;
    /* 0x06 */ unsigned char pad_06[2];
} CamZoom;  // size = 0x08

typedef struct CamMode {
    /* 0x00 */ char *name;
    /* 0x04 */ unsigned short mode_flags;
    /* 0x06 */ unsigned char zoom;
    /* 0x07 */ unsigned char zoom_count;
    /* 0x08 */ CamZoom zooms[3];
    /* 0x20 */ TaskFunc update;
    /* 0x24 */ unsigned short yaw_shift;
    /* 0x26 */ unsigned char pad_26[2];
} CamMode;  // size = 0x28

typedef struct CamRailPoint {
    /* 0x00 */ unsigned short angle;
    /* 0x02 */ unsigned char pad_02[2];
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
    /* 0x10 */ float distance;
    /* 0x14 */ signed char section;
    /* 0x15 */ unsigned char pad_15[3];
} CamRailPoint;  // size = 0x18

typedef struct CamRail {
    /* 0x0 */ unsigned char closed;
    /* 0x1 */ unsigned char pad_01;
    /* 0x2 */ short x;
    /* 0x4 */ short y;
    /* 0x6 */ short z;
} CamRail;  // size = 0x8

Task *cam_main_get_cam(Task *task);
void cam_main_idle(Task *task, Obj *obj);
void cam_main_create(void);
void cam_main_get_stage_config(AnimeCamera *camera);
void cam_main_reset_to_stage(unsigned char mode);
void cam_main_ease_fov(Task *task, AnimeCamera *key);
void cam_main_reset(Task *task, ObjSolid *obj);
void cam_main_shift_pl_near(Task *task, AnimeCamera *key);
void cam_main_shift_pl_far(Task *task, AnimeCamera *key);
void cam_main_key_fixed(Task *task, AnimeCamera *key);
void cam_main_key_behind(Task *task, AnimeCamera *key);
void cam_main_key_behind_offset(Task *task, AnimeCamera *key);
int cam_main_key_try_fixed(Task *task, AnimeCamera *key);
void cam_main_shift_pl_objs(Task *task, float distance);
unsigned short cam_main_point_facing(Task *task, AnimeCamera *key, unsigned short step,
                                     unsigned short offset);
void cam_main_key_place_eye(Task *task, AnimeCamera *key);
void cam_main_rail_setup(Task *task, AnimeCamera *key);
signed char cam_main_rail_move(Task *task, AnimeCamera *key);
int cam_main_rail_find_point(Task *task);
float cam_main_rail_get_dist(unsigned char point, float distance);
void cam_main_rail_find_near(Task *task, AnimeCamera *key);
void cam_main_rail_add_point(Vec3f *dir, unsigned char section, unsigned char key, float distance);
void cam_main_rail_load(Task *task);
void cam_main_set_mode(Task *task, unsigned char mode);

extern unsigned char rail_no_max;
extern CamMode g_cam_main_modes[18];
extern AnimeCamera g_cam_main_cam[];
extern AnimeCamera g_cam_main_head_cam;

#endif  // DOUCHU_CAM_MAIN_H
