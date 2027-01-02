#ifndef OPENING_OPENING_H
#define OPENING_OPENING_H

#include "common.h"
#include "math_types.h"
#include "task.h"

typedef struct OpeningTrack {
    /* 0x00 */ float target;
    /* 0x04 */ float speed;
} OpeningTrack;  // size = 0x8

#ifdef EUROPE
#define OPENING_FRAMES(count) ((int)((count) * 5.0 / 6.0 + 0.9))
#define OPENING_SPEED(speed)  ((speed) * 6.0 / 5.0)
#else
#define OPENING_FRAMES(count) (count)
#define OPENING_SPEED(speed)  (speed)
#endif

#define OPENING_TRACK_MOVE(value, track)                     \
    if (ABS_DIFF((track).target, (value)) < (track).speed) { \
        (value) = (track).target;                            \
        (track).speed = 0.0f;                                \
    } else if ((track).target < (value)) {                   \
        (value) -= (track).speed;                            \
    } else {                                                 \
        (value) += (track).speed;                            \
    }

#define OPENING_TRACK_STEP(value, track, still) \
    if ((still) < (track).speed) {              \
        OPENING_TRACK_MOVE(value, track)        \
    }

typedef struct OpeningChrWork {
    /* 0x00 */ unsigned char still;
    /* 0x01 */ unsigned char loop;
    /* 0x04 */ float anim_speed;
    /* 0x08 */ float frames;
    /* 0x0C */ float x;
    /* 0x10 */ OpeningTrack x_track;
    /* 0x18 */ float y;
    /* 0x1C */ OpeningTrack y_track;
    /* 0x24 */ float z;
    /* 0x28 */ OpeningTrack z_track;
    /* 0x30 */ unsigned short angle;
    /* 0x32 */ short turn_frames;
    /* 0x34 */ short turn_step;
    /* 0x38 */ ObjSolid *shadow;
} OpeningChrWork;  // size = 0x3C

#define OPENING_CHR_WORK(task) ((OpeningChrWork *)(task)->work.words)

typedef struct OpeningBeamWork {
    /* 0x00 */ float frames;
    /* 0x04 */ float x;
    /* 0x08 */ float y;
    /* 0x0C */ float z;
    /* 0x10 */ float scale_x;
    /* 0x14 */ OpeningTrack scale_x_track;
    /* 0x1C */ float scale_y;
    /* 0x20 */ OpeningTrack scale_y_track;
    /* 0x28 */ float r;
    /* 0x2C */ float g;
    /* 0x30 */ float b;
    /* 0x34 */ float alpha;
    /* 0x38 */ ObjSolid *model;
} OpeningBeamWork;  // size = 0x3C

#define OPENING_BEAM_WORK(task) ((OpeningBeamWork *)(task)->work.words)

typedef struct OpeningImgFrame {
    /* 0x00 */ unsigned char *image;
    /* 0x04 */ unsigned short wave_no;
    /* 0x06 */ unsigned char pad_06[0x2];
} OpeningImgFrame;  // size = 0x8

typedef struct OpeningImgAnim {
    /* 0x0 */ unsigned char timer;
    /* 0x1 */ unsigned char index;
    /* 0x4 */ OpeningImgFrame *frames;
} OpeningImgAnim;  // size = 0x8

#define OPENING_IMG_ANIM(obj) ((OpeningImgAnim *)(obj)->work)

typedef struct OpeningMoveWork {
    /* 0x00 */ unsigned char still;
    /* 0x02 */ short timer;
    /* 0x04 */ float frames;
    /* 0x08 */ float x;
    /* 0x0C */ OpeningTrack x_track;
    /* 0x14 */ float y;
    /* 0x18 */ OpeningTrack y_track;
    /* 0x20 */ float z;
    /* 0x24 */ OpeningTrack z_track;
    /* 0x2C */ unsigned short angle;
    /* 0x2E */ short turn_frames;
    /* 0x30 */ short turn_step;
    /* 0x34 */ ObjSolid *model;
    /* 0x38 */ ObjSolid *barrier;
} OpeningMoveWork;  // size = 0x3C

#define OPENING_MOVE_WORK(task) ((OpeningMoveWork *)(task)->work.words)

typedef struct OpeningEntryWork {
    /* 0x00 */ unsigned char state;
} OpeningEntryWork;  // size = 0x1

#define OPENING_ENTRY_WORK(task) ((OpeningEntryWork *)(task)->work.words)

typedef struct OpeningFadeWork {
    /* 0x00 */ int unk_00;
    /* 0x04 */ float frames;
    /* 0x08 */ float alpha;
    /* 0x0C */ float target_alpha;
    /* 0x10 */ float alpha_speed;
    /* 0x14 */ unsigned char r;
    /* 0x15 */ unsigned char g;
    /* 0x16 */ unsigned char b;
    /* 0x17 */ unsigned char unk_17[0x1];
} OpeningFadeWork;  // size = 0x18

#define OPENING_FADE_WORK(task) ((OpeningFadeWork *)(task)->work.words)

typedef struct OpeningScissorWork {
    /* 0x00 */ unsigned short x;
    /* 0x02 */ unsigned short y;
    /* 0x04 */ unsigned short width;
    /* 0x06 */ unsigned short height;
    /* 0x08 */ Gwords gfx[3];
} OpeningScissorWork;  // size = 0x20

#define OPENING_SCISSOR_WORK(task) ((OpeningScissorWork *)(task)->work.words)

typedef struct OpeningSeqWork {
    /* 0x00 */ unsigned char state;
    /* 0x02 */ short timer;
    /* 0x04 */ Task *light;
    /* 0x08 */ Task *camera;
    /* 0x0C */ Task *fade;
    /* 0x10 */ Task *player;
    /* 0x14 */ Task *ebisumaru;
    /* 0x18 */ Task *manager;
    /* 0x1C */ Task *tombi;
    /* 0x20 */ Task *characters[4];
    /* 0x30 */ Task *effects[3];
    /* 0x3C */ Task *battleship;
    /* 0x40 */ Task *castle;
} OpeningSeqWork;  // size = 0x44

#define OPENING_SEQ_WORK(task) ((OpeningSeqWork *)(task)->work.words)

void opening_ldl_start(void);
void opening_ldl_init(void);
void opening_fade_main(Task *fade, ObjSolid *obj);
void opening_fade_set_frames(Task *fade, float frames);
void opening_fade_set_alpha(Task *fade, float level);
void opening_fade_set_color(Task *fade, unsigned char r, unsigned char g, unsigned char b);
void opening_fade_to(Task *fade, float target);
Task *opening_fade_create(Task *task);
void opening_scissor_main(Task *scissor, ObjSolid *obj);
Task *opening_scissor_create(Task *task, int x, int y, int width, int height, int draw_list);
void opening_hide_stage_add(void);
void opening_hide_stage(void);
void opening_hide_skybox(void);
void opening_show_skybox(void);
void opening_show_stage(void);
void opening_load_vram(void);
void opening_load_battleship(void);
void opening_clear_battleship(void);
void opening_load_chr(void);
void opening_clear_tombi(void);
void opening_load_battleship_interior(void);
int opening_load_battleship_interior_step(void);
void opening_clear_battleship_interior(void);
void opening_load_castle(void);
void opening_clear_castle(void);
void opening_main(Task *opening, ObjSolid *obj);
void opening_delete(Task *task);
Task *opening_create(Task *task);
void opening_entry_main(Task *entry, ObjSolid *obj);

extern Gfx *g_opening_ldl;

#endif  // OPENING_OPENING_H
