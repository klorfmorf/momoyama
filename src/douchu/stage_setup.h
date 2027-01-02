#ifndef DOUCHU_STAGE_SETUP_H
#define DOUCHU_STAGE_SETUP_H

#include "common.h"
#include "math_types.h"
#include "task.h"
#include "sys/obj.h"

#define PL_DEAD_LIFE            1
#define PL_DEAD_HEALTH          0x80

#define STAGE_CHANGE_START      0x01
#define STAGE_CHANGE_SUSPEND_PL 0x02
#define STAGE_CHANGE_HIDE_CAM   0x04
#define STAGE_CHANGE_SET_CAM    0x08
#define STAGE_CHANGE_WARP       0x80

typedef struct StageIdleType {
    /* 0x0 */ unsigned short stage_no;
    /* 0x2 */ unsigned char type;
    /* 0x3 */ unsigned char pad_3;
} StageIdleType;  // size = 0x4

typedef struct StageFloor {
    /* 0x00 */ unsigned char stage_no;
    /* 0x01 */ unsigned char floor;
    /* 0x02 */ unsigned char split;
} StageFloor;  // size = 0x3

#define Estage_change_hit work.E.buf[2].hu1

void stage_setup_light_init(Task *task, Obj *obj);
void stage_setup_light_follow(Task *task, Obj *obj);
void stage_setup_set_next_pos(unsigned short stage, unsigned short cam_yaw_step, short x, short y,
                              short z, unsigned short angle);
void stage_setup_light_color(unsigned short r, unsigned short g, unsigned short b);
void stage_setup_set_pos_cam(unsigned short stage, short x, short y, short z, unsigned short angle,
                             int cam_dist, unsigned short cam_yaw);
void stage_setup_set_pos(unsigned short stage, short x, short y, short z, unsigned short angle);
void stage_setup_set_start_pos(unsigned short stage, short x, short y, short z,
                               unsigned short angle, unsigned char hide_cam);
void stage_setup_visit(unsigned short scene);
void stage_setup_visit_mode(unsigned short scene, unsigned char hide_cam);
void stage_setup_go_back(void);
void stage_setup_go_back_mode(unsigned char hide_cam);
void stage_setup_set_area(void);
void stage_setup_load_stage_pl(Task *parent, unsigned short stage_no);
void stage_setup_start_pl_no_stage(Task *task);
void stage_setup_start_pl(Task *task);
void stage_setup_place_pl(void);
void stage_setup_add_stage(Task *task, unsigned short stage_no);
void stage_setup_load_stage(Task *task, unsigned short stage_no);
void stage_setup_get_backdrop_pos(float *out, Vec3f *dir, float width, float height);
void OBJ_KIRIKAE_HIT(unsigned short state, Task *wall_task);
void stage_setup_hurt_pl(void);
void stage_setup_stop_pl(void);
void stage_setup_lock_input(void);
void stage_setup_clear_pad(void);
void stage_setup_update_floor(void);
void stage_setup_set_idle_type(void);
double stage_setup_atan(double x);

extern ObjSpritePart g_stage_setup_minimap_arrows[16];
extern ObjSpritePart g_stage_setup_minimap_frames[];
extern ObjSpriteTex g_stage_setup_minimap_textures[];

#endif  // DOUCHU_STAGE_SETUP_H
