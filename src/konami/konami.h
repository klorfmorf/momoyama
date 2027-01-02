#ifndef KONAMI_KONAMI_H
#define KONAMI_KONAMI_H

#include "common.h"

#define KONAMI_MTX_COUNT    6

#define KONAMI_IMAGE_RGBA16 0
#define KONAMI_IMAGE_CI8    1
#define KONAMI_IMAGE_CI4    2

typedef struct KonamiPoseKey {
    /* 0x00 */ float rx;
    /* 0x04 */ float ry;
    /* 0x08 */ float rz;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ float scale;
} KonamiPoseKey;  // size = 0x1C

typedef struct KonamiCameraKey {
    /* 0x00 */ float eye_x;
    /* 0x04 */ float eye_y;
    /* 0x08 */ float eye_z;
    /* 0x0C */ float at_x;
    /* 0x10 */ float at_y;
    /* 0x14 */ float at_z;
    /* 0x18 */ float fovy;
} KonamiCameraKey;  // size = 0x1C

typedef struct KonamiImage {
    /* 0x00 */ unsigned short visible;
    /* 0x02 */ unsigned char unk_02[0x2];
    /* 0x04 */ unsigned char *map;
    /* 0x08 */ unsigned short *cells;
    /* 0x0C */ unsigned short *cell_texels;
    /* 0x10 */ unsigned char *texels;
    /* 0x14 */ unsigned short *palettes;
    /* 0x18 */ unsigned short unk_18;
    /* 0x1A */ unsigned char format;
    /* 0x1B */ unsigned char unk_1B;
    /* 0x1C */ short map_width;
    /* 0x1E */ short map_height;
    /* 0x20 */ short tile_width;
    /* 0x22 */ short tile_height;
} KonamiImage;  // size = 0x24

void konami_main(void);
void konami_start(void);
void konami_run(void);
void konami_reset(void);
Gfx *konami_draw(int frame, Gfx *gfx);
void konami_draw_fade(unsigned char alpha);
void konami_draw_models(void);
void konami_draw_model(Gfx *dl, Mtx *mtx, KonamiPoseKey *keys, int key, float t);
void konami_set_cam(Mtx *mtx, KonamiCameraKey *keys, int key, float t);
void konami_set_image(KonamiImage *src);
void konami_draw_image(void);
void konami_draw_cells(KonamiImage *image);

#endif  // KONAMI_KONAMI_H
