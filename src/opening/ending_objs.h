#ifndef OPENING_ENDING_OBJS_H
#define OPENING_ENDING_OBJS_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"
#include "sys/obj.h"
#include "sys/yamamoto.h"

#define SPACE_LOAD_TILE(pkt, timg, uls, ult, lrs, lrt)                                            \
    gDPPipeSync(pkt);                                                                             \
    gDPSetTextureImage(pkt, G_IM_FMT_CI, G_IM_SIZ_8b, 640, timg);                                 \
    gDPSetTile(pkt, G_IM_FMT_CI, G_IM_SIZ_8b,                                                     \
               (((lrs) - (uls) + 1) * G_IM_SIZ_8b_TILE_BYTES + 7) >> 3, 0, G_TX_LOADTILE, 0,      \
               G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP, 5, G_TX_NOLOD);                             \
    gDPLoadSync(pkt);                                                                             \
    gDPLoadTile(pkt, G_TX_LOADTILE, (uls) << G_TEXTURE_IMAGE_FRAC, (ult) << G_TEXTURE_IMAGE_FRAC, \
                (lrs) << G_TEXTURE_IMAGE_FRAC, (lrt) << G_TEXTURE_IMAGE_FRAC);                    \
    gDPPipeSync(pkt);                                                                             \
    gDPSetTile(pkt, G_IM_FMT_CI, G_IM_SIZ_8b,                                                     \
               (((lrs) - (uls) + 1) * G_IM_SIZ_8b_LINE_BYTES + 7) >> 3, 0, G_TX_RENDERTILE, 0,    \
               G_TX_CLAMP, 6, G_TX_NOLOD, G_TX_CLAMP, 5, G_TX_NOLOD);                             \
    gDPSetTileSize(pkt, G_TX_RENDERTILE, 0, 0, ((lrs) - (uls)) << G_TEXTURE_IMAGE_FRAC,           \
                   ((lrt) - (ult)) << G_TEXTURE_IMAGE_FRAC)

typedef enum SpbackMode { SPBACK_SPACE = 0, SPBACK_SUNSET = 1 } SpbackMode;

typedef enum EndingImpactAnim { ENDING_IMPACT_FLY = 6, ENDING_IMPACT_STAND = 7 } EndingImpactAnim;

typedef struct XpotWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ unsigned char unk_30[0x2];
    /* 0x32 */ unsigned short spin_x;
    /* 0x34 */ unsigned short spin_y;
    /* 0x36 */ unsigned short spin_z;
    /* 0x38 */ float frames;
    /* 0x3C */ OpeningTrack x_track;
    /* 0x44 */ OpeningTrack y_track;
    /* 0x4C */ OpeningTrack z_track;
    /* 0x54 */ OpeningTrack scale_track;
    /* 0x5C */ ObjSolid *model;
} XpotWork;  // size = 0x60

#define XPOT_WORK(task) ((XpotWork *)(task)->work.words)

typedef struct SpbackWork {
    /* 0x00 */ unsigned char unk_00[0x1];
    /* 0x01 */ unsigned char mode;
    /* 0x02 */ short steps;
    /* 0x04 */ float frames;
    /* 0x08 */ float x;
    /* 0x0C */ float x_speed;
    /* 0x10 */ float target_x;
    /* 0x14 */ float y;
    /* 0x18 */ float y_speed;
    /* 0x1C */ float target_y;
    /* 0x20 */ ObjGbg *image;
} SpbackWork;  // size = 0x24

#define SPBACK_WORK(task) ((SpbackWork *)(task)->work.words)

typedef struct Spback2Work {
    /* 0x00 */ unsigned char unk_00[0x2];
    /* 0x02 */ short steps;
    /* 0x04 */ float u;
    /* 0x08 */ float v;
    /* 0x0C */ float u_speed;
    /* 0x10 */ float v_speed;
    /* 0x14 */ float frames;
    /* 0x18 */ float alpha;
    /* 0x1C */ float target_alpha;
    /* 0x20 */ float alpha_speed;
    /* 0x24 */ ObjGbg *image;
} Spback2Work;  // size = 0x28

#define SPBACK2_WORK(task) ((Spback2Work *)(task)->work.words)

typedef struct EndingObjsPortraitWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float alpha;
    /* 0x08 */ float target_alpha;
    /* 0x0C */ float alpha_speed;
    /* 0x10 */ Gfx *gfx;
} EndingObjsPortraitWork;  // size = 0x14

#define ENDING_OBJS_PORTRAIT_WORK(task) ((EndingObjsPortraitWork *)(task)->work.words)

typedef struct KirakiraWork {
    /* 0x00 */ float anim_speed;
    /* 0x04 */ Gfx *gfx;
    /* 0x08 */ ObjSolid *model;
    /* 0x0C */ ObjSolid *model2;
} KirakiraWork;  // size = 0x10

#define KIRAKIRA_WORK(task) ((KirakiraWork *)(task)->work.words)

typedef struct EndingObjsSpaceWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float alpha;
    /* 0x08 */ float target_alpha;
    /* 0x0C */ float alpha_speed;
} EndingObjsSpaceWork;  // size = 0x10

#define ENDING_OBJS_SPACE_WORK(task) ((EndingObjsSpaceWork *)(task)->work.words)

typedef struct EndingObjsPhotoWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float alpha;
    /* 0x08 */ float target_alpha;
    /* 0x0C */ float alpha_speed;
    /* 0x10 */ unsigned char r1;
    /* 0x11 */ unsigned char g1;
    /* 0x12 */ unsigned char b1;
    /* 0x13 */ unsigned char r2;
    /* 0x14 */ unsigned char g2;
    /* 0x15 */ unsigned char b2;
    /* 0x16 */ unsigned char unk_16[0x2];
} EndingObjsPhotoWork;  // size = 0x18

#define ENDING_OBJS_PHOTO_WORK(task) ((EndingObjsPhotoWork *)(task)->work.words)

typedef struct EndingObjsImpactWork {
    /* 0x00 */ unsigned char act;
    /* 0x04 */ float anim_speed;
    /* 0x08 */ float frames;
    /* 0x0C */ OpeningTrack scale_track;
    /* 0x14 */ float x;
    /* 0x18 */ OpeningTrack x_track;
    /* 0x20 */ float y;
    /* 0x24 */ OpeningTrack y_track;
    /* 0x2C */ float z;
    /* 0x30 */ OpeningTrack z_track;
} EndingObjsImpactWork;  // size = 0x38

#define ENDING_OBJS_IMPACT_WORK(task) ((EndingObjsImpactWork *)(task)->work.words)

void xpot_main(Task *escape_pod, ObjSolid *obj);
void xpot_set_frames(Task *escape_pod, float frames);
void xpot_set_pos(Task *escape_pod, float x, float y, float z);
void xpot_get_pos(Task *escape_pod, float *x, float *y, float *z);
void xpot_stop(Task *escape_pod);
void xpot_face(Task *escape_pod, float x, float z);
void xpot_scale_to(Task *escape_pod, float scale);
void xpot_set_scale(Task *escape_pod, float scale);
void xpot_move_to(Task *escape_pod, float x, float y, float z);
Task *xpot_create(Task *task, float x, float y, float z);
void spback_main(Task *backdrop, ObjSolid *obj);
void spback_check(Task *backdrop);
void spback_set_frames(Task *backdrop, float frames);
void spback_scroll_to(Task *backdrop, float x, float y);
void spback_scroll(Task *backdrop, float speed_x, float speed_y, int steps);
Task *spback_create(Task *task, float x, float y, int mode);
void spback2_main(Task *backdrop, ObjSolid *obj);
void spback2_scroll(Task *backdrop, float speed_x, float speed_y, int steps);
void spback2_set_frames(Task *backdrop, float frames);
void spback2_fade_to(Task *backdrop, unsigned char alpha);
Task *spback2_create(Task *task, float x, float y, int draw_list);
void ending_objs_dancin_portrait_main(Task *dancin, ObjSolid *obj);
void ending_objs_dancin_portrait_set_frames(Task *dancin, float frames);
void ending_objs_dancin_portrait_fade_to(Task *dancin, unsigned char alpha);
Task *ending_objs_dancin_portrait_create(Task *task, float x, float y, float z);
void ending_objs_lily_portrait_main(Task *lily, ObjSolid *obj);
void ending_objs_lily_portrait_set_frames(Task *lily, float frames);
void ending_objs_lily_portrait_fade_to(Task *lily, unsigned char alpha);
Task *ending_objs_lily_portrait_create(Task *task, float x, float y, float z);
void kirakira_main(Task *twinkle, ObjSolid *obj);
Task *kirakira_create(Task *task, float x, float y, float z, float scale);
void ending_objs_impact_main(Task *impact, ObjSolid *obj);
void ending_objs_impact_set_frames(Task *impact, float frames);
void ending_objs_impact_scale_to(Task *impact, float scale);
void ending_objs_impact_set_anim(Task *impact, int mode);
void ending_objs_impact_face(Task *impact, float x, float z);
void ending_objs_impact_set_pos(Task *impact, float x, float y, float z);
void ending_objs_impact_get_pos(Task *impact, float *x, float *y, float *z);
void ending_objs_impact_set_scale(Task *impact, float scale);
void ending_objs_impact_move_to(Task *impact, float x, float y, float z);
Task *ending_objs_impact_create(Task *task, float x, float y, float z);
void ending_objs_cockpit_main(Task *task, ObjSolid *obj);
Task *ending_objs_cockpit_create(Task *task, float x, float y, float z);
void ending_objs_earth_main(Task *cockpit, ObjSolid *obj);
void ending_objs_earth_get_pos(Task *earth, float *x, float *y, float *z);
Task *ending_objs_earth_create(Task *task, float x, float y, float z);
void ending_objs_space_main(Task *space, ObjSolid *obj);
unsigned int g_make_space(unsigned int texels, unsigned int palette);
void ending_objs_space_set_draw_list(Task *space, int draw_list);
void ending_objs_space_set_frames(Task *space, float frames);
void ending_objs_space_fade_to(Task *space, unsigned char alpha);
Task *ending_objs_space_create(Task *task, float x, float y, float z, int draw_list,
                               unsigned char alpha);
void ending_objs_photo_make(void);
Gfx *ending_objs_photo_draw(Gfx *gfx, unsigned char r1, unsigned char g1, unsigned char b1,
                            unsigned char r2, unsigned char g2, unsigned char b2,
                            unsigned char alpha);
void ending_objs_photo_main(Task *photo, ObjSolid *obj);
void ending_objs_photo_set_frames(Task *photo, float frames);
void ending_objs_photo_fade_to(Task *photo, float alpha);
Task *ending_objs_photo_create(Task *task, unsigned char r1, unsigned char g1, unsigned char b1,
                               unsigned char r2, unsigned char g2, unsigned char b2);

#endif  // OPENING_ENDING_OBJS_H
