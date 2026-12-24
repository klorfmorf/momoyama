#ifndef OPENING_OP_OBJS_H
#define OPENING_OP_OBJS_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"
#include "sys/yamamoto.h"

typedef struct OpObjsWesternCastleWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float scale_speed;
    /* 0x08 */ float target_scale;
} OpObjsWesternCastleWork;  // size = 0xC

#define OP_OBJS_WESTERN_CASTLE_WORK(task) ((OpObjsWesternCastleWork *)(task)->work.words)

typedef struct LBALL_W {
    /* 0x00 */ float frames;
    /* 0x04 */ OpeningTrack x_track;
    /* 0x0C */ OpeningTrack y_track;
    /* 0x14 */ OpeningTrack z_track;
    /* 0x1C */ OpeningTrack scale_track;
    /* 0x24 */ float r;
    /* 0x28 */ OpeningTrack r_track;
    /* 0x30 */ float g;
    /* 0x34 */ OpeningTrack g_track;
    /* 0x3C */ float b;
    /* 0x40 */ OpeningTrack b_track;
    /* 0x48 */ float alpha;
    /* 0x4C */ OpeningTrack alpha_track;
    /* 0x54 */ Gfx *gfx;
} LBALL_W;  // size = 0x58

#define LBALL_WORK(task) ((LBALL_W *)(task)->work.words)

typedef struct KSMOKE_W {
    /* 0x00 */ float frames;
    /* 0x04 */ OpeningTrack x_track;
    /* 0x0C */ OpeningTrack y_track;
    /* 0x14 */ OpeningTrack z_track;
    /* 0x1C */ OpeningTrack scale_track;
    /* 0x24 */ float r;
    /* 0x28 */ OpeningTrack r_track;
    /* 0x30 */ float g;
    /* 0x34 */ OpeningTrack g_track;
    /* 0x3C */ float b;
    /* 0x40 */ OpeningTrack b_track;
    /* 0x48 */ float alpha;
    /* 0x4C */ OpeningTrack alpha_track;
    /* 0x54 */ Gfx *gfx;
} KSMOKE_W;  // size = 0x58

#define KSMOKE_WORK(task) ((KSMOKE_W *)(task)->work.words)

typedef struct OpObjsMonitorWork {
    /* 0x00 */ ObjSolid *screen;
    /* 0x04 */ ObjSolid *frame;
    /* 0x08 */ short timer;
    /* 0x0A */ unsigned char unk_0a[0x2];
} OpObjsMonitorWork;  // size = 0xC

#define OP_OBJS_MONITOR_WORK(task) ((OpObjsMonitorWork *)(task)->work.words)

typedef struct BsparkWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ float frames;
    /* 0x34 */ OpeningTrack x_track;
    /* 0x3C */ OpeningTrack y_track;
    /* 0x44 */ OpeningTrack z_track;
    /* 0x4C */ OpeningTrack scale_track;
    /* 0x54 */ float alpha;
    /* 0x58 */ OpeningTrack alpha_track;
    /* 0x60 */ Gfx *gfx;
} BsparkWork;  // size = 0x64

#define BSPARK_WORK(task) ((BsparkWork *)(task)->work.words)

void op_objs_img_start(ObjSolid *obj, OpeningImgFrame *frames, unsigned char index);
int op_objs_img_step(ObjSolid *obj, unsigned char index, unsigned char period);
int op_objs_img_step_loop(ObjSolid *obj, unsigned char index, unsigned char period);
void op_objs_battleship_main(Task *battleship, ObjSolid *obj);
void op_objs_battleship_set_frames(Task *battleship, float frames);
void op_objs_battleship_set_scale(Task *battleship, float scale);
void op_objs_battleship_set_pos(Task *battleship, float x, float y, float z, unsigned short rot);
void op_objs_battleship_get_pos(Task *battleship, float *x, float *y, float *z);
void op_objs_battleship_stop(Task *battleship);
void op_objs_battleship_turn_to(Task *battleship, float x, float z);
void op_objs_battleship_move_to(Task *battleship, float x, float y, float z);
Task *op_objs_battleship_create(Task *task, float x, float y, float z);
void op_objs_doors_main(Task *task, ObjSolid *obj);
Task *op_objs_doors_create(Task *task);
void op_objs_castle_main(Task *door, ObjSolid *obj);
void op_objs_castle_set_rot(Task *castle, float rot);
Task *op_objs_castle_create(Task *task, float x, float y, float z);
void op_objs_western_castle_main(Task *western_castle, ObjSolid *obj);
void op_objs_western_castle_set_frames(Task *western_castle, float frames);
void op_objs_western_castle_set_scale(Task *western_castle, float scale);
void op_objs_western_castle_set_rot(Task *western_castle, float rot);
void op_objs_western_castle_scale_to(Task *western_castle, float target);
Task *op_objs_western_castle_create(Task *task, float x, float y, float z);
void lball_main(Task *light_ball, ObjSolid *obj);
void lball_set_frames(Task *light_ball, float frames);
void lball_scale_to(Task *light_ball, float scale);
void lball_move_to(Task *light_ball, float x, float y, float z);
void lball_color_to(Task *light_ball, unsigned char r, unsigned char g, unsigned char b,
                    unsigned char a);
Task *lball_create(Task *task, float x, float y, float z, float scale, unsigned char r,
                   unsigned char g, unsigned char b, unsigned char a, int kind);
void op_objs_monitor_main(Task *monitor, ObjSolid *obj);
Task *op_objs_monitor_create(Task *task, float x, float y, float z, float to_x, float to_z);
void op_objs_beam_main(Task *beam, ObjSolid *obj);
void op_objs_beam_set_frames(Task *beam, float frames);
void op_objs_beam_scale_x_to(Task *beam, float target);
void op_objs_beam_scale_y_to(Task *beam, float target);
void op_objs_beam_face(Task *beam, float x, float y, float z, float to_x, float to_y, float to_z);
Task *op_objs_beam_create(Task *task, float x, float y, float z, unsigned char r, unsigned char g,
                          unsigned char b, unsigned char a);
void ksmoke_main(Task *smoke, ObjSolid *obj);
void ksmoke_set_frames(Task *smoke, float frames);
void ksmoke_scale_to(Task *smoke, float scale);
void ksmoke_move_to(Task *smoke, float x, float y, float z);
void ksmoke_color_to(Task *smoke, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a);
Task *ksmoke_create(Task *task, float x, float y, float z, float scale, unsigned char r,
                    unsigned char g, unsigned char b, unsigned char a, int kind);
void bspark_main(Task *explosion, ObjSolid *obj);
void bspark_set_frames(Task *explosion, float frames);
void bspark_scale_to(Task *explosion, float scale);
void bspark_set_pos(Task *explosion, float x, float y, float z);
void bspark_move_to(Task *explosion, float x, float y, float z);
void bspark_fade_to(Task *explosion, unsigned char alpha);
Task *bspark_create(Task *task, float x, float y, float z, float scale, unsigned char alpha,
                    int kind);

extern Gfx g_xlu_zcmp_dl[];
extern Gfx g_xlu_zupd_dl[];

#endif  // OPENING_OP_OBJS_H
