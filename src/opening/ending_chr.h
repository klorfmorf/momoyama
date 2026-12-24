#ifndef OPENING_ENDING_CHR_H
#define OPENING_ENDING_CHR_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"
#include "sys/yamamoto.h"

typedef enum EndingAnim {
    ENDING_ANIM_RUN = 0,
    ENDING_ANIM_TALK = 4,
    ENDING_ANIM_TALK_2 = 5,
    ENDING_ANIM_TURN_BACK = 6,
    ENDING_ANIM_IDLE = 7,
    ENDING_ANIM_LOOK_BEHIND = 9,
    ENDING_ANIM_GASP = 10,
    ENDING_ANIM_LAUGH = 11,
    ENDING_ANIM_STOP = 12,
    ENDING_ANIM_LAUGH_ONCE = 17
} EndingAnim;

typedef struct EndingChrFanGirlsWork {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ unsigned char unk_30[0x4];
    /* 0x34 */ float frames;
    /* 0x38 */ float x;
    /* 0x3C */ OpeningTrack x_track;
    /* 0x44 */ float y;
    /* 0x48 */ OpeningTrack y_track;
    /* 0x50 */ float z;
    /* 0x54 */ OpeningTrack z_track;
} EndingChrFanGirlsWork;  // size = 0x5C

#define ENDING_CHR_FAN_GIRLS_WORK(task) ((EndingChrFanGirlsWork *)(task)->work.words)

typedef struct Amazones2Work {
    /* 0x00 */ Link3DWork link;
    /* 0x30 */ short timer;
    /* 0x32 */ unsigned char unk_32[0x2];
} Amazones2Work;  // size = 0x34

#define AMAZONES2_WORK(task) ((Amazones2Work *)(task)->work.words)

typedef struct EndingChrStrawSandalWork {
    /* 0x00 */ unsigned char state;
    /* 0x04 */ float vel_x;
    /* 0x08 */ float vel_y;
    /* 0x0C */ float vel_z;
} EndingChrStrawSandalWork;  // size = 0x10

#define ENDING_CHR_STRAW_SANDAL_WORK(task) ((EndingChrStrawSandalWork *)(task)->work.words)

void ending_chr_sas_main(Task *sasuke, ObjSolid *obj);
void ending_chr_sas_set_anim(Task *sasuke, int anim, float blend);
void ending_chr_sas_set_frames(Task *sasuke, float frames);
void ending_chr_sas_set_pos(Task *sasuke, float x, float y, float z);
void ending_chr_sas_get_pos(Task *sasuke, float *x, float *y, float *z);
void ending_chr_sas_stop(Task *sasuke);
void ending_chr_sas_turn_to(Task *sasuke, float x, float z);
void ending_chr_sas_face(Task *sasuke, float x, float z);
void ending_chr_sas_walk_to(Task *sasuke, float x, float z);
void ending_chr_sas_hide(Task *sasuke);
void ending_chr_sas_show(Task *sasuke);
Task *ending_chr_sas_create(Task *task, float x, float y, float z);
void ending_chr_yae_main(Task *yae, ObjSolid *obj);
void ending_chr_yae_set_anim(Task *yae, int anim, float blend);
void ending_chr_yae_set_frames(Task *yae, float frames);
void ending_chr_yae_face(Task *yae, float x, float z);
void ending_chr_yae_set_pos(Task *yae, float x, float y, float z);
void ending_chr_yae_get_pos(Task *yae, float *x, float *y, float *z);
void ending_chr_yae_stop(Task *yae);
void ending_chr_yae_turn_to(Task *yae, float x, float z);
void ending_chr_yae_walk_to(Task *yae, float x, float z);
void ending_chr_yae_hide(Task *yae);
void ending_chr_yae_show(Task *yae);
Task *ending_chr_yae_create(Task *task, float x, float y, float z);
void ending_chr_ebi_main(Task *ebisumaru, ObjSolid *obj);
void ending_chr_ebi_set_anim(Task *ebisumaru, int anim, float blend);
void ending_chr_ebi_set_frames(Task *ebisumaru, float frames);
void ending_chr_ebi_face(Task *ebisumaru, float x, float z);
void ending_chr_ebi_set_pos(Task *ebisumaru, float x, float y, float z);
void ending_chr_ebi_get_pos(Task *ebisumaru, float *x, float *y, float *z);
void ending_chr_ebi_stop(Task *ebisumaru);
void ending_chr_ebi_turn_to(Task *ebisumaru, float x, float z);
void ending_chr_ebi_walk_to(Task *ebisumaru, float x, float z);
void ending_chr_ebi_hide(Task *ebisumaru);
void ending_chr_ebi_show(Task *ebisumaru);
Task *ending_chr_ebi_create(Task *task, float x, float y, float z);
void ending_chr_tombi_main(Task *tombi, ObjSolid *obj);
void ending_chr_tombi_set_frames(Task *tombi, float frames);
void ending_chr_tombi_move_to(Task *tombi, float x, float y, float z);
Task *ending_chr_tombi_create(Task *task, float x, float y, float z);
void ending_chr_town_main(Task *task, ObjSolid *obj);
Task *ending_chr_town_create(Task *task, float x, float y, float z);
void ending_chr_mountains_main(Task *town, ObjSolid *obj);
Task *ending_chr_mountains_create(Task *task, float x, float y, float z);
void ending_chr_fence_main(Task *mountains, ObjSolid *obj);
Task *ending_chr_fence_create(Task *task, float x, float y, float z);
void ending_chr_kyushu_main(Task *kyushu, ObjSolid *obj);
void ending_chr_kyushu_set_frames(Task *kyushu, float frames);
void ending_chr_kyushu_set_scale(Task *kyushu, float scale);
void ending_chr_kyushu_set_pos(Task *kyushu, float x, float y, float z, unsigned short rot);
void ending_chr_kyushu_get_pos(Task *kyushu, float *x, float *y, float *z);
void ending_chr_kyushu_stop(Task *kyushu);
void ending_chr_kyushu_move_to(Task *kyushu, float x, float y, float z);
Task *ending_chr_kyushu_create(Task *task, float x, float y, float z);
void ending_chr_crowd_main(Task *crowd, ObjSolid *obj);
void ending_chr_crowd_set_frames(Task *crowd, float frames);
void ending_chr_crowd_set_scale(Task *crowd, float scale);
void ending_chr_crowd_set_pos(Task *crowd, float x, float y, float z, unsigned short rot);
void ending_chr_crowd_get_pos(Task *crowd, float *x, float *y, float *z);
void ending_chr_crowd_stop(Task *crowd);
void ending_chr_crowd_move_to(Task *crowd, float x, float y, float z);
Task *ending_chr_crowd_create(Task *task, float x, float y, float z);
void amazones2_main(Task *fan_girl, ObjSolid *obj);
Task *amazones2_create(Task *task, int type, float x, float y, float z);
void ending_chr_fan_girls_main(Task *fan_girls, ObjSolid *obj);
void ending_chr_fan_girls_set_frames(Task *fan_girls, float frames);
void ending_chr_fan_girls_set_pos(Task *fan_girls, float x, float y, float z);
void ending_chr_fan_girls_get_pos(Task *fan_girls, float *x, float *y, float *z);
void ending_chr_fan_girls_stop(Task *fan_girls);
void ending_chr_fan_girls_move_to(Task *fan_girls, float x, float y, float z);
Task *ending_chr_fan_girls_create(Task *task, float x, float y, float z);
void ending_chr_straw_sandal_main(Task *straw_sandal, ObjSolid *obj);
void ending_chr_straw_sandal_stop(Task *straw_sandal);
Task *ending_chr_straw_sandal_create(Task *task, float x, float y, float z, float vel_x,
                                     float vel_y, float vel_z);

#endif  // OPENING_ENDING_CHR_H
