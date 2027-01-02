#ifndef BOSS3D_BOSS3D_BG_H
#define BOSS3D_BOSS3D_BG_H

#include "common.h"
#include "task.h"

#define BOSS3D_BG_NONE   0
#define BOSS3D_BG_STILL  1
#define BOSS3D_BG_SUNSET 2
#define BOSS3D_BG_SKY    3
#define BOSS3D_BG_SPACE  4

typedef struct Boss3dBgCubeColor {
    /* 0x00 */ unsigned char r;
    /* 0x01 */ unsigned char g;
    /* 0x02 */ unsigned char b;
    /* 0x03 */ unsigned char is_set;
} Boss3dBgCubeColor;  // size = 0x4

typedef struct Boss3dBgCube {
    /* 0x00 */ Task *task;
    /* 0x04 */ Boss3dBgCubeColor tint;
    /* 0x08 */ ObjSolid *model;
    /* 0x0C */ unsigned char kind;
    /* 0x0D */ unsigned char kind_changed;
    /* 0x0E */ unsigned char unk_0e[0x2];
} Boss3dBgCube;  // size = 0x10

typedef struct Boss3dBgCubeModel {
    /* 0x00 */ unsigned int model;
    /* 0x04 */ unsigned short wave_no;
    /* 0x08 */ float parallax;
} Boss3dBgCubeModel;  // size = 0xC

typedef struct Boss3dBgImg {
    /* 0x00 */ int texels;
    /* 0x04 */ int palette;
    /* 0x08 */ unsigned short wave_no;
    /* 0x0A */ unsigned char unk_0a[0x2];
} Boss3dBgImg;  // size = 0xC

#define BScube_parallax work.BS.buf00.fl
#define BSbg_mode       work.BS.buf00.i
#define BSbg_scroll     work.BS.buf01.fl
#define BSbg_scroll2    work.BS.buf02.fl
#define BSbg_glist      work.BS.buf16
#define BSflash_is_new  work.BS.slot_0.i
#define BSflash_r       work.BS.buf00.i
#define BSflash_g       work.BS.buf01.i
#define BSflash_b       work.BS.buf02.i
#define BSflash_a       work.BS.buf03.i

void boss3d_bg_cube_init(Task *task, ObjSolid *obj);
void boss3d_bg_cube_main(Task *task, ObjSolid *obj);
Task *boss3d_bg_cube_create(unsigned char kind);
void boss3d_bg_cube_set_kind(unsigned char kind);
void boss3d_bg_cube_set_color(unsigned char r, unsigned char g, unsigned char b);
Task *boss3d_bg_create(unsigned char mode);
void boss3d_bg_init(Task *task, ObjSolid *obj);
void boss3d_bg_start(Task *task, ObjSolid *obj);
void boss3d_bg_still_main(Task *task, ObjSolid *obj);
void boss3d_bg_sunset_main(Task *task, ObjSolid *obj);
void boss3d_bg_sky_main(Task *task, ObjSolid *obj);
void boss3d_bg_space_main(Task *task, ObjSolid *obj);
void boss3d_bg_flash_init(Task *task, ObjSolid *obj);
void boss3d_bg_flash_main(Task *task, ObjSolid *obj);
void boss3d_bg_flash(unsigned short r, unsigned short g, unsigned short b, unsigned short a);

extern Boss3dBgCube *cube_all_work;
extern int g_boss3d_bg_fog_near;

#endif  // BOSS3D_BOSS3D_BG_H
