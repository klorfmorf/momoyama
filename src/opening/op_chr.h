#ifndef OPENING_OP_CHR_H
#define OPENING_OP_CHR_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"

typedef enum OpEbiAnim {
    OP_EBI_RUN = 0,
    OP_EBI_THROWN_OUT = 1,
    OP_EBI_GET_UP = 2,
    OP_EBI_STOP = 3,
    OP_EBI_DANCE = 4,
    OP_EBI_SHAKEN = 6,
    OP_EBI_IDLE = 7,
    OP_EBI_LOOK_UP = 8
} OpEbiAnim;

typedef enum OpManagerAnim {
    OP_MANAGER_IDLE = 0,
    OP_MANAGER_WALK = 1,
    OP_MANAGER_SCOLD = 2
} OpManagerAnim;

typedef struct OpChrPlWork {
    /* 0x00 */ unsigned char still;
    /* 0x02 */ unsigned short angle;
    /* 0x04 */ short turn_frames;
    /* 0x06 */ short turn_step;
    /* 0x08 */ float frames;
    /* 0x0C */ float x;
    /* 0x10 */ OpeningTrack x_track;
    /* 0x18 */ float y;
    /* 0x1C */ OpeningTrack y_track;
    /* 0x24 */ float z;
    /* 0x28 */ OpeningTrack z_track;
    /* 0x30 */ float scale;
    /* 0x34 */ OpeningTrack scale_track;
    /* 0x3C */ unsigned char hold_time;
    /* 0x40 */ float held_time;
} OpChrPlWork;  // size = 0x44

#define OP_CHR_PL_WORK(task) ((OpChrPlWork *)(task)->work.words)

typedef struct OpChrRedWomanWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float vel_z;
    /* 0x08 */ unsigned short angle;
    /* 0x0A */ short turn_frames;
    /* 0x0C */ short turn_step;
    /* 0x0E */ unsigned char unk_0e[0x2];
} OpChrRedWomanWork;  // size = 0x10

#define OP_CHR_RED_WOMAN_WORK(task) ((OpChrRedWomanWork *)(task)->work.words)

typedef struct OpChrMobWork {
    /* 0x00 */ unsigned char still;
} OpChrMobWork;  // size = 0x1

#define OP_CHR_MOB_WORK(task) ((OpChrMobWork *)(task)->work.words)

typedef struct OpChrDangoPlateWork {
    /* 0x00 */ unsigned char still;
    /* 0x04 */ float vel_x;
    /* 0x08 */ float vel_y;
    /* 0x0C */ float vel_z;
} OpChrDangoPlateWork;  // size = 0x10

#define OP_CHR_DANGO_PLATE_WORK(task) ((OpChrDangoPlateWork *)(task)->work.words)

typedef struct OpChrTombiWork {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ short timer;
    /* 0x04 */ ObjSolid *model;
    /* 0x08 */ float center_x;
    /* 0x0C */ float y;
    /* 0x10 */ float center_z;
    /* 0x14 */ float radius;
#ifdef EUROPE
    /* 0x18 */ float angle_sum;
    /* 0x1C */ unsigned short angle;
    /* 0x1E */ unsigned char unk_1e[0x2];
} OpChrTombiWork;  // size = 0x20
#else
    /* 0x18 */ unsigned short angle;
    /* 0x1A */ unsigned char unk_1a[0x2];
} OpChrTombiWork;  // size = 0x1C
#endif

#define OP_CHR_TOMBI_WORK(task) ((OpChrTombiWork *)(task)->work.words)

typedef struct OpChrManagerWork {
    /* 0x00 */ unsigned char still;
    /* 0x01 */ unsigned char loop;
    /* 0x02 */ unsigned short angle;
    /* 0x04 */ float anim_speed;
    /* 0x08 */ float frames;
    /* 0x0C */ float x;
    /* 0x10 */ OpeningTrack x_track;
    /* 0x18 */ float y;
    /* 0x1C */ OpeningTrack y_track;
    /* 0x24 */ float z;
    /* 0x28 */ OpeningTrack z_track;
} OpChrManagerWork;  // size = 0x30

#define OP_CHR_MANAGER_WORK(task) ((OpChrManagerWork *)(task)->work.words)

void op_chr_pl_main(Task *player, ObjSolid *obj);
void op_chr_pl_set_frames(Task *player, float frames);
void op_chr_pl_hold_time(Task *player);
void op_chr_pl_release_time(Task *player);
void op_chr_pl_set_pos(Task *player, float x, float y, float z);
void op_chr_pl_get_pos(Task *player, float *x, float *y, float *z);
void op_chr_pl_stop(Task *player);
void op_chr_pl_turn_to(Task *player, float x, float z);
void op_chr_pl_face(Task *player, float x, float z);
void op_chr_pl_walk_to(Task *player, float x, float z);
void op_chr_pl_scale_to(Task *player, float target);
void op_chr_pl_move_to(Task *player, float x, float y, float z);
void op_chr_pl_hide(Task *player);
void op_chr_pl_show(Task *player);
Task *op_chr_pl_create(Task *task, float x, float y, float z);
void op_chr_ebi_main(Task *ebisumaru, ObjSolid *obj);
void op_chr_ebi_set_anim(Task *ebisumaru, int anim, float blend);
void op_chr_ebi_set_frames(Task *ebisumaru, float frames);
void op_chr_ebi_set_pos(Task *ebisumaru, float x, float y, float z);
void op_chr_ebi_get_pos(Task *ebisumaru, float *x, float *y, float *z);
void op_chr_ebi_stop(Task *ebisumaru);
void op_chr_ebi_turn_to(Task *ebisumaru, float x, float z);
void op_chr_ebi_walk_to(Task *ebisumaru, float x, float z);
void op_chr_ebi_hide(Task *ebisumaru);
void op_chr_ebi_show(Task *ebisumaru);
Task *op_chr_ebi_create(Task *task, float x, float y, float z);
void op_chr_red_woman_main(Task *red_woman, ObjSolid *obj);
void op_chr_red_woman_turn_to(Task *red_woman, float x, float z);
Task *op_chr_red_woman_create(Task *task, float x, float y, float z);
void op_chr_old_man_main(Task *old_man, ObjSolid *obj);
Task *op_chr_old_man_create(Task *task, float x, float y, float z);
void op_chr_blue_man_main(Task *blue_man, ObjSolid *obj);
Task *op_chr_blue_man_create(Task *task, float x, float y, float z);
void op_chr_boy_main(Task *boy, ObjSolid *obj);
Task *op_chr_boy_create(Task *task, float x, float y, float z);
void op_chr_dango_plate_main(Task *dango_plate, ObjSolid *obj);
Task *op_chr_dango_plate_create(Task *task, int type, float x, float y, float z, float speed_x,
                                float speed_y, float speed_z);
void op_chr_tombi_main(Task *tombi, ObjSolid *obj);
void op_chr_tombi_get_pos(Task *tombi, float *x, float *y, float *z);
Task *op_chr_tombi_create(Task *task, float x, float y, float z);
void op_chr_manager_main(Task *manager, ObjSolid *obj);
void op_chr_manager_set_anim(Task *manager, int type);
void op_chr_manager_set_frames(Task *manager, float frames);
void op_chr_manager_walk_to(Task *manager, float x, float z);
Task *op_chr_manager_create(Task *task, float x, float y, float z);

#endif  // OPENING_OP_CHR_H
