#ifndef OPENING_GETON_OBJS_H
#define OPENING_GETON_OBJS_H

#include "common.h"
#include "task.h"
#include "opening/opening.h"
#include "sys/obj.h"

typedef enum HaikeiKind { HAIKEI_SUNSET = 0, HAIKEI_SKY = 1, HAIKEI_HANGAR = 2 } HaikeiKind;

typedef enum GetonPlAnim {
    GETON_PL_IDLE = 8,
    GETON_PL_BLOW_SHELL = 13,
    GETON_PL_RISE = 14,
    GETON_PL_FALL = 15,
    GETON_PL_SEAT = 16
} GetonPlAnim;

typedef enum GetonImpactAnim {
    GETON_IMPACT_RAISE_HEAD = 6,
    GETON_IMPACT_HEAD_RAISED = 7
} GetonImpactAnim;

typedef struct GetonObjsPlWork {
    /* 0x00 */ unsigned char character;
    /* 0x01 */ unsigned char loop;
    /* 0x02 */ short img_period;
    /* 0x04 */ float anim_speed;
    /* 0x08 */ float frames;
    /* 0x0C */ float x;
    /* 0x10 */ OpeningTrack x_track;
    /* 0x18 */ float y;
    /* 0x1C */ OpeningTrack y_track;
    /* 0x24 */ float z;
    /* 0x28 */ OpeningTrack z_track;
    /* 0x30 */ float scale;
    /* 0x34 */ OpeningTrack scale_track;
    /* 0x3C */ unsigned short angle;
    /* 0x3E */ short turn_frames;
    /* 0x40 */ short turn_step;
    /* 0x44 */ ObjSolid *shadow;
} GetonObjsPlWork;  // size = 0x48

#define GETON_OBJS_PL_WORK(task) ((GetonObjsPlWork *)(task)->work.words)

typedef struct GetonObjsTritonShellWork {
    /* 0x00 */ Task *target;
} GetonObjsTritonShellWork;  // size = 0x4

#define GETON_OBJS_TRITON_SHELL_WORK(task) ((GetonObjsTritonShellWork *)(task)->work.words)

typedef struct GetonObjsImpactBustWork {
    /* 0x00 */ unsigned char unk_00;
    /* 0x01 */ unsigned char loop;
    /* 0x02 */ signed char eye_alpha_set;
    /* 0x04 */ unsigned short angle;
    /* 0x08 */ float frames;
    /* 0x0C */ float anim_speed;
    /* 0x10 */ float x;
    /* 0x14 */ OpeningTrack x_track;
    /* 0x1C */ float y;
    /* 0x20 */ OpeningTrack y_track;
    /* 0x28 */ float z;
    /* 0x2C */ OpeningTrack z_track;
    /* 0x34 */ float alpha;
    /* 0x38 */ OpeningTrack alpha_track;
    /* 0x40 */ float eye_alpha;
    /* 0x44 */ OpeningTrack eye_alpha_track;
    /* 0x4C */ OpeningTrack scale_track;
    /* 0x54 */ ObjSolid *model;
    /* 0x58 */ ObjSolid *eyes;
} GetonObjsImpactBustWork;  // size = 0x5C

#define GETON_OBJS_IMPACT_BUST_WORK(task) ((GetonObjsImpactBustWork *)(task)->work.words)

typedef struct GetonObjsFootMachineryWork {
    /* 0x00 */ float frames;
    /* 0x04 */ unsigned char unk_04;
    /* 0x05 */ unsigned char loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float z;
    /* 0x18 */ OpeningTrack y_track;
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ unsigned char unk_24[0x44];
    /* 0x68 */ int scroll;
} GetonObjsFootMachineryWork;  // size = 0x6C

#define GETON_OBJS_FOOT_MACHINERY_WORK(task) ((GetonObjsFootMachineryWork *)(task)->work.words)

typedef struct HaikeiWork {
    /* 0x00 */ unsigned char kind;
    /* 0x04 */ ObjSolid *models[4];
    /* 0x14 */ ObjGbg *image;
} HaikeiWork;  // size = 0x18

#define HAIKEI_WORK(task) ((HaikeiWork *)(task)->work.words)

typedef struct GetonObjsArmMachineryWork {
    /* 0x00 */ unsigned char unk_00[0x5];
    /* 0x05 */ unsigned char loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ unsigned char unk_0c[0x14];
    /* 0x20 */ ObjSolid *models[5];
    /* 0x34 */ int scroll;
} GetonObjsArmMachineryWork;  // size = 0x38

#define GETON_OBJS_ARM_MACHINERY_WORK(task) ((GetonObjsArmMachineryWork *)(task)->work.words)

typedef struct GetonObjsPartWork {
    /* 0x00 */ unsigned char unk_00[0x4];
    /* 0x04 */ float frames;
    /* 0x08 */ float alpha;
    /* 0x0C */ OpeningTrack alpha_track;
    /* 0x14 */ float scale_speed;
    /* 0x18 */ float target_scale;
} GetonObjsPartWork;  // size = 0x1C

#define GETON_OBJS_PART_WORK(task) ((GetonObjsPartWork *)(task)->work.words)

typedef struct GetonObjsBodyMachineryWork {
    /* 0x00 */ float frames;
    /* 0x04 */ unsigned char unk_04[0x1];
    /* 0x05 */ unsigned char loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ float alpha;
    /* 0x10 */ OpeningTrack alpha_track;
    /* 0x18 */ unsigned char unk_18[0x14];
    /* 0x2C */ ObjSolid *model;
    /* 0x30 */ int scroll;
} GetonObjsBodyMachineryWork;  // size = 0x34

#define GETON_OBJS_BODY_MACHINERY_WORK(task) ((GetonObjsBodyMachineryWork *)(task)->work.words)

typedef struct GetonObjsImpactWork {
    /* 0x00 */ unsigned char unk_00;
    /* 0x01 */ unsigned char loop;
    /* 0x02 */ unsigned short angle;
    /* 0x04 */ unsigned short angle_step;
    /* 0x08 */ float frames;
    /* 0x0C */ float anim_speed;
    /* 0x10 */ float x;
    /* 0x14 */ OpeningTrack x_track;
    /* 0x1C */ float y;
    /* 0x20 */ OpeningTrack y_track;
    /* 0x28 */ float z;
    /* 0x2C */ OpeningTrack z_track;
    /* 0x34 */ unsigned char stick_on;
    /* 0x36 */ unsigned short stick_angle;
    /* 0x38 */ ObjSolid *models[3];
} GetonObjsImpactWork;  // size = 0x44

#define GETON_OBJS_IMPACT_WORK(task) ((GetonObjsImpactWork *)(task)->work.words)

typedef struct GetonObjsHeadMachineryWork {
    /* 0x00 */ unsigned char unk_00[0x5];
    /* 0x05 */ unsigned char loop;
    /* 0x08 */ float anim_speed;
    /* 0x0C */ unsigned char unk_0c[0x14];
    /* 0x20 */ ObjSolid *model;
    /* 0x24 */ int scroll;
} GetonObjsHeadMachineryWork;  // size = 0x28

#define GETON_OBJS_HEAD_MACHINERY_WORK(task) ((GetonObjsHeadMachineryWork *)(task)->work.words)

typedef struct GetonObjsSeatWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
    /* 0x10 */ OpeningTrack y_track;
} GetonObjsSeatWork;  // size = 0x18

#define GETON_OBJS_SEAT_WORK(task) ((GetonObjsSeatWork *)(task)->work.words)

typedef struct GetonObjsPetalsWork {
    /* 0x00 */ unsigned char loop;
    /* 0x04 */ float anim_speed;
    /* 0x08 */ unsigned char unk_08[0x8];
    /* 0x10 */ float x;
    /* 0x14 */ float y;
    /* 0x18 */ float z;
} GetonObjsPetalsWork;  // size = 0x1C

#define GETON_OBJS_PETALS_WORK(task) ((GetonObjsPetalsWork *)(task)->work.words)

void geton_objs_triton_shell_main(Task *triton_shell, ObjSolid *obj);
Task *geton_objs_triton_shell_create(Task *task, int character, float x, float y, float z);
void geton_objs_impact_bust_main(Task *impact, ObjSolid *obj);
void geton_objs_impact_bust_set_anim(Task *impact, int anim);
void geton_objs_impact_bust_face(Task *impact, float x, float z);
void geton_objs_impact_bust_move_to(Task *impact, float x, float y, float z);
void geton_objs_impact_bust_set_draw_list(Task *impact, int draw_list);
void geton_objs_impact_bust_set_frames(Task *impact, float frames);
void geton_objs_impact_bust_get_pos(Task *impact, float *x, float *y, float *z);
void geton_objs_impact_bust_scale_to(Task *impact, float scale);
void geton_objs_impact_bust_set_scale(Task *impact, float scale);
void geton_objs_impact_bust_fade_to(Task *impact, unsigned char target);
void geton_objs_impact_bust_set_alpha(Task *impact, unsigned char value);
void geton_objs_impact_bust_fade_eyes_to(Task *impact, unsigned char target);
void geton_objs_impact_bust_set_eye_alpha(Task *impact, unsigned char value);
Task *geton_objs_impact_bust_create(Task *task, float x, float y, float z);
void geton_objs_beam_main(Task *beam, ObjSolid *obj);
void geton_objs_beam_set_frames(Task *beam, float frames);
void geton_objs_beam_scale_x_to(Task *beam, float target);
void geton_objs_beam_scale_y_to(Task *beam, float target);
void geton_objs_beam_face_away(Task *beam, float x, float y, float z);
Task *geton_objs_beam_create(Task *task, float x, float y, float z, unsigned char a);
void geton_objs_tube_main(Task *task, ObjSolid *obj);
void geton_objs_tube_set_pos(Task *tube, float x, float y, float z);
void geton_objs_tube_set_rot(Task *tube, float rot);
Task *geton_objs_tube_create(Task *task, float x, float y, float z);
void geton_objs_foot_machinery_main(Task *foot_machinery, ObjSolid *obj);
void geton_objs_foot_machinery_set_frames(Task *foot_machinery, float frames);
void geton_objs_foot_machinery_set_anim(Task *foot_machinery, int anim);
void geton_objs_foot_machinery_get_pos(Task *foot_machinery, float *x, float *y, float *z);
void geton_objs_foot_machinery_rise_to(Task *foot_machinery, float y);
Task *geton_objs_foot_machinery_create(Task *task, float x, float y, float z);
void geton_objs_foot_main(Task *foot, ObjSolid *obj);
void geton_objs_foot_set_frames(Task *foot, float frames);
void geton_objs_foot_scale_to(Task *foot, float scale);
void geton_objs_foot_set_scale(Task *foot, float scale);
void geton_objs_foot_fade_to(Task *foot, unsigned char target);
void geton_objs_foot_set_alpha(Task *foot, unsigned char alpha);
float geton_objs_foot_get_scale(Task *foot);
unsigned char geton_objs_foot_get_alpha(Task *foot);
Task *geton_objs_foot_create(Task *task, float x, float y, float z);
void geton_objs_arm_machinery_main(Task *arm_machinery, ObjSolid *obj);
Task *geton_objs_arm_machinery_create(Task *task, float x, float y, float z);
void geton_objs_arm_main(Task *arm, ObjSolid *obj);
void geton_objs_arm_set_frames(Task *arm, float frames);
void geton_objs_arm_scale_to(Task *arm, float scale);
void geton_objs_arm_set_scale(Task *arm, float scale);
void geton_objs_arm_fade_to(Task *arm, unsigned char target);
void geton_objs_arm_set_alpha(Task *arm, unsigned char alpha);
Task *geton_objs_arm_create(Task *task, float x, float y, float z);
void geton_objs_head_machinery_main(Task *head_machinery, ObjSolid *obj);
Task *geton_objs_head_machinery_create(Task *task, float x, float y, float z);
void geton_objs_body_machinery_main(Task *body_machinery, ObjSolid *obj);
void geton_objs_body_machinery_set_frames(Task *body_machinery, float frames);
void geton_objs_body_machinery_fade_to(Task *body_machinery, unsigned char target);
Task *geton_objs_body_machinery_create(Task *task, float x, float y, float z);
void geton_objs_impact_main(Task *impact, ObjSolid *obj);
void geton_objs_impact_set_anim(Task *impact, int anim);
void geton_objs_impact_set_spin(Task *impact, int angle);
void geton_objs_impact_face(Task *impact, float x, float z);
void geton_objs_impact_move_to(Task *impact, float x, float y, float z);
void geton_objs_impact_set_frames(Task *impact, float frames);
Task *geton_objs_impact_create(Task *task, float x, float y, float z);
void geton_objs_rising_sun_main(Task *rising_sun, ObjSolid *obj);
Task *geton_objs_rising_sun_create(Task *task, float x, float y, float z);
void geton_objs_seat_main(Task *seat, ObjSolid *obj);
void geton_objs_seat_set_frames(Task *seat, float frames);
void geton_objs_seat_rise_to(Task *seat, float y);
Task *geton_objs_seat_create(Task *task, float x, float y, float z);
void geton_objs_petals_main(Task *petals, ObjSolid *obj);
Task *geton_objs_petals_create(Task *task, float x, float y, float z, int rot_x);
void geton_objs_pl_main(Task *player, ObjSolid *obj);
void geton_objs_pl_set_anim(Task *player, int act, float frame);
void geton_objs_pl_set_frames(Task *player, float frames);
int geton_objs_pl_get_anim_speed(Task *player);
void geton_objs_pl_set_pos(Task *player, float x, float y, float z);
void geton_objs_pl_get_pos(Task *player, float *x, float *y, float *z);
void geton_objs_pl_stop(Task *player);
void geton_objs_pl_turn_to(Task *player, float x, float z);
void geton_objs_pl_face(Task *player, float x, float z);
void geton_objs_pl_walk_to(Task *player, float x, float z);
void geton_objs_pl_scale_to(Task *player, float target);
void geton_objs_pl_move_to(Task *player, float x, float y, float z);
void geton_objs_pl_hide(Task *player);
void geton_objs_pl_show(Task *player);
Task *geton_objs_pl_create(Task *task, int character, float x, float y, float z);
void geton_objs_pl_load(int index);
void haikei_main(Task *task, ObjSolid *obj);
void haikei_hide(Task *background);
Task *haikei_create(Task *task, int kind, float x, float y, float z);
void haikei_load(int index);

#endif  // OPENING_GETON_OBJS_H
