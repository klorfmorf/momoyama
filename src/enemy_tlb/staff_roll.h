#ifndef ENEMY_TLB_STAFF_ROLL_H
#define ENEMY_TLB_STAFF_ROLL_H

#include "common.h"
#include "task.h"

#if defined(JAPAN_0) || defined(JAPAN_1)
#define LOAD_TILE_4B_AT_ORIGIN(pkt, timg, fmt, width, height, uls, ult, lrs, lrt, pal, cms, cmt, \
                               masks, maskt, shifts, shiftt)                                     \
    {                                                                                            \
        gDPSetTextureImage(pkt, fmt, G_IM_SIZ_8b, ((width) >> 1), timg);                         \
        gDPSetTile(pkt, fmt, G_IM_SIZ_8b, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0,            \
                   G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);                    \
        gDPLoadSync(pkt);                                                                        \
        gDPLoadTile(pkt, G_TX_LOADTILE, (uls) << (G_TEXTURE_IMAGE_FRAC - 1),                     \
                    (ult) << (G_TEXTURE_IMAGE_FRAC), (lrs) << (G_TEXTURE_IMAGE_FRAC - 1),        \
                    (lrt) << (G_TEXTURE_IMAGE_FRAC));                                            \
        gDPPipeSync(pkt);                                                                        \
        gDPSetTile(pkt, fmt, G_IM_SIZ_4b, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0,            \
                   G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);                \
        gDPSetTileSize(pkt, G_TX_RENDERTILE, 0, 0, ((lrs) - (uls)) << G_TEXTURE_IMAGE_FRAC,      \
                       ((lrt) - (ult)) << G_TEXTURE_IMAGE_FRAC);                                 \
    }
#else
#define LOAD_TILE_4B_AT_ORIGIN(pkt, set_timg, timg, fmt, uls, ult, lrs, lrt, pal, cms, cmt, masks, \
                               maskt, shifts, shiftt)                                              \
    {                                                                                              \
        Gfx *_g = (Gfx *)(pkt);                                                                    \
        _g->words.w0 = (set_timg);                                                                 \
        _g->words.w1 = (unsigned int)(timg);                                                       \
        gDPSetTile(pkt, fmt, G_IM_SIZ_8b, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0,              \
                   G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);                      \
        gDPLoadSync(pkt);                                                                          \
        gDPLoadTile(pkt, G_TX_LOADTILE, (uls) << (G_TEXTURE_IMAGE_FRAC - 1),                       \
                    (ult) << (G_TEXTURE_IMAGE_FRAC), (lrs) << (G_TEXTURE_IMAGE_FRAC - 1),          \
                    (lrt) << (G_TEXTURE_IMAGE_FRAC));                                              \
        gDPPipeSync(pkt);                                                                          \
        gDPSetTile(pkt, fmt, G_IM_SIZ_4b, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0,              \
                   G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);                  \
        gDPSetTileSize(pkt, G_TX_RENDERTILE, 0, 0, ((lrs) - (uls)) << G_TEXTURE_IMAGE_FRAC,        \
                       ((lrt) - (ult)) << G_TEXTURE_IMAGE_FRAC);                                   \
    }
#endif

#define STAFF_ROLL_DRAW_TEXT(gfx, pal, x, y, text)              \
    do {                                                        \
        (gfx) = (*yamamoto_set_font_pal)((gfx), (pal));         \
        (gfx) = (*yamamoto_draw_text)((gfx), (x), (y), (text)); \
    } while (0)

#define STAFF_ROLL_PLAY_PICTURE_SE(shown, num, se) \
    if ((shown) == (num))                          \
    (*SdSet)(se)

typedef struct PictureDesc {
    /* 0x00 */ short x;
    /* 0x02 */ short y;
    /* 0x04 */ short width;
    /* 0x06 */ short height;
    /* 0x08 */ int image;
    /* 0x0C */ int unk_0c;
    /* 0x10 */ unsigned short wave_no;
} PictureDesc;  // size = 0x14

typedef struct SceneEntry {
    /* 0x00 */ unsigned char panel;
    /* 0x01 */ signed char picture;
    /* 0x02 */ signed char count;
    /* 0x03 */ unsigned char unk_03;
    /* 0x04 */ short stage;
    /* 0x06 */ short character;
    /* 0x08 */ short x;
    /* 0x0A */ short y;
    /* 0x0C */ short z;
    /* 0x0E */ unsigned short angle;
    /* 0x10 */ unsigned short cam_yaw_step;
    /* 0x12 */ unsigned char unk_12[2];
    /* 0x14 */ int address;
    /* 0x18 */ unsigned short wave_no;
    /* 0x1A */ unsigned char unk_1a[2];
} SceneEntry;  // size = 0x1C

typedef struct StaffRollFadeValue {
    /* 0x00 */ float value;
    /* 0x04 */ float target;
    /* 0x08 */ float step;
} StaffRollFadeValue;  // size = 0xC

typedef struct DispnameWork {
    /* 0x00 */ float duration;
    /* 0x04 */ float alpha;
    /* 0x08 */ float target;
    /* 0x0C */ float step;
    /* 0x10 */ int index;
    /* 0x14 */ Gfx *dl;
} DispnameWork;  // size = 0x18

#define DISPNAME_WORK(task) ((DispnameWork *)(task)->work.words)

typedef struct MonotoneWork {
    /* 0x00 */ float duration;
    /* 0x04 */ StaffRollFadeValue values[4];
    /* 0x34 */ unsigned char colour[6];
    /* 0x3A */ unsigned char unk_3a[2];
    /* 0x3C */ Gfx *dl;
} MonotoneWork;  // size = 0x40

#define MONOTONE_WORK(task) ((MonotoneWork *)(task)->work.words)

typedef struct KnekoWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ signed char speed;
    /* 0x02 */ short timer;
    /* 0x04 */ int sprite;
    /* 0x08 */ int background;
    /* 0x0C */ Gfx *dl;
    /* 0x10 */ ObjSolid *model;
    /* 0x14 */ int count;
    /* 0x18 */ int max;
} KnekoWork;  // size = 0x1C

#define KNEKO_WORK(task) ((KnekoWork *)(task)->work.words)

typedef struct MagicWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[1];
    /* 0x02 */ short timer;
    /* 0x04 */ Task *monotone;
    /* 0x08 */ Task *dispname;
    /* 0x0C */ Task *fade;
    /* 0x10 */ Task *kneko;
    /* 0x14 */ unsigned short player_flags;
    /* 0x16 */ unsigned char unk_16[2];
} MagicWork;  // size = 0x18

#define MAGIC_WORK(task) ((MagicWork *)(task)->work.words)

typedef struct StaffRollSceneStartWork {
    /* 0x00 */ unsigned char state;
    /* 0x01 */ unsigned char unk_01[3];
    /* 0x04 */ Task *magic;
} StaffRollSceneStartWork;  // size = 0x8

#define STAFF_ROLL_SCENE_START_WORK(task) ((StaffRollSceneStartWork *)&(task)->work.E.buf[0])

Gfx *dispname_draw(Gfx *gfx, PictureDesc *desc, unsigned char alpha);
void dispname_task(Task *task, ObjSolid *obj);
Task *dispname_delete(Task *task);
void dispname_set_duration(Task *task, float duration);
void dispname_set_alpha(Task *task, float target);
Task *dispname_create(Task *parent, int index);
void monotone_copy_screen(void);
Gfx *monotone_draw(Gfx *gfx, unsigned char prim_r, unsigned char prim_g, unsigned char prim_b,
                   unsigned char env_r, unsigned char env_g, unsigned char env_b,
                   unsigned int env_a, int x, int y, float scale);
void monotone_task(Task *task, ObjSolid *obj);
void monotone_set_duration(Task *task, float duration);
void monotone_move(Task *task, int target0, int target1);
void monotone_set_scale(Task *task, float target);
void monotone_set_alpha(Task *task, float target);
Task *monotone_create(Task *parent, unsigned char colour0, unsigned char colour1,
                      unsigned char colour2, unsigned char colour3, unsigned char colour4,
                      unsigned char colour5);
void tfade_task(Task *task, ObjSolid *obj);
int tfade_delete(Task *task);
void tfade_set_duration(Task *task, float duration);
void staff_roll_nop(void);
void staff_roll_nop_2(void);
void tfade_set_alpha(Task *task, float target);
Task *tfade_create(Task *parent);
void kneko_load(void);
void kneko_task(Task *header, ObjSolid *model);
void kneko_count(Task *task);
Task *kneko_create(Task *parent);
void staff_roll_give_all(void);
void magic_task(Task *task, ObjSolid *obj);
Task *magic_create(Task *parent);
void staff_roll_start_once(Task *task, ObjSolid *obj);

#endif  // ENEMY_TLB_STAFF_ROLL_H
