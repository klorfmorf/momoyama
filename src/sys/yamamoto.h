#ifndef SYS_YAMAMOTO_H
#define SYS_YAMAMOTO_H

#include "common.h"
#include "task.h"
#include "sys/anime.h"
#include "sys/obj.h"

typedef struct SpriteList {
    /* 0x00 */ short in_use;
    /* 0x02 */ short count;
    /* 0x04 */ short max;
    /* 0x06 */ short unk_06;
    /* 0x08 */ ObjSpritePart *parts;
} SpriteList;  // size = 0xC

typedef struct Link2DWork {
    /* 0x00 */ struct Link2DWork *parent;
    /* 0x04 */ void (*destroy)(Task *);
    /* 0x08 */ int offset_x;
    /* 0x0C */ int offset_y;
    /* 0x10 */ int x;
    /* 0x14 */ int y;
    /* 0x18 */ TaskFunc exec;
} Link2DWork;  // size = 0x1C

#define LINK2D_WORK(task) ((Link2DWork *)(task)->work.words)

typedef struct Link3DWork {
    /* 0x00 */ struct Link3DWork *parent;
    /* 0x04 */ void (*destroy)(Task *);
    /* 0x08 */ float offset_x;
    /* 0x0C */ float offset_y;
    /* 0x10 */ float offset_z;
    /* 0x14 */ unsigned short offset_rx;
    /* 0x16 */ unsigned short offset_ry;
    /* 0x18 */ unsigned short offset_rz;
    /* 0x1A */ unsigned char pad_1a[2];
    /* 0x1C */ float x;
    /* 0x20 */ float y;
    /* 0x24 */ float z;
    /* 0x28 */ unsigned short rx;
    /* 0x2A */ unsigned short ry;
    /* 0x2C */ unsigned short rz;
} Link3DWork;  // size = 0x30

#define LINK3D_WORK(task) ((Link3DWork *)(task)->work.words)

#if defined(JAPAN_0) || defined(JAPAN_1)
typedef unsigned short FontChar;
#else
typedef char FontChar;
#endif

typedef struct Link2DSolidWork {
    /* 0x0 */ int x;
    /* 0x4 */ int y;
} Link2DSolidWork;  // size = 0x8

#define LINK2D_SOLID_WORK(obj) ((Link2DSolidWork *)((ObjSolid *)(obj))->work)

void yamamoto_nop(int a, int b);
void yamamoto_print_sp_screens(int a);
void init_sp_screen(void);
int yamamoto_alloc_tex(unsigned short width, unsigned short height, unsigned char fmt,
                       unsigned char palette, void *data, unsigned short wave);
void yamamoto_free_tex(int index);
void yamamoto_free_all_tex(void);
void yamamoto_clear_sp_screen(int list);
void yamamoto_free_sp_screen(int list);
int yamamoto_create_sp_screen(Task *owner, unsigned int max, int priority);
void yamamoto_finish_sp_screen(int index);
void yamamoto_finish_all_sp_screens(void);
int write_sprite(int list, int x, int y, int w, int h, int tex, int s, int t);
int yamamoto_rewrite_sprite(int list, int index, int x, int y, int w, int h, int tex, int s, int t);
int yamamoto_hide_sprite(int list, int index);
int yamamoto_show_sprite(int list, int index);
Gfx *yamamoto_begin_fill(Gfx *gfx);
Gfx *yamamoto_fill_rect(Gfx *gdl, int x, int y, int w, int h, int r, int g, int b, int a);
void yamamoto_set_font_size(unsigned int width, unsigned int height, unsigned int space_x,
                            unsigned int space_y);
Gfx *yamamoto_set_font_pal(Gfx *gdl, int idx);
Gfx *yamamoto_begin_text(Gfx *gdl);
#if defined(JAPAN_0) || defined(JAPAN_1)
Gfx *yamamoto_draw_char(Gfx *gfx, int x, int y, int code);
Gfx *yamamoto_draw_text(Gfx *gfx, int x, int y, unsigned short *text);
#else
Gfx *yamamoto_draw_char(Gfx *gfx, int x, int y, unsigned char code);
Gfx *yamamoto_draw_text(Gfx *gfx, int x, int y, unsigned char *text);
#endif
Gfx *yamamoto_draw_number(Gfx *gfx, int x, int y, int value, int place);
int link2D_update(Task *task);
AnimeCamera *link2D_create_camera(Task *task, int count, int priority);
void link2D_move(Task *task, int dx, int dy);
void link2D_set_solid_pos(ObjSolid *obj, int x, int y);
void link2D_set_pos(Task *task, int x, int y);
void link2D_set_parent(Task *task, Task *parent);
void link2D_destroy_tasks(Task *task, unsigned short level);
Task *link2D_destroy(Task *task);
void link2D_wait_release(Task *task, Obj *obj);
void link2D_exec_after_release(Task *task, TaskFunc next);
int link3D_update(Task *task);
void link3D_set_pos(Task *task, float x, float y, float z);
void link3D_set_rotation(Task *task, unsigned short rx, unsigned short ry, unsigned short rz);
void link3D_set_parent(Task *task, Task *parent);
void connect_magicfix(void);
ObjSolid *yamamoto_alloc_solid_front(void *task, int priority);
ObjSolid *yamamoto_alloc_solid_back(void *task, int priority);
void dbprint(void);
void yamamoto_print_solid(ObjSolid *obj);

extern AnimeCamera g_yamamoto_link2D_cam;
extern int g_yamamoto_font_width;
extern int g_yamamoto_font_space_x;
extern Gfx g_yamamoto_fill_dl[];
extern Gfx g_yamamoto_empty_dl[];
extern short g_yamamoto_dispname_id;
extern ObjSpriteTex g_yamamoto_tex_table[40];

#endif  // SYS_YAMAMOTO_H
