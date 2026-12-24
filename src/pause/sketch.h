#ifndef PAUSE_SKETCH_H
#define PAUSE_SKETCH_H

#include "common.h"
#include "task.h"
#include "bomber/bomber.h"
#include "sys/yamamoto.h"

#define CMAP_SPIN          0
#define CMAP_TILT          1
#define CMAP_FLATTEN       2

#define SKETCH_IDLE        0
#define SKETCH_FLOOR_DOWN  1
#define SKETCH_FLOOR_UP    2
#define SKETCH_FLOOR_ENTER 3

#define SKETCH_VIEW_FLAT   0
#define SKETCH_VIEW_TILTED 1
#define SKETCH_VIEW_NEAR   2

typedef struct CmapTurn {
    /* 0x00 */ short angle;
    /* 0x02 */ short frames;
    /* 0x04 */ short step;
    /* 0x06 */ short target;
} CmapTurn;  // size = 0x8

typedef struct CmapWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ ObjSolid *model;
    /* 0x34 */ unsigned char unk_34[0x4];
    /* 0x38 */ Gfx *color;
    /* 0x3C */ int fade;
    /* 0x40 */ int fade_step;
    /* 0x44 */ float x;
    /* 0x48 */ float y;
    /* 0x4C */ float z;
    /* 0x50 */ float radius;
    /* 0x54 */ float speed;
    /* 0x58 */ float target_y;
    /* 0x5C */ unsigned char mode;
    /* 0x5E */ short angle;
    /* 0x60 */ CmapTurn turn_x;
    /* 0x68 */ CmapTurn turn_y;
} CmapWork;  // size = 0x70

#define CMAP_WORK(task) ((CmapWork *)(task)->work.words)

typedef struct SketchbackWork {
    /* 0x00 */ Link2DWork link;
    /* 0x1C */ Gfx *gfx;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ ObjSolid *text;
    /* 0x28 */ int arrow_next;
    /* 0x2C */ int arrow_prev;
    /* 0x30 */ int sprite_screen;
    /* 0x34 */ int castle;
    /* 0x38 */ int floor;
    /* 0x3C */ int floor_count;
    /* 0x40 */ int blink_timer;
    /* 0x44 */ signed char still;
} SketchbackWork;  // size = 0x48

#define SKETCHBACK_WORK(task) ((SketchbackWork *)(task)->work.words)

typedef struct SketchWork {
    /* 0x00 */ unsigned char unk_00[0x1C];
    /* 0x1C */ Task *camera;
    /* 0x20 */ Task *cmap;
    /* 0x24 */ Task *back;
    /* 0x28 */ ObjSolid *fade_obj;
    /* 0x2C */ short fade;
    /* 0x2E */ unsigned char mode;
    /* 0x2F */ unsigned char unk_2f;
    /* 0x30 */ unsigned int last_buttons;
    /* 0x34 */ short held_frames;
    /* 0x36 */ signed char view_point;
    /* 0x37 */ signed char view;
    /* 0x38 */ signed char floor;
    /* 0x39 */ unsigned char unk_39[0x3];
    /* 0x3C */ unsigned char *bits;
    /* 0x40 */ short start_room;
    /* 0x42 */ short start_floor;
    /* 0x44 */ short castle;
    /* 0x46 */ short character;
    /* 0x48 */ float pan_x;
    /* 0x4C */ float pan_y;
} SketchWork;  // size = 0x50

#define SKETCH_WORK(task) ((SketchWork *)(task)->work.words)

void sketch_load_tex(void);
void sketch_free_tex(void);
Gfx *sketch_begin_copy(Gfx *gfx);
Gfx *sketch_draw_tile(Gfx *gfx, int x, int y, int width, int height, int sprite, int s, int t);
ObjSolid *sketch_add_pl(Task *task, int type, int draw_list);
ObjSolid *sketch_add_yajirushi(Task *task, int draw_list);
void sketch_yajirushi_main(Task *task, ObjSolid *obj);
Task *sketch_yajirushi_create(Task *parent, float x, float y, float z, int draw_list);
void cmap_main(Task *cmap, ObjSolid *obj);
void cmap_delete(Task *cmap);
int cmap_is_moving(Task *cmap);
void cmap_view_flat(Task *cmap);
void cmap_view_tilted(Task *cmap);
void cmap_rise(Task *cmap);
void cmap_sink(Task *cmap);
void cmap_set_above(Task *cmap);
void cmap_set_below(Task *cmap);
Task *cmap_create(Task *task, int draw_list, int unused, int castle, int floor, int room,
                  unsigned char *bits);
int sketch_get_floor_y(int index, int count);
void sketchback_main(Task *panel, ObjSolid *obj);
void sketchback_delete(Task *panel);
void sketchback_stop_blink(Task *panel);
void sketchback_start_blink(Task *panel);
void sketchback_set_floor(Task *panel, int floor);
Task *sketchback_create(Task *task, int x, int y, int draw_list, int unused_a, int unused_b,
                        int unused_c, int type, int castle, int floor);
void sketch_get_view_pos(int index, float *x, float *y, float *z);
void sketch_control(Task *sketch, ObjSolid *obj);
void sketch_delete(Task *sketch);
Task *sketch_create(Task *task, int character, int unused_a, int unused_b, int unused_c, int castle,
                    int floor, int room, unsigned char *bits);
void sketch_fade_in(Task *sketch, ObjSolid *obj);
void sketch_fade_out(Task *sketch, ObjSolid *obj);

#endif  // PAUSE_SKETCH_H
