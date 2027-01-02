#ifndef PAUSE_ATLAS_H
#define PAUSE_ATLAS_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "opening/opening.h"

typedef struct AtlasFadeWork {
    /* 0x00 */ int unk_00;
    /* 0x04 */ float frames;
    /* 0x08 */ float alpha;
    /* 0x0C */ float target_alpha;
    /* 0x10 */ float alpha_speed;
    /* 0x14 */ unsigned char r;
    /* 0x15 */ unsigned char g;
    /* 0x16 */ unsigned char b;
    /* 0x17 */ unsigned char unk_17;
    /* 0x18 */ unsigned int gfx[31];
} AtlasFadeWork;  // size = 0x94

#define ATLAS_FADE_WORK(task) ((AtlasFadeWork *)(task)->work.words)

typedef struct AtlasCamWork {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
    /* 0x08 */ float z;
    /* 0x0C */ OpeningTrack x_track;
    /* 0x14 */ OpeningTrack z_track;
    /* 0x1C */ OpeningTrack y_track;
    /* 0x24 */ int saved;
    /* 0x28 */ float saved_x;
    /* 0x2C */ float saved_z;
    /* 0x30 */ int clamp;
} AtlasCamWork;  // size = 0x34

#define ATLAS_CAM_WORK(task) ((AtlasCamWork *)(task)->work.words)

typedef struct AtlasMapWork {
    /* 0x00 */ ObjSolid *places[16];
    /* 0x40 */ ObjSolid *cursor;
    /* 0x44 */ unsigned char unk_44[0x4];
    /* 0x48 */ int blink_timer;
    /* 0x4C */ int scroll;
    /* 0x50 */ ObjSolid *ground;
    /* 0x54 */ unsigned char hidden;
} AtlasMapWork;  // size = 0x58

#define ATLAS_MAP_WORK(task) ((AtlasMapWork *)(task)->work.words)

typedef struct AtlasWork {
    /* 0x00 */ Task *cam;
    /* 0x04 */ Task *map;
    /* 0x08 */ Task *info;
    /* 0x0C */ Task *flight;
    /* 0x10 */ ObjSolid *fade_obj;
    /* 0x14 */ TaskFunc control;
    /* 0x18 */ int fade;
    /* 0x1C */ unsigned char unk_1c[0x4];
    /* 0x20 */ int zoom;
    /* 0x24 */ unsigned int last_buttons;
    /* 0x28 */ int held_frames;
    /* 0x2C */ int place;
    /* 0x30 */ int count;
    /* 0x34 */ int stage;
    /* 0x38 */ float stage_x;
    /* 0x3C */ float stage_y;
} AtlasWork;  // size = 0x3C

#define ATLAS_WORK(task) ((AtlasWork *)(task)->work.words)

Gfx *atlas_make_fog_dl(int fog_min);
Gfx *atlas_make_scroll_dl(int alpha, Gfx *dl, int layers, int tmem, void *image, unsigned int width,
                          unsigned int height, int uls, int ult, int uls2, int ult2, int masks,
                          int maskt);
void atlas_fade_main(Task *fade, ObjSolid *obj);
void atlas_fade_nop(void);
void atlas_fade_nop_2(void);
void atlas_fade_nop_3(void);
void atlas_fade_nop_4(void);
void atlas_fade_to(Task *fade, float target);
Task *atlas_fade_create(Task *task);
void atlas_cam_main(Task *cam, ObjSolid *obj);
void atlas_cam_set_clamp(Task *cam, int value);
void atlas_cam_set_pos(Task *cam, float x, int zoom, float z);
void atlas_cam_move_by(Task *cam, float dx, float dz);
void atlas_cam_move_to(Task *cam, float x, float z);
void atlas_cam_zoom_to(Task *cam, int zoom);
Task *atlas_cam_create(Task *task);
void atlas_map_main(Task *map, ObjSolid *obj);
void atlas_map_show(Task *map);
void atlas_map_hide(Task *map);
void atlas_map_set_cursor(Task *map, float x, float y, float z);
Task *atlas_map_create(Task *task, int count, int character, int stage, float stage_x,
                       float stage_y);
void atlas_fade_in(Task *atlas, ObjSolid *obj);
void atlas_fade_out(Task *atlas, ObjSolid *obj);
void atlas_control(Task *atlas, ObjSolid *obj);
void atlas_load_waves(void);
void atlas_delete(Task *task);
Task *atlas_create(Task *task, int mode, int count, int character, int stage, float stage_x,
                   float stage_y);
Task *atlas_create_flight(Task *task, int which);

extern Gfx g_atlas_tex_edge_dl[];

#endif  // PAUSE_ATLAS_H
