#ifndef SYS_OBJ_H
#define SYS_OBJ_H

#include "common.h"
#include "task.h"

#define OBJ_KIND_NONE            0
#define OBJ_KIND_2D              1
#define OBJ_KIND_SOLID           2
#define OBJ_KIND_MOJI            3
#define OBJ_KIND_BG              4
#define OBJ_KIND_GBG             5
#define OBJ_HIDDEN               0x80
#define OBJ_KIND_MASK            0x7F
#define LAYER_SORT_ENABLE        0x01
#define LAYER_SORT_REVERSE       0x80
#define SPRITE_ATTR_SCROLL_LAYER 0x000F
#define SPRITE_ATTR_CLIP_LAYER   0x00F0
#define SPRITE_ATTR_SCROLL_X     0x0100
#define SPRITE_ATTR_SCROLL_Y     0x0200
#define SPRITE_ATTR_CLIP         0x0400
#define SPRITE_ATTR_KILL_OFF_X   0x2000
#define SPRITE_ATTR_KILL_OFF_Y   0x4000
#define SPRITE_ATTR_PAL          0x8000
#define SPRITE_PART_TEX_MASK     0x1FFF
#define SPRITE_PART_SKIP         0x2000
#define SPRITE_PART_TEX          0x4000
#define SPRITE_PART_END          0x8000
#define SPRITE_FMT_TYPE_MASK     0x07
#define SPRITE_FMT_SIZE_MASK     0x18
#define SPRITE_FMT_4B            0x00
#define SPRITE_FMT_8B            0x08
#define SPRITE_FMT_16B           0x10
#define SPRITE_PAL_NONE          0xFF

typedef struct ObjSpriteFlags {
    unsigned int mode : 3;
    unsigned int dither_alpha : 1;
    unsigned int modulate_color : 1;
    unsigned int scaled : 1;
    unsigned int override_mode : 1;
    unsigned int wrap_s : 3;
    unsigned int wrap_t : 3;
    unsigned int tex_width_shift : 4;
    unsigned int tex_height_shift : 4;
    unsigned int flip_x : 1;
    unsigned int flip_y : 1;
    unsigned int unk_b0 : 9;
} ObjSpriteFlags;  // size = 0x4

typedef struct ObjSpritePart {
    /* 0x00 */ unsigned short flags;
    /* 0x02 */ unsigned char width;
    /* 0x03 */ unsigned char height;
    /* 0x04 */ short x;
    /* 0x06 */ short y;
    /* 0x08 */ unsigned short s;
    /* 0x0A */ unsigned short t;
} ObjSpritePart;  // size = 0xC

typedef struct ObjSpriteTex {
    /* 0x00 */ unsigned short width;
    /* 0x02 */ unsigned short height;
    /* 0x04 */ unsigned char fmt;
    /* 0x05 */ unsigned char palette;
    /* 0x06 */ unsigned short unk_6;
    /* 0x08 */ void *data;
    /* 0x0C */ unsigned short wave;
    /* 0x0E */ unsigned short unk_e;
} ObjSpriteTex;  // size = 0x10

typedef struct ObjSprite {
    /* 0x00 */ Obj header;
    /* 0x08 */ ObjSpriteFlags flags;

    /* 0x0C */ unsigned char pal_slot;
    /* 0x0D */ unsigned char r;
    /* 0x0E */ unsigned char g;
    /* 0x0F */ unsigned char b;
    /* 0x10 */ unsigned char a;
    /* 0x11 */ unsigned char unk_11;
    /* 0x12 */ unsigned char unk_12;
    /* 0x13 */ unsigned char unk_13;
    /* 0x14 */ ObjSpriteTex *textures;
    /* 0x18 */ unsigned short attr;
    /* 0x1A */ unsigned char unk_1a;
    /* 0x1B */ unsigned char unk_1b;
    /* 0x1C */ short x;
    /* 0x1E */ short pad_1e;

    /* 0x20 */ short y;
    /* 0x22 */ short pad_22;

    /* 0x24 */ unsigned char unk_24;
    /* 0x25 */ unsigned char unk_25;
    /* 0x26 */ unsigned char unk_26;
    /* 0x27 */ unsigned char unk_27;
    /* 0x28 */ unsigned char unk_28;
    /* 0x29 */ unsigned char unk_29;
    /* 0x2A */ unsigned char unk_2a;
    /* 0x2B */ unsigned char unk_2b;
    /* 0x2C */ float scale_x;
    /* 0x30 */ float scale_y;
    /* 0x34 */ ObjSpritePart *parts;
    /* 0x38 */ unsigned short *palette;
    /* 0x3C */ unsigned int unk_3c;
} ObjSprite;  // size = 0x40

typedef struct ObjMoji {
    /* 0x000 */ Obj header;
    /* 0x008 */ int unk_8;
    /* 0x00C */ short scroll_x;
    /* 0x00E */ short pad_e;

    /* 0x010 */ short scroll_y;
    /* 0x012 */ short pad_12;

    /* 0x014 */ int unk_14;
    /* 0x018 */ int unk_18;
    /* 0x01C */ short width;
    /* 0x01E */ short height;
    /* 0x020 */ short unk_20;
    /* 0x022 */ short unk_22;
    /* 0x024 */ unsigned char unk_24;
    /* 0x025 */ unsigned char unk_25;
    /* 0x026 */ unsigned char unk_26;
    /* 0x027 */ unsigned char unk_27;
    /* 0x028 */ unsigned short *pal_src;
    /* 0x02C */ unsigned char unk_2c;
    /* 0x02D */ unsigned char unk_2d;
    /* 0x02E */ unsigned char unk_2e;
    /* 0x02F */ unsigned char unk_2f;
    /* 0x030 */ unsigned char unk_30;
    /* 0x031 */ unsigned char unk_31;
    /* 0x032 */ short unk_32;
    /* 0x034 */ unsigned short clip_x0;
    /* 0x036 */ unsigned short clip_y0;
    /* 0x038 */ unsigned short clip_x1;
    /* 0x03A */ unsigned short clip_y1;
    /* 0x03C */ short r;
    /* 0x03E */ short g;
    /* 0x040 */ short b;
    /* 0x042 */ short a;
    /* 0x044 */ short unk_44;
    /* 0x046 */ short unk_46;
    /* 0x048 */ short unk_48;
    /* 0x04A */ short unk_4a;
    /* 0x04C */ unsigned char unk_4c;
    /* 0x04D */ unsigned char unk_4d;
    /* 0x04E */ unsigned char unk_4e;
    /* 0x04F */ unsigned char unk_4f;
    /* 0x050 */ unsigned short palette[256];
} ObjMoji;  // size = 0x250

typedef struct ObjGbg {
    /* 0x00 */ Obj header;
    /* 0x08 */ int unk_8;
    /* 0x0C */ unsigned short wave_no;
    /* 0x0E */ unsigned short flags;
    /* 0x10 */ short tex_width, tex_height;
    /* 0x14 */ float u, v;
    /* 0x1C */ float x, y;
    /* 0x24 */ float w, h;
    /* 0x2C */ unsigned char alpha;
    /* 0x2E */ short min_x, min_y;
    /* 0x32 */ short max_x, max_y;
    /* 0x38 */ unsigned char *tex_data;
    /* 0x3C */ unsigned char *pal_data;
    /* 0x40 */ unsigned short bits_per_pixel;
} ObjGbg;  // size = 0x44

typedef struct ObjLayer {
    /* 0x000 */ Obj *objects[220];
    /* 0x370 */ unsigned char size;
    /* 0x371 */ unsigned char sort_flags;
} ObjLayer;  // size = 0x374

void obj_reset_sprite_state(void);
void obj_init_render_state(void);
void obj_draw_layer(ObjLayer *layer);
void obj_draw_sprite(ObjSprite *sprite);
unsigned short obj_set_sprite_mode(ObjSpriteFlags flags, unsigned char r, unsigned char g,
                                   unsigned char b, unsigned char a);
void obj_load_sprite_tex(ObjSprite *sprite, ObjSpriteTex *tex);
void obj_init_all(void);
void obj_init_sprites(void);
void obj_reset_sprite_color(void);
void obj_init_sprite_range(int start, int end);
void obj_init_sprite(ObjSprite *sprite);
ObjSprite *obj_find_free_sprite(int group);
void obj_init_mojis(void);
void obj_init_moji(ObjMoji *moji);
void obj_init_gbgs(void);
void obj_init_gbg(ObjGbg *background);
void obj_init_solids(void);
void obj_init_solid_range(int first, int last);
void obj_init_solid(ObjSolid *solid);
void obj_enable_sort(void);

#endif  // SYS_OBJ_H
